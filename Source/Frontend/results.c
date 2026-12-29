#include "types.h"
#include "Render/material_color_and_fog_views.h"
#include "Frontend/archivedata.h"
#include "Pakinterfacescreen/ovl1_j.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ui/XFiles/x_stdio.h"
#include "XFiles/x_plus.h"
#include "Frontend/scenario_result_rows.h"
#include "Frontend/menuimage.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Ui/XFiles/x_plus.h"

/* unit RESULTS_ANIMATERESULTSOPTIONSSCREEN.CPP */
#include "Common/player_join_requests.h"
#include "Common/menulistscreen.h"
#include "Frontend/results_refreshtrialcataloguewidgets.h"
#include "Frontend/results_fillprofileweaponrows.h"
#include "Render/rangenode.h"
#include "Frontend/resultsoptionsscreen.h"
#include "Engine/scene_findtrackedactors.h"
#include "Ai/playerprofile.h"
#include "Frontend/node.h"
#include "Frontend/random.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"


/**
 * Runs the results options screen once per frame: slides the side panels, acts on a pending menu choice reply and pulses the highlight.
 * @behavior Consumes a ready menu choice reply first: a value other than -1 dims the item to alpha 90, marks the event handled and switches to that screen; -1 restores alpha 255 and reloads the completion flags. It then steps the screen state: slide in, flicker, idle, slide out, choice (state 8 sends result 11) or reload. The finished slide out switches to screen 3 in controller mode 4 and 7 otherwise. While idle it advances the clock and, with no reply, pulses the selected window alpha between 50 and 250.
 * @param element Unused menu element.
 * @param eventId Unused event identifier.
 * @param delta Ticks added to the highlight clock while the screen is idle.
 * @return Always zero.
 * @invariant g_trialCatalogueScreen MUST be valid while this handler is installed.
 */
s32 Results_AnimateResultsOptionsScreen(void *element, void *eventId, s32 delta) {
    s32 clock;

    if (g_selectionMessageReply.ready == 1) {
        g_selectionMessageReply.ready = 0;
        if (g_selectionMessageReply.value != -1) {
            g_trialCatalogueScreen->item->alpha = 90;
            MarkMenuEventHandled();
            SmXlate_SwitchScreen(g_selectionMessageReply.value);
            return 0;
        }
        g_trialCatalogueScreen->item->alpha = 0xFF;
        g_trialCatalogueScreen->state = 9;
    }
    switch (g_trialCatalogueScreen->state) {
    case 1:
        g_trialCatalogueScreen->leftPanel->x += (u16)g_trialCatalogueScreen->leftStep;
        g_trialCatalogueScreen->rightPanel->x -= (u16)g_trialCatalogueScreen->rightStep;
        if (--g_trialCatalogueScreen->slideFrames > 0) {
            break;
        }
        SoundElement_PlayFlatSound(3705);
        Widget_SetWidgetFlag08(g_trialCatalogueScreen->focusItem, 1);
        SmpFlicker_StartFlicker(g_trialCatalogueScreen->resource, 4);
        g_trialCatalogueScreen->state = 4;
        g_trialCatalogueScreen->slideFrames = 4;
        break;
    case 2:
        g_trialCatalogueScreen->leftPanel->x -= (u16)g_trialCatalogueScreen->leftStep;
        g_trialCatalogueScreen->rightPanel->x += (u16)g_trialCatalogueScreen->rightStep;
        if (--g_trialCatalogueScreen->slideFrames > 0) {
            break;
        }
        g_trialCatalogueScreen->state = 3;
        MarkMenuEventHandled();
        if (g_gameSettings.controllerMode == 4) {
            SmXlate_SwitchScreen(3);
        } else {
            SmXlate_SwitchScreen(7);
        }
        return 0;
    case 3:
        if (g_trialCatalogueScreen->controllerStateActivated == 0) {
            Tsmos_ActivateControllerState();
            g_trialCatalogueScreen->controllerStateActivated = 1;
        }
        break;
    case 4:
        g_trialCatalogueScreen->slideFrames = RW_CLAMP(g_trialCatalogueScreen->slideFrames - 1, 0, g_trialCatalogueScreen->slideFrames);
        if (g_trialCatalogueScreen->slideFrames <= 0 && SmpFlicker_IsFlickerIdle(g_trialCatalogueScreen->resource) != 0) {
            SmpFlicker_RestoreFlickerValue(g_trialCatalogueScreen->resource);
            g_trialCatalogueScreen->state = 3;
        }
        break;
    case 5:
        SoundElement_PlayFlatSound(3704);
        Widget_SetWidgetFlag08(g_trialCatalogueScreen->focusItem, 0);
        switch (g_gameSettings.controllerMode) {
        case 1:
        case 3:
        case 4:
            Results_ShowTrialPreviewBanner();
        }
        Results_HideTrialCatalogueWidgets();
        g_trialCatalogueScreen->state = 2;
        g_trialCatalogueScreen->slideFrames = 4;
        break;
    case 8:
        g_trialCatalogueScreen->state = 3;
        Results_HideTrialCatalogueWidgets();
        Random_SetMenuChoiceResult(11);
        return 0;
    case 9:
        g_trialCatalogueScreen->state = 3;
        Results_LoadTrialCompletionFlags();
        break;
    }
    if (g_trialCatalogueScreen->state == 3) {
        clock = g_trialCatalogueScreen->clock + delta;
        g_trialCatalogueScreen->clock = clock;
        if (g_selectionMessageReply.value == -1) {
            g_trialCatalogueScreen->window->alpha = (u32)(Math_Cosf(clock * 0.005f) * 100.0f + 150.0f);
        }
    }
    return 0;
}

/* unit RESULTS_RENDERRESULTSOPTIONSPREVIEW.CPP */
#include "Frontend/results.h"
#include "Menu/menu.h"
#include "Frontend/frontend_drawmodelpreview.h"
#include "Engine/defs.h"
#include "Common/playerprofiles.h"

/* Draw callback of the results screen g_trialCatalogueScreen: on draw event 1 in states 3, 8 or 9 it resets
   the fill colour g_menuModelFillEnabled to opaque white, and for each of the one or two viewports clips the
   display list to its rectangle in g_menuPlayerScissorRects (0, then 2 for the lower view), draws the player's panel through Preview_DrawModelPreview and restores the
   full-screen clip. Outside two-player mode (and unless GetMenuScreenOwner reports 0x19) it plays sound
   0x259 past the base at 0xA44 on the twentieth frame, raises the banner blink after six more
   frames, and fades the two banner sprites out by 30 per frame before hiding them. Returns zero. */

/* Loads the stage list of the results screen g_trialCatalogueScreen: clears its two 36-bit sets at 0xA74 and
   0xA79, copies into the first the 36 cleared-stage bits that the player record g_localPlayerProfiles[index at
   0xA5C] keeps for the current mode g_gameControllerMode (at 0x7E, 0x83, 0x88 or 0x8D for modes 1 to 4), and
   refreshes the list through Results_RefreshTrialCatalogueWidgets. */


/**
 * Draws the player model previews inside their frames and fades the preview banner away.
 * @behavior Acts only on event 1 in states 3, 8 and 9. It turns the menu model fill off, resets its colour to opaque white and draws one preview, or two in controller mode 2, each scissored to its rectangle. Outside mode 2, unless screen 25 owns the dispatch, it requests track selection + 601 on the 20th frame, starts the banner fade six frames later and lowers banner and shadow alpha by 30 per frame until both are hidden.
 * @param element Unused menu element.
 * @param eventId Unused event identifier.
 * @param event Event code; only 1 (draw) acts.
 * @return Always zero.
 */
s32 Results_RenderResultsOptionsPreview(void *element, void *eventId, s32 event) {
    s32 views;
    s32 i;
    s32 alpha;
    s32 k;

    if (event == 1 && (g_trialCatalogueScreen->state == 3 || g_trialCatalogueScreen->state == 8 || g_trialCatalogueScreen->state == 9)) {
        g_menuModelFillEnabled = 0;
        g_menuModelFillColor[0] = 255.0f;
        g_menuModelFillColor[1] = 255.0f;
        g_menuModelFillColor[2] = 255.0f;
        g_menuModelFillColor[3] = 255.0f;
        views = 1;
        if (g_gameSettings.controllerMode == 2) {
            views = 2;
        }
        for (i = 0, k = 0; i < views; i++, k = 2) {
            gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, g_menuPlayerScissorRects[k].left, g_menuPlayerScissorRects[k].top, g_menuPlayerScissorRects[k].right, g_menuPlayerScissorRects[k].bottom);
            Preview_DrawModelPreview(g_trialCatalogueScreen->panels[i]);
            gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WD - 1, SCREEN_HT - 1);
        }
        if (g_gameSettings.controllerMode != 2 && GetMenuScreenOwner() != 25) {
            if (g_trialCatalogueScreen->frames < 20) {
                if (++g_trialCatalogueScreen->frames == 20) {
                    k = g_trialCatalogueScreen->selection;
                    Menu_SetOptionsSceneSelection(k + 601);
                    g_trialCatalogueScreen->blinkDelay = 0;
                }
            }
            if (g_trialCatalogueScreen->blinkDelay != -1) {
                if (++g_trialCatalogueScreen->blinkDelay >= 6) {
                    g_trialCatalogueScreen->blinking = 1;
                    g_trialCatalogueScreen->blinkDelay = -1;
                }
            }
            if (g_trialCatalogueScreen->blinking == 1) {
                alpha = g_trialCatalogueScreen->banner->alpha;
                alpha -= 30;
                if (alpha <= 0) {
                    g_trialCatalogueScreen->blinking = 0;
                    Widget_SetWidgetFlag08(g_trialCatalogueScreen->bannerShadow, 0);
                    Widget_SetWidgetFlag08(g_trialCatalogueScreen->banner, 0);
                    alpha = 0xFF;
                }
                g_trialCatalogueScreen->banner->alpha = alpha;
                g_trialCatalogueScreen->bannerShadow->alpha = alpha;
            }
        }
    }
    return 0;
}

