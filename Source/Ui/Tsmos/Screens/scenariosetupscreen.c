#include "Engine/Audio/T2SoundElement.h"
extern float g_scenarioPreviewOffsetY;
#include "Ui/Tsmos/Screens/scenariosetupscreen.h"
#include "Common/menulistscreen.h"
#include "Render/rangenode.h"
#include "Common/self.h"
#include "Common/level_goal.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/results_setup_text.h"
#include "Achieve/match_updateranktext.h"
#include "Achieve/achieve.h"
#include "Common/player_join_requests.h"
#include "Engine/scene_findtrackedactors.h"
#include "Frontend/archivedata.h"
#include "Frontend/menuimage.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/defs.h"
#include "Achieve/modelpreviewscreen.h"
#include "Ui/XFiles/x_stdio.h"
#include "Ui/match_reason.h"
#include "Ui/ui_address_symbols.h"




/* Sets the alpha of every catalogue icon on the screen g_setupScreen: for categories 0 to 3 (tables
   (&g_cupArenaControls[23]), (&g_cupArenaControls[12]), (&g_cupArenaControls[5]) and (&g_cupArenaControls[0])) it walks the count ScenarioSetup_GetCategoryEntryCount gives for the
   category's list ScenarioSetup_CategoryToList and, for the first of the forty 16-byte icon records g_scenarioCatalogueWidgetPairs
   whose key matches the entry, sets the alpha of the item its key names (and of the item its second
   word names unless that is -1) and shows them through Widget_SetWidgetFlag08_EquipActivateequipmentpanel while the alpha is at least
   12. */

/* Refreshes the selection on the screen g_setupScreen: for the current category (0 to 3) it takes the item
   the selection names in the table (&g_cupArenaControls[23]), (&g_cupArenaControls[12]), (&g_cupArenaControls[5]) or
   (&g_cupArenaControls[0]) from the window into the screen, copies the selection's name into the screen label (the
   default label for selection 0, otherwise the resource name Scene_CopyLevelName reads from
   g_world_AchieveUpdateresultsscreen for the entry ScenarioSetup_ResolveArenaFromSelection finds in the category's list ScenarioSetup_CategoryToList), points the
   label to that text and calls Cinema_ReleaseSequenceContext_FrontendHandletaboptionsshortcut. */

/* Starts the next stage of the current cup g_scenarioCupProgress unless ScenarioSetup_IsCupComplete reports the cup over:
   draws random stage numbers below the cup's size (5, 7, 17 or 11 stages) until one not yet marked
   in the played set at g_scenarioCupPlayedBits turns up (giving up after 15000 draws), marks it, counts the stage in
   g_scenarioCupStageCount, maps it through the cup's stage table to an arena id, finds that id among the 40
   arena entries at g_scenarioCatalogueWidgetPairs and starts the cup with the entry's value through Random_SetSelectedStage.
   Returns 1 when a stage was started, else 0. */

/* Dispatches event eventId to the first row of this widget's event handler table whose event matches and whose actor kind
   equals the widget's actor kind or is ANY_ACTOR_KIND; returns that handler's result, or 0 when no row matches. */






/* Shows the model preview of the screen g_matchResultBadgeScreen when its model id is set: shows the
   version-specific preview item of the screen window with alpha 0xAF and the preview image, then sets up the
   preview view of the screen through Frontend_InitModelPreviewTransform with mode 0, a uniform g_scenarioPreviewScale scale and the
   offset (0, g_scenarioPreviewOffsetY, g_resultBadgeDrawParameters), through Frontend_SetPreviewRotation with a zero vector, through
   Frontend_SetPreviewRotationSpeed with (0, g_scenarioPreviewPositionY, 0), and loads the model through Model_SetPreviewModel. */
#include "Ui/Tsmos/Screens/scenariosetupscreen_layouts.h"

#define PREVIEW_SCREEN ((PreviewScreen *)g_matchResultBadgeScreen)

void ScenarioSetup_ResetSelectionIndicators(void);
void ScenarioSetup_SetCatalogueAlpha(s32 alpha);
s32 ScenarioSetup_CategoryToList(s32 category);
int ScenarioSetup_GetCategoryEntryCount(int index);
s32 ScenarioSetup_ResolveArenaFromSelection(s32 gameMode, s32 arenaSelection);
void ScenarioSetup_ClearFlagBits(void);
void ScenarioSetup_SetCupCategory(s32 value);
void ScenarioSetup_SetCupStageCount(s32 value);
s32 ScenarioSetup_StartRandomCupStage(void);
s32 ScenarioSetup_IsCupComplete(void);
void ScenarioSetup_HideArenaCatalogueWidgets(void);
void ScenarioSetup_FillResultRows(void);
void ScenarioSetup_HideResultCatalogueWidgets(void);
void ScenarioSetup_InitResultModelPreview(void);
void ScenarioSetup_SortResultsPlayers(void);
static inline Shared_PlayerSettingsRecord *playerSettings(void);

#if !defined(VERSION_DE)
/* Advances the menu transition state and updates its visual effects. */

/* The values ScenarioSetup_UpdateSetupTransition loads by address:
 * The float constant 0.0033333334 (k_setupPulsePhaseScale)
 * The float constant 100.0 (k_setupPulseAlphaAmplitude)
 * The float constant 150.0
 * The float constant 2147483600.0 (k_setupPulseFloatToIntLimit)
 * The float constant 0.0033333334 (k_setupPulsePhaseScaleDe)
 * The float constant 100.0 (k_setupPulseAlphaAmplitudeDe)
 * The float constant 150.0
 * The float constant 2147483600.0 (k_setupPulseFloatToIntLimitDe)
 */

void Tsmos_ActivateControllerState(void);

void SmpFlicker_StartFlicker(struct FlickerUpdateState *object, s32 count);

void SmXlate_SwitchScreen(s32);

/**
 * Maps a resource id of the scenario setup screen to the id used by the current version.
 * @param id resource id of the US layout.
 * @return the id, shifted by 4 on EU-X.
 */
static inline s32 setupRes(s32 id) {
#if defined(VERSION_EU_X)
    return id + 4;
#else
    return id;
#endif
}

/**
 * Runs the scenario setup screen state machine each frame: handles the options dialog reply, slides the side panels, activates the controller and pulses the selected item.
 * @param root root widget of the screen.
 * @param unusedEventId unused event identifier.
 * @param phaseStep amount added to the pulse phase.
 * @return always zero.
 * @behavior Drives the scenario setup screen each frame, sliding its panels and handling the options dialog reply.
 */
