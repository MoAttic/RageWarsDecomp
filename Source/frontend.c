#include "Render/rangenode.h"
#include "Ui/Tsmos/Screens/scenariosetupscreen.h"
#include "Render/material_color_and_fog_views.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Common/level_goal.h"
#include "Frontend/frontend.h"
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Achieve/achieve.h"
#include "Ui/Tsmos/TSMOS.h"
#include "Ui/XFiles/x_plus.h"
#include "Common/stagepreset.h"
#include "Common/playerprofiles.h"
#include "LIBC.H"
#include "Frontend/frontend_updateslidergeometry.h"
#include "menu.h"
#include "Data/data_address_symbols.h"
#include "Common/frontend_clock_state.h"
#include "Frontend/scenario_result_rows.h"
#include "Frontend/scenario_cup_catalogue.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Engine/Audio/T2SoundElement.h"

/* unit SLOT.CPP */
#if defined(VERSION_US_REV1) || defined(VERSION_US) || defined(VERSION_EU) || defined(VERSION_DE) || defined(VERSION_EU_X)

/**
 * Converts a resource id of this screen to the one of the version built. Relative to the US ids, DE subtracts 4 and
 * EU X adds 4.
 * @param id Resource id in the US builds.
 * @return Resource id in this build.
 */
static inline s32 slotRes(s32 id) {
#if defined(VERSION_DE)
    return id - 4;
#elif defined(VERSION_EU_X)
    return id + 4;
#else
    return id;
#endif
}

/* Builds the player-selection menu block for one menu tree: it allocates the block
 * with a 528-byte window request, remembers the tree and the pool SmpOverlay_CreateOverlayNode_Slot returns for it,
 * arms the tree's four option groups with id 513, hands the pool back to SmpOverlay_SetObjectValue, and
 * keeps the windows 492, 491, 486, 563, 510, 512, 511 and their lookup results in the block. The
 * window geometry is nudged by whole groups of four pixels so each window snaps to a 4-pixel grid;
 * the menu item window 488 and the two label windows 496/497 get fixed alpha bytes 110/120, window
 * 493 gets 110, and window 511 is cleared before the block is handed to Focus_AdvanceActiveSlot_Menu. */
/**
 * Builds the player record screen with its panels, overlay slots and item windows.
 * @param menuTree root of the menu tree the screen is built in.
 * @return 0.
 * @behavior Opens the profile statistics screen with its panels sliding in and the item windows snapped to the pixel grid.
 */
s32 Frontend_CreateSlotSelectionMenu(void *menuTree) {
    SlotSelectionWidget *item;
    s32 shift;
    s32 adjust;

    g_profileStatisticsScreen = (SlotSelectionMenuBlock *) Cache_AllocateMemory(528);
    g_profileStatisticsScreen->root = menuTree;
    g_profileStatisticsScreen->list = SmpOverlay_CreateOverlayNode((s32) menuTree, 4);
    SmpOverlay_ShowSlotById((s32) menuTree, 0, slotRes(513));
    SmpOverlay_ShowSlotById((s32) menuTree, 1, slotRes(513));
    SmpOverlay_ShowSlotById((s32) menuTree, 2, slotRes(513));
    SmpOverlay_ShowSlotById((s32) menuTree, 3, slotRes(513));
    SmpOverlay_SetObjectValue((struct Object6C *) g_profileStatisticsScreen->list, 1);

    g_profileStatisticsScreen->menuPhase = 1;
    g_profileStatisticsScreen->reservedWord = 4;
    g_profileStatisticsScreen->item492 = Node_FindWidgetByResourceId(menuTree, slotRes(492));
    g_profileStatisticsScreen->item492->x = g_profileStatisticsScreen->item492->x - g_profileStatisticsScreen->item492->w;
    shift = g_profileStatisticsScreen->item492->w;
    if (shift < 0) {
        shift += 3;
    }
    g_profileStatisticsScreen->round492 = shift >> 2;
    adjust = g_profileStatisticsScreen->item492->w - ((shift >> 2) << 2);
    g_profileStatisticsScreen->item492->x = g_profileStatisticsScreen->item492->x + adjust;

    g_profileStatisticsScreen->item491 = Node_FindWidgetByResourceId(menuTree, slotRes(491));
    g_profileStatisticsScreen->item491->x = g_profileStatisticsScreen->item491->x + g_profileStatisticsScreen->item491->w;
    shift = g_profileStatisticsScreen->item491->w;
    if (shift < 0) {
        shift += 3;
    }
    g_profileStatisticsScreen->round491 = shift >> 2;
    adjust = g_profileStatisticsScreen->item491->w - ((shift >> 2) << 2);
    g_profileStatisticsScreen->item491->x = g_profileStatisticsScreen->item491->x - adjust;

    Node_FindWidgetByResourceId(menuTree, slotRes(488))->alpha = 110;
    g_profileStatisticsScreen->lookup486 = SmpFlicker_CreateFlickerWidget((s32)slotRes(486), 255);

    item = Node_FindWidgetByResourceId(menuTree, slotRes(486));
    g_profileStatisticsScreen->item486 = item;
    Widget_SetWidgetFlag08(item, 0);

    item = Node_FindWidgetByResourceId(menuTree, slotRes(563));
    g_profileStatisticsScreen->item563 = item;
    Widget_SetWidgetFlag08(item, 0);

    Node_FindWidgetByResourceId(menuTree, slotRes(496))->alpha = 110;
    Node_FindWidgetByResourceId(menuTree, slotRes(497))->alpha = 120;

    item = Node_FindWidgetByResourceId(menuTree, slotRes(512));
    g_profileStatisticsScreen->item512 = item;
    Widget_SetWidgetFlag08(item, 0);

    g_profileStatisticsScreen->style = 0;
    g_profileStatisticsScreen->reservedWord1 = 27;
    item = Node_FindWidgetByResourceId(menuTree, slotRes(511));
    g_profileStatisticsScreen->item511 = item;
    Widget_SetWidgetFlag08(item, 0);

    g_profileStatisticsScreen->item511->alpha = 0;
    g_profileStatisticsScreen->reservedWord2 = 25;
    item = Node_FindWidgetByResourceId(menuTree, slotRes(510));
    g_profileStatisticsScreen->item510 = item;

    g_profileStatisticsScreen->player = 0;
    g_profileStatisticsScreen->activeSlot = -1;
    Focus_AdvanceActiveSlot(&g_profileStatisticsScreen->activeSlot);
    Focus_RefreshProfileStatistics();
    Focus_ShowUnlockedEntries(g_profileStatisticsScreen->style);
    Node_FindWidgetByResourceId(menuTree, slotRes(493))->alpha = 110;
    g_profileStatisticsScreen->focus = 0;
    return 0;
}
#endif

/* Steps the record screen's transition state machine: slides the two panels in or out, swaps the
   visible item groups as each phase's timer runs out, and while idle (state 3) pulses the cursor's
   style from the elapsed time and moves the cursor to the node now under focus. */
/**
 * Steps the player record screen once per frame.
 * @param element menu element the event targets.
 * @param eventId event the handler was called for.
 * @param animationStep frame step of the animation.
 * @return 0.
 * @behavior Slides the two panels in and out and swaps the visible item groups as each phase ends. While idle the cursor pulses and follows the focus.
 */