/**
 * Reloads the completed trial bits of the selected player for the current controller mode and redraws the catalogue.
 * @behavior Clears the 36 owned and pending bits, copies into the owned bits the profile level flags of the selected player for controller mode 1, 2, 3 or 4, and refreshes the catalogue widgets. In any other mode no bits are loaded.
 * @invariant g_trialCatalogueScreen MUST be valid and its player index set.
 */
void Results_LoadTrialCompletionFlags(void) {
    s32 i;

    i = 0;
    do {
        Defs_SetBitValue(g_trialCatalogueScreen->owned, i, 0);
        Defs_SetBitValue(g_trialCatalogueScreen->pending, i, 0);
        i++;
    } while (i < 36);
    switch (g_gameSettings.controllerMode) {
    case 1:
        i = 0;
        do {
            Defs_SetBitValue(g_trialCatalogueScreen->owned, i, Defs_TestBit(g_localPlayerProfiles[0].levelFlags[0] + g_trialCatalogueScreen->player * sizeof(g_localPlayerProfiles[0]), i));
            i++;
        } while (i < 36);
        break;
    case 2:
        i = 0;
        do {
            Defs_SetBitValue(g_trialCatalogueScreen->owned, i, Defs_TestBit(g_localPlayerProfiles[0].levelFlags[1] + g_trialCatalogueScreen->player * sizeof(g_localPlayerProfiles[0]), i));
            i++;
        } while (i < 36);
        break;
    case 3:
        i = 0;
        do {
            Defs_SetBitValue(g_trialCatalogueScreen->owned, i, Defs_TestBit(g_localPlayerProfiles[0].levelFlags[2] + g_trialCatalogueScreen->player * sizeof(g_localPlayerProfiles[0]), i));
            i++;
        } while (i < 36);
        break;
    case 4:
        i = 0;
        do {
            Defs_SetBitValue(g_trialCatalogueScreen->owned, i, Defs_TestBit(g_localPlayerProfiles[0].levelFlags[3] + g_trialCatalogueScreen->player * sizeof(g_localPlayerProfiles[0]), i));
            i++;
        } while (i < 36);
        break;
    }
    Results_RefreshTrialCatalogueWidgets();
}


/**
 * Extends a chain of linked trials, depth first, with the remaining trial nodes.
 * @behavior Appends to the path the first remaining node linked to the last node of the path, clears its remaining bit and recurses. The arrays are modified in place and no other state changes.
 * @param remaining Bit set of the 36 nodes not yet on the path; bits of appended nodes are cleared.
 * @param path Node indices ending with -1; it MUST hold at least one node and have room for 36 indices plus the terminator.
 * @return Always 1, even when no chain covers every remaining node.
 * @bug Every return is 1, so the recursive result test always succeeds and the backtracking code that restores a node never runs.
 */
s32 Results_FindUnlockPath(u8 *remaining, s32 *path) {
    s32 anyLeft;
    s32 node;
    s32 last;
    s32 linked;

    anyLeft = 0;
    node = 0;
    do {
        if (Defs_TestBit(remaining, node) == 1) {
            anyLeft = 1;
        }
        node++;
    } while (node < 36 && anyLeft == 0);
    if (anyLeft != 0) {
        last = 0;
        while (path[last] != -1) {
            last++;
        }
        last--;
        node = 0;
        while (node < 36) {
            if (Defs_TestBit(remaining, node) == 0) {
                node++;
            } else {
                linked = Results_IsUnlockLinked(g_trialCatalogueStages[path[last]].id, g_trialCatalogueStages[node].id);
                if (linked == 1) {
                    last++;
                    path[last] = node;
                    path[last + 1] = -1;
                    Defs_SetBitValue(remaining, node, 0);
                    if (Results_FindUnlockPath(remaining, path) == linked) {
                        return 1;
                    }
                    Defs_SetBitValue(remaining, node, 1);
                    path[last] = -1;
                    last--;
                }
                node++;
            }
        }
    }
    return 1;
}

/* unit RESULTS_UPDATERESULTSHEADING_DATA.CPP */
#if !(defined(VERSION_US_REV1))
const char g_characterAndTimeFormatText[27] =
    "[CHARACTER]\000%d:%02d\000[TIME]\000";
#endif

#if defined(VERSION_US_REV1)
const char k_ResultsUpdateresultsheadingEncodedBytes[27] =
    "[CHARACTER]\000%d:%02d\000[TIME]";
#endif

/* unit RESULTS_SETTRIALWEAPONROW.CPP */
/**
 * Shows a weapon icon on one row of the weapon list.
 * @behavior Finds the window of the row, hides its empty-row child and gives its icon child alpha 100 and the icon value of the weapon.
 * @param row Row index, 0 to 4; a larger value selects the first window of the first list.
 * @param weaponId Weapon whose icon is shown.
 * @param amount Zero selects the first list of row windows, nonzero the second list; the two player listing passes the player column here.
 * @hazard The window and its children MUST exist in the screen; the lookups are not checked for null.
 */
void Results_SetTrialWeaponRow(u32 row, s32 weaponId, s32 amount) {
    s32 id;
    MenuWidget *element;
    MenuWidget *field;
    s32 value;

    switch (row) {
    case 0:
        id = 479 + ID_SHIFT;
        if (amount == 0) {
            id = 329 + OPTION_SHIFT;
        }
        break;
    case 1:
        id = 480 + ID_SHIFT;
        if (amount == 0) {
            id = 332 + OPTION_SHIFT;
        }
        break;
    case 2:
        id = 481 + ID_SHIFT;
        if (amount == 0) {
            id = 333 + OPTION_SHIFT;
        }
        break;
    case 3:
        id = 482 + ID_SHIFT;
        if (amount == 0) {
            id = 334 + OPTION_SHIFT;
        }
        break;
    case 4:
        id = 483 + ID_SHIFT;
        if (amount == 0) {
            id = 335 + OPTION_SHIFT;
        }
        break;
    default:
        id = 329 + OPTION_SHIFT;
        break;
    }
    element = (MenuWidget *) Node_FindWidgetByResourceId(g_trialCatalogueScreen->root, id);
    Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(element, 331 + OPTION_SHIFT), 0);
    value = Results_GetWeaponIconValue(weaponId);
    field = (MenuWidget *) Node_FindWidgetByResourceId(element, 330 + OPTION_SHIFT);
    field->alpha = 100;
    field->value = value;
}

/**
 * Maps a weapon id to its icon value.
 * @behavior Searches the 8 entry main table, then the 4 entry bonus table and the 3 entry special table. No state changes.
 * @param id Weapon id to find.
 * @return The icon value of the first matching entry, or the first bonus entry when no table holds the id.
 */
int Results_GetWeaponIconValue(int id) {
 int i;
 for(i=0;i<8;i++) if(g_loadoutWeaponIds[i*4]==id) return g_loadoutWeaponItems[i].resource;
 for(i=0;i<4;i++) if(g_trialBonusWeaponIds[i*4]==id) return g_loadoutBonusWeaponItems[i*4];
 for(i=0;i<3;i++) if(g_trialSpecialWeaponIds[i*4]==id) return g_loadoutSpecialWeaponItems[i*4];
 return g_loadoutBonusWeaponItems[0];
}

/* unit CTRIALCATALOGUE_SHOWTRIALOPTIONCHILDREN.CPP */
#define g_gameSettingsView ((u8 *)&g_gameSettings)

#if defined(VERSION_DE)
/**
 * Widget resource ids of the weapon list rows of the trial catalogue for this language build.
 * @behavior Row lookups MUST use these ids.
 */
enum { RESULTS_OPTION_329 = 327, RESULTS_OPTION_331 = 329, RESULTS_OPTION_332 = 330, RESULTS_OPTION_333 = 331, RESULTS_OPTION_334 = 332, RESULTS_OPTION_335 = 333 };
#elif defined(VERSION_EU_X)
/**
 * Widget resource ids of the weapon list rows of the trial catalogue for this language build.
 * @behavior Row lookups MUST use these ids.
 */
enum { RESULTS_OPTION_329 = 333, RESULTS_OPTION_331 = 335, RESULTS_OPTION_332 = 336, RESULTS_OPTION_333 = 337, RESULTS_OPTION_334 = 338, RESULTS_OPTION_335 = 339 };
#else
/**
 * Widget resource ids of the weapon list rows of the trial catalogue for this language build.
 * @behavior Row lookups MUST use these ids.
 */