s32 ScenarioSetup_UpdateSetupTransition(void *root, s32 unusedEventId, s32 phaseStep) {
    ListScreenScreen *countdown;
    f32 pulseAlpha;
    s32 updatedPulsePhase;
    s32 catalogueAlpha;
    s32 transitionStateOrAlpha;
    s32 exitCountdown;
    s32 entryCountdown;
    s32 previousCountdown;
    s32 enabled;
    s32 clampedCountdown;
    ListScreenItem *closeLeft;
    ListScreenItem *closeRight;
    ListScreenItem *openLeft;
    ListScreenItem *openRight;
    void *flagWidget;
    ListScreenItem *pulseWidget;
    void *visibilityWidget;

    if (g_selectionMessageReply.ready == 1) {
        g_selectionMessageReply.ready = 0;
        if (g_selectionMessageReply.value != -1) {
            g_setupScreen->widget30C->alpha = 90;
            MarkMenuEventHandled();
            SmXlate_SwitchScreen(g_selectionMessageReply.value);
            return 0;
        }
        g_setupScreen->widget30C->alpha = 0xFF;
        g_setupScreen->screenState = 9;
        if (g_setupScreen->selection == 0) {
            Widget_SetWidgetFlag08(g_setupScreen->widget30B, 1);
            flagWidget = g_setupScreen->widget35D;
        } else {
            flagWidget = g_setupScreen->widget30D;
        }
        Widget_SetWidgetFlag08(flagWidget, 1);
        Widget_SetWidgetFlag08(g_setupScreen->label, 1);
        Widget_SetWidgetFlag08(g_setupScreen->widget310, 1);
        goto block_7;
    }
block_7:
    transitionStateOrAlpha = g_setupScreen->screenState;
    switch (transitionStateOrAlpha) {
    case 1:
        openLeft = g_setupScreen->left;
        openLeft->x = (u16) (openLeft->x + (u16)g_setupScreen->leftCount);
        openRight = g_setupScreen->right;
        openRight->x = (u16) (openRight->x - (u16)g_setupScreen->rightCount);
        exitCountdown = g_setupScreen->stateCountdown - 1;
        g_setupScreen->stateCountdown = exitCountdown;
        if (exitCountdown <= 0) {
            SoundElement_PlayFlatSound(3705);
            Widget_SetWidgetFlag08(g_setupScreen->widget301, 1);
            SmpFlicker_StartFlicker(g_setupScreen->text3E4, 4);
            g_setupScreen->screenState = 4;
            g_setupScreen->stateCountdown = 4;
        }
        break;
    case 2:
        closeLeft = g_setupScreen->left;
        closeLeft->x = (u16) (closeLeft->x - (u16)g_setupScreen->leftCount);
        closeRight = g_setupScreen->right;
        closeRight->x = (u16) (closeRight->x + (u16)g_setupScreen->rightCount);
        entryCountdown = g_setupScreen->stateCountdown - 1;
        g_setupScreen->stateCountdown = entryCountdown;
        if (entryCountdown <= 0) {
            g_setupScreen->screenState = 3;
            MarkMenuEventHandled();
            SmXlate_SwitchScreen(8);
            return 0;
        }
        break;
    case 3:
        if (g_setupScreen->controllerActivated == 0) {
            Tsmos_ActivateControllerState();
            enabled = 0;
            visibilityWidget = g_setupScreen->widget300;
            g_setupScreen->controllerActivated = 1;
            Widget_SetWidgetFlag08(visibilityWidget, enabled);
        }
        break;
    case 4:
        countdown = g_setupScreen;
        previousCountdown = countdown->countdown;
        clampedCountdown = previousCountdown - 1 < 0 ? 0 : previousCountdown - 1 > previousCountdown ? previousCountdown : previousCountdown - 1;
        countdown->countdown = clampedCountdown;

        if ((((ListScreenScreen *) g_setupScreen)->countdown <= 0) && (SmpFlicker_IsFlickerIdle(g_setupScreen->text3E4) != 0)) {
            SmpFlicker_RestoreFlickerValue(g_setupScreen->text3E4);
            ScenarioSetup_SetCatalogueAlpha(10);
            g_setupScreen->screenState = 9;
        }
        break;
    case 5:
        Widget_SetWidgetFlag08(g_setupScreen->widget300, 1);
        Widget_SetWidgetFlag08(g_setupScreen->widget301, 0);
        ScenarioSetup_ResetSelectionIndicators();
        ScenarioSetup_SetCatalogueAlpha(0);
        g_setupScreen->screenState = 2;
        g_setupScreen->stateCountdown = 4;
        Widget_SetWidgetFlag08(g_setupScreen->widget35D, 0);
        SoundElement_PlayFlatSound(3704);
        break;
    case 8:
        transitionStateOrAlpha = ((ListScreenItem *)Node_FindWidgetByResourceId(root, setupRes(790)))->alpha;
        catalogueAlpha = transitionStateOrAlpha >> 1;
        ScenarioSetup_SetCatalogueAlpha(catalogueAlpha);
        if (catalogueAlpha < 10) {
            g_setupScreen->screenState = 3;
            Random_SetMenuChoiceResult(11);
            return 0;
        }
        break;
    case 9:
        catalogueAlpha = ((ListScreenItem *)Node_FindWidgetByResourceId(root, setupRes(790)))->alpha;
        catalogueAlpha = (catalogueAlpha + 1) * 2;
        if (catalogueAlpha >= 66) {
            catalogueAlpha = 65;
            g_setupScreen->screenState = 3;
        }
        ScenarioSetup_SetCatalogueAlpha(catalogueAlpha);
        enabled = 1;
        if (g_setupScreen->selection == 0) {
            visibilityWidget = g_setupScreen->widget35D;
            Widget_SetWidgetFlag08(visibilityWidget, enabled);
        }
        break;
    default:
        break;
    }
    if (g_setupScreen->screenState == 3) {
            updatedPulsePhase = g_setupScreen->pulsePhase + phaseStep;
            g_setupScreen->pulsePhase = updatedPulsePhase;
            if (g_selectionMessageReply.value == -1) {
                if (g_setupScreen->selection == 0) {
                    pulseAlpha = (Math_Cosf((f32) updatedPulsePhase * 0.0033333334f) * 100.0f) + 150.0f;
                    pulseWidget = g_setupScreen->widget35D;
                    pulseWidget->alpha = (u8) (u32) pulseAlpha;
                } else {
                    pulseAlpha = (Math_Cosf((f32) updatedPulsePhase * 0.0033333334f) * 100.0f) + 150.0f;
                    pulseWidget = g_setupScreen->item;
                    pulseWidget->alpha = (u8) (u32) pulseAlpha;
                }
            }
        }
        return 0;
}
#endif

#if defined(VERSION_DE)
/**
 * Runs the German scenario setup screen state machine each frame: handles the options dialog reply, slides the side panels, activates the controller and pulses the selected item.
 * @param root root widget of the screen.
 * @param eventKind unused event identifier.
 * @param delta amount added to the pulse phase.
 * @return always zero.
 * @behavior Drives the German scenario setup screen each frame, sliding its panels and handling the options dialog reply.
 */
s32 ScenarioSetup_UpdateSetupTransitionDe(void *root, s32 eventKind, s32 delta) {
    MenuWidget *item;
    f32 alpha;
    s32 fade;
    s32 count, previous, level;
    SetupScreen *countdown;
    if (g_selectionMessageReply.ready == 1) {
        g_selectionMessageReply.ready = 0;
        if (g_selectionMessageReply.value != -1) {
            g_setupScreen->widget30C->alpha = 90;
            MarkMenuEventHandled();
            SmXlate_SwitchScreen(g_selectionMessageReply.value);
            return 0;
        }
        g_setupScreen->widget30C->alpha = 0xFF;
        g_setupScreen->screenState = 9;
        if (g_setupScreen->selection == 0) {
            Widget_SetWidgetFlag08(g_setupScreen->widget30B, 1);
            item = g_setupScreen->widget35D;
        } else item = g_setupScreen->widget30D;
        Widget_SetWidgetFlag08(item, 1);
        Widget_SetWidgetFlag08(g_setupScreen->label, 1);
        Widget_SetWidgetFlag08(g_setupScreen->widget310, 1);
    }
    switch (g_setupScreen->screenState) {
    case 1:
        g_setupScreen->left->x += (u16)g_setupScreen->leftCount;
        g_setupScreen->right->x -= (u16)g_setupScreen->rightCount;
        if (--g_setupScreen->stateCountdown <= 0) {
            SoundElement_PlayFlatSound(3705);
            Widget_SetWidgetFlag08(g_setupScreen->widget301, 1);
            SmpFlicker_StartFlicker(g_setupScreen->text3E4, 4);
            g_setupScreen->screenState = 4;
            g_setupScreen->stateCountdown = 4;
        }
        break;
    case 2:
        g_setupScreen->left->x -= (u16)g_setupScreen->leftCount;
        g_setupScreen->right->x += (u16)g_setupScreen->rightCount;
        if (--g_setupScreen->stateCountdown <= 0) {
            g_setupScreen->screenState = 3;
            MarkMenuEventHandled();
            SmXlate_SwitchScreen(8);
            return 0;
        }
        break;
    case 3:
        if (g_setupScreen->controllerActivated == 0) {
            Tsmos_ActivateControllerState();
            g_setupScreen->controllerActivated = 1;
            Widget_SetWidgetFlag08(g_setupScreen->widget300, 0);
        }
        break;
    case 4:
        countdown = g_setupScreen;
        previous = countdown->stateCountdown;
        count = previous - 1 < 0 ? 0 : previous - 1 > previous ? previous : previous - 1;
        countdown->stateCountdown = count;
        if (g_setupScreen->stateCountdown <= 0 && SmpFlicker_IsFlickerIdle(g_setupScreen->text3E4)) {
            SmpFlicker_RestoreFlickerValue(g_setupScreen->text3E4);
            ScenarioSetup_SetCatalogueAlpha(10);
            g_setupScreen->screenState = 9;
        }
        break;
    case 5:
        Widget_SetWidgetFlag08(g_setupScreen->widget300, 1);
        Widget_SetWidgetFlag08(g_setupScreen->widget301, 0);
        ScenarioSetup_ResetSelectionIndicators();
        ScenarioSetup_SetCatalogueAlpha(0);
        g_setupScreen->screenState = 2;
        g_setupScreen->stateCountdown = 4;
        Widget_SetWidgetFlag08(g_setupScreen->widget35D, 0);
        SoundElement_PlayFlatSound(3704);
        break;
    case 6: case 7: break;
    case 8:
        level = Node_FindWidgetByResourceId(root, 786)->alpha;
        fade = level >> 1;
        ScenarioSetup_SetCatalogueAlpha(fade);
        if (fade < 10) {
            g_setupScreen->screenState = 3;
            Random_SetMenuChoiceResult(11);
            return 0;
        }
        break;
    case 9:
        fade = Node_FindWidgetByResourceId(root, 786)->alpha;
        fade = (fade + 1) * 2;
        if (fade > 65) { fade = 65; g_setupScreen->screenState = 3; }
        ScenarioSetup_SetCatalogueAlpha(fade);
        if (g_setupScreen->selection == 0) Widget_SetWidgetFlag08(g_setupScreen->widget35D, 1);
        break;
    }
    if (g_setupScreen->screenState == 3) {
        g_setupScreen->pulsePhase += delta;
        if (g_selectionMessageReply.value == -1) {
            if (g_setupScreen->selection == 0) {
                alpha = Math_Cosf((f32)g_setupScreen->pulsePhase * 0.0033333334f) * 100.0f + 150.0f;
                item = g_setupScreen->widget35D;
                item->alpha = (u32)alpha;
            } else {
                alpha = Math_Cosf((f32)g_setupScreen->pulsePhase * 0.0033333334f) * 100.0f + 150.0f;
                item = g_setupScreen->item;
                item->alpha = (u32)alpha;
            }
        }
    }
    return 0;
}
#endif