s32 Frontend_AnimateSlotSelectionMenu(s32 element, s32 eventId, s32 animationStep) {
    SlotSelectionWidget *node;

    switch (g_profileStatisticsScreen->menuPhase) {
    case 1:
        g_profileStatisticsScreen->item492->unsignedX += g_profileStatisticsScreen->leftStep;
        g_profileStatisticsScreen->item491->unsignedX -= g_profileStatisticsScreen->rightStep;
        if (--g_profileStatisticsScreen->reservedWord <= 0) {
            SoundElement_PlayFlatSound(3705);
            Widget_SetWidgetFlag08(g_profileStatisticsScreen->item486, 1);
            SmpFlicker_StartFlicker(g_profileStatisticsScreen->lookup486, 4);
            g_profileStatisticsScreen->menuPhase = 4;
            g_profileStatisticsScreen->reservedWord = 4;
        }
        break;
    case 2:
        g_profileStatisticsScreen->item492->unsignedX -= g_profileStatisticsScreen->leftStep;
        g_profileStatisticsScreen->item491->unsignedX += g_profileStatisticsScreen->rightStep;
        if (--g_profileStatisticsScreen->reservedWord <= 0) {
            g_profileStatisticsScreen->menuPhase = 3;
            MarkMenuEventHandled();
            Menu_ReturnToPreviousScreen();
            return 0;
        }
        break;
    case 4:
        if (SmpFlicker_IsFlickerIdle(g_profileStatisticsScreen->lookup486) != 0) {
            SmpFlicker_RestoreFlickerValue(g_profileStatisticsScreen->lookup486);
            g_profileStatisticsScreen->menuPhase = 6;
            g_profileStatisticsScreen->reservedWord = 4;
            Widget_SetWidgetFlag08(g_profileStatisticsScreen->item512, 1);
            Widget_SetWidgetFlag08(g_profileStatisticsScreen->item511, 1);
        }
        break;
    case 5:
        SoundElement_PlayFlatSound(3704);
        g_profileStatisticsScreen->menuPhase = 2;
        g_profileStatisticsScreen->reservedWord = 4;
        Widget_SetWidgetFlag08(g_profileStatisticsScreen->item512, 0);
        Widget_SetWidgetFlag08(g_profileStatisticsScreen->item511, 0);
        Widget_SetWidgetFlag08(g_profileStatisticsScreen->item486, 0);
        break;
    case 6:
        g_profileStatisticsScreen->style += g_profileStatisticsScreen->reservedWord1;
        g_profileStatisticsScreen->item511->alpha += g_profileStatisticsScreen->alphaStep;
        Focus_ShowUnlockedEntries(g_profileStatisticsScreen->style);
        if (--g_profileStatisticsScreen->reservedWord <= 0) {
            g_profileStatisticsScreen->item511->alpha = 100;
            Focus_ShowUnlockedEntries(110);
            g_profileStatisticsScreen->menuPhase = 3;
            Widget_SetWidgetFlag08(g_profileStatisticsScreen->item563, 1);
        }
        break;
    case 7:
        break;
    }

    if (g_profileStatisticsScreen->menuPhase == 3) {
        g_profileStatisticsScreen->clock += animationStep;
        g_profileStatisticsScreen->item563->alpha = Math_Cosf((f32) g_profileStatisticsScreen->clock * 0.0033333334f) * 30.0f + 220.0f;
        node = SmpOverlay_GetSlotValue((struct sm_dlmultiuser_t *) g_profileStatisticsScreen->list, 0);
        if (node != g_profileStatisticsScreen->focus) {
            SoundElement_PlayFlatSound(3710);
            if (g_profileStatisticsScreen->focus != 0) {
                g_profileStatisticsScreen->focus->alpha = 110;
            }
            g_profileStatisticsScreen->focus = node;
            node->alpha = 225;
            Focus_RefreshUnlockedFocusLabel();
            Focus_UpdateFocusCaption();
            g_profileStatisticsScreen->item563->unsignedX = node->unsignedX - 2;
            g_profileStatisticsScreen->item563->unsignedY = node->unsignedY;
        }
    }
    return 0;
}

#if !(defined(VERSION_EU) || defined(VERSION_US))
unsigned int k_SlotZeroWords[1] = {
    0x00000000,
};
#endif
#if defined(VERSION_EU) || defined(VERSION_US)
const unsigned int k_SlotZeroWords[1] = {
    0x00000000,
};
#endif

/* unit SETUP.CPP */
/* Opens the screen g_setupScreen: allocates its 0x470-byte state for the window, sets up the list,
   the left and right arrows (shifted by their width and snapped to 4 pixels), the labels and
   items of the window with their alpha and visibility, resets the selection and the counters at
   g_selectionMessageReply.ready, clears the pending flag at 0x91 of the eight g_playerSettings_Achieve records, places the four
   character models (ids 0xEA6 to 0xEA9, x 0, -6, -13, -19) and a fifth model 0xEA6, then issues
   request 0xE78 through SoundElement_PlayFlatSound and calls Menu_InitializeOptionsScene; returns zero. */

#if defined(VERSION_DE)
#define ID_2FE 762
#define ID_2FF 764
#define ID_300 763
#define ID_301 765
#define ID_303 767
#define ID_306 770
#define ID_308 772
#define ID_309 773
#define ID_30A 775
#define ID_30B 776
#define ID_30C 774
#define ID_30D 777
#define ID_30E 778
#define ID_30F 779
#define ID_310 780
#define ID_35D 857
#elif defined(VERSION_EU_X)
#define ID_2FE 771
#define ID_2FF 772
#define ID_300 568
#define ID_301 773
#define ID_303 775
#define ID_306 778
#define ID_308 780
#define ID_309 781
#define ID_30A 783
#define ID_30B 784
#define ID_30C 782
#define ID_30D 785
#define ID_30E 787
#define ID_30F 786
#define ID_310 788
#define ID_35D 865
#else
#define ID_2FE 766
#define ID_2FF 767
#define ID_300 768
#define ID_301 769
#define ID_303 771
#define ID_306 774
#define ID_308 776
#define ID_309 777
#define ID_30A 778
#define ID_30B 779
#define ID_30C 780
#define ID_30D 781
#define ID_30E 782
#define ID_30F 783
#define ID_310 784
#define ID_35D 861
#endif

/**
 * Opens the scenario setup screen with its model previews and option items.
 * @param window window the screen is built in.
 * @return 0.
 * @behavior Shows the scenario setup screen with the player previews posed and the opponent options filled from the game settings.
 */