enum { RESULTS_OPTION_329 = 329, RESULTS_OPTION_331 = 331, RESULTS_OPTION_332 = 332, RESULTS_OPTION_333 = 333, RESULTS_OPTION_334 = 334, RESULTS_OPTION_335 = 335 };
#endif

/* The window table stores word-valued resource identifiers: the key is the word cast to 16 bits. The halfword at
   word+2 (the table symbol g_trialCatalogueStageIdLowHalves) is only its low half on big-endian MIPS. */
#define entryWindowKey(index) ((u16)g_trialCatalogueStages[index].id)



/**
 * Puts the five weapon rows of the first list back into their empty look.
 * @behavior Shows the empty-row child of each of the five row windows. Results_SetTrialWeaponRow hides that child again on the rows it fills. The second list of row windows is not touched.
 * @invariant g_trialCatalogueScreen MUST be valid.
 */
void CTrialCatalogue_ShowTrialOptionChildren(void) {
    s32 id = 0;
    s32 option;

    for (option = 0; option < 5; option++) {
        switch (option) {
        case 0:
            id = RESULTS_OPTION_329;
            break;
        case 1:
            id = RESULTS_OPTION_332;
            break;
        case 2:
            id = RESULTS_OPTION_333;
            break;
        case 3:
            id = RESULTS_OPTION_334;
            break;
        case 4:
            id = RESULTS_OPTION_335;
            break;
        }
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, id), RESULTS_OPTION_331), 1);
    }
}

/**
 * Tears the trial catalogue screen down.
 * @behavior Frees the screen block, activates the controller state, clears g_trialCatalogueScreen and releases the cinema sequence context.
 * @return Always zero.
 * @hazard Handlers of this screen MUST NOT run afterwards: the screen pointer is null.
 */
s32 CTrialCatalogue_CloseTrialOptionsScreen(void) {
    Cache_FreeMemory(g_trialCatalogueScreen);
    Tsmos_ActivateControllerState();
    g_trialCatalogueScreen = 0;
    Cinema_ReleaseSequenceContext();
    return 0;
}

/**
 * Moves the screen into its choice state when the confirm control reports its release value.
 * @behavior For event kind 3 with value 0 it marks the event handled, sets screen state 8, dims the item to alpha 90 and plays sound 3708. Other events do nothing.
 * @param first Unused.
 * @param second Unused.
 * @param event Event word; its high 16 bits give the event kind.
 * @param value Event value; only 0 acts.
 * @return Always zero.
 */
s32 CTrialCatalogue_HandleTrialOptionRelease(void *first, void *second, u32 event, s32 value) {
    ResultsOptionsScreen *state;

    if ((event >> 16) == 3 && value == 0) {
        MarkMenuEventHandled();
        state = g_trialCatalogueScreen;
        state->state = 8;
        state->item->alpha = 90;
        SoundElement_PlayFlatSound(3708);
    }
    return 0;
}

/**
 * Moves the trial cursor up.
 * @behavior Marks the event handled. On value 1, when the upper neighbor exists and its owned bit is set, plays sound 3709, restores the old window alpha (70 pending, 170 otherwise), selects the neighbor and refreshes the label. Outside controller mode 2 it also reshows the banner, restarts its timer and updates the heading; in mode 4 it reloads the character preview.
 * @param parent Widget tree that holds the trial windows.
 * @param eventId Unused event identifier.
 * @param eventPayload Unused event data.
 * @param event Event value; only 1 moves the cursor.
 * @return Always zero.
 */