/* Resets the selection screen: maps the menu mode to a category (0 to 2, 1 to 3, 2 to 1,
   otherwise 0), builds the category list through ScenarioSetup_ResolveArenaFromSelection, hides the forty controls of the
   table g_scenarioCatalogueWidgetPairs (and each entry's optional second control), refreshes the list, hides five fixed
   widgets and restores the selection, starting from the first entry when nothing was selected. */

/**
 * Maps a game mode 0 to 3 to its catalogue category.
 * @param mode game mode.
 * @return the category, or 0 for an unknown mode.
 */
static inline int map_category(int mode) {
    int category;

    switch (mode) {
        case 3:
            category = 0;
            break;
        case 2:
            category = 1;
            break;
        case 1:
            category = 3;
            break;
        case 0:
            category = 2;
            break;
        default:
            return 0;
    }
    return category;
}

/**
 * Shows or hides the catalogue widgets of every category and sets their alpha, showing them from alpha 12.
 * @param alpha alpha applied to each catalogue widget.
 * @behavior Fades the arena catalogue in or out. Widgets stay hidden at low alpha and appear once it passes a small threshold.
 */
void ScenarioSetup_SetCatalogueAlpha(s32 alpha) {
    MenuWidget *item;
    s32 *table;
    s32 visible;
    s32 category;
    s32 count;
    s32 list;
    s32 found;
    s32 i;
    s32 j;

    visible = alpha >= 12;
    for (category = 0; category < 4; category++) {
        switch (category) {
        case 3:
            table = (&g_cupArenaControls[0]);
            list = 3;
            break;
        case 2:
            table = (&g_cupArenaControls[5]);
            list = 2;
            break;
        case 0:
            table = (&g_cupArenaControls[23]);
            list = 0;
            break;
        case 1:
            table = (&g_cupArenaControls[12]);
            list = 1;
            break;
        default:
            return;
        }
        do {
            count = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(list));
            for (i = 0; i < count; i++) {
                found = 0;
                j = 0;
            scan:
                if (table[i] == g_scenarioCatalogueWidgetPairs[j].key) {
                    item = Node_FindWidgetByResourceId(g_setupScreen->window, (u16)g_scenarioCatalogueWidgetPairs[j].key);
                    Widget_SetWidgetFlag08(item, visible);
                    item->alpha = alpha;
                    if (g_scenarioCatalogueWidgetPairs[j].other != -1) {
                        item = Node_FindWidgetByResourceId(g_setupScreen->window, (u16)g_scenarioCatalogueWidgetPairs[j].other);
                        Widget_SetWidgetFlag08(item, visible);
                        item->alpha = alpha;
                    }
                    found = 1;
                }
                j++;
                if (j < 40 && found == 0) {
                    goto scan;
                }
            }
        } while (0);
    }
}

/**
 * Finds the selected arena's widget and sets the label to its level name in upper case, or the cup title for the first entry.
 * @behavior Updates the arena name label to match the selected entry, or to the cup title for the cup entry.
 */
void ScenarioSetup_RefreshSelectedArenaLabel(void) {
    s32 *table;
    char buffer[64];
    switch (g_setupScreen->category) {
    case 3:
        table = (&g_cupArenaControls[0]);
        break;
    case 2:
        table = (&g_cupArenaControls[5]);
        break;
    case 1:
        table = (&g_cupArenaControls[12]);
        break;
    case 0:
        table = (&g_cupArenaControls[23]);
        break;
    default:
        return;
    }
    g_setupScreen->item = Node_FindWidgetByResourceId(g_setupScreen->window, (u16)table[g_setupScreen->selection]);
    if (g_setupScreen->selection == 0) {
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
        XPlus_CopyString(g_setupScreen->text, g_matchOptionLabelSlots[0]);
#elif defined(VERSION_EU) || defined(VERSION_EU_X)
        XPlus_CopyString(g_setupScreen->text, g_scenarioSetupLocalizedTitles[g_languageIndex]);
#endif
    } else {
        Scene_CopyLevelName(&g_world,
                      ScenarioSetup_ResolveArenaFromSelection(ScenarioSetup_CategoryToList(g_setupScreen->category), g_setupScreen->selection),
                      buffer, 63);
        XPlus_CopyString(g_setupScreen->text, XPlus_UppercaseString(buffer));
    }
    g_setupScreen->label->text = g_setupScreen->text;
    Cinema_ReleaseSequenceContext();
}

/**
 * Hides the catalogue widgets, stores the selected arena as the chosen stage and starts a random cup stage for the first entry or records the stage count.
 * @behavior Commits the chosen arena as the stage to play. The cup entry begins a random cup stage instead.
 */
void ScenarioSetup_StartSelectedScenario(void) {
    int category;
    int list;
    int i;

    category = map_category(g_setupScreen->category);
    list = ScenarioSetup_ResolveArenaFromSelection(category, g_setupScreen->selection);
    for (i = 0; i < 40; i++) {
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_setupScreen->window, (u16)g_scenarioCatalogueWidgetPairs[i].key), 0);
        if (g_scenarioCatalogueWidgetPairs[i].other != -1) {
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_setupScreen->window, (unsigned short)g_scenarioCatalogueWidgetPairs[i].other), 0);
        }
    }
    Random_SetSelectedStage(category, list);
    Random_SetMenuChoiceResult(21);
    Widget_SetWidgetFlag08(((struct ScreenScenarioSetupRefreshSelectedArenaLabel *)g_setupScreen)->widgetC, 0);
    Widget_SetWidgetFlag08(((struct ScreenScenarioSetupRefreshSelectedArenaLabel *)g_setupScreen)->widgetE, 0);
    Widget_SetWidgetFlag08(((struct ScreenScenarioSetupRefreshSelectedArenaLabel *)g_setupScreen)->widgetD, 0);
    Widget_SetWidgetFlag08(g_setupScreen->label, 0);
    Widget_SetWidgetFlag08(((struct ScreenScenarioSetupRefreshSelectedArenaLabel *)g_setupScreen)->widgetB, 0);
    ScenarioSetup_ClearFlagBits();
    if (g_setupScreen->selection == 0) {
        ScenarioSetup_SetCupCategory(category);
        ScenarioSetup_SetCupStageCount(0);
        ScenarioSetup_StartRandomCupStage();
    } else {
        ScenarioSetup_SetCupCategory(-1);
        ScenarioSetup_SetCupStageCount(g_setupScreen->selection);
    }
}

/**
 * Gives the number of stages of a cup.
 * @param cup cup index 0 to 3.
 * @return the stage count, or 0 for an unknown cup.
 */
static inline s32 cup_stages(s32 cup) {
    switch (cup) {
    case 0:
        return 5;
    case 1:
        return 7;
    case 3:
        return 11;
    case 2:
        return 17;
    }
    return 0;
}