s32 CScenarioSetup_OpenScenarioSetupScreen(void *window) {
    SetupModelVector scale;
    SetupModelVector position;
    SetupModelVector rotation;
    SetupModelVector offset;
    MenuWidget *item1, *item2, *item3, *item4, *item5, *item6, *item7, *item8;
    MenuWidget *opacityItem;
    f32 z;
    Shared_PlayerSettingsRecord *record;
    s32 i;
    s32 x;
    s32 id;

    g_setupScreen = Cache_AllocateMemory(sizeof(SetupScreen));
    g_setupScreen->window = window;
    g_setupScreen->list = SmpOverlay_CreateOverlayNode(window, 4);
    SmpOverlay_ShowSlotById(window, 0, ID_2FF);
    SmpOverlay_ShowSlotById(window, 1, ID_2FF);
    SmpOverlay_ShowSlotById(window, 2, ID_2FF);
    SmpOverlay_ShowSlotById(window, 3, ID_2FF);
    g_setupScreen->screenState = 1;
    g_setupScreen->pulsePhase = 0;
    g_setupScreen->stateCountdown = 4;

    item1 = Node_FindWidgetByResourceId(window, ID_306);
    g_setupScreen->left = item1;
    item1->x -= item1->width;
    g_setupScreen->leftCount = g_setupScreen->left->width / 4;
    x = g_setupScreen->left->width - g_setupScreen->leftCount * 4;
    g_setupScreen->left->x += x;

    item2 = Node_FindWidgetByResourceId(window, ID_30F);
    g_setupScreen->right = item2;
    item2->x += item2->width;
    g_setupScreen->rightCount = g_setupScreen->right->width / 4;
    x = g_setupScreen->right->width - g_setupScreen->rightCount * 4;
    g_setupScreen->right->x -= x;

    opacityItem = Node_FindWidgetByResourceId(window, ID_30A);
    opacityItem->alpha = 110;
    item3 = Node_FindWidgetByResourceId(window, ID_35D);
    g_setupScreen->widget35D = item3;
    item3->alpha = 65;
    Widget_SetWidgetFlag08(g_setupScreen->widget35D, 0);
    g_setupScreen->text3E4 = SmpFlicker_CreateFlickerWidget(ID_303, 110);
    item4 = Node_FindWidgetByResourceId(window, ID_301);
    g_setupScreen->widget301 = item4;
    Widget_SetWidgetFlag08(item4, 0);
    g_setupScreen->label = Node_FindWidgetByResourceId(window, ID_30E);
    g_setupScreen->widget310 = Node_FindWidgetByResourceId(window, ID_310);
    ScenarioSetup_HideSetupCatalogue();
    g_setupScreen->selection = 0;
    g_setupScreen->category = 0;
    ScenarioSetup_RefreshSelectedArenaLabel();
    ScenarioSetup_LoadSetupArenaLabel();
    g_selectionMessageReply.ready = 0;
    g_selectionMessageReply.value = -1;
    g_setupScreen->widget308 = Node_FindWidgetByResourceId(window, ID_308);
    opacityItem = Node_FindWidgetByResourceId(window, ID_309);
    opacityItem->alpha = 110;
    g_setupScreen->reservedWord3 = 0;
    item5 = Node_FindWidgetByResourceId(window, ID_30B);
    g_setupScreen->widget30B = item5;
    item5->alpha = 140;
    Widget_SetWidgetFlag08(g_setupScreen->widget30B, 1);
    item6 = Node_FindWidgetByResourceId(window, ID_30D);
    g_setupScreen->widget30D = item6;
    item6->alpha = 140;
    Widget_SetWidgetFlag08(g_setupScreen->widget30D, 0);
    item7 = Node_FindWidgetByResourceId(window, ID_30C);
    g_setupScreen->widget30C = item7;
    item7->alpha = 0xFF;
    g_setupScreen->widget2FE = Node_FindWidgetByResourceId(window, ID_2FE);
    item8 = Node_FindWidgetByResourceId(window, ID_300);
    g_setupScreen->widget300 = item8;
    Widget_SetWidgetFlag08(item8, 1);
    Tsmos_DeactivateControllerState();
    g_setupScreen->controllerActivated = 0;
    g_setupScreen->reservedWord1 = 0;
    g_setupScreen->reservedWord2 = -1;

    for (i = 0; i < 8; i++) {
        record = &g_playerSettings[i];
        if (record->locked == 1) {
            record->enabled = 0;
            record->locked = 0;
        }
    }
    Tsmos_SetMenuModelFlag(1);

    x = 0;
    id = 0;
    scale.value.x = g_setupRowPreviewScale;
    scale.value.y = g_setupRowPreviewScale;
    scale.value.z = g_setupRowPreviewScale;
    rotation.value.x = 0.0f;
    rotation.value.y = 0.0f;
    rotation.value.z = 0.0f;
    offset.value.x = 0.0f;
    offset.value.y = g_setupRowPreviewYOffset;
    offset.value.z = 0.0f;
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            x = 0;
            id = 3750;
            break;
        case 1:
            x = -6;
            id = 3751;
            break;
        case 2:
            x = -13;
            id = 3752;
            break;
        case 3:
            x = -19;
            id = 3753;
            break;
        }
        position.value.x = x;
        position.value.y = g_setupRowPreviewY;
        z = g_setupPreviewDepth;
        position.value.z = z;
        Frontend_InitModelPreviewTransform(&g_setupScreen->models[i].initial, id, scale.words, position.words);
        Frontend_SetPreviewRotation(&g_setupScreen->models[i].initial, rotation.words);
        Frontend_SetPreviewRotationSpeed(&g_setupScreen->models[i].initial, offset.words);
    }
    scale.value.x = g_setupExtraPreviewScale;
    scale.value.y = g_setupExtraPreviewScale;
    scale.value.z = g_setupExtraPreviewScale;
    position.value.z = z;
    position.value.x = g_setupExtraPreviewX;
    position.value.y = g_setupExtraPreviewY;
    Frontend_InitModelPreviewTransform(&g_setupScreen->models[4].initial, 3750, scale.words, position.words);
    Frontend_SetPreviewRotation(&g_setupScreen->models[4].initial, rotation.words);
    Frontend_SetPreviewRotationSpeed(&g_setupScreen->models[4].initial, offset.words);
    SoundElement_PlayFlatSound(3704);
    Menu_InitializeOptionsScene();
    return 0;
}

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)

#endif

/* unit SETUPRESULTS.CPP */
#include "Preview/preview.h"

/* Draw callback of the versus results screen g_setupScreen: on draw event 1 in states 3, 8 or 9 it
   sets the fill g_menuModelFillEnabled to blended white, restores the full-screen clip, and at alpha 210 draws
   the four player panels (on screen 0x14 with no pending pause) and the tie panel at 0x308 unless a
   winner is set, then resets the fill. On update event 0 (unless GetMenuScreenOwner reports 0x19) it
   plays the winner's voice on the twentieth frame, raises the banner blink six frames later, and
   fades the two banner sprites out by 30 per frame before hiding them. Returns zero. */
/**
 * Draws and updates the result panels of the scenario setup screen.
 * @param element menu element the event targets.
 * @param eventId event the handler was called for.
 * @param event draw event 1 or update event 0.
 * @return 0.
 * @behavior Draws the player previews and winner banner on the draw event. On the update event it times the winner voice and banner blink and fades the banner out.
 */