s32 CTrialCatalogue_SelectNeighborAbove(void *parent, s32 eventId, s32 eventPayload, s32 event) {
    s32 next;
    s32 set;
    u8 *options;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    next = g_trialCatalogueNeighbors[1][g_trialCatalogueScreen->selection * 7];
    if (next == -1) {
        return 0;
    }
    set = Defs_TestBit(g_trialCatalogueScreen->owned, next);
    if (set != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    if (Defs_TestBit(g_trialCatalogueScreen->pending, g_trialCatalogueScreen->selection) == set) {
        g_trialCatalogueScreen->window->alpha = 70;
    } else {
        g_trialCatalogueScreen->window->alpha = 170;
    }
    g_trialCatalogueScreen->selection = next;
    g_trialCatalogueScreen->window = Node_FindWidgetByResourceId(parent, entryWindowKey(next));
    Results_RefreshTrialSelectionLabel();
    options = g_gameSettingsView;
    if (options[13] != 2) {
        Results_ShowTrialPreviewBanner();
        g_trialCatalogueScreen->frames = 0;
        Results_UpdateResultsHeading();
    }
    if (options[13] == 4) {
        Results_RefreshTrialCharacterPreview();
    }
    return 0;
}

/**
 * Moves the trial cursor down.
 * @behavior Marks the event handled. On value 1, when the lower neighbor exists and its owned bit is set, plays sound 3709, restores the old window alpha (70 pending, 170 otherwise), selects the neighbor and refreshes the label. Outside controller mode 2 it also reshows the banner, restarts its timer and updates the heading; in mode 4 it reloads the character preview.
 * @param parent Widget tree that holds the trial windows.
 * @param eventId Unused event identifier.
 * @param eventPayload Unused event data.
 * @param event Event value; only 1 moves the cursor.
 * @return Always zero.
 */
s32 CTrialCatalogue_SelectNeighborBelow(void *parent, s32 eventId, s32 eventPayload, s32 event) {
    s32 next;
    s32 set;
    u8 *options;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    next = g_trialCatalogueNeighbors[2][g_trialCatalogueScreen->selection * 7];
    if (next == -1) {
        return 0;
    }
    set = Defs_TestBit(g_trialCatalogueScreen->owned, next);
    if (set != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    if (Defs_TestBit(g_trialCatalogueScreen->pending, g_trialCatalogueScreen->selection) == set) {
        g_trialCatalogueScreen->window->alpha = 70;
    } else {
        g_trialCatalogueScreen->window->alpha = 170;
    }
    g_trialCatalogueScreen->selection = next;
    g_trialCatalogueScreen->window = Node_FindWidgetByResourceId(parent, entryWindowKey(next));
    Results_RefreshTrialSelectionLabel();
    options = g_gameSettingsView;
    if (options[13] != 2) {
        Results_ShowTrialPreviewBanner();
        g_trialCatalogueScreen->frames = 0;
        Results_UpdateResultsHeading();
    }
    if (options[13] == 4) {
        Results_RefreshTrialCharacterPreview();
    }
    return 0;
}

/**
 * Moves the trial cursor left.
 * @behavior Marks the event handled. On value 1, when the left neighbor exists and its owned bit is set, plays sound 3709, restores the old window alpha (70 pending, 170 otherwise), selects the neighbor and refreshes the label. Outside controller mode 2 it also reshows the banner, restarts its timer and updates the heading; in mode 4 it reloads the character preview.
 * @param parent Widget tree that holds the trial windows.
 * @param eventId Unused event identifier.
 * @param eventPayload Unused event data.
 * @param event Event value; only 1 moves the cursor.
 * @return Always zero.
 */
s32 CTrialCatalogue_SelectNeighborLeft(void *parent, s32 eventId, s32 eventPayload, s32 event) {
    s32 next;
    s32 set;
    u8 *options;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    next = g_trialCatalogueNeighbors[0][g_trialCatalogueScreen->selection * 7];
    if (next == -1) {
        return 0;
    }
    set = Defs_TestBit(g_trialCatalogueScreen->owned, next);
    if (set != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    if (Defs_TestBit(g_trialCatalogueScreen->pending, g_trialCatalogueScreen->selection) == set) {
        g_trialCatalogueScreen->window->alpha = 70;
    } else {
        g_trialCatalogueScreen->window->alpha = 170;
    }
    g_trialCatalogueScreen->selection = next;
    g_trialCatalogueScreen->window = Node_FindWidgetByResourceId(parent, entryWindowKey(next));
    Results_RefreshTrialSelectionLabel();
    options = g_gameSettingsView;
    if (options[13] != 2) {
        Results_ShowTrialPreviewBanner();
        g_trialCatalogueScreen->frames = 0;
        Results_UpdateResultsHeading();
    }
    if (options[13] == 4) {
        Results_RefreshTrialCharacterPreview();
    }
    return 0;
}

/**
 * Moves the trial cursor right.
 * @behavior Marks the event handled. On value 1, when the right neighbor exists and its owned bit is set, plays sound 3709, restores the old window alpha (70 pending, 170 otherwise), selects the neighbor and refreshes the label. Outside controller mode 2 it also reshows the banner, restarts its timer and updates the heading; in mode 4 it reloads the character preview.
 * @param parent Widget tree that holds the trial windows.
 * @param eventId Unused event identifier.
 * @param eventPayload Unused event data.
 * @param event Event value; only 1 moves the cursor.
 * @return Always zero.
 */
s32 CTrialCatalogue_SelectNeighborRight(void *parent, s32 eventId, s32 eventPayload, s32 event) {
    s32 next;
    s32 set;
    u8 *options;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    next = g_trialCatalogueNeighborZero[g_trialCatalogueScreen->selection * 7];
    if (next == -1) {
        return 0;
    }
    set = Defs_TestBit(g_trialCatalogueScreen->owned, next);
    if (set != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    if (Defs_TestBit(g_trialCatalogueScreen->pending, g_trialCatalogueScreen->selection) == set) {
        g_trialCatalogueScreen->window->alpha = 70;
    } else {
        g_trialCatalogueScreen->window->alpha = 170;
    }
    g_trialCatalogueScreen->selection = next;
    g_trialCatalogueScreen->window = Node_FindWidgetByResourceId(parent, entryWindowKey(next));
    Results_RefreshTrialSelectionLabel();
    options = g_gameSettingsView;
    if (options[13] != 2) {
        Results_ShowTrialPreviewBanner();
        g_trialCatalogueScreen->frames = 0;
        Results_UpdateResultsHeading();
    }
    if (options[13] == 4) {
        Results_RefreshTrialCharacterPreview();
    }
    return 0;
}

/**
 * Leaves the trial catalogue without choosing a trial.
 * @behavior Marks the event handled, hides the catalogue widgets and sends menu choice result 14.
 * @return Always zero.
 */
s32 CTrialCatalogue_ExitTrialCatalogue(void) {
    MarkMenuEventHandled();
    Results_HideTrialCatalogueWidgets();
    Random_SetMenuChoiceResult(14);
    return 0;
}

/**
 * Chooses the selected trial to play.
 * @behavior Marks the event handled, hides the catalogue widgets, stores the stage pair of the selected trial as the selected stage and sends menu choice result 25.
 * @return Always zero.
 */
s32 CTrialCatalogue_ConfirmTrialStage(void) {
    s32 selection;

    MarkMenuEventHandled();
    Results_HideTrialCatalogueWidgets();
    selection = g_trialCatalogueScreen->selection;
    Random_SetSelectedStage(g_trialCatalogueStages[selection].first, g_trialCatalogueStages[selection].second);
    Random_SetMenuChoiceResult(25);
    return 0;
}

/**
 * Routes a trial catalogue event to the first handler registered for it and this widget.
 * @behavior Walks the handler table until a null handler. A row matches when its event id equals eventId and its kind is the widget resource id or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.
 * @param eventObject Widget the event targets; MUST be non null when a row has the event id.
 * @param eventId Event identifier to match.
 * @param eventPayload First event argument, passed through.
 * @param eventValue Second event argument, passed through.
 * @param eventExtra Third event argument, passed through.
 * @return The result of the handler, or zero when no row matches.
 */
s32 CTrialCatalogue_DispatchCatalogueEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    TrialCatalogueEventHandlerFn *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_trialCatalogueEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_trialCatalogueEventHandlers;
        index = 0;
        do {
            if (g_trialCatalogueEventIds[index][0] == eventId) {
                actor = eventObject;
                actor_kind = actor->resource;
                table_kind = g_trialCatalogueEventKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventObject, eventId, eventPayload, eventValue, eventExtra);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

/**
 * Routes a trial options event to the first handler registered for it and this widget.
 * @behavior Walks the handler table until a null handler. A row matches when its event id equals eventId and its kind is the widget resource id or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.
 * @param eventObject Widget the event targets; MUST be non null when a row has the event id.
 * @param eventId Event identifier to match.
 * @param eventPayload First event argument, passed through.
 * @param eventValue Second event argument, passed through.
 * @param eventExtra Third event argument, passed through.
 * @return The result of the handler, or zero when no row matches.
 */
s32 CTrialCatalogue_DispatchOptionsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    TrialOptionsEventHandlerFn *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    struct MenuWidget *actor;

    if (g_trialOptionsEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_trialOptionsEventHandlers;
        index = 0;
        do {
            if (g_trialOptionsEventIds[index][0] == eventId) {
                actor = eventObject;
                actor_kind = actor->resource;
                table_kind = g_trialOptionsEventKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventObject, eventId, eventPayload, eventValue, eventExtra);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

/* unit RESULTS_CREATERESULTSOPTIONSSCREEN.CPP */
/**
 * Converts a US resource id of the results options screen to the id of the built version.
 * @behavior Subtracts 2 on de, adds 4 on eu-x and keeps the id elsewhere. No state changes.
 * @param id Resource id in the US numbering.
 * @return The id in the numbering of this build.
 */
static inline s32 resultsRes(s32 id) {
#if defined(VERSION_DE)
    return id - 2;
#elif defined(VERSION_EU_X)
    return id + 4;
#else
    return id;
#endif
}

#if defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_EU) || defined(VERSION_DE) || defined(VERSION_EU_X)
void Results_SelectSuggestedTrial(void);
void Frontend_InitMenuImage(s32 *record, s32 first, s32 second, s32 third, s32 fourth);

/* The option block at g_gameOptions: its byte 5 is the screen mode, also read as g_gameControllerMode elsewhere. */
/**
 * View of the option block whose byte 5 holds the screen mode.
 * @behavior Readers use the mode to tell which kind of game is set up.
 */
struct GameOptions {
    /** Leading word of the option block. @behavior Readers of the mode MUST NOT depend on it. */
    s32 word0;
    /** Byte ahead of the mode. @behavior Readers of the mode MUST NOT depend on it. */
    u8 byte4;
    /** Screen mode of the game. @behavior MUST match the controller mode. */
    u8 mode;
};
/**
 * Builds the results options screen with its side panels about to slide in.
 * @behavior Allocates and publishes g_trialCatalogueScreen, creates the overlay node and flicker widget, moves both side panels off screen for a four frame slide and selects the first active player, or 0. It deactivates players marked for clearing, loads completion flags, picks the suggested trial, resets the menu choice reply to -1, sets up the preview banner, weapon rows and heading by controller mode, and plays sound 3704.
 * @param rootWidget Root widget of the screen; it MUST contain the panel, item and label resources looked up here.
 * @return Always zero.
 * @hazard The allocation and the widget lookups are not checked for null.
 */
s32 Results_CreateResultsOptionsScreen(MenuWidget *rootWidget) {
    ResultsOptionsScreen *screen;
    s32 i;
    s32 d;
    s32 mode;
    MenuWidget *wLeft;
    MenuWidget *wRight;
    MenuWidget *wHead;
    MenuWidget *wItem;
    screen = Cache_AllocateMemory(2688);
    g_trialCatalogueScreen = screen;
    screen->root = rootWidget;
    g_trialCatalogueScreen->nodes = SmpOverlay_CreateOverlayNode(rootWidget, 4);
    SmpOverlay_ShowSlotById(rootWidget, 0, resultsRes(318));
    SmpOverlay_ShowSlotById(rootWidget, 1, resultsRes(318));
    SmpOverlay_ShowSlotById(rootWidget, 2, resultsRes(318));
    SmpOverlay_ShowSlotById(rootWidget, 3, resultsRes(318));
    for (i = 0; i < 36; i++) {
        Defs_SetBitValue(g_trialCatalogueScreen->owned, i, 0);
        Defs_SetBitValue(g_trialCatalogueScreen->pending, i, 0);
    }
    g_trialCatalogueScreen->state = 1;
    g_trialCatalogueScreen->slideFrames = 4;
    wLeft = Node_FindWidgetByResourceId(rootWidget, resultsRes(325));
    g_trialCatalogueScreen->leftPanel = wLeft;
    wLeft->x -= wLeft->width;
    g_trialCatalogueScreen->leftStep = g_trialCatalogueScreen->leftPanel->width / 4;
    d = g_trialCatalogueScreen->leftPanel->width - g_trialCatalogueScreen->leftStep * 4;
    g_trialCatalogueScreen->leftPanel->x += d;
    wRight = Node_FindWidgetByResourceId(rootWidget, resultsRes(324));
    g_trialCatalogueScreen->rightPanel = wRight;
    wRight->x += wRight->width;
    g_trialCatalogueScreen->rightStep = g_trialCatalogueScreen->rightPanel->width / 4;
    d = g_trialCatalogueScreen->rightPanel->width - g_trialCatalogueScreen->rightStep * 4;
    g_trialCatalogueScreen->rightPanel->x -= d;
    g_trialCatalogueScreen->resource = SmpFlicker_CreateFlickerWidget(resultsRes(321), 110);
    wHead = Node_FindWidgetByResourceId(rootWidget, resultsRes(319));
    g_trialCatalogueScreen->focusItem = wHead;
    Widget_SetWidgetFlag08(wHead, 0);
    g_trialCatalogueScreen->owner = (void *)Node_FindWidgetByResourceId(rootWidget, resultsRes(340));
    g_trialCatalogueScreen->item155 = Node_FindWidgetByResourceId(rootWidget, resultsRes(341));
    g_trialCatalogueScreen->player = 0;
    for (i = 0; i < 4; i++) {
        if (((PlayerSettings *)g_playerSettings)[i].enabled == 1) {
            g_trialCatalogueScreen->player = i;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (((PlayerSettings *)g_playerSettings)[i].computer == 1) {
            ((PlayerSettings *)g_playerSettings)[i].enabled = 0;
            ((PlayerSettings *)g_playerSettings)[i].computer = 0;
        }
    }
    Results_LoadTrialCompletionFlags();
    Results_SelectSuggestedTrial();
    g_trialCatalogueScreen->window = Node_FindWidgetByResourceId(rootWidget, (u16)g_trialCatalogueStages[g_trialCatalogueScreen->selection].id);
    Results_RefreshTrialSelectionLabel();
    g_selectionMessageReply.ready = 0;
    g_selectionMessageReply.value = -1;
    Frontend_InitMenuImage((s32 *)g_trialCatalogueScreen, 103, 0, 0, 0);
    wItem = Node_FindWidgetByResourceId(rootWidget, resultsRes(337));
    g_trialCatalogueScreen->item = wItem;
    wItem->alpha = 0xFF;
    g_trialCatalogueScreen->modeFlag = 0;
    mode = g_gameOptions.mode;
    if (mode < 5) {
        if (mode >= 3) {
            g_trialCatalogueScreen->modeFlag = 1;
            /* This call passes the catalogue pointer. The preview reads the selection
             * and player from the global trial catalogue. */
            Results_RefreshTrialCharacterPreview(g_trialCatalogueScreen);
        }
    }
    g_trialCatalogueScreen->blinking = 0;
    g_trialCatalogueScreen->frames = 0;
    g_trialCatalogueScreen->blinkDelay = -1;
    switch (g_gameOptions.mode) {
    case 1:
    case 3:
    case 4:
        g_trialCatalogueScreen->bannerShadow = Node_FindWidgetByResourceId(rootWidget, resultsRes(317));
        Menu_InitializeOptionsScene();
        g_trialCatalogueScreen->banner = Node_FindWidgetByResourceId(rootWidget, resultsRes(327));
        Node_FindWidgetByResourceId(rootWidget, resultsRes(328))->alpha = 110;
        break;
    case 2:
        break;
    }
    switch (g_gameOptions.mode) {
    case 1:
        Results_FillProfileWeaponRows();
        break;
    case 3:
        Results_FillSelectedPlayerWeaponRows();
        break;
    case 2:
        Results_FillTwoPlayerWeaponRows();
        break;
    }
    if (g_gameOptions.mode != 2) {
        Results_UpdateResultsHeading();
    }
    SoundElement_PlayFlatSound(3704);
    return 0;
}
#endif

/**
 * Starts the character model previews of the first two active players.
 * @behavior Sets the menu model flag, deactivates the controller state, clears the flag that records its reactivation and initialises one preview per active player, up to two, with the portrait scale, position, distance and light of that character.
 * @return Always zero.
 * @invariant g_trialCatalogueScreen MUST be valid.
 */
s32 Results_ShowResultsPlayerModels(void) {
    s32 shown;
    s32 layout;
    s32 previewOffset;
    s32 row;
    s32 i;
    CVector3 scale;
    PlayerSettings *status;
    s32 statusOffset;

    Tsmos_SetMenuModelFlag(1);
    Tsmos_DeactivateControllerState();
    shown = 0;
    layout = 0;
    i = 0;
    statusOffset = 0;
    previewOffset = 32;
    g_trialCatalogueScreen->controllerStateActivated = 0;
next:
    status = (PlayerSettings *)((char *)g_playerSettings + statusOffset);
    if (status->enabled == 1) {
        shown++;
        row = Key_FindKeyIndex(status->character);
        scale.x = g_characterPortraitRecords[row].scale[layout];
        scale.y = g_characterPortraitRecords[row].scale[layout];
        scale.z = g_characterPortraitRecords[row].scale[layout];
        Preview_InitModelPreview((char *)g_trialCatalogueScreen + previewOffset, 9, status->character + 911, 75, 24000, scale,
                      g_characterPortraitRecords[row].position[layout], g_characterPortraitRecords[row].distance[layout],
                      g_characterPortraitRecords[row].light[layout]);
        previewOffset += 1192;
        layout = 2;
        if (shown >= layout) {
            goto done;
        }
    }
    i++;
    statusOffset += sizeof(PlayerSettings);
    if (i < 4) {
        goto next;
    }
done:
    return 0;
}

/* unit RESULTS_REFRESHTRIALCATALOGUEWIDGETS.CPP */
#include "Achieve/achieve.h"

/* Hides every model named by the sixty-four 12-byte entries of g_arenaCompatibilityTable: for each entry it looks
   up the first and second identifier in the current screen's context at 0x970 through Node_FindWidgetByResourceId
   and disables the object with Widget_SetWidgetFlag08_EquipActivateequipmentpanel, and does the same for the third identifier unless it
   is -1. The identifiers are passed as their low halfword, and the loop walks a manual byte offset
   so the table address is not hoisted. */
/**
 * Hides the whole trial catalogue.
 * @behavior Hides every widget named by the 64 entries of the arena compatibility table: the first two ids of each entry and the third unless it is -1.
 * @invariant g_trialCatalogueScreen MUST be valid and its root widget tree MUST contain those ids.
 */
void Results_HideTrialCatalogueWidgets(void) {
    s32 absentResource;
    s32 byteOffset;
    s32 index;

    /* The ROM indexes the table by a byte offset on every pass, so the table address is not hoisted out of the loop. */
#define CATALOGUE_PAIR_AT(offset) ((struct Pair *)((u8 *)g_arenaCompatibilityTable + (offset)))
    index = 0;
    absentResource = -1;
    byteOffset = index;
    do {
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_trialCatalogueScreen->root, CATALOGUE_PAIR_AT(byteOffset)->a & 0xFFFF), 0);
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_trialCatalogueScreen->root, CATALOGUE_PAIR_AT(byteOffset)->b & 0xFFFF), 0);
        if (CATALOGUE_PAIR_AT(byteOffset)->c.id != absentResource) {
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_trialCatalogueScreen->root, (u16)CATALOGUE_PAIR_AT(byteOffset)->c.id), 0);
        }
        index += 1;
        byteOffset += sizeof(struct Pair);
    } while (index < 64);
#undef CATALOGUE_PAIR_AT
}


/**
 * Finds the catalogue index of a stage id.
 * @behavior Searches the 36 catalogue stages. No state changes.
 * @param resourceKey Stage id to look for.
 * @return The stage index, or zero when none matches.
 */
static inline s32 Results_FindTrialCatalogueStageIndex(s32 resourceKey) {
    s32 index;

    for (index = 0; index < 36; index++) {
        if (g_trialCatalogueStages[index].id == resourceKey) {
            return index;
        }
    }
    return 0;
}

/**
 * Redraws the trial catalogue so that only the trials open to the player show, each shaded by its progress.
 * @behavior Hides everything, then treats every trial as available, except in controller mode 1 where only trial 0 and the trials some preset of the player character unlocks are. Available entries show at alpha 20. It marks trials unlocked by completed ones as pending, adds pending bits to the owned bits and sets completed entries to alpha 170 and pending ones to 70.
 * @note After this call the owned bits mean selectable trials: completed ones plus pending ones.
 * @hazard The preset lookup of controller mode 1 is not checked for null.
 */
void Results_RefreshTrialCatalogueWidgets(void) {
    u8 availableFlags[8];
    Preset *unlockedPreset;
    SlotSelectionWidget *widget;
    s32 entryIndex, unlockSlot, unlockIndex;
    s32 unlockValue;
    s32 resourceKey;
    Shared_Game *playerSettings, *settings;
    u8 opacity;
    Results_HideTrialCatalogueWidgets();
    for (entryIndex = 0; entryIndex < 36; entryIndex++) {
        Defs_SetBitValue(availableFlags, entryIndex, 0);
    }
    Defs_SetBitValue(availableFlags, 0, 1);
    settings = &g_gameSettings;
    if (settings->controllerMode == 1) {
        playerSettings = settings;
        for (entryIndex = 0; entryIndex < 36; entryIndex++) {
            unlockedPreset = Achieve_CopyPreset(entryIndex, 0, g_trialCatalogueScreen->player[playerSettings->playerSettings].character);
            unlockValue = unlockedPreset->bytes[1];
            if (unlockValue > 0) Defs_SetBitValue(availableFlags, unlockValue - 1, 1);
            for (unlockSlot = 0; unlockSlot < 3; unlockSlot++) {
                unlockValue = *((u8 *)unlockedPreset + unlockSlot + 2);
                if (unlockValue > 0) Defs_SetBitValue(availableFlags, unlockValue - 1, 1);
            }
        }
    } else {
        for (entryIndex = 0; entryIndex < 36; entryIndex++) {
            Defs_SetBitValue(availableFlags, entryIndex, 1);
        }
    }
    for (entryIndex = 0; entryIndex < 64; entryIndex++) {
        resourceKey = g_arenaCompatibilityTable[entryIndex].a;
        unlockIndex = Results_FindTrialCatalogueStageIndex(resourceKey);
        if (Defs_TestBit((s32)availableFlags, unlockIndex) == 1) {
            widget = Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, (u16)g_arenaCompatibilityTable[entryIndex].a);
            Widget_SetWidgetFlag08(widget, 1);
            widget->alpha = 20;
            resourceKey = g_arenaCompatibilityTable[entryIndex].b;
            unlockIndex = Results_FindTrialCatalogueStageIndex(resourceKey);
            if (Defs_TestBit((s32)availableFlags, unlockIndex) == 1) {
                widget = Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, (u16)g_arenaCompatibilityTable[entryIndex].b);
                Widget_SetWidgetFlag08(widget, 1);
                widget->alpha = 20;
                if (g_arenaCompatibilityTable[entryIndex].c.id != -1) {
                    widget = Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, (u16)g_arenaCompatibilityTable[entryIndex].c.id);
                    Widget_SetWidgetFlag08(widget, 1);
                    widget->alpha = 20;
                }
            }
        }
    }
    for (entryIndex = 0; entryIndex < 36; entryIndex++) {
        if (Defs_TestBit((s32)g_trialCatalogueScreen->owned, entryIndex) == 1) ((void (*)(s32))Results_MarkLinkedTrialsAvailable)(entryIndex);
    }
    for (entryIndex = 0; entryIndex < 36; entryIndex++) {
        if (Defs_TestBit((s32)g_trialCatalogueScreen->pending, entryIndex) == 1) Defs_SetBitValue(g_trialCatalogueScreen->owned, entryIndex, 1);
    }
    for (entryIndex = 0; entryIndex < 64; entryIndex++) {
        opacity = 170;
        resourceKey = g_arenaCompatibilityTable[entryIndex].a;
        unlockIndex = Results_FindTrialCatalogueStageIndex(resourceKey);
        if (Defs_TestBit((s32)g_trialCatalogueScreen->owned, unlockIndex) == 1) {
            widget = Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, (u16)g_arenaCompatibilityTable[entryIndex].a);
            if (Defs_TestBit((s32)g_trialCatalogueScreen->pending, unlockIndex) == 1) { widget->alpha = 70; opacity = 70; }
            else widget->alpha = 170;
            resourceKey = g_arenaCompatibilityTable[entryIndex].b;
            unlockIndex = Results_FindTrialCatalogueStageIndex(resourceKey);
            if (Defs_TestBit((s32)g_trialCatalogueScreen->owned, unlockIndex) == 1) {
                widget = Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, (u16)g_arenaCompatibilityTable[entryIndex].b);
                if (Defs_TestBit((s32)g_trialCatalogueScreen->pending, unlockIndex) == 1) { widget->alpha = 70; opacity = 70; }
                else widget->alpha = 170;
                if (g_arenaCompatibilityTable[entryIndex].c.id != -1) {
                    widget = Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, (u16)g_arenaCompatibilityTable[entryIndex].c.id);
                    widget->alpha = opacity;
                }
            }
        }
    }
}