/**
 * Finds the arena value of a stage of a cup in the catalogue widget pairs.
 * @param cup cup index 0 to 3.
 * @param stage stage index, with 0 treated as 1.
 * @return the arena value, or 0 when none matches.
 */
static inline s32 stage_arena(s32 cup, s32 stage) {
    s32 *table;
    s32 id;
    s32 value;
    s32 found;
    s32 i;

    value = 0;
    if (stage == 0) {
        stage = 1;
    }
    switch (cup) {
    case 0:
        table = (&g_cupArenaControls[0]);
        break;
    case 1:
        table = (&g_cupArenaControls[5]);
        break;
    case 3:
        table = (&g_cupArenaControls[12]);
        break;
    case 2:
        table = (&g_cupArenaControls[23]);
        break;
    default:
        return 0;
    }
    id = table[stage];
    found = 0;
    i = 0;
    do {
        if (id == g_scenarioCatalogueWidgetPairs[i].key) {
            found = 1;
            value = g_scenarioCatalogueWidgetPairs[i].value;
        }
        i++;
    } while (i < 40 && !found);
    return value;
}

/**
 * Draws a random unplayed stage of the selected cup, marks it played, counts it and stores it as the selected stage.
 * @return 1 when a stage was started, or 0 when the cup is complete.
 * @behavior Picks a random stage of the selected cup that has not been played yet and selects it as the next stage.
 */
s32 ScenarioSetup_StartRandomCupStage(void) {
    s32 started;
    s32 found;
    s32 stage;
    s32 draws;
    s32 size;

    started = 0;
    if (ScenarioSetup_IsCupComplete() == 0) {
        started = 1;
        stage = 0;
        draws = 0;
        found = 0;
        size = cup_stages(g_scenarioCupProgress.index) - 1;
        while (!found) {
            stage = Graphu64_NextRandom() % size + 1;
            if (Defs_TestBit(g_scenarioCupProgress.played, stage) == 0) {
                found = 1;
                Defs_SetBitValue(g_scenarioCupProgress.played, stage, found);
            }
            draws++;
            if (draws >= 15001) {
                found = 1;
            }
        }
        g_scenarioCupProgress.stages++;
        Random_SetSelectedStage(g_scenarioCupProgress.index, stage_arena(g_scenarioCupProgress.index, stage));
    }
    return started;
}

/* Returns whether g_scenarioCupProgress holds anything other than -1; ScenarioSetup_SetCupCategory stores it. */

/**
 * Tells whether a cup is selected.
 * @return nonzero when the cup index is not -1.
 * @behavior Answers whether the player picked a cup rather than a single arena.
 */
s32 ScenarioSetup_IsCupSelected(void) {
    return g_scenarioCupProgress.index != -1;
}

/**
 * Tells whether the selected cup has run all its stages.
 * @return 1 when no cup is selected or all stages were played, otherwise 0.
 * @behavior Answers whether every stage of the selected cup has been played.
 */
s32 ScenarioSetup_IsCupComplete(void) {
    s32 complete = 1;
    if (g_scenarioCupProgress.index >= 0) {
        complete = cup_stages(g_scenarioCupProgress.index);
        complete = (g_scenarioCupProgress.stages + 1) == complete;
    }
    return complete;
}

/* Stores its argument in g_scenarioCupStageCount. */

/* Refreshes the name label of screen g_setupScreen: with no selected entry it uses the default text
   g_matchOptionLabelSlots; otherwise it formats the entry's name from ScenarioSetup_ResolveArenaFromSelection on the list ScenarioSetup_CategoryToList
   returns for the current category into a local text buffer through g_world_AchieveUpdateresultsscreen and takes the text XPlus_UppercaseString
   makes of it. Either text is copied into the screen's label through XPlus_CopyString_ResultsFillprofileweaponrows, and the
   label widget is pointed at that text. */

/* Calls ScenarioSetup_HideArenaCatalogueWidgets and then ScenarioSetup_SetCatalogueAlpha with 0. */

/* Hides each primary and optional secondary selection widget. */



/**
 * Gate placeholder for the results screen.
 * @return always 1.
 * @behavior Always answers yes, so the results screen is never blocked by this gate.
 */
s32 ScenarioSetup_ReturnResultsGateTrue(void) {
    return 1;
}

/* Stores its argument in g_scenarioCupProgress. */

/**
 * Stores the selected cup index.
 * @param value cup index, or -1 for none.
 * @behavior Records which cup the player selected.
 */
void ScenarioSetup_SetCupCategory(s32 value) {
    g_scenarioCupProgress.index = value;
}

/**
 * Stores the number of stages played in the cup.
 * @param value stage count.
 * @behavior Records how many stages of the cup have been played.
 */
void ScenarioSetup_SetCupStageCount(s32 value) {
    g_scenarioCupProgress.stages = value;
}

/**
 * Sets the label to the cup title for the first entry, otherwise to the selected arena's level name in upper case.
 * @behavior Shows the cup title or the selected arena's name in capitals in the setup screen label.
 */
void ScenarioSetup_LoadSetupArenaLabel(void) {
    char buffer[64];

    if (g_setupScreen->selection == 0) {
        XPlus_CopyString(g_setupScreen->text,
#if defined(VERSION_EU) || defined(VERSION_EU_X)
g_matchOptionLabelSlots[g_gameSettings.language]
#else
g_matchOptionLabelSlots[0]
#endif
);
    } else {
        Scene_CopyLevelName(&g_world, ScenarioSetup_ResolveArenaFromSelection(ScenarioSetup_CategoryToList(g_setupScreen->category), g_setupScreen->selection),
                      buffer, 63);
        XPlus_CopyString(g_setupScreen->text, XPlus_UppercaseString(buffer));
    }
    g_setupScreen->label->text = g_setupScreen->text;
}

/**
 * Hides the arena catalogue widgets and sets their alpha to zero.
 * @behavior Makes the arena catalogue invisible.
 */
void ScenarioSetup_HideSetupCatalogue(void) {
    ScenarioSetup_HideArenaCatalogueWidgets();
    ScenarioSetup_SetCatalogueAlpha(0);
}

/**
 * Hides every widget named by the 40 entries of the arena catalogue.
 * @behavior Hides every arena entry widget of the catalogue.
 */
void ScenarioSetup_HideArenaCatalogueWidgets(void) {
    s32 offset;
    s32 index;
    index = 0;
    do {
        offset = index * 16;
        Widget_SetWidgetFlag08((void *)Node_FindWidgetByResourceId((void*)g_setupScreen->window, (u16)*(s32 *)(g_scenarioCatalogueWidgetIds - 2 + offset)), 0);
        if (*(s32 *)(g_scenarioCatalogueWidgetIds + 2 + offset) != -1) {
            Widget_SetWidgetFlag08((void *)Node_FindWidgetByResourceId((void*)g_setupScreen->window, (u16)*(s32 *)(g_scenarioCatalogueWidgetIds + 2 + offset)), 0);
        }
            index += 1;
    } while (index < 40);
}

/**
 * Gives the number of entries of a catalogue list.
 * @param index list index 0 to 3.
 * @return 5, 7, 17 or 11 for lists 0 to 3, otherwise 0.
 * @behavior Reports how many arenas a catalogue list offers.
 */
int ScenarioSetup_GetCategoryEntryCount(int index) {
    int r;

    switch (index) {
    case 0:
        return 5;
    case 1:
        return 7;
    case 3:
        return 11;
    case 2:
        return 17;
    default:
        r = 0;
        break;
    }
    return r;
}

/**
 * Looks up the arena value of a selected entry of a game mode's control table.
 * @param gameMode game mode 0 to 3.
 * @param arenaSelection entry index, with 0 treated as 1.
 * @return the arena value, or 0 when none matches.
 * @behavior Turns the chosen catalogue entry into the arena value that the selected game mode plays on.
 */
s32 ScenarioSetup_ResolveArenaFromSelection(s32 gameMode, s32 arenaSelection) {
    s32 result = 0;
    s32 *table;
    s32 key;
    s32 found;
    s32 i;
    if (arenaSelection == 0) {
        arenaSelection = 1;
    }
    switch (gameMode) {
    case 0:
        table = (&g_cupArenaControls[0]);
        break;
    case 1:
        table = (&g_cupArenaControls[5]);
        break;
    case 3:
        table = (&g_cupArenaControls[12]);
        break;
    case 2:
        table = (&g_cupArenaControls[23]);
        break;
    default:
        return 0;
    }
    key = table[arenaSelection];
    found = 0;
    i = 0;
    do {
        if (key == g_scenarioCatalogueWidgetPairs[i].key) {
            found = 1;
            result = g_scenarioArenaSelectionTable[i * 4];
        }
        i++;
    } while ((i < 40) && (found == 0));
    return result;
}