s32 Frontend_DrawSetupResultPanels(void *element, void *eventId, s32 event) {
    s32 i;
    s32 alpha;

    if (event == 1 && (((struct VersusResultsScreen *)g_setupScreen)->state == 3 || ((struct VersusResultsScreen *)g_setupScreen)->state == 8 || ((struct VersusResultsScreen *)g_setupScreen)->state == 9)) {
        /* Both stores are kept: the first writes the mode field of the same word as the fill-enabled flag. */
        ((struct MenuRenderFill *)&g_menuModelFillEnabled)->mode = 0;
        g_menuModelFillEnabled = 1;
        g_menuModelFillColor[0] = 255.0f;
        g_menuModelFillColor[1] = 255.0f;
        g_menuModelFillColor[2] = 255.0f;
        g_menuModelFillColor[3] = 255.0f;
        gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, 0, 0, g_hudReferenceViewportWidth - 1, g_hudReferenceViewportHeight - 1);
        g_menuModelFillColor[3] = 210.0f;
        if (GetMenuScreenOwner() == 20 && g_selectionMessageReply.ready == 0) {
            for (i = 0; i < 4; i++) {
#if defined(VERSION_DE)

#if defined(VERSION_DE)
Preview_DrawMenuModelItem
#else
Frontend_DrawResultModelPreviewDe
#endif
(((struct VersusResultsScreen *)g_setupScreen)->panels[i]);
#else

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Preview_DrawMenuModelItem
#else
Preview_DrawMenuModelItem_Setupresults
#endif
(((struct VersusResultsScreen *)g_setupScreen)->panels[i]);
#endif
            }
        }
        if (((struct VersusResultsScreen *)g_setupScreen)->winner == 0) {
#if defined(VERSION_DE)

#if defined(VERSION_DE)
Preview_DrawMenuModelItem
#else
Frontend_DrawResultModelPreviewDe
#endif
(((struct VersusResultsScreen *)g_setupScreen)->tie);
#else

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Preview_DrawMenuModelItem
#else
Preview_DrawMenuModelItem_Setupresults
#endif
(((struct VersusResultsScreen *)g_setupScreen)->tie);
#endif
        }
        g_menuModelFillEnabled = 0;
        g_menuModelFillColor[3] = 255.0f;
    }
    if (event == 0 && GetMenuScreenOwner() != 25) {
        if (((struct VersusResultsScreen *)g_setupScreen)->frames < 20) {
            if (++((struct VersusResultsScreen *)g_setupScreen)->frames == 20 && ((struct VersusResultsScreen *)g_setupScreen)->winner > 0) {
                Menu_SetOptionsSceneSelection(ScenarioSetup_ResolveArenaFromSelection(ScenarioSetup_CategoryToList(((struct VersusResultsScreen *)g_setupScreen)->winnerSlot), ((struct VersusResultsScreen *)g_setupScreen)->winner) + 601);
                ((struct VersusResultsScreen *)g_setupScreen)->blinkDelay = 0;
            }
        }
        if (((struct VersusResultsScreen *)g_setupScreen)->blinkDelay != -1) {
            if (++((struct VersusResultsScreen *)g_setupScreen)->blinkDelay >= 6) {
                ((struct VersusResultsScreen *)g_setupScreen)->blinking = 1;
                ((struct VersusResultsScreen *)g_setupScreen)->blinkDelay = -1;
            }
        }
        if (((struct VersusResultsScreen *)g_setupScreen)->blinking == 1) {
            alpha = ((struct VersusResultsScreen *)g_setupScreen)->banner->value;
            alpha -= 30;
            if (alpha <= 0) {
                ((struct VersusResultsScreen *)g_setupScreen)->blinking = 0;
                Widget_SetWidgetFlag08(((struct VersusResultsScreen *)g_setupScreen)->bannerShadow, 0);
                Widget_SetWidgetFlag08(((struct VersusResultsScreen *)g_setupScreen)->banner, 0);
                alpha = 0xFF;
            }
            ((struct VersusResultsScreen *)g_setupScreen)->banner->value = alpha;
            ((struct VersusResultsScreen *)g_setupScreen)->bannerShadow->value = alpha;
        }
    }
    return 0;
}

/* unit STAGE.CPP */
/* Prepares a match: stops the current screen, starts screen 2, resets the eight player status
   records (clearing bytes 0x94 and 0x95 and, for human slots, the team byte 0x92) while counting
   active humans, clears the match counters, and outside mode 0 looks up the stage default for the
   first active player through Achieve_CopyPreset and resets the round state. It then runs the setup of
   the current rule set g_currentResultMode, copies each active human's name and the five profile bytes at 0x189
   of their player record into status bytes 0x7B, 0x7D, 0x79, 0x7A and 0x82, sets the game mode (team mode 2 falls back to 1 with fewer than two
   humans) and, when SoundElement_GetMusicPlaybackEnabled allows, picks a random arena 0x38 to 0x3B. */


/**
 * Starts the match configured on the setup screens.
 * @behavior Closes the frontend, fills the match status from the player settings and level data, and begins the transition into the match. A random arena may be picked when music playback allows.
 */
void Stage_StartConfiguredMatch(void) {
    u8 *settings;
    u8 *config;
    struct Shared_PlayerSettingsRecord *status;
    s32 humans;
    s32 i;
    s32 first;
    CGameStatus *match;

    MarkMenuEventHandled();
    SmXlate_SwitchScreen(2);
    Tsmos_RequestFrontendShutdown();
    humans = 0;
    settings = (u8 *)&g_gameSettings;
    for (i = 0; i < 8; i++) {
        status = (struct Shared_PlayerSettingsRecord *)((u8 *)&((Shared_Game *)settings)->playerSettings[i]);
        status->controlMode = 0;
        status->active = 0;
        if (status->locked == 0) {
            ((AiProfile *)status)->team = 0xFF;
        }
        if (status->locked == 0 && status->enabled == 1) {
            humans++;
        }
    }
    match = &g_gameSettings.counters;
    match->enabled = 0;
    match->m_bPhoenixRoomActive = 0;
    g_currentStagePreset = 0;
    if (settings[13] != 0) {
        first = 0;
        while (((struct Shared_PlayerSettingsRecord *)((u8 *)&((Shared_Game *)settings)->playerSettings[first]))->enabled == 0) {
            first++;
        }
        status = (struct Shared_PlayerSettingsRecord *)((u8 *)&((Shared_Game *)settings)->playerSettings[first]);
        switch (settings[13]) {
        case 1:
            g_currentStagePreset = Achieve_CopyPreset(g_selectedLevelId, 0, status->character);
            break;
        case 2:
            g_currentStagePreset = Achieve_CopyPreset(g_selectedLevelId, 1, 0);
            break;
        case 3:
            g_currentStagePreset = Achieve_CopyPreset(g_selectedLevelId, 3, 0);
            break;
        case 4:
            g_currentStagePreset = Achieve_CopyPreset(g_selectedLevelId, 2, 0);
            break;
        }
        g_gameSettings.counters.humanWon = 0;
        Stage_PlaceStageOpponents();
    }
    switch (g_currentResultMode.kind) {
    case 0:
        Random_StartCaptureTheFlagMatch();
        break;
    case 1:
        Random_StartFragTagMatch();
        break;
    case 2:
        Random_StartIndividualMatch();
        break;
    case 3:
        Random_StartTeamMatch();
        break;
    }
    for (i = 0; i < 4; i++) {
        status = (struct Shared_PlayerSettingsRecord *)((u8 *)&((Shared_Game *)settings)->playerSettings[i]);
        if (status->enabled == 1 && status->locked == 0) {
            XPlus_CopyString((char *)status->name, g_localPlayerProfiles[i].name);
            if (settings[13] != 0) {
                ((AiProfile *)status)->team = 0;
            } else {
                ((AiProfile *)status)->team = 0xFF;
            }
            ((AiProfile *)status)->controlMode = g_localPlayerProfiles[i].setting[0];
            ((AiProfile *)status)->pitchMode = g_localPlayerProfiles[i].setting[1];
            ((AiProfile *)status)->yawSensitivity = g_localPlayerProfiles[i].setting[2];
            ((AiProfile *)status)->sensitivity = g_localPlayerProfiles[i].setting[3];
            ((AiProfile *)status)->weaponWheelMode = g_localPlayerProfiles[i].setting[4];
        }
    }
    config = (u8 *)&g_gameSettings;
    if (config[1408] == 2 && humans >= 2) {
        Frontend_RequestScreenMode(1);
    } else {
        Frontend_RequestScreenMode(config[1408]);
    }
    if (SoundElement_GetMusicPlaybackEnabled() != 0) {
        SoundElement_SetMusicPlaybackEnabled(Graphu64_NextRandom() % 4 + 56);
    }
}

/* Places the computer opponents of the stage entry g_currentStagePreset: first frees the player settings
   records still marked joined and locked, then for each of the entry's seven opponent records with a
   nonzero kind places it through Random_AddStageOpponent and, by kind, sets the returned slot's controlMode
   and the match counters: kind 12 sets 2 with enabled, timer 100 and cooldown -1; 13 sets 1 with
   enabled; 16 sets 2; 14 sets 1 with enabled for the first such opponent and 0 afterwards; 15 sets 1
   with enabled and clears m_nTalsetLives; any other kind sets 0 and, once a kind 15 opponent was placed,
   marks the slot active. */
/**
 * Seats the opponents the chosen stage asks for.
 * @behavior Gives each opponent slot its role for the stage. Bosses, escorted allies and plain opponents are enabled or left idle according to their kind.
 */