/* Updates the selected player's appearance and creates its results-screen model. */
#include "Results/frontend_activateresultsaction.h"

#include "Frontend/results_layouts.h"



/**
 * Shows the weapons and character model of the selected trial.
 * @behavior Only in controller mode 4: fills the weapon rows from the level data of the selected trial, stores the trial character in the selected player settings and starts a model preview of it in the first panel.
 * @invariant g_trialCatalogueScreen MUST be valid with its selection and player set.
 */
void Results_RefreshTrialCharacterPreview(void) {
    CVector3 scale;
    s32 trialSelection;
    s32 portraitIndex;
    u8 kind;
    PlayerSettings *entry;
    Shared_Game *settings = (Shared_Game *)&g_gameSettings;
    if (settings->controllerMode == 4) {
        trialSelection = g_trialCatalogueScreen->selection;
        entry = &((Shared_Game *)&g_gameSettings)->playerSettings[g_trialCatalogueScreen->player];
        Results_FillTrialPresetWeaponRows(trialSelection);
        kind = ((PreviewRecord *)Scene_GetBlLevelData(&g_world, trialSelection))->character;
        entry->character = kind;
        portraitIndex = Key_FindKeyIndex((s8)kind);
        scale.x = g_characterPortraitRecords[portraitIndex].scale[0];
        scale.y = g_characterPortraitRecords[portraitIndex].scale[0];
        scale.z = g_characterPortraitRecords[portraitIndex].scale[0];
        Preview_InitModelPreview((ModelPreview *)g_trialCatalogueScreen->panels, 9, entry->character + 911, 75, 24000, scale,
                         g_characterPortraitRecords[portraitIndex].position[0], g_characterPortraitRecords[portraitIndex].distance[0],
                         g_characterPortraitRecords[portraitIndex].light[0]);
    }
}