/**
 * Maps a catalogue category to its list index.
 * @param category category 0 to 3.
 * @return the list index.
 * @behavior Converts a catalogue category into the index of the list that shows it.
 */
s32 ScenarioSetup_CategoryToList(s32 category) {
    s32 list;
    switch (category) {
    default:
        list = 0;
        break;
    case 2:
        list = 1;
        break;
    case 1:
        list = 3;
        break;
    case 0:
        list = 2;
        break;
    }
    return list;
}

/**
 * Event handler placeholder that ignores the event.
 * @return always zero.
 * @behavior Ignores the event and reports zero.
 */
s32 ScenarioSetup_ReturnSetupEventZero(void) {
    return 0;
}

/**
 * Makes the two selection indicator widgets visible at full alpha and clears the pulse word.
 * @behavior Shows both selection arrows fully opaque and stops their pulse.
 */
void ScenarioSetup_ResetSelectionIndicators(void) {
    g_setupScreen->widget308->alpha = 0xFF;
    g_setupScreen->widget2FE->alpha = 0xFF;
    Widget_SetWidgetFlag08(g_setupScreen->widget2FE, 1);
    Widget_SetWidgetFlag08(g_setupScreen->widget308, 1);
    g_setupScreen->reservedWord3 = 0;
}

/**
 * Clears the 40 played bits of the cup progress.
 * @behavior Forgets which cup stages were played, so a cup can start over.
 */
void ScenarioSetup_ClearFlagBits(void) {
    s32 i;

    for (i = 0; i < 40; i++) {
        Defs_SetBitValue(g_scenarioCupProgress.played, i, 0);
    }
}

/**
 * Frees the setup screen, reactivates the controller state, releases the options scene and clears the pointer.
 * @return always zero.
 * @behavior Closes the scenario setup screen and hands control back to the controller state.
 */
s32 ScenarioSetup_CloseSetupScreen(void) {
    Cache_FreeMemory(g_setupScreen);
    Tsmos_ActivateControllerState();
    Menu_ReleaseOptionsScene();
    g_setupScreen = 0;
    return 0;
}

/**
 * Event handler placeholder that ignores the event.
 * @return always zero.
 * @behavior Ignores the event and reports zero.
 */
s32 ScenarioSetup_ReturnSetupEventZeroAlt(void) {
    return 0;
}

/**
 * When the screen is in state 3, no reply is pending and the event is a type 3 release, dims the catalogue, hides the buttons and moves to the confirmation state.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param eventPayload event data whose high 16 bits give the event kind.
 * @param eventValue event value, only 0 acts.
 * @return always zero.
 * @behavior Starts the confirmation step when the player releases the select control on the main setup state, hiding the catalogue and buttons.
 */
s32 ScenarioSetup_BeginSetupConfirmation(s32 element, s32 eventId, s32 eventPayload, s32 eventValue)
{
    s32 screenState = g_setupScreen->screenState;

    if (screenState != 3) {
        return 0;
    }
    if (g_selectionMessageReply.value != -1) {
        return 0;
    }
    if ((u32)eventPayload >> 16 != screenState) {
        return 0;
    }
    if (eventValue != 0) {
        return 0;
    }

    MarkMenuEventHandled();
    g_setupScreen->screenState = 8;
    ScenarioSetup_SetCatalogueAlpha(65);

    Widget_SetWidgetFlag08(g_setupScreen->widget30B, 0);
    Widget_SetWidgetFlag08(g_setupScreen->widget30D, 0);
    Widget_SetWidgetFlag08(g_setupScreen->widget35D, 0);
    Widget_SetWidgetFlag08(g_setupScreen->label, 0);
    Widget_SetWidgetFlag08(g_setupScreen->widget310, 0);

    g_setupScreen->widget30C->alpha = 90;
    SoundElement_PlayFlatSound(3708);

    return 0;
}

#define SCR4D4 ((struct ScreenScenarioSetupSelectPreviousCatalogueItem *)g_setupScreen)
/**
 * On event 1, moves the selection to the previous entry of the category, updating the label, indicators and preview.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param eventPayload unused event data.
 * @param event event value, only 1 acts.
 * @return always zero.
 * @behavior Moves the arena selection back one entry in its category and refreshes the label, arrows and preview.
 */
s32 ScenarioSetup_SelectPreviousCatalogueItem(void *element, void *eventId, void *eventPayload, s32 event) {
    s32 changed;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    changed = 0;
    if (SCR4D4->category != 0) {
        if (SCR4D4->selection > 0) {
            changed = 1;
            SCR4D4->selection = SCR4D4->selection - 1;
        }
    } else if (SCR4D4->selection >= 11) {
        s32 next = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(0));
        if (SCR4D4->selection + 1 < next) {
            changed = 1;
            SCR4D4->selection = SCR4D4->selection + 1;
        }
    } else if (SCR4D4->selection > 0) {
        SCR4D4->selection = SCR4D4->selection - 1;
        changed = 1;
    }
    if (changed != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    ScenarioSetup_ResetSelectionIndicators();
    SCR4D4->word45C = 0;
    SCR4D4->word464 = 0;
    SCR4D4->item->alpha = 65;
    ScenarioSetup_RefreshSelectedArenaLabel();
    if (SCR4D4->selection != 0) {
        return 0;
    }
    Widget_SetWidgetFlag08(SCR4D4->left, 1);
    Widget_SetWidgetFlag08(SCR4D4->marker, 1);
    SCR4D4->marker->x = SCR4D4->category * 34 + 124;
    Widget_SetWidgetFlag08(SCR4D4->right, 0);
    Model_SetPreviewModel(SCR4D4->view, SCR4D4->category + 3750);
    return 0;
}

#undef SCR4D4

/**
 * On event 1, moves the selection to the next entry of the category, reversing the order on the second page, and updates the label and indicators.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param eventPayload unused event data.
 * @param event event value, only 1 acts.
 * @return always zero.
 * @behavior Moves the arena selection forward one entry in its category and refreshes the label and arrows.
 */
s32 ScenarioSetup_SelectNextSetupItem(void *element, void *eventId, void *eventPayload, s32 event) {
    SetupScreen *screen;
    s32 changed;
    s32 count;
    s32 next;
    s32 limit;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    changed = 0;
    count = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(g_setupScreen->category));
    screen = g_setupScreen;
    if (screen->category != 0) {
        next = screen->selection + 1;
        if (next < count) {
            changed = 1;
            screen->selection = next;
        }
    } else {
        if (screen->selection >= 11) {
            next = screen->selection - 1;
            limit = 10;
        } else {
            limit = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(0));
            screen = g_setupScreen;
            next = screen->selection + 1;
            if (next == limit) {
                goto moved;
            }
            limit = 11;
        }
        if (next != limit) {
            changed = 1;
            screen->selection = next;
        }
    }
moved:
    if (changed != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    ScenarioSetup_ResetSelectionIndicators();
    g_setupScreen->pulsePhase = 0;
    g_setupScreen->reservedWord1 = 0;
    g_setupScreen->item->alpha = 65;
    ScenarioSetup_RefreshSelectedArenaLabel();
    Widget_SetWidgetFlag08(g_setupScreen->widget30B, 0);
    Widget_SetWidgetFlag08(g_setupScreen->widget30D, 1);
    Widget_SetWidgetFlag08(g_setupScreen->widget35D, 0);
    return 0;
}

#define SCR78C ((struct ScreenScenarioSetupSelectPreviousCatalogueCategory *)g_setupScreen)
/**
 * On event 1, moves to the previous category, keeping the selection within its entries, and updates the label, indicators and preview.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param eventPayload unused event data.
 * @param event event value, only 1 acts.
 * @return always zero.
 * @behavior Switches to the previous arena category, keeping the selection inside its entries, and refreshes the label, arrows and preview.
 */