void Stage_PlaceStageOpponents(void) {
    CGameStatus *match;
    Shared_PlayerSettingsRecord *player;
    s32 boss;
    s32 escorted;
    s32 i;
    s32 slot;
    s32 on;
    Shared_Game *game;

    boss = 0;
    escorted = 0;
    match = &g_gameSettings.counters;
    for (i = 0; i < 8; i++) {
        player = &g_gameSettings.playerSettings[i];
        if (player->enabled == 1 && player->locked == player->enabled) {
            player->enabled = 0;
            player->locked = 0;
        }
    }
    for (i = 0; i < 7; i++) {
        on = 1;
        game = &g_gameSettings;
        if (g_currentStagePreset->opponents[i][0] == 0) {
            continue;
        }
        switch (g_currentStagePreset->opponents[i][0]) {
        case 12:
            match->enabled = on;
            slot = Random_AddStageOpponent(g_currentStagePreset->opponents[i]);
            (game->playerSettings + slot)->controlMode = 2;
            match->m_nBastilleShield = 100;
            match->m_nBastilleTimer = -1;
            break;
        case 13:
            match->enabled = on;
            slot = Random_AddStageOpponent(g_currentStagePreset->opponents[i]);
            (game->playerSettings + slot)->controlMode = on;
            break;
        case 16:
            slot = Random_AddStageOpponent(g_currentStagePreset->opponents[i]);
            (game->playerSettings + slot)->controlMode = 2;
            break;
        case 14:
            slot = Random_AddStageOpponent(g_currentStagePreset->opponents[i]);
            if (boss == 0) {
                boss = 1;
                match->enabled = on;
                (game->playerSettings + slot)->controlMode = on;
            } else {
                (game->playerSettings + slot)->controlMode = 0;
            }
            break;
        case 15:
            escorted = 1;
            match->enabled = on;
            match->m_nTalsetLives = 0;
            slot = Random_AddStageOpponent(g_currentStagePreset->opponents[i]);
            (game->playerSettings + slot)->controlMode = on;
            break;
        default:
            slot = Random_AddStageOpponent(g_currentStagePreset->opponents[i]);
            game->playerSettings[slot].controlMode = 0;
            if (escorted) {
                game->playerSettings[slot].active = on;
            }
            break;
        }
    }
}

/* unit K_FRONTENDENCODEDWORDS.CPP */

/* unit SCREEN.CPP */
#include "Common/packed_callback_symbols.h"
#include "types.h"
#include "Engine/defs.h"

/* Selects the video mode and applies framebuffer and display configuration; the mode-to-word-array cast preserves configuration-store and mode-load scheduling. */
void Frontend_SetVideoModeAndViewports(unsigned, int, int, int, int, int);
/**
 * Stores the five video options.
 * @param a Dither filter switch.
 * @param b Antialiasing switch.
 * @param c Variant bit of the video mode.
 * @param d Texture filter override.
 * @param e Texture perspective override.
 */
static inline void Frontend_ApplyVideoConfig(int a,int b,int c,int d,int e) {
        g_frontendViDitherFilterEnabled = a;
        g_geometryAntialiasingEnabled = b;
        g_frontendVideoModeVariantBit = c;
        g_geometryTextureFilterOverride = d;
        g_geometryTexturePerspectiveOverride = e;
}
/**
 * Applies a video mode: stores its size as the HUD reference and sets the mode and viewports.
 * @param videoMode Six words with the size and the viewport of the mode.
 */
static inline void Frontend_ApplyHudReferenceViewport(s32 *videoMode) {
        g_hudReferenceViewportWidth = (s32) videoMode[0];
        g_hudReferenceViewportHeight = (s32) videoMode[1];
        Frontend_SetVideoModeAndViewports(videoMode[0], videoMode[1], videoMode[2], videoMode[3], videoMode[4], videoMode[5]);
}
/**
 * Applies the chosen screen mode to the video hardware.
 * @behavior Picks the default mode from the memory size when none is set, then sets the video mode and viewports for the chosen mode.
 */
void Frontend_ApplyVideoMode(void) {
    char *unusedPointer;
    s32 featureCommands;
    s32 unusedValue;
    s32 unusedValue1;
    struct FrontendVideoModeParameters *videoMode;
    videoMode = NULL;
    g_frontendStartupState = 2;
    if (g_frontendCurrentVideoModeIndex == -1) {
        if (Defs_GetMemorySize() != 0x400000) {
            g_frontendCurrentVideoModeIndex = 1;
        } else {
            g_frontendCurrentVideoModeIndex = 0;
        }
        g_frontendSavedVideoModeIndex[0] = (u8)g_frontendCurrentVideoModeIndex;
    }
    switch(g_consoleTvType) {
    case 1: videoMode=&((struct FrontendVideoModeParameters *)g_frontendRegionVideoModes)[g_frontendCurrentVideoModeIndex];break;
    case 0:case 2:videoMode=&g_frontendDefaultVideoModes[g_frontendCurrentVideoModeIndex];break;
    }
    if (videoMode != NULL) {
        FrontendRenderConfig config=g_frontendVideoModeRenderConfigs[g_frontendCurrentVideoModeIndex];
        Frontend_ApplyVideoConfig(config.viDitherFilterEnabled,config.antialiasingEnabled,config.videoModeVariant,config.textureFilterOverride,config.texturePerspectiveOverride);
        Frontend_ApplyHudReferenceViewport((s32 *)videoMode);
        featureCommands = 128;
        if (g_frontendViDitherFilterEnabled != 0) {
            featureCommands = 64;
        }
        osViSetSpecialFeatures(featureCommands);
        osViSetSpecialFeatures(32);
        osViSetSpecialFeatures(2);
    }
}

/**
 * VI vertical start register, first line in the high half and last line in the low half.
 * @behavior A little endian host MUST keep the low half at the first address.
 */
typedef union VideoInterval {
    /** The register value. @behavior MUST alias the halves. */
    u32 packed;
    /**
     * A video register word split into its first and last position halves.
     * @behavior Both halves MUST alias the register value.
     */
    struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        /** First and last position of the register. @behavior MUST alias the register value. */
        u16 last, first; /* last and first position */
#else
        /** First and last position of the register. @behavior MUST alias the register value. */
        u16 first, last; /* first and last position */
#endif
    } half;
} VideoInterval;
/**
 * VI horizontal start register, signed first pixel in the high half and last pixel in the low half.
 * @behavior A little endian host MUST keep the low half at the first address.
 */
typedef union VideoHorizontal {
    /** The register value. @behavior MUST alias the halves. */
    u32 packed;
    /**
     * A video register word split into its signed first pixel and last pixel.
     * @behavior Both halves MUST alias the register value.
     */
    struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        /** Signed first pixel and last pixel of the register. @behavior MUST alias the register value. */
        u32 last : 16; s32 first : 16; /* last pixel, signed first pixel */
#else
        /** Signed first pixel and last pixel of the register. @behavior MUST alias the register value. */
        s32 first : 16; u32 last : 16; /* signed first pixel, last pixel */
#endif
    } edge;
} VideoHorizontal;
/* Resizes the selected VI mode (table g_videoModeLabels[g_frontendVideoModeId], copied to g_frontendVideoMode) to width x height around its
 * horizontal and field centres moved by (x, y), shrinks the active area by the borders, rescales X and Y, clamps the
 * last pixel and lines to the original mode and applies it. */
/**
 * Resizes the selected video mode to a viewport and applies it.
 * @param width viewport width in pixels.
 * @param height viewport height in pixels.
 * @param x horizontal shift of the viewport centre.
 * @param y vertical shift of the viewport centre.
 * @param borderX horizontal border removed from the active area.
 * @param borderY vertical border removed from the active area.
 * @behavior The screen shows the chosen viewport size and position. The result never exceeds the original video mode.
 */