/* unit RESULTS_UPDATERESULTSHEADING.CPP */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define RES_TIMEFMT g_resultsBestTimeFormatEuro
#define RES_TIMEPOST g_resultsBestTimePlaceholderEuro
#define RES_HEAD3 ((char *)g_resultsTimeTrialHeadingTranslations[g_languageIndex])
#define RES_HEAD4 ((char *)g_resultsFragFestHeadingTranslations[settings->language])
#define RES_NAME(m) (((char **)g_resultCharacterHeadingTranslations[m].name)[settings->language])
#else
#define RES_TIMEFMT g_resultsBestTimeFormat
#define RES_TIMEPOST g_resultsBestTimePlaceholder
#define RES_HEAD3 g_resultsTimeTrialHeadingText
#define RES_HEAD4 g_resultsFragFestHeadingText
#define RES_NAME(m) (g_resultCharacterHeadings[m].name->text)
#endif
/* Writes the heading of the results screen g_trialCatalogueScreen into item 0x153: in one-player mode the
   label 0x69 followed by the name of the character in the player's status record; in three-player
   mode the label 0x3D with the stage's best time as minutes and seconds in item 0x156 (the record's
   time when set, else the stage default from Achieve_CopyPreset) and the heading g_resultsTimeTrialHeadingText; in
   four-player mode the heading g_resultsFragFestHeadingText. */

/* The results screen item and phrase ids renumber on the de cartridge: its heading item is 0x151,
   its name phrase 0x6B, its time phrase 0x3F and its time item 0x154; on eu-x 0x157, 0x6C, 0x40 and
   0x15A. eu and eu-x pick the heading and character name strings by language (RES_* above). */
#if defined(VERSION_DE)
/**
 * Widget and phrase ids of the results heading for this language build.
 * @behavior Heading updates MUST use these ids.
 */
enum { HEADING_ITEM = 337, NAME_PHRASE = 107, TIME_PHRASE = 63, TIME_ITEM = 340 };
#elif defined(VERSION_EU_X)
/**
 * Widget and phrase ids of the results heading for this language build.
 * @behavior Heading updates MUST use these ids.
 */
enum { HEADING_ITEM = 343, NAME_PHRASE = 108, TIME_PHRASE = 64, TIME_ITEM = 346 };
#else
/**
 * Widget and phrase ids of the results heading for this language build.
 * @behavior Heading updates MUST use these ids.
 */
enum { HEADING_ITEM = 339, NAME_PHRASE = 105, TIME_PHRASE = 61, TIME_ITEM = 342 };
#endif


/**
 * Writes the heading of the trial catalogue for the current controller mode.
 * @behavior Points the heading widget at the screen heading buffer. Mode 1 writes the character phrase with the character name. Mode 3 shows the time widget with the best time of the selected trial, or the preset time when none is saved, and writes the time trial heading. Mode 4 writes the frag fest heading. eu and eu-x pick strings by language.
 * @hazard The heading and time buffers hold 50 bytes and the copies are not bounded.
 */
void Results_UpdateResultsHeading(void) {
    Shared_Game *settings;
    struct MenuWidget *item;
    s32 time;
    u8 best;
    char buffer[32];

    ((struct MenuWidget *) Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, HEADING_ITEM))->text = g_trialCatalogueScreen->heading;
    settings = &g_gameSettings;
    switch (settings->controllerMode) {
    case 1:
        XPlus_CopyString(g_trialCatalogueScreen->heading, Node_GetStringByIndex(NAME_PHRASE));
        Random_ReplaceTextOccurrences(g_trialCatalogueScreen->heading, g_characterAndTimeFormatText,
                      RES_NAME(Key_FindKeyIndex(settings->playerSettings[g_trialCatalogueScreen->player].character)));
        break;
    case 3:
        XPlus_CopyString(g_trialCatalogueScreen->time, Node_GetStringByIndex(TIME_PHRASE));
        item = (struct MenuWidget *) Node_FindWidgetByResourceId(g_trialCatalogueScreen->parent, TIME_ITEM);
        Widget_SetWidgetFlag08(item, 1);
        item->text = g_trialCatalogueScreen->time;
        time = g_localPlayerProfiles[g_trialCatalogueScreen->player].times[g_trialCatalogueScreen->selection];
        if (time > 0) {
            XStdio_FormatBuffer(buffer, RES_TIMEFMT, time / 60, time % 60);
        } else {
            best = ((struct ResultsHeadingStage *) Achieve_CopyPreset(g_trialCatalogueScreen->selection, 3, 0))->time;
            XStdio_FormatBuffer(buffer, RES_TIMEFMT, (u8)(best / 60), (u8)(best % 60));
        }
        Random_ReplaceTextOccurrences(g_trialCatalogueScreen->time, RES_TIMEPOST, buffer);
        XPlus_CopyString(g_trialCatalogueScreen->heading, RES_HEAD3);
        break;
    case 4:
        XPlus_CopyString(g_trialCatalogueScreen->heading, RES_HEAD4);
        break;
    }
}