s32 ScenarioSetup_SelectPreviousCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event) {
    s32 changed;
    s32 count;
    s32 mirror;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    changed = 0;
    if (SCR78C->category != 0) {
        changed = 1;
        SCR78C->category = SCR78C->category - 1;
    } else if ((u32)(SCR78C->selection - 5) < 6) {
        mirror = 21 - SCR78C->selection;
        if (mirror < ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(0))) {
            changed = 1;
            SCR78C->selection = mirror;
        }
    }
    if (changed != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    ScenarioSetup_ResetSelectionIndicators();
    SCR78C->word45C = 0;
    SCR78C->word464 = 0;
    SCR78C->item->alpha = 65;
    count = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(SCR78C->category));
    if (SCR78C->selection >= count) {
        SCR78C->selection = count - 1;
    }
    ScenarioSetup_RefreshSelectedArenaLabel();
    if (SCR78C->selection == 0) {
        Model_SetPreviewModel(SCR78C->view, SCR78C->category + 3750);
        Widget_SetWidgetFlag08(SCR78C->marker, 1);
        SCR78C->marker->x = SCR78C->category * 34 + 124;
    }
    return 0;
}

#undef SCR78C

#define SCR904 ((struct ScreenScenarioSetupSelectPreviousCatalogueCategory *)g_setupScreen)
/**
 * On event 1, moves to the next category, keeping the selection within its entries, and updates the label, indicators and preview.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param eventPayload unused event data.
 * @param event event value, only 1 acts.
 * @return always zero.
 * @behavior Switches to the next arena category, keeping the selection inside its entries, and refreshes the label, arrows and preview.
 */
s32 ScenarioSetup_SelectNextCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event) {
    s32 changed;
    s32 count;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    changed = 0;
    if (SCR904->category != 3) {
        changed = SCR904->category == 0;
        if (changed) {
            changed = 1;
            if (SCR904->selection >= 11) {
                SCR904->selection = 21 - SCR904->selection;
            } else {
                SCR904->category = changed;
            }
        } else {
            changed = 1;
            SCR904->category = SCR904->category + changed;
        }
    }
    if (changed != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    ScenarioSetup_ResetSelectionIndicators();
    SCR904->word45C = 0;
    SCR904->word464 = 0;
    SCR904->item->alpha = 65;
    count = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(SCR904->category));
    if (SCR904->selection >= count) {
        SCR904->selection = count - 1;
    }
    ScenarioSetup_RefreshSelectedArenaLabel();
    if (SCR904->selection == 0) {
        Model_SetPreviewModel(SCR904->view, SCR904->category + 3750);
        Widget_SetWidgetFlag08(SCR904->marker, 1);
        SCR904->marker->x = SCR904->category * 34 + 124;
    }
    return 0;
}

#undef SCR904

/**
 * Marks the event handled and, in state 3, starts the exit by moving to state 5 with a countdown of 4.
 * @return always zero.
 * @behavior Consumes the event and begins leaving the setup screen when it is in the main state.
 */
s32 ScenarioSetup_EndSetupInput(void) {
    MarkMenuEventHandled();
    if (g_setupScreen->screenState == 3) {
        g_setupScreen->screenState = 5;
        g_setupScreen->stateCountdown = 4;
        return 0;
    }
    return 0;
}

/**
 * Starts the selected scenario while the setup screen is in state 3.
 * @return always zero.
 * @behavior Starts the selected scenario when the screen is in its main state.
 */
s32 ScenarioSetup_RefreshSetupScreen(void) {
    if (g_setupScreen->screenState == 3) {
        ScenarioSetup_StartSelectedScenario();
        return 0;
    }
    return 0;
}

/**
 * Calls the scenario catalogue handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Runs the catalogue handler that accepts the event for this widget and returns its result, or zero when none does.
 */
s32 ScenarioSetup_DispatchCatalogueEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    ScenarioCatalogueEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_scenarioCatalogueEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_scenarioCatalogueEventHandlers;
        index = 0;
        do {
            if (g_scenarioCatalogueEventIds[index].value == eventId) {
                actor = widget;
                actor_kind = actor->resource;
                table_kind = g_scenarioCatalogueEventActorKinds[index].value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

/**
 * Builds the results screen for a finished match: sorts the players, awards
 * achievements and fills the result rows.
 *
 * @note Retail bug: the wrong end reason from Frontend_GetMatchEndReason makes
 *       a won Frag Tag trial report failure and withholds its medal.
 * @param root Window the results widgets belong to.
 * @return Result of the final screen setup step.
 * @behavior Opens the results screen of a finished match, ranking the players and granting achievements before it shows.
 */
s32 ScenarioSetup_OpenResultsScreen(void *root) {
    char buffer[64];
    MenuWidget *item;
    MatchScoreScreenView *screen;
    Shared_Game *game;
    Shared_Game *slot;
    Shared_PlayerSettingsRecord *config;
    s32 i, offset;

    g_matchResultBadgeScreen = (void *)Cache_AllocateMemory(816);
    g_matchResultBadgeScreen->window = root;
    Widget_SetWidgetFlag08(root, 0);
    Frontend_InitMenuImage(g_matchResultBadgeScreen->transition, 103, 0, 0, 0);
    Frontend_StartMenuImageTransition(g_matchResultBadgeScreen->transition);
    g_matchResultBadgeScreen->active = 1;
    Node_FindWidgetByResourceId(root, 564 + RESULTS_MENU_SHIFT)->alpha = 110;
    Node_FindWidgetByResourceId(root, 569 + RESULTS_MENU_SHIFT)->alpha = 20;
    Node_FindWidgetByResourceId(root, 566 + RESULTS_MENU_SHIFT)->alpha = 20;
    Frontend_AccumulatePlayerStatistics();
    screen = g_matchResultBadgeScreen;
    for (i = 0; i < 8; i++) {
        screen->icons[i][0] = -1;
        screen->icons[i][1] = -1;
    }
    g_matchResultBadgeScreen->selection = -1;
    ScenarioSetup_SortResultsPlayers();
    game = &g_gameSettings;
    switch (game->controllerMode) {
    case 0:
        Match_UpdateMatchCounters(g_matchResultBadgeScreen->data, g_selectedLevelId);
        Frontend_AwardResultAchievements();
        g_matchResultBadgeScreen->mode = 0;
        break;
    case 2:
        if (game->humanWon == 1) {
            g_matchResultBadgeScreen->mode = 0;
            Frontend_AwardResultMilestones();
            config = game->playerSettings;
            for (i = 0; i < 4; i++) {
                if (config[i].enabled == 1 && config[i].locked == 0) Achieve_MarkLevelPlayed(i);
            }
        } else g_matchResultBadgeScreen->mode = 1;
        break;
    }
    slot = &g_gameSettings;
    switch (slot->controllerMode) {
    case 0:
        ScenarioSetup_FillResultRows();
        break;
    case 2:
        screen = g_matchResultBadgeScreen;
        if (screen->mode == 1) {
            screen->first = 0;
            screen->count = 0;
            ScenarioSetup_HideResultCatalogueWidgets();
            item = Node_FindWidgetByResourceId(root, 614 + RESULTS_MENU_SHIFT);
            Widget_SetWidgetFlag08(item, 1);
            item->alpha = 115;
            item->text = resultsUnavailable(slot);
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(root, RESULTS_RIGHT_ITEM), 0);
        } else if (screen->selection != -1) {
            screen->first = 0;
            screen->count = 0;
            ScenarioSetup_HideResultCatalogueWidgets();
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(root, RESULTS_RIGHT_ITEM), 0);
            ScenarioSetup_InitResultModelPreview();
        } else {
            ScenarioSetup_FillResultRows();
        }
        break;
    }
    SmpButton_WrapButtonWidget(567 + RESULTS_MENU_SHIFT);
    SmpButton_WrapButtonWidget(568 + RESULTS_MENU_SHIFT);
    SmpButton_WrapButtonWidget(572 + RESULTS_MENU_SHIFT);
    Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, 568 + RESULTS_MENU_SHIFT), 1);
    i = 0;
    offset = 0;
    do {
        i++;
        if (g_profileSlotIndices[0][offset] >= 0 && g_profileSlotEnabledFlags[offset] == 0) {
            Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, 568 + RESULTS_MENU_SHIFT), 0);
            break;
        }
        offset += 400;
    } while (i < 4);
    if (Widget_ListHasFlag100(Node_FindWidgetByResourceId(root, 568 + RESULTS_MENU_SHIFT)) == 0 && ScenarioSetup_IsCupSelected() == 1 && ScenarioSetup_ReturnResultsGateTrue() == 0) {
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(root, 568 + RESULTS_MENU_SHIFT), 1);
    }
    item = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, RESULTS_HEADING1);
    if (g_currentResultMode.kind == 0) item->text = resultsFirstHeading();
    else item->text = resultsSecondHeading();
    item = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, RESULTS_HEADING2);
    switch (g_currentResultMode.kind) {
    case 3: item->text = resultsFirstHeading(); break;
    case 0: item->text = resultsFourthHeading(); break;
    case 1:
    default: item->text = resultsThirdHeading(); break;
    }
    item = Node_FindWidgetByResourceId(root, 565 + RESULTS_MENU_SHIFT);
    Scene_CopyLevelName(&g_world, g_selectedLevelId, buffer, 63);
    XPlus_CopyString(g_matchResultBadgeScreen->name, XPlus_UppercaseString(buffer));
    item->text = g_matchResultBadgeScreen->name;
    g_matchResultBadgeScreen->buttonAddress = (s32)Node_FindWidgetByResourceId(root, 573 + RESULTS_MENU_SHIFT);
    g_matchResultBadgeScreen->dirty = 1;
    g_frontendScreenStatus.status[7] = 1;
    g_matchResultBadgeScreen->phase = 0;
    Tsmos_DeactivateControllerState();
    return 0;
}