void Frontend_SetVideoViewport(s32 width, s32 height, s32 x, s32 y, s32 borderX, s32 borderY) {
    VideoInterval vertical[2];
    VideoInterval originalVertical[2];
    u16 centerY[2];
    Modep *mode = &g_frontendVideoMode;
    VideoHorizontal horizontal, originalHorizontal;
    u32 scaleY;
    s32 centerX, scaleX;

    Libc_CopyBytes(mode, &g_videoModeLabels[(s16)g_frontendVideoModeId], 80);
    horizontal.packed = mode->comRegs.hStart;
    vertical[0].packed = mode->fldRegs[0].vStart;
    originalHorizontal = horizontal;
    centerX = ((s16)horizontal.edge.last - horizontal.edge.first) / 2 + horizontal.edge.first - x;
    centerY[0] = vertical[0].half.first + ((s16)vertical[0].half.last - (s16)vertical[0].half.first) / 2;
    scaleY = mode->fldRegs[0].yScale;
    horizontal.edge.first = centerX - width / 2 + borderX / 2;
    horizontal.edge.last = centerX + width / 2 - borderX * 2;
    vertical[1].packed = mode->fldRegs[1].vStart;
    centerY[1] = vertical[1].half.first + ((s16)vertical[1].half.last - (s16)vertical[1].half.first) / 2;
    centerY[0] -= y;
    vertical[0].half.first = centerY[0] - height / 2 + borderY / 2;
    vertical[0].half.last = centerY[0] + height / 2 - borderY * 2;
    scaleY &= 0xFFFF0000;
    scaleY |= (((height << 11) /
        ((s16)vertical[0].half.last - (s16)vertical[0].half.first)) & 0xFFFF);
    originalVertical[0].packed = mode->fldRegs[0].vStart;
    centerY[1] -= y;
    vertical[1].half.first = centerY[1] - height / 2 + borderY / 2;
    vertical[0].half.last -= 3;
    vertical[1].half.last = centerY[1] + height / 2 - borderY * 2;
    originalVertical[1].packed = mode->fldRegs[1].vStart;
    vertical[1].half.last -= 3;
    scaleX = (width << 10) / ((s16)horizontal.edge.last - horizontal.edge.first);
    if ((s16)originalVertical[0].half.last < (s16)vertical[0].half.last) vertical[0].half.last = originalVertical[0].half.last;
    if ((s16)originalVertical[1].half.last < (s16)vertical[1].half.last) vertical[1].half.last = originalVertical[1].half.last;
    if ((s16)originalHorizontal.edge.last < (s16)horizontal.edge.last) horizontal.edge.last = originalHorizontal.edge.last;
    mode->fldRegs[0].yScale = scaleY;
    mode->fldRegs[1].yScale = scaleY;
    mode->fldRegs[0].origin = 0;
    mode->fldRegs[1].origin = width * 2;
    mode->comRegs.width = width;
    mode->comRegs.xScale = scaleX;
    mode->comRegs.hStart = horizontal.packed;
    mode->fldRegs[0].vStart = vertical[0].packed;
    mode->fldRegs[1].vStart = vertical[1].packed;
    osViSetMode(mode);
}

/* Cycles the video mode within the memory budget and chooses dimensions large enough for both active buffers. */
/**
 * Moves to the next video mode that fits the memory budget.
 * @behavior Chooses a video mode for the console's TV type. Its buffer size is large enough for both active frame buffers and the viewport size follows it.
 */
void Frontend_AdvanceVideoMode(void)
{
  int region = 0;
  int budget;
  int memory;
  int w;
  int h;
  int *mode;
  switch (g_consoleTvType)
  {
    case 0:
    case 2:
      region = 1;
      break;
    case 1:
      break;
  }
  mode = (int *) (&g_frontendRegionVideoModes[region][g_frontendCurrentVideoModeIndex]);
  memory = Defs_GetMemorySize();
  budget = 63072;
  if (memory != 0x400000)
  {
    budget = 172800;
  }
  if (!g_frontendKeepCurrentVideoModeOnce)
  {
    g_frontendCurrentVideoModeIndex = (g_frontendCurrentVideoModeIndex + 1) % g_frontendVideoModeCounts[region];
    while ((mode[0] * mode[1]) > budget)
    {
      g_frontendCurrentVideoModeIndex = (g_frontendCurrentVideoModeIndex + 1) % g_frontendVideoModeCounts[region];
    }
  }
  else
  {
    g_frontendKeepCurrentVideoModeOnce = 0;
  }
  memory = g_frontendRegionVideoModes[region][g_frontendActiveVideoModeIndex].width;
  w = g_frontendRegionVideoModes[region][g_frontendCurrentVideoModeIndex].width;
  if (w < memory)
  {
    w = g_frontendRegionVideoModes[region][g_frontendActiveVideoModeIndex].width;
  }
  g_hudReferenceViewportWidth = w;
  h = g_frontendRegionVideoModes[region][g_frontendCurrentVideoModeIndex].height;
  if (h < g_frontendRegionVideoModes[region][g_frontendActiveVideoModeIndex].height)
  {
    h = g_frontendRegionVideoModes[region][g_frontendActiveVideoModeIndex].height;
  }
  g_hudReferenceViewportHeight = h;
}
/* Stores its argument in g_frontendCurrentVideoModeIndex, which Frontend_GetCurrentVideoModeIndex_de returns, and calls Frontend_ApplyVideoMode. */
/**
 * Sets the screen mode to a value and applies it.
 * @param value screen mode index.
 * @behavior The screen switches to the given mode at once.
 */
void Frontend_ApplyScreenModeValue(s32 value) {
    g_frontendCurrentVideoModeIndex = value;
    Frontend_ApplyVideoMode();
}
/* Gives g_selectionMessageStage the value 0x14 when it is still zero. */
/**
 * Starts the countdown that confirms a screen mode change.
 * @behavior Begins the confirmation countdown unless one is already running.
 */
void Frontend_StartScreenModeFade(void) {
    if (g_selectionMessageStage == 0) {
        g_selectionMessageStage = 20;
    }
}
/* Detects the storage configuration and updates the cached selection. */
/**
 * Keeps the applied video mode in step with the chosen screen mode.
 * @behavior Picks a default screen mode on first use and applies the chosen mode whenever it differs from the active one, outside the confirmation countdown.
 */
void Frontend_UpdateScreenMode(void) {
    if (g_frontendCurrentVideoModeIndex == -1) {
        if (Defs_GetMemorySize() != 0x400000) {
            g_frontendCurrentVideoModeIndex = 1;
        } else {
            g_frontendCurrentVideoModeIndex = 0;
        }
        g_frontendSavedVideoModeIndex[0] = (u8)g_frontendCurrentVideoModeIndex;
    }
    if ((g_selectionMessageStage < 5) && (g_frontendActiveVideoModeIndex != g_frontendCurrentVideoModeIndex)) {
        Frontend_ApplyVideoMode();
        g_frontendActiveVideoModeIndex = g_frontendCurrentVideoModeIndex;
    }
}
/* Returns the palette for the current screen mode g_frontendCurrentVideoModeIndex: modes 1, 2 and 3 have their own, mode 0
   and anything else use the first. */
/**
 * Returns the label palette that matches the current screen mode.
 * @return palette of the current mode, or the default palette for mode 0 and unknown modes.
 * @behavior Gives the palette the options screen uses to draw the mode label.
 */