/* unit RESULTS_MARKLINKEDTRIALSAVAILABLE.CPP */
/* Grants unowned unlocks for the completed game using its mode and player kind. */


/**
 * Flags the trials that completing one trial unlocks.
 * @behavior Reads the preset of the trial for the controller mode and player character and sets the pending bit of each of its up to four follow-up trials whose owned bit is clear.
 * @param trialBits Trial index, passed in a pointer typed parameter; callers pass an integer.
 * @hazard The preset lookup is not checked for null.
 */
void Results_MarkLinkedTrialsAvailable(void *trialBits) {
    struct Shared_Game *globals;
    struct TableFrontendMarkLinkedTrialsAvailable *table;
    unsigned int category;
    s32 kind;
    s32 value;
    s32 i;

    category=(uintptr_t)&g_gameSettings;
    globals=(struct Shared_Game *)category;
    switch (globals->controllerMode) {
    case 1:
        kind = globals->playerSettings[g_trialCatalogueScreen->player].character;
        category = 0;
        break;
    case 2:
        category = 1;
        kind = 0;
        break;
    case 3:
        category = 3;
        kind = 0;
        break;
    case 4:
        category = 2;
        kind = 0;
        break;
    default:
        kind = (s8)(&g_activeProfileCharacterSelections)[g_trialCatalogueScreen->player * 150];
        table = Achieve_CopyPreset(trialBits, 0, kind);
        goto preset_selected;
    }
    table = Achieve_CopyPreset(trialBits, category, kind);
preset_selected:
    if ((value = table->first) > 0) {

        if (Defs_TestBit(g_trialCatalogueScreen->owned, value-1) == 0) {
            Defs_SetBitValue(g_trialCatalogueScreen->pending, value-1, 1);
        }
    }
    for (i = 0; i < 3; i++) {
        if ((value = table->items[i]) > 0) {

            if (Defs_TestBit(g_trialCatalogueScreen->owned, value-1) == 0) {
                Defs_SetBitValue(g_trialCatalogueScreen->pending, value-1, 1);
            }
        }
    }
}

/* unit RESULTS_SELECTSUGGESTEDTRIAL.CPP */
/**
 * Places the catalogue cursor on the trial that follows the last one played.
 * @behavior Selects the last selected level. When its owned bit is set and the human won, moves to the first follow-up trial of its preset for the current mode, or to trial 0 when it names none. Only the screen selection changes.
 * @bug The range checks reject indices from 37 up although the catalogue has 36 trials, so index 36 is accepted.
 * @hazard The preset lookup is not checked for null.
 */
void Results_SelectSuggestedTrial(void) {
    CGameStatus *state;
    Shared_Game *config;
    Preset *preset;
    s32 value, choice, i;
    g_trialCatalogueScreen->selection = g_selectedLevelId;
    if (g_trialCatalogueScreen->selection >= 37) g_trialCatalogueScreen->selection = 0;
    if (Defs_TestBit(g_trialCatalogueScreen->owned, g_trialCatalogueScreen->selection) != 0) {
        state = &g_gameSettings.counters;
        if (state->humanWon != 0) {
            config = &g_gameSettings;
            switch (config->controllerMode) {
            case 1:
                preset = Achieve_CopyPreset(g_trialCatalogueScreen->selection, 0, config->playerSettings[g_trialCatalogueScreen->player].character);
                break;
            case 2:
                preset = Achieve_CopyPreset(g_trialCatalogueScreen->selection, 1, 0);
                break;
            case 3:
                preset = Achieve_CopyPreset(g_trialCatalogueScreen->selection, 3, 0);
                break;
            case 4:
                preset = Achieve_CopyPreset(g_trialCatalogueScreen->selection, 2, 0);
                break;
            default:
                preset = Achieve_CopyPreset(g_trialCatalogueScreen->selection, 0, g_gameSettings.playerSettings[g_trialCatalogueScreen->player].character);
                break;
            }
            choice = 0;
            if ((value = preset->bytes[1]) > 0) {
                choice = value - 1;
            } else {
                for (i = 0; i < 3; i++) {
                    if ((value = (preset->bytes + i)[2]) > 0) {
                        choice = value - 1;
                        break;
                    }
                }
            }
            if (choice >= 37) choice = 0;
            g_trialCatalogueScreen->selection = choice;
        }
    }
}

/* unit RESULTS_FILLPROFILEWEAPONROWS.CPP */
/* Formats the name of entry g_trialCatalogueScreen's word at 0xA44 into a local 0x40-byte buffer through
   Scene_CopyLevelName from g_world_AchieveUpdateresultsscreen, passes the length XPlus_UppercaseString measures to XPlus_CopyString_ResultsFillprofileweaponrows for the
   text object at offset 0xA04, and points word 0x38 of the object at 0x998 to that text object. */

/* Returns the index of the entry among the 0x24 28-byte entries of g_trialCatalogueStages whose identifier
   matches, or zero when none does. */




/* Returns one when the two arguments are equal or when any of the sixty-four 12-byte pairs of g_arenaCompatibilityTable holds exactly that ordered pair, zero otherwise.
   Adapted from Key_GetCharacterPreviewModel with the single-key slot scan changed to an ordered-pair lookup over 64 twelve-byte entries. */




/* Sets the byte at offset 0x10 of the two objects at offsets 0xA64 and 0xA60 of the structure g_trialCatalogueScreen
   points to to 0xFF, shows both through Widget_SetWidgetFlag08_EquipActivateequipmentpanel and clears the word at 0xA68. */

/* Reports every set entry of each ready slot to the handler, stopping after two slots. */

/* Rebuilds the item list for the player g_trialCatalogueScreen selects: clears it through CTrialCatalogue_ShowTrialOptionChildren, looks
   up that player's model in g_world_AchieveUpdateresultsscreen, and for each of the model's eight slot ids at 0x4C that is
   at least 0x4C3 adds the nonzero id less 0x4C3 as the next row through Results_SetTrialWeaponRow when
   Player_HasProfileUnlockFlag accepts it for the player's 400-byte record in g_localPlayerProfiles. */

/* Rebuilds the weapon menu for the player g_trialCatalogueScreen selects: clears it through CTrialCatalogue_ShowTrialOptionChildren, then
   for each of the 0x16 weapon ids (excluding id 0) whose owned flag in g_gameSettings (offset 0x11C,
   player stride 0x96) is set, appends a row through Results_SetTrialWeaponRow. */

/* Enumerates the eight item identifiers of the record Scene_GetBlLevelData finds for a key and registers each nonzero identifier above 0x4C3 through Results_SetTrialWeaponRow, translated by 0x4C3 and numbered in order. */

/**
 * Shows the level name of the selected trial in capitals.
 * @behavior Copies up to 63 bytes of the level name, upper cases it into the screen text buffer and points the label widget at that buffer.
 * @invariant g_trialCatalogueScreen MUST be valid with its label widget set.
 */
void Results_RefreshTrialSelectionLabel(void) {
    char buffer[64];

    Scene_CopyLevelName(&g_world, g_trialCatalogueScreen->selection, buffer, 63);
    XPlus_CopyString(g_trialCatalogueScreen->text, XPlus_UppercaseString(buffer));
    g_trialCatalogueScreen->owner->text = g_trialCatalogueScreen->text;
}

/**
 * Finds the catalogue position of a stage id.
 * @behavior Searches the 36 catalogue stages. No state changes.
 * @param id Stage id to look for.
 * @return The stage index, or zero when none matches.
 * @note Zero is also the index of the first stage, so a miss cannot be told apart from it.
 */
s32 Results_FindTrialValueIndex(s32 id) {
    s32 i;

    for (i = 0; i < 36; i++) {
        if (g_trialCatalogueStages[i].id == id) {
            return i;
        }
    }
    return 0;
}

/**
 * Tells whether one trial stage links to another.
 * @behavior Compares the ids and searches the first two words of the 64 compatibility entries for the ordered pair. No state changes.
 * @param a Stage id the link starts from.
 * @param b Stage id the link leads to.
 * @return 1 when the ids are equal or the pair (a, b) is listed, otherwise 0; the reversed pair does not count.
 */
s32 Results_IsUnlockLinked(s32 a, s32 b) {
    s32 i;

    if (a == b) {
        return 1;
    }
    for (i = 0; i < 64; i++) {
        if (g_arenaCompatibilityTable[i].a == a && g_arenaCompatibilityTable[i].b == b) {
            return 1;
        }
    }
    return 0;
}

/**
 * Brings the preview banner back at full strength.
 * @behavior Sets banner and shadow alpha to 255, shows both and clears the fading flag.
 * @invariant The banner widgets MUST have been set up, which screen creation does only in controller modes 1, 3 and 4.
 */