/**
 * Fills the four visible player rows of the match results screen with portrait, name, rank, kills, score and badges.
 * @behavior Shows the four visible players of the results screen with their portrait, name, rank, kills, score and badges.
 */
void ScenarioSetup_FillResultRows(void) {
    s32 row, player, attempts, percent;
    SlotSelectionPlayerConfig *record;
    MenuWidget *widget, *pending;
    char *name;

    ScenarioSetup_HideResultCatalogueWidgets();
    for (row = 0; row < 4; row++) {
        if (row >= g_matchResultBadgeScreen->count) return;
        player = g_matchResultBadgeScreen->players[g_matchResultBadgeScreen->first + row];
        record = &g_playerSettings[player];

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[0]);
        Widget_SetWidgetFlag08(widget, 1);
        widget->alpha = 150;
        pending = widget;
        pending->value = g_characterPortraitRecords[Key_FindKeyIndex(record->kind)].portrait;

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[2]);
        Widget_SetWidgetFlag08(widget, 1);
        widget->alpha = 25;

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[4]);
        widget->alpha = 175;
        Widget_SetWidgetFlag08(widget, 1);
        if (record->out == 0) {
            widget->text = g_localPlayerProfiles[player].name;
        } else {
            name = record->name;
            XPlus_CopyString(name, XPlus_UppercaseString(name));
            widget->text = name;
        }

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[6]);
        widget->alpha = 115;
        Widget_SetWidgetFlag08(widget, 1);
        if (record->out == 0) widget->text = Match_UpdateRankText(player);
        else widget->text = resultsRankText(record->rank);

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[8]);
        widget->alpha = 175;
        Widget_SetWidgetFlag08(widget, 1);
        XStdio_FormatBuffer(g_matchResultBadgeScreen->killText[row], resultsNumberFormat(), record->kills);
        widget->text = g_matchResultBadgeScreen->killText[row];

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[10]);
        widget->alpha = 175;
        Widget_SetWidgetFlag08(widget, 1);
        XStdio_FormatBuffer(g_matchResultBadgeScreen->scoreText[row], resultsNumberFormat(), record->score + record->total);
        *&widget->text = g_matchResultBadgeScreen->scoreText[row];

        if (g_currentResultMode.kind == 0) {
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[12]), 0);
            Frontend_ShowResultRankBadge(player, row, RESULTS_RANK_GROUP);
        } else {
            widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[12]);
            widget->alpha = 175;
            Widget_SetWidgetFlag08(widget, 1);
            attempts = g_playerCountedShots[player];
            percent = 0;
            if (attempts > 0) percent = g_playerHitCounts[player] * 100 / attempts;
            XStdio_FormatBuffer(g_matchResultBadgeScreen->ratioText[row], resultsPercentFormat(), percent);
            widget->text = g_matchResultBadgeScreen->ratioText[row];
        }

        if (g_currentResultMode.kind == 3) {
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[14]), 0);
            Frontend_ShowResultRankBadge(player, row, RESULTS_SECONDARY_GROUP);
        } else {
            widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[14]);
            widget->alpha = 175;
            Widget_SetWidgetFlag08(widget, 1);
            pending = widget;
            switch (g_currentResultMode.kind) {
            case 0:
                XStdio_FormatBuffer(g_matchResultBadgeScreen->valueText[row], resultsNumberFormat(), record->other);
                break;
            case 1:
                XStdio_FormatBuffer(g_matchResultBadgeScreen->valueText[row], resultsNumberFormat(), record->selected);
                break;
            default:
                XStdio_FormatBuffer(g_matchResultBadgeScreen->valueText[row], resultsNumberFormat(), 0);
                break;
            }
            pending->text = g_matchResultBadgeScreen->valueText[row];
        }

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[16]);
        Widget_SetWidgetFlag08(widget, 0);
        widget->alpha = 150;
        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[18]);
        Widget_SetWidgetFlag08(widget, 0);
        widget->alpha = 150;
        if (record->out == 0) {
            if (g_matchResultBadgeScreen->icons[player][0] != -1) {
                widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[16]);
                Widget_SetWidgetFlag08(widget, 1);
                widget->value = g_resultAchievementBadgeImages[g_matchResultBadgeScreen->icons[player][0]];
            }
            if (g_matchResultBadgeScreen->icons[player][1] != -1) {
                widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[18]);
                Widget_SetWidgetFlag08(widget, 1);
                widget->value = g_resultAchievementBadgeImages[g_matchResultBadgeScreen->icons[player][1]];
            }
        }
        pending = 0;
    }
}

/**
 * Gives the game settings record.
 * @return the game settings.
 */
static inline Shared_Game *resultsGame(void) { return &g_gameSettings; }

/**
 * Gives the current result mode record.
 * @return the level goal.
 */
static inline LevelGoal *levelGoal(void) { return &g_currentResultMode; }

/**
 * Gives the game status counters.
 * @return the counters block.
 */
static inline CGameStatus *gameStatus(void) { return &resultsGame()->counters; }

/**
 * Gives a team's total for the current goal: its count in goal kind 0, otherwise its score.
 * @param group team index.
 * @return the team total.
 */
static inline s32 resultsTeamTotal(s32 group) {
    if (levelGoal()->kind == 0) return gameStatus()->counts[group];
    return gameStatus()->scores[group];
}

/**
 * Gives the player settings array of the game settings.
 * @return the first player settings record.
 */
static inline Shared_PlayerSettingsRecord *playerSettings(void) { return resultsGame()->playerSettings; }

/* Swap two sort entries through the caller's temp. */
#define RESULTS_SWAP(x, y) do { temp = x; x = y; y = temp; } while (0)
/* Swap the joined players at slots n and n + 1. */
#define RESULTS_SWAP_PLAYERS(n) do { RESULTS_SWAP(g_matchResultBadgeScreen->players[n], g_matchResultBadgeScreen->players[(n) + 1]); } while (0)
/**
 * Orders the joined players for the results screen: in team games teams by total and players by their team, otherwise players by the mode's score, with ties falling back to kills.
 * @behavior Ranks the players for the results screen by team total or score, breaking ties by kills.
 */