int *Frontend_GetScreenModePalette(void) {
    switch (g_frontendCurrentVideoModeIndex) {
    case 0:
    default:
        return &g_frontendScreenModePaletteDefault;
    case 1:
        return &g_frontendScreenModeHiRezLabel;
    case 2:
        return &g_frontendScreenModeHiRezLetterboxLabel;
    case 3:
        return &g_frontendScreenModeLoRezLetterboxLabel;
    }
}
/* Requests a new value when no change is pending: if g_selectionMessageStage is zero and the value differs from
   g_frontendCurrentVideoModeIndex, remembers the old value in g_frontendActiveVideoModeIndex, stores the new one, sets g_frontendKeepCurrentVideoModeOnce and starts
   the 0x14-tick countdown g_selectionMessageStage. */
/**
 * Asks for a new screen mode.
 * @param value requested screen mode index.
 * @behavior Switches to the requested mode and starts the confirmation countdown. A request is ignored while a change is pending or when the mode is already in use.
 */
void Frontend_RequestScreenMode(s32 value) {
    if (g_selectionMessageStage == 0 && value != g_frontendCurrentVideoModeIndex) {
        g_frontendKeepCurrentVideoModeOnce = 1;
        g_frontendActiveVideoModeIndex = g_frontendCurrentVideoModeIndex;
        g_frontendCurrentVideoModeIndex = value;
        g_selectionMessageStage = 20;
    }
}
/* Returns the word held in g_frontendCurrentVideoModeIndex. */
/**
 * Returns the current screen mode.
 * @return screen mode index.
 * @behavior Reports the screen mode in use.
 */
s32 Frontend_GetScreenMode(void) {
    return g_frontendCurrentVideoModeIndex;
}
/**
 * Selects the video mode for the TV type and viewport width, then resizes every screen view.
 * @behavior MUST apply the viewport and MUST reset origin and size of the default camera and every linked camera to the HUD reference size. Writes g_frontendVideoModeId.
 * @param width viewport width in pixels; above 320 selects a high resolution mode
 * @param viewportHeight viewport height in pixels
 * @param offsetX horizontal shift in pixels
 * @param offsetY vertical shift in pixels
 * @param borderX horizontal border removed from the active area
 * @param borderY vertical border removed from the active area
 */
void Frontend_SetVideoModeAndViewports(unsigned width, int viewportHeight, int offsetX, int offsetY, int borderX, int borderY) {
    int flags = 0;
    int region = 0;
    FrontendScreenViewport *node;
    float height;

    switch (g_consoleTvType) {
    case 0: region = 1; break;
    case 1: break;
    case 2: region = 2; break;
    }
    if (width > 320) flags |= 4;
    if (g_frontendVideoModeVariantBit) flags |= 2;
    if (width > 320) flags |= 1;
    g_frontendVideoModeId = VideoModeIds[region][flags];
    Frontend_SetVideoViewport(width, viewportHeight, offsetX, offsetY, borderX, borderY);
    node = &((struct VideoViewList *)&g_gameplayCameraList)->defaultView;
    if (node) {
        node->camera.viewWidth = g_hudReferenceViewportWidth;
        height = g_hudReferenceViewportHeight;
        node->camera.viewLeft = 0;
        node->camera.viewTop = 0;
        node->camera.viewHeight = height;
    }
    node = ((struct VideoViewList *)&g_gameplayCameraList)->head;
    while (node) {
        node->camera.viewLeft = 0;
        node->camera.viewTop = 0;
        node->camera.viewWidth = g_hudReferenceViewportWidth;
        node->camera.viewHeight = g_hudReferenceViewportHeight;
        node = (FrontendScreenViewport *)node->camera.next;
    }
}

/* unit SLIDER.CPP */
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1) || defined(VERSION_DE) || defined(VERSION_EU)
/* Slider widget message handler: clamps the current value into range, then dispatches on the
   message to get/set the value, range, step or user word, adjusts by one step, or posts the new
   value to the parent. */

/**
 * Handles a message sent to a slider widget.
 * @param slider slider that receives the message.
 * @param msg message code that asks to read or change the value, range, step or user word.
 * @param valueOrUpperBound new value or upper bound for the message.
 * @param notifyOrLowerBound lower bound, or nonzero to notify the parent.
 * @return result of the message.
 * @behavior Keeps the slider value inside its range, answers read requests and moves the value one step on a step message. Changes are posted to the parent when requested.
 */
s32 Frontend_HandleSliderMessage(Slider *slider, s32 msg, s32 valueOrUpperBound, s32 notifyOrLowerBound) {
    Slider *widget = slider;

    if (widget->value < widget->min) {
        widget->value = widget->min;
    }
    if (widget->value > widget->max) {
        widget->value = widget->max;
    }

    switch (msg) {
        case 5:
        case 8:
            if (notifyOrLowerBound != 0) {
                s32 v = widget->value + widget->step;
                s32 hi = widget->max;
                widget->value = v;
                if (hi < v) {
                    widget->value = hi;
                }
            }
            break;

        case 6:
        case 7:
            if (notifyOrLowerBound != 0) {
                s32 v = widget->value - widget->step;
                s32 lo = widget->min;
                widget->value = v;
                if (v < lo) {
                    widget->value = lo;
                }
            }
            break;

        case 4096:
            return widget->value;

        case 4098:
            return widget->min;

        case 4099:
            return widget->max;

        case 4102:
            return widget->step;

        case 4104:
            return widget->flags;

        case 4101:
            if (valueOrUpperBound >= widget->min && valueOrUpperBound <= widget->max) {
                widget->value = valueOrUpperBound;
            }
            break;

        case 4100:
            if (widget->min < valueOrUpperBound) {
                widget->max = valueOrUpperBound;
            }
            if (notifyOrLowerBound < widget->max) {
                widget->min = notifyOrLowerBound;
            }
            break;

        case 4103:
            if (valueOrUpperBound < (widget->max - widget->min)) {
                widget->step = valueOrUpperBound;
            }
            break;

        case 4105:
            widget->flags = valueOrUpperBound;
            break;

        default:
            return 0;
    }

    Frontend_UpdateSliderGeometry((Slider *)widget);
    Menu_RouteElementEvent(GetMenuScreenOwner(), 4106, slider->parentId, widget->value, 0);
    MarkMenuEventHandled();
    return 0;
}
#endif

#if !(defined(VERSION_US))
/**
 * Does nothing.
 * @behavior Returns at once and changes nothing.
 */
void Frontend_ReturnWithoutAction(void) {
}
#endif

/* Lays out a slider from its value: scales value - min over max - min onto the track span, then
   for a vertical slider (flag 1) sets the fill's y and height and centres the thumb vertically on
   that edge, and for a horizontal slider sets the fill's width and moves the thumb from the fill's
   x by that edge less half its width. */
/**
 * Lays out the fill and thumb of a slider from its value.
 * @param slider slider to lay out.
 * @behavior Sizes the fill to the share of the track the value covers and centres the thumb on its edge, for vertical and horizontal sliders alike.
 */
void Frontend_UpdateSliderGeometry(Slider *slider) {
    s32 pos;

    if (slider->flags & 1) {
        pos = (slider->bottom - slider->top) * (slider->value - slider->min) / (slider->max - slider->min);
        slider->fill->y = pos;
        slider->fill->height = slider->bottom - pos;
        if (slider->thumb != 0) {
            slider->thumb->y = pos - slider->thumb->height / 2;
        }
    } else {
        pos = (slider->right - slider->left) * (slider->value - slider->min) / (slider->max - slider->min);
        slider->fill->width = pos;
        if (slider->thumb != 0) {
            slider->thumb->x = slider->fill->x - (pos - slider->thumb->width / 2);
        }
    }
}