void Results_ShowTrialPreviewBanner(void) {
    (g_trialCatalogueScreen->banner)->alpha = 0xFF;
    (g_trialCatalogueScreen->bannerShadow)->alpha = 0xFF;
    Widget_SetWidgetFlag08(g_trialCatalogueScreen->bannerShadow, 1);
    Widget_SetWidgetFlag08(g_trialCatalogueScreen->banner, 1);
    g_trialCatalogueScreen->blinking = 0;
}

/**
 * Lists the weapons of the first two enabled players side by side.
 * @behavior For each of the first two enabled players of the four, shows every owned weapon from 1 to 21 on successive rows of that player list. Weapon 0 is left out.
 * @note The row number is not capped: a sixth or later weapon is drawn on the first window of the first list.
 */
void Results_FillTwoPlayerWeaponRows(void) {
    Shared_Game *st;
    s32 n;
    s32 k;
    s32 i;
    Shared_Game *base;
    s32 j;

    k = 0;
    st = &g_gameSettings;
    for (n = 0; n < 4; n++) {
        if (st->playerSettings[n].enabled == 1) {
            j = 0;
            for (i = 0; i < 22; i++) {
                if (((base = &g_gameSettings)->playerSettings[n].weapons[i] == 1) && (i != 0)) {
                    Results_SetTrialWeaponRow(j, i, k);
                    j++;
                }
            }
            k++;
            if (k >= 2) {
                return;
            }
        }
    }
}

/**
 * Lists the weapons of the selected character that the player profile has unlocked.
 * @behavior Empties the rows, then walks the eight item slots of the character definition and adds a row for each weapon item, from id 1219 up, other than weapon 0 that the profile has unlocked.
 * @hazard The character definition lookup is not checked for null.
 */
void Results_FillProfileWeaponRows(void) {
    struct Character *model;
    s32 player;
    s32 id;
    s32 row;
    s32 i;

    CTrialCatalogue_ShowTrialOptionChildren();
    player = g_trialCatalogueScreen->player;
    model = Scene_FindActorDefinition(&g_world, 11, g_gameSettings.playerSettings[player].character);
    row = 0;
    for (i = 0; i < 8; i++) {
        id = model->loadout[i];
        if (id >= 1219) {
            id -= 1219;
            if (Player_HasProfileUnlockFlag(&g_localPlayerProfiles[player], id) == 1 && id != 0) {
                Results_SetTrialWeaponRow(row, id, 0);
                row++;
            }
        }
    }
}

/**
 * Lists the weapons the selected player owns.
 * @behavior Empties the rows, then adds a row for each owned weapon from 1 to 21 of the selected player settings. Weapon 0 is left out.
 * @note The row number is not capped: a sixth or later weapon is drawn on the first window.
 * @note Each flag is read through a settings pointer shifted by the player and weapon offset, so it sits at weapon 0 of the first record.
 */
void Results_FillSelectedPlayerWeaponRows(void) {
    s32 count;
    s32 weapon;
    s32 base;

    CTrialCatalogue_ShowTrialOptionChildren();
    count = 0;
    base = g_trialCatalogueScreen->player * sizeof(PlayerSettings);
    for (weapon = 0; weapon < 22; weapon++) {
        if (((Shared_Game *)(weapon + base + (u8 *)&g_gameSettings))->playerSettings[0].weapons[0] == 1) {
            if (weapon != 0) {
                Results_SetTrialWeaponRow(count, weapon, 0);
                count += 1;
            }
        }
    }
}

/**
 * Lists the weapons a trial provides.
 * @behavior Empties the rows, then adds a row for each of the eight level data items from id 1219 up other than weapon 0. The profile is not consulted.
 * @param key Trial index used to find the level data.
 * @hazard The level data lookup is not checked for null.
 */
void Results_FillTrialPresetWeaponRows(s32 key) {
    LevelChallenge *record;
    s32 count;
    s32 i;
    s32 item;

    CTrialCatalogue_ShowTrialOptionChildren();
    record = Scene_GetBlLevelData(&g_world, key);
    count = 0;
    for (i = 0; i < 8; i++) {
        item = record->weapons[i];
        if (item >= 1219) {
            item -= 1219;
            if (item != 0) {
                Results_SetTrialWeaponRow(count, item, 0);
                count++;
            }
        }
    }
}

/* unit FRONTEND_ACTIVATERESULTSACTION.CPP */
/* Handles the answer on the screen g_matchResultBadgeScreen. */


/**
 * Acts on the focused element of the results menu.
 * @behavior Marks the event handled and does nothing more while the screen image is transitioning. Otherwise it clears the pause flag and acts on the focused element: replay starts the image transition in controller mode 0, else clears the replay and exit flags and switches to screen 15; the pak entry sets pak screen phase 5 and switches to screen 19; leave sends result 33 during a cup, else switches to screen 20 in mode 0 and 15 otherwise.
 * @return Always zero.
 * @note The three element ids are 567, 568 and 572 on us, us-rev1 and eu, 4 lower on de and 5 higher on eu-x.
 */
s32 Frontend_ActivateResultsAction(void) {
    s32 *paused;
    MarkMenuEventHandled();
    if (Frontend_GetMenuImageState(g_matchResultBadgeScreen) == 1) {
        return 0;
    }
    paused = &g_simpleObjectPauseState;
    *paused = 0;
    switch (Menu_GetFocusedElementId()) {
#if defined(VERSION_DE)
    case 565 - 2:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 569 - 2:
#elif defined(VERSION_EU_X)
    case 574 - 2:
#endif
        if (((Shared_MenuData *)((u8 *)paused - offsetof(Shared_MenuData, pause)))->game.controllerMode == 0) {
            Frontend_StartMenuImageTransition(g_matchResultBadgeScreen);
            g_matchResultBadgeScreen->active = 0;
        } else {
            g_resultReplayPending = 0;
            g_resultExitPending = 0;
            SmXlate_SwitchScreen(15);
        }
        break;
#if defined(VERSION_DE)
    case 565 - 1:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 569 - 1:
#elif defined(VERSION_EU_X)
    case 574 - 1:
#endif
        PAKInterface_SetScreenPhase(5);
        SmXlate_SwitchScreen(19);
        break;
#if defined(VERSION_DE)
    case 565 + 3:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 569 + 3:
#elif defined(VERSION_EU_X)
    case 574 + 3:
#endif
        if (ScenarioSetup_IsCupSelected() == 1) {
            Random_SetMenuChoiceResult(33);
            return 0;
        }
        if (((Shared_MenuData *)((u8 *)paused - offsetof(Shared_MenuData, pause)))->game.controllerMode == 0) {
            SmXlate_SwitchScreen(20);
        } else {
            SmXlate_SwitchScreen(15);
        }
        break;
    default:
        return 0;
    }
    return 0;
}

/**
 * Swallows a results screen event.
 * @behavior Marks the current menu event handled and does nothing else.
 * @return Always zero.
 */
s32 Frontend_ConsumeResultsEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Scrolls the result rows back by one.
 * @behavior On value 1 marks the event handled and, unless the first row is already shown, moves the window up one row and refills the rows.
 * @param first Unused.
 * @param second Unused.
 * @param third Unused.
 * @param fourth Event value; only 1 acts.
 * @return Always zero.
 */
s32 Frontend_ScrollResultsBackward(void *first, void *second, void *third, s32 fourth) {
    MatchScoreScreen *state;

    if (fourth == 1) {
        MarkMenuEventHandled();
        state = g_matchResultBadgeScreen;
        if (state->first > 0) {
            state->first--;
            ScenarioSetup_FillResultRows();
            return 0;
        }
    }
    return 0;
}

/**
 * Scrolls the result rows forward by one.
 * @behavior On value 1 marks the event handled and, while rows remain below the four shown, moves the window down one row and refills the rows.
 * @param first Unused.
 * @param second Unused.
 * @param third Unused.
 * @param fourth Event value; only 1 acts.
 * @return Always zero.
 */
s32 Frontend_ScrollResultsForward(void *first, void *second, void *third, s32 fourth) {
    MatchScoreScreen *state;
    s32 position;

    if (fourth == 1) {
        MarkMenuEventHandled();
        state = g_matchResultBadgeScreen;
        position = state->first;
        if (position + 4 < state->count) {
            state->first = position + 1;
            ScenarioSetup_FillResultRows();
            return 0;
        }
    }
    return 0;
}

/**
 * Routes a results screen event to the first handler registered for it and this widget.
 * @behavior Walks the handler table until a null handler. A row matches when its event id equals eventId and its kind is the widget resource id or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.
 * @param eventObject Widget the event targets; MUST be non null when a row has the event id.
 * @param eventId Event identifier to match.
 * @param eventPayload First event argument, passed through.
 * @param eventValue Second event argument, passed through.
 * @param eventExtra Third event argument, passed through.
 * @return The result of the handler, or zero when no row matches.
 */
s32 Frontend_DispatchResultsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    ResultsEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    struct MenuWidget *actor;

    if (g_resultsEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_resultsEventHandlers;
        index = 0;
        do {
            if (g_resultsEventIds[index][0] == eventId) {
                actor = eventObject;
                actor_kind = actor->resource;
                table_kind = g_resultsEventKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventObject, eventId, eventPayload, eventValue, eventExtra);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}