void ScenarioSetup_SortResultsPlayers(void) {
    s32 groups[5];
    s32 i, j, k, mode, temp, leftTotal, rightTotal, group, a, b, leftKills, rightKills, leftScore, rightScore, nextTotal;

    g_matchResultBadgeScreen->first = 0;
    g_matchResultBadgeScreen->count = 0;
    /* leftKills doubles as the empty-slot marker while the slots are cleared. */
    for (i = 0, leftKills = -1; i < 8; i++) {
        g_matchResultBadgeScreen->players[i] = leftKills;
        if (playerSettings()[i].enabled == 1) {
            g_matchResultBadgeScreen->players[g_matchResultBadgeScreen->count] = i;
            g_matchResultBadgeScreen->count++;
        }
    }
    mode = Frontend_GetMatchEndReason();
    if (mode == 0) {
        switch (g_currentResultMode.kind) {
        case 2: mode = 1; break;
        case 1: mode = 2; break;
        case 0: mode = 3; break;
        default: mode = 1; break;
        }
    }
    if (g_currentResultMode.kind == 3 || g_currentResultMode.kind == 0) {
        for (i = 4; i >= 0; i--) groups[i] = i;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 4; j++) {
                a = groups[j];
                leftTotal = resultsTeamTotal(a);
                b = groups[j + 1];
                rightTotal = resultsTeamTotal(b);
                if (leftTotal < rightTotal) {
                    RESULTS_SWAP(groups[j], groups[j + 1]);
                }
            }
        }
        for (j = 0; j < g_matchResultBadgeScreen->count; j++) {
            for (k = 0; k < g_matchResultBadgeScreen->count - 1; k++) {
                a = g_matchResultBadgeScreen->players[k];
                leftTotal = resultsGame()->playerSettings[a].rank;
                if (leftTotal >= 5) leftTotal = -1;
                else leftTotal = resultsTeamTotal(leftTotal);
                b = g_matchResultBadgeScreen->players[k + 1];
                rightTotal = resultsGame()->playerSettings[b].rank;
                if (rightTotal >= 5) nextTotal = -1;
                else nextTotal = resultsTeamTotal(rightTotal);
                if (leftTotal < nextTotal) {
                    RESULTS_SWAP_PLAYERS(k);
                }
            }
        }
        for (i = 0; i < 5; i++) {
            group = groups[i];
            for (j = 0; j < g_matchResultBadgeScreen->count; j++) {
                for (k = 0; k < g_matchResultBadgeScreen->count - 1; k++) {
                    a = g_matchResultBadgeScreen->players[k];
                    b = g_matchResultBadgeScreen->players[k + 1];
                    leftKills = resultsGame()->playerSettings[a].score;
                    rightKills = resultsGame()->playerSettings[b].score;
                    if (resultsGame()->playerSettings[a].rank == group && resultsGame()->playerSettings[b].rank == group) {
                        switch (mode) {
                        case 1: leftScore = leftKills; rightScore = rightKills; break;
                        case 3: leftScore = resultsGame()->playerSettings[a].resultAlternate; rightScore = resultsGame()->playerSettings[b].resultAlternate; break;
                        default: leftScore = leftKills; rightScore = rightKills; break;
                        }
                        if (leftScore < rightScore || (leftScore == rightScore && leftKills < rightKills)) {
                            RESULTS_SWAP_PLAYERS(k);
                        }
                    }
                }
            }
        }
    } else {
        for (i = 0; i < g_matchResultBadgeScreen->count; i++) {
            for (j = 0; j < g_matchResultBadgeScreen->count - 1; j++) {
                a = g_matchResultBadgeScreen->players[j];
                b = g_matchResultBadgeScreen->players[j + 1];
                leftKills = resultsGame()->playerSettings[a].score;
                rightKills = resultsGame()->playerSettings[b].score;
                switch (mode) {
                case 3: leftScore = resultsGame()->playerSettings[a].resultAlternate; rightScore = resultsGame()->playerSettings[b].resultAlternate; break;
                case 2: leftScore = resultsGame()->playerSettings[a].resultScore; rightScore = resultsGame()->playerSettings[b].resultScore; break;
                case 1:
                default: leftScore = leftKills; rightScore = rightKills; break;
                }
                if (leftScore < rightScore || (leftScore == rightScore && leftKills < rightKills)) {
                    RESULTS_SWAP_PLAYERS(j);
                }
            }
        }
    }
}

/**
 * Hides the ten widgets of each of the four result rows, then hides the two rank badge groups.
 * @behavior Clears the results screen rows and badges so a fresh set of results can be shown.
 */
void ScenarioSetup_HideResultCatalogueWidgets(void)
{
    s32 bank;
    s32 offset;
    void *resource;

    bank = 0;
    offset = 0;
    do {
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[0]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[2]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[4]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[6]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[8]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[10]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[12]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[14]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[16]);
        Widget_SetWidgetFlag08(resource, 0);
        resource = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[bank].ids[18]);
        Widget_SetWidgetFlag08(resource, 0);
        offset += 40;
        bank++;
    } while (bank < 4);

#if defined(VERSION_DE)
    Frontend_HideResultBadgeGroup(612);
    Frontend_HideResultBadgeGroup(617);
#elif defined(VERSION_EU_X)
    Frontend_HideResultBadgeGroup(621);
    Frontend_HideResultBadgeGroup(626);
#else
    Frontend_HideResultBadgeGroup(617);
    Frontend_HideResultBadgeGroup(622);
#endif
}

/**
 * Shows the result model item and sets up its model preview transform, rotation and speed when a model is selected.
 * @behavior Shows the model preview for a selected result with its starting turn and spin speed.
 */
void ScenarioSetup_InitResultModelPreview(void) {
    struct MenuWidget *item;
    CVector3 scale;
    CVector3 offset;
    CVector3 angle;
    CVector3 position;
    f32 scaleValue;
    f32 positionY;
    f32 offsetY;
    f32 badgeOffsetZ;
    if (PREVIEW_SCREEN->model != -1) {
#if defined(VERSION_DE)
        item = Node_FindWidgetByResourceId(PREVIEW_SCREEN->window, 611);
#elif defined(VERSION_EU_X)
        item = Node_FindWidgetByResourceId(PREVIEW_SCREEN->window, 620);
#else
        item = Node_FindWidgetByResourceId(PREVIEW_SCREEN->window, 616);
#endif
        Widget_SetWidgetFlag08(item, 1);
        item->alpha = 175;
        scaleValue = g_scenarioPreviewScale;
        positionY = g_scenarioPreviewPositionY;
        offsetY = g_scenarioPreviewOffsetY;
        badgeOffsetZ = g_resultBadgeDrawParameters[0];
        item->image = previewModelImage();
        scale.x = scaleValue;
        scale.y = scaleValue;
        scale.z = scaleValue;
        angle.x = 0;
        angle.y = 0;
        angle.z = 0;
        position.x = 0;
        position.y = positionY;
        position.z = 0;
        offset.x = 0;
        offset.y = offsetY;
        offset.z = badgeOffsetZ;
        ((void (*)(void *, s32, CVector3, CVector3))Frontend_InitModelPreviewTransform)(PREVIEW_SCREEN->view, 0, scale, offset);
        ((void (*)(void *, CVector3))Frontend_SetPreviewRotation)(PREVIEW_SCREEN->view, angle);
        ((void (*)(void *, CVector3))Frontend_SetPreviewRotationSpeed)(PREVIEW_SCREEN->view, position);
        Model_SetPreviewModel(PREVIEW_SCREEN->view, PREVIEW_SCREEN->model);
    }
}

#if defined(VERSION_US_REV1)
extern char *g_resultsSingleLapsPluralFormat;
unsigned int g_scenarioSetupLabelRecord[3] = {
    0x00000000, 0xFFFFFFEC, (unsigned int)&g_resultsSingleLapsPluralFormat,
};
#endif

#if defined(VERSION_EU_X)
unsigned int k_ScenarioSetupRowAndOffsetData[3] = {
    0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8,
};
#endif

#if defined(VERSION_US)
char s_ScenariosetupscreenRAXINTText[12] =
    "\000\000\000\000\023RAX_INT";
#endif

#if defined(VERSION_EU)
unsigned int g_scenarioSetupLabelIdPairs[3] = {
    0x00BA00C9, 0x00BB00C2, 0x00BC00BF,
};
#endif

#if defined(VERSION_DE)
unsigned int k_ScenariosetupscreenData[3] = {
    0x25642525, 0x00000000, 0x3E99999A,
};
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

#endif

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)

#endif

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)

#endif



#if defined(VERSION_DE)
const unsigned short g_FrontendCreatematchoptionsHalfwords[] = {
    0x0042, 0x994C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
#if defined(VERSION_DE)
    0x0329,
#endif
};
#endif

#if !(defined(VERSION_DE))
#ifdef VERSION_EU
const u16 k_OvldatZero[4] = {
    0, 0, 0, 813,
};
#endif
#ifdef VERSION_EU_X
const u16 k_OvldatZero[4] = {
    0, 0, 0, 817,
};
#endif
#ifdef VERSION_US
const u16 k_OvldatZero[4] = {
    0, 0, 0, 813,
};
#endif
#ifdef VERSION_US_REV1
const s32 k_OvldatZero[1] = {
    0,
};
#endif
#endif

/* Retained data for this translation unit. */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
const unsigned char s_ScenarioSetup_FillResultRowsNumberFormat[3] = {
    0x25, 0x64, 0x00,
};
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char s_ScenarioSetup_FillResultRowsTextDe[5] =
    "%d%%";
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
const unsigned char g_resultRowIntFormat[3] = {
    0x25, 0x64, 0x00,
};
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
const char g_resultRowPercentFormat[5] =
    "%d%%";
#endif

const float k_scenariosetupInitresultmodelpreviewDataFloatConstantWords[4] = {
    0.3f, 3.0f, -3e+01f, -1e+02f,
};