/* unit KEY.CPP */
/* Returns the index of the first of the seventeen key slots of g_frontendKeyUnlockEntries whose leading word equals the argument, or zero when none does. */
/**
 * Finds a key in the key unlock table.
 * @param key key identifier to look up.
 * @return slot index of the key, or 0 when it is absent.
 * @behavior Reports which of the seventeen unlock slots holds the key.
 */
s32 Key_FindKeyIndex(s32 key) {
    s32 index = 0;
    s32 found = 0;
    s32 i;

    for (i = 0; i < 17 && !found; i++) {
        if (g_frontendKeyUnlockEntries[i].key == key) {
            found = 1;
            index = i;
        }
    }
    return index;
}

/* Returns the index of the first of the seventeen key slots of g_frontendKeyEntries whose leading word equals the argument, or zero when none does. */

/* Returns the second word of the first of the seventeen key slots of g_frontendKeyEntries whose leading word equals the argument, or zero when none does. */
/**
 * Finds a key in the character preview table.
 * @param key key identifier to look up.
 * @return row index of the key, or 0 when it is absent.
 * @behavior Reports which of the seventeen preview rows holds the key.
 */
s32 Key_FindCharacterPreviewRow(s32 key) {
    s32 index = 0;
    s32 found = 0;
    s32 i;

    for (i = 0; i < 17 && !found; i++) {
        if (g_frontendKeyEntries[i].id == key) {
            found = 1;
            index = i;
        }
    }
    return index;
}

/**
 * Returns the preview model of a key.
 * @param key key identifier to look up.
 * @return model value of the key, or 0 when it is absent.
 * @behavior Reports the model shown for the key in the character preview.
 */
s32 Key_GetCharacterPreviewModel(s32 key) {
    s32 value = 0;
    s32 found = 0;
    s32 i;

    for (i = 0; i < 17 && !found; i++) {
        if (g_frontendKeyEntries[i].id == key) {
            found = 1;
            value = g_frontendKeyEntries[i].value;
        }
    }
    return value;
}

/* unit FRONTEND.CPP */
#if defined(VERSION_US)

/**
 * Routes a pak profile event to its handler.
 * @param actor actor the event targets.
 * @param event event code.
 * @param eventPayload first event argument.
 * @param eventValue second event argument.
 * @param eventExtra third event argument.
 * @return result of the handler, or 0 when none matches.
 * @behavior Runs the first handler that matches the event for this actor. Handlers that name the wildcard kind accept any actor.
 */
s32 Frontend_DispatchPakProfileEventUs(ActorDefinitionHeader *actor, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    s32 index;
    index = 0;
    if (g_pakProfileHandlerEvents[index].handler != 0) {
        do {
            if (g_pakProfileHandlerEvents[index].event == event) {
                if (g_pakProfileHandlerEvents[index].actorKind == actor->character || g_pakProfileHandlerEvents[index].actorKind == 30000) {
                    return g_pakProfileHandlerEvents[index].handler(actor, event, eventPayload, eventValue, eventExtra);
                }
            }
            index++;
        } while (g_pakProfileHandlerEvents[index].handler != 0);
    }
    return 0;
}
#endif

#if defined(VERSION_US)
/* Stale tag text "gHdrR"; no instruction reads it. */
#endif

/* unit FRONTEND.CPP */
#if defined(VERSION_US)
/* The collision setup table CCollision_Initialize hands to CCollision_ApplySetupTable (through its KUSEG alias
 * g_collisionSetupTableResource): one row per collision info, ended by an empty row. */
CCollisionSetup_t g_collisionSetupTable[36] = {
    { &g_collisionInfoSlotsB[11].info, 0x3C5729, 5, 2, 2, -2303.9998f, 0.0f, 0.7f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[3].info, 0x3C552B, 5, 2, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[14].info, 0x3C5529, 2, 2, 2, -2100.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[0].info, 0x3C5729, 5, 2, 2, -2303.9998f, 0.0f, 0.7f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[6].info, 0x3C5729, 5, 2, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)(unsigned int)&g_pagerPageCounters[8], 0x3C5D29, 5, 2, 2, -69.119995f, 0.0f, 0.0f, 0.0f, 0.08f },
    { &g_particleCollisionProbeResult[15].info, 0x3C5529, 5, 2, 2, 0.0f, 0.0f, 0.9f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[9].info, 0x2C5729, 5, 2, 2, -2303.9998f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[2].info, 0x3C5729, 5, 2, 2, -2303.9998f, 0.0f, 0.7f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[11].info, 0x3C5309, 5, 6, 2, -2303.9998f, 0.3f, 0.7f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[5].info, 0x3C5729, 0, 0, 2, -2303.9998f, 0.0f, 0.7f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[1].info, 0x3C5308, 5, 3, 2, -2303.9998f, 0.3f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[10].info, 0x3C5308, 5, 3, 2, -2303.9998f, 0.3f, 0.7f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[12].info, 0x3C5108, 5, 2, 2, 0.0f, 0.3f, 0.0f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[4].info, 0x3C5109, 5, 2, 2, 0.0f, 0.3f, 0.7f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[12].info, 0x3C5309, 5, 6, 2, -2303.9998f, 0.3f, 0.7f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[13].info, 0x3C5108, 5, 2, 2, 0.0f, 0.3f, 0.7f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[15].info, 0x344108, 0, 3, 3, -1235.4816f, 0.5f, 0.25f, 0.0f, 0.25f },
    { &g_particleCollisionProbeResult[6].info, 0x110108, 1, 3, 3, -4941.9263f, 0.7083334f, 0.1f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[10].info, 0x345309, 0, 3, 3, -1535.9999f, 0.6f, 1.0f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[8].info, 0x305109, 0, 3, 3, 0.0f, 0.6f, 1.0f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[16].info, 0x10, 0, 0, 0, 0.0f, 0.3f, 0.7f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[8].info, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[5].info, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[4].info, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[1].info, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[0].info, 0x1C000, 1, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[9].info, 0x204408, 1, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[3].info, 0x1C000, 1, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[16].info, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[13].info, 0x0, 0, 2, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_particleCollisionProbeResult[7].info, 0x341508, 2, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[7].info, 0x141508, 2, 2, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[14].info, 0x101508, 1, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { &g_collisionInfoSlotsB[2].info, 0x105529, 5, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0 },
};
#endif

/* Eight bytes before the row preview values vary by release. */
#if defined(VERSION_DE)
f32 g_setupPreviewPrefix[2] = { 13.0f, -50.0f };
#elif defined(VERSION_EU)
u16 g_setupPreviewPrefix[4] = { 2048, 39, 2048, 40 };
#elif defined(VERSION_EU_X)
/**
 * Eight bytes ahead of the setup row preview values in the European multi language release.
 * @behavior The data MUST keep its position before the preview values.
 */
struct {
    /** First word of the span. @behavior MUST lead the span. */
    s32 index;
    /** Second word of the span, a float. @behavior MUST follow index. */
    f32 scale;
} g_setupPreviewPrefix = { 22, 0.11f };
#elif defined(VERSION_US)
char g_setupPreviewPrefix[8] = "_3T\0\0\004";
#elif defined(VERSION_US_REV1)
s32 g_setupPreviewPrefix[2] = { 31, 36 };
#endif

f32 g_setupRowPreviewScale = 0.018f;
f32 g_setupRowPreviewYOffset = 5.0f;
f32 g_setupRowPreviewY = 13.0f;
f32 g_setupPreviewDepth = -50.0f;
f32 g_setupExtraPreviewScale = 0.04f;
f32 g_setupExtraPreviewX = 17.0f;
f32 g_setupExtraPreviewY = -10.0f;

/* Video modes per region, read by the video mode toggle; the reference holds them at the fact address (v7). */
int g_frontendVideoModeCounts[2] = { 3, 3 };
