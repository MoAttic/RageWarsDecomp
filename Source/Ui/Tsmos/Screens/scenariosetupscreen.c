#include "Engine/Audio/T2SoundElement.h"
#include "Ui/Tsmos/Screens/scenariosetupscreen.h"
#include "Common/menulistscreen.h"
#include "Render/rangenode.h"
#include "Common/self.h"
#include "Common/level_goal.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/results_setup_text.h"
#include "types.h"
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
#include "Achieve/match.h"
#include "Frontend/model.h"
#include "Frontend/node.h"
#include "Frontend/random.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"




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
static inline PlayerSettings *playerSettings(void);

#if !defined(VERSION_DE)
void Tsmos_ActivateControllerState(void);

void SmpFlicker_StartFlicker(struct FlickerUpdateState *object, s32 count);

void SmXlate_SwitchScreen(s32);

/**
 * Converts a US resource id of the setup screen to the id of the built version.
 * @behavior Pure function.
 * @param id resource id in the US layout.
 * @return id + 4 on EU-X, otherwise id.
 */
static inline s32 setupRes(s32 id) {
#if defined(VERSION_EU_X)
    return id + 4;
#else
    return id;
#endif
}

/**
 * Advances the setup screen's state machine by one update.
 * @behavior First applies a ready sub screen reply: a screen number switches to it, -1 restores the widgets and
 *     fades the catalogue back in. Then by state: 1 slides the panels in, 4 waits for the title flicker, 9 fades
 *     the catalogue in, 3 (main) turns controller handling on once and pulses the selected item while no reply is
 *     pending, 5 and 2 slide the panels out and switch to screen 8, and 8 fades the catalogue out and posts screen
 *     11 as the reply. State changes play sounds.
 * @param root root widget of the screen.
 * @param unusedEventId not read.
 * @param phaseStep ticks since the previous update, added to the pulse phase in state 3.
 * @return always 0.
 */
s32 ScenarioSetup_UpdateSetupTransition(void *root, s32 unusedEventId, s32 phaseStep) {
    SetupScreen *screen;
    f32 pulseAlpha;
    s32 updatedPulsePhase;
    s32 catalogueAlpha;
    s32 transitionStateOrAlpha;
    s32 exitCountdown;
    s32 entryCountdown;
    s32 previousCountdown;
    s32 enabled;
    s32 clampedCountdown;
    MenuWidget *closeLeft;
    MenuWidget *closeRight;
    MenuWidget *openLeft;
    MenuWidget *openRight;
    void *flagWidget;
    MenuWidget *pulseWidget;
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
            Widget_SetWidgetFlag08(g_setupScreen->leftArrow, 1);
            flagWidget = g_setupScreen->marker;
        } else {
            flagWidget = g_setupScreen->rightArrow;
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
        screen = g_setupScreen;
        previousCountdown = screen->stateCountdown;
        clampedCountdown = previousCountdown - 1 < 0 ? 0 : previousCountdown - 1 > previousCountdown ? previousCountdown : previousCountdown - 1;
        screen->stateCountdown = clampedCountdown;

        if ((g_setupScreen->stateCountdown <= 0) && (SmpFlicker_IsFlickerIdle(g_setupScreen->text3E4) != 0)) {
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
        Widget_SetWidgetFlag08(g_setupScreen->marker, 0);
        SoundElement_PlayFlatSound(3704);
        break;
    case 8:
        transitionStateOrAlpha = ((MenuWidget *)Node_FindWidgetByResourceId(root, setupRes(790)))->alpha;
        catalogueAlpha = transitionStateOrAlpha >> 1;
        ScenarioSetup_SetCatalogueAlpha(catalogueAlpha);
        if (catalogueAlpha < 10) {
            g_setupScreen->screenState = 3;
            Random_SetMenuChoiceResult(11);
            return 0;
        }
        break;
    case 9:
        catalogueAlpha = ((MenuWidget *)Node_FindWidgetByResourceId(root, setupRes(790)))->alpha;
        catalogueAlpha = (catalogueAlpha + 1) * 2;
        if (catalogueAlpha >= 66) {
            catalogueAlpha = 65;
            g_setupScreen->screenState = 3;
        }
        ScenarioSetup_SetCatalogueAlpha(catalogueAlpha);
        enabled = 1;
        if (g_setupScreen->selection == 0) {
            visibilityWidget = g_setupScreen->marker;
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
                    pulseWidget = g_setupScreen->marker;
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
 * Advances the German build's setup screen state machine by one update.
 * @behavior First applies a ready sub screen reply: a screen number switches to it, -1 restores the widgets and
 *     fades the catalogue back in. Then by state: 1 slides the panels in, 4 waits for the title flicker, 9 fades
 *     the catalogue in, 3 (main) turns controller handling on once and pulses the selected item while no reply is
 *     pending, 5 and 2 slide the panels out and switch to screen 8, and 8 fades the catalogue out and posts screen
 *     11 as the reply. State changes play sounds.
 * @param root root widget of the screen.
 * @param eventKind not read.
 * @param delta ticks since the previous update, added to the pulse phase in state 3.
 * @return always 0.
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
            Widget_SetWidgetFlag08(g_setupScreen->leftArrow, 1);
            item = g_setupScreen->marker;
        } else item = g_setupScreen->rightArrow;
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
        Widget_SetWidgetFlag08(g_setupScreen->marker, 0);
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
        if (g_setupScreen->selection == 0) Widget_SetWidgetFlag08(g_setupScreen->marker, 1);
        break;
    }
    if (g_setupScreen->screenState == 3) {
        g_setupScreen->pulsePhase += delta;
        if (g_selectionMessageReply.value == -1) {
            if (g_setupScreen->selection == 0) {
                alpha = Math_Cosf((f32)g_setupScreen->pulsePhase * 0.0033333334f) * 100.0f + 150.0f;
                item = g_setupScreen->marker;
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

/**
 * Maps a screen catalogue category to its cup index.
 * @behavior Pure function.
 * @param mode catalogue category 0 to 3.
 * @return 2, 3, 1 or 0 for categories 0 to 3; 0 for any other value.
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
 * Sets the alpha of every catalogue entry widget of all four categories.
 * @behavior For each entry, sets the alpha of its widget and of its second widget when it has one, and shows them
 *     from alpha 12 while hiding them below it.
 * @param alpha alpha 0 to 255.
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
 * Points the setup screen at the selected entry's widget and updates the arena name label.
 * @behavior Stores the entry widget in item. Entry 0 shows the cup title, others the level name in upper case.
 *     Then releases the cinema sequence context. An unknown category does nothing.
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
 * Commits the selected entry as the next stage and posts screen 21 as the reply.
 * @behavior Hides the catalogue and setup widgets, stores cup index and arena as the selected stage, and clears
 *     the played stage bits. Entry 0 selects the cup, resets its stage count and draws a random first stage; any
 *     other entry clears the cup selection and stores the entry number as the stage count.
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
    Widget_SetWidgetFlag08(g_setupScreen->leftArrow, 0);
    Widget_SetWidgetFlag08(g_setupScreen->marker, 0);
    Widget_SetWidgetFlag08(g_setupScreen->rightArrow, 0);
    Widget_SetWidgetFlag08(g_setupScreen->label, 0);
    Widget_SetWidgetFlag08(g_setupScreen->widget310, 0);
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
 * Returns the number of catalogue entries of a cup, counting its cup entry.
 * @behavior Pure function.
 * @param cup cup index 0 to 3.
 * @return 5, 7, 17 or 11 for cups 0 to 3; 0 for any other value.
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
 * Looks up the arena value of one stage of a cup.
 * @behavior Finds the cup's stage widget id among the 40 catalogue entries.
 * @param cup cup index 0 to 3.
 * @param stage entry number within the cup, with 0 treated as 1; MUST be below the cup's entry count.
 * @return the matching entry's arena value; 0 for an unknown cup or an id not in the catalogue.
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
 * Draws an unplayed stage of the selected cup and stores it as the next stage.
 * @behavior Picks random stage numbers until one is unplayed, marks it, increments the cup's stage count and
 *     records the selected stage.
 * @return 1 when a stage was selected; 0 when the cup is complete or none is selected.
 * @note After 15001 draws it gives up and uses the last number drawn, even if already played.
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

/**
 * Tells whether a cup is being played.
 * @behavior Reads g_scenarioCupProgress.
 * @return 1 when the cup index is not -1, otherwise 0.
 */
s32 ScenarioSetup_IsCupSelected(void) {
    return g_scenarioCupProgress.index != -1;
}

/**
 * Tells whether the selected cup has no stage left to play.
 * @behavior Compares the stage count with the cup's entry count less one.
 * @return 1 when all stages were played or the cup index is negative, otherwise 0.
 */
s32 ScenarioSetup_IsCupComplete(void) {
    s32 complete = 1;
    if (g_scenarioCupProgress.index >= 0) {
        complete = cup_stages(g_scenarioCupProgress.index);
        complete = (g_scenarioCupProgress.stages + 1) == complete;
    }
    return complete;
}

/**
 * Constant gate read by the results screen.
 * @behavior No side effects.
 * @return always 1.
 */
s32 ScenarioSetup_ReturnResultsGateTrue(void) {
    return 1;
}

/**
 * Stores the selected cup index.
 * @behavior Writes g_scenarioCupProgress.index.
 * @param value cup index 0 to 3, or -1 for no cup.
 */
void ScenarioSetup_SetCupCategory(s32 value) {
    g_scenarioCupProgress.index = value;
}

/**
 * Stores the cup's stage count.
 * @behavior Writes g_scenarioCupProgress.stages.
 * @param value stage count.
 */
void ScenarioSetup_SetCupStageCount(s32 value) {
    g_scenarioCupProgress.stages = value;
}

/**
 * Updates the arena name label for the current selection.
 * @behavior Entry 0 shows the cup title, others the level name in upper case; the text is stored in the setup
 *     screen and the label points at it.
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
 * Hides the whole arena catalogue.
 * @behavior Hides every catalogue widget and sets their alpha to 0.
 */
void ScenarioSetup_HideSetupCatalogue(void) {
    ScenarioSetup_HideArenaCatalogueWidgets();
    ScenarioSetup_SetCatalogueAlpha(0);
}

/**
 * Hides the widgets of all 40 catalogue entries.
 * @behavior Clears the visible flag of each entry's widget and of its second widget when it has one.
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
 * Returns the number of entries of a cup's catalogue list, counting the cup entry.
 * @behavior Pure function.
 * @param index cup index 0 to 3.
 * @return 5, 7, 17 or 11 for 0 to 3; 0 for any other value.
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
 * Looks up the arena value of a selected catalogue entry.
 * @behavior Finds the entry's widget id among the 40 catalogue entries.
 * @param gameMode cup index 0 to 3.
 * @param arenaSelection entry number, with 0 (the cup entry) treated as 1.
 * @return the arena value; 0 for an unknown cup or an id not in the catalogue.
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
 * Maps a screen catalogue category to its cup index.
 * @behavior Pure function.
 * @param category catalogue category 0 to 3.
 * @return 2, 3, 1 or 0 for categories 0 to 3; 0 for any other value.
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
 * Event handler that does nothing.
 * @behavior No side effects.
 * @return always 0.
 */
s32 ScenarioSetup_ReturnSetupEventZero(void) {
    return 0;
}

/**
 * Shows the two selection indicator widgets at full alpha.
 * @behavior Sets both to alpha 255 and visible, and clears the banner blink flag of the setup screen.
 */
void ScenarioSetup_ResetSelectionIndicators(void) {
    g_setupScreen->banner->alpha = 0xFF;
    g_setupScreen->bannerShadow->alpha = 0xFF;
    Widget_SetWidgetFlag08(g_setupScreen->bannerShadow, 1);
    Widget_SetWidgetFlag08(g_setupScreen->banner, 1);
    g_setupScreen->blinking = 0;
}

/**
 * Forgets which cup stages were played.
 * @behavior Writes 40 played bits as 0.
 * @hazard The played array is 4 bytes, so bits 32 to 39 land one byte past it.
 */
void ScenarioSetup_ClearFlagBits(void) {
    s32 i;

    for (i = 0; i < 40; i++) {
        Defs_SetBitValue(g_scenarioCupProgress.played, i, 0);
    }
}

/**
 * Releases the scenario setup screen.
 * @behavior Frees the screen state, turns frontend controller handling on, releases the options scene and clears
 *     g_setupScreen.
 * @return always 0.
 */
s32 ScenarioSetup_CloseSetupScreen(void) {
    Cache_FreeMemory(g_setupScreen);
    Tsmos_ActivateControllerState();
    Menu_ReleaseOptionsScene();
    g_setupScreen = 0;
    return 0;
}

/**
 * Screen ready handler that does nothing.
 * @behavior No side effects.
 * @return always 0.
 */
s32 ScenarioSetup_ReturnSetupEventZeroAlt(void) {
    return 0;
}

/**
 * Starts the fade out to screen 11 on a first press of C up.
 * @behavior Acts only in state 3 with no reply pending, for a payload from controller source 3 and button 0.
 *     Consumes the event, enters state 8, sets the catalogue to alpha 65, hides the selection widgets, dims one
 *     widget and plays a sound.
 * @param element not read.
 * @param eventId not read.
 * @param eventPayload packed controller source (high 16 bits) and device.
 * @param eventValue button id of the press.
 * @return always 0.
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

    Widget_SetWidgetFlag08(g_setupScreen->leftArrow, 0);
    Widget_SetWidgetFlag08(g_setupScreen->rightArrow, 0);
    Widget_SetWidgetFlag08(g_setupScreen->marker, 0);
    Widget_SetWidgetFlag08(g_setupScreen->label, 0);
    Widget_SetWidgetFlag08(g_setupScreen->widget310, 0);

    g_setupScreen->widget30C->alpha = 90;
    SoundElement_PlayFlatSound(3708);

    return 0;
}

/**
 * Moves the arena selection one entry back within the category.
 * @behavior Always consumes the event. In category 0 entries 11 and above step upward, mirroring the second row.
 *     On a change plays a sound, resets the indicators and pulse, and updates the label; on reaching entry 0 also
 *     shows the cup marker and the category's preview model.
 * @param element not read.
 * @param eventId not read.
 * @param eventPayload not read.
 * @param event 1 on a new press of the direction; other values do not move.
 * @return always 0.
 */
s32 ScenarioSetup_SelectPreviousCatalogueItem(void *element, void *eventId, void *eventPayload, s32 event) {
    s32 changed;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    changed = 0;
    if (g_setupScreen->category != 0) {
        if (g_setupScreen->selection > 0) {
            changed = 1;
            g_setupScreen->selection = g_setupScreen->selection - 1;
        }
    } else if (g_setupScreen->selection >= 11) {
        s32 next = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(0));
        if (g_setupScreen->selection + 1 < next) {
            changed = 1;
            g_setupScreen->selection = g_setupScreen->selection + 1;
        }
    } else if (g_setupScreen->selection > 0) {
        g_setupScreen->selection = g_setupScreen->selection - 1;
        changed = 1;
    }
    if (changed != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    ScenarioSetup_ResetSelectionIndicators();
    g_setupScreen->pulsePhase = 0;
    g_setupScreen->frames = 0;
    g_setupScreen->item->alpha = 65;
    ScenarioSetup_RefreshSelectedArenaLabel();
    if (g_setupScreen->selection != 0) {
        return 0;
    }
    Widget_SetWidgetFlag08(g_setupScreen->leftArrow, 1);
    Widget_SetWidgetFlag08(g_setupScreen->marker, 1);
    g_setupScreen->marker->x = g_setupScreen->category * 34 + 124;
    Widget_SetWidgetFlag08(g_setupScreen->rightArrow, 0);
    Model_SetPreviewModel(&g_setupScreen->models[4].initial, g_setupScreen->category + 3750);
    return 0;
}

/**
 * Moves the arena selection one entry forward within the category.
 * @behavior Always consumes the event. In category 0 entries 11 and above step downward to entry 11 at the lowest,
 *     and entry 10 does not advance. On a change plays a sound, resets the indicators and pulse, updates the label
 *     and switches which selection widgets are shown.
 * @param element not read.
 * @param eventId not read.
 * @param eventPayload not read.
 * @param event 1 on a new press of the direction; other values do not move.
 * @return always 0.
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
    g_setupScreen->frames = 0;
    g_setupScreen->item->alpha = 65;
    ScenarioSetup_RefreshSelectedArenaLabel();
    Widget_SetWidgetFlag08(g_setupScreen->leftArrow, 0);
    Widget_SetWidgetFlag08(g_setupScreen->rightArrow, 1);
    Widget_SetWidgetFlag08(g_setupScreen->marker, 0);
    return 0;
}

/**
 * Moves to the previous arena category.
 * @behavior Always consumes the event. In category 0, entries 5 to 10 instead jump to entry 21 - selection when it
 *     exists. On a change plays a sound, resets the indicators and pulse, clamps the selection to the category,
 *     updates the label and, for entry 0, the preview model and cup marker.
 * @param element not read.
 * @param eventId not read.
 * @param eventPayload not read.
 * @param event 1 on a new press of the direction; other values do not move.
 * @return always 0.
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
    if (g_setupScreen->category != 0) {
        changed = 1;
        g_setupScreen->category = g_setupScreen->category - 1;
    } else if ((u32)(g_setupScreen->selection - 5) < 6) {
        mirror = 21 - g_setupScreen->selection;
        if (mirror < ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(0))) {
            changed = 1;
            g_setupScreen->selection = mirror;
        }
    }
    if (changed != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    ScenarioSetup_ResetSelectionIndicators();
    g_setupScreen->pulsePhase = 0;
    g_setupScreen->frames = 0;
    g_setupScreen->item->alpha = 65;
    count = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(g_setupScreen->category));
    if (g_setupScreen->selection >= count) {
        g_setupScreen->selection = count - 1;
    }
    ScenarioSetup_RefreshSelectedArenaLabel();
    if (g_setupScreen->selection == 0) {
        Model_SetPreviewModel(&g_setupScreen->models[4].initial, g_setupScreen->category + 3750);
        Widget_SetWidgetFlag08(g_setupScreen->marker, 1);
        g_setupScreen->marker->x = g_setupScreen->category * 34 + 124;
    }
    return 0;
}

/**
 * Moves to the next arena category.
 * @behavior Always consumes the event. Category 3 does not move; in category 0, entries 11 and above instead jump
 *     to entry 21 - selection. On a change plays a sound, resets the indicators and pulse, clamps the selection to
 *     the category, updates the label and, for entry 0, the preview model and cup marker.
 * @param element not read.
 * @param eventId not read.
 * @param eventPayload not read.
 * @param event 1 on a new press of the direction; other values do not move.
 * @return always 0.
 */
s32 ScenarioSetup_SelectNextCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event) {
    s32 changed;
    s32 count;

    MarkMenuEventHandled();
    if (event != 1) {
        return 0;
    }
    changed = 0;
    if (g_setupScreen->category != 3) {
        changed = g_setupScreen->category == 0;
        if (changed) {
            changed = 1;
            if (g_setupScreen->selection >= 11) {
                g_setupScreen->selection = 21 - g_setupScreen->selection;
            } else {
                g_setupScreen->category = changed;
            }
        } else {
            changed = 1;
            g_setupScreen->category = g_setupScreen->category + changed;
        }
    }
    if (changed != 1) {
        return 0;
    }
    SoundElement_PlayFlatSound(3709);
    ScenarioSetup_ResetSelectionIndicators();
    g_setupScreen->pulsePhase = 0;
    g_setupScreen->frames = 0;
    g_setupScreen->item->alpha = 65;
    count = ScenarioSetup_GetCategoryEntryCount(ScenarioSetup_CategoryToList(g_setupScreen->category));
    if (g_setupScreen->selection >= count) {
        g_setupScreen->selection = count - 1;
    }
    ScenarioSetup_RefreshSelectedArenaLabel();
    if (g_setupScreen->selection == 0) {
        Model_SetPreviewModel(&g_setupScreen->models[4].initial, g_setupScreen->category + 3750);
        Widget_SetWidgetFlag08(g_setupScreen->marker, 1);
        g_setupScreen->marker->x = g_setupScreen->category * 34 + 124;
    }
    return 0;
}

/**
 * Starts leaving the setup screen.
 * @behavior Consumes the event. In state 3 enters state 5 with a countdown of 4.
 * @return always 0.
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
 * Confirms the selected scenario.
 * @behavior In state 3 calls ScenarioSetup_StartSelectedScenario; the event is not marked handled.
 * @return always 0.
 */
s32 ScenarioSetup_RefreshSetupScreen(void) {
    if (g_setupScreen->screenState == 3) {
        ScenarioSetup_StartSelectedScenario();
        return 0;
    }
    return 0;
}

/**
 * Screen handler that runs the first table entry matching the event and widget id.
 * @behavior Scans the catalogue handler table until a null handler. An entry matches when its event equals eventId
 *     and its id equals the widget's resource id or is 30000.
 * @param widget widget the event targets.
 * @param eventId event code.
 * @param eventData0 first payload word, passed on.
 * @param eventData1 second payload word, passed on.
 * @param eventData2 third payload word, passed on.
 * @return the matching handler's result; 0 when none matches.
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
            if (g_scenarioCatalogueEventIds[index][0] == eventId) {
                actor = widget;
                actor_kind = actor->resource;
                table_kind = g_scenarioCatalogueEventActorKinds[index][0];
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
 * Builds the results screen of a finished match: ranks the players, grants awards and fills the rows.
 * @behavior Allocates g_matchResultBadgeScreen (816 bytes), starts the opening image transition, accumulates
 *     player statistics and sorts the players. Controller mode 0 updates counters and achievements; mode 2 awards
 *     milestones when the humans won. Shows the rows, the failure text or the award preview, wraps the buttons,
 *     sets headings and level name, and turns controller handling off.
 * @param root root widget of the results screen.
 * @return always 0.
 * @bug The wrong end reason from Frontend_GetMatchEndReason makes a won Frag Tag trial report failure and
 *     withholds its medal.
 * @hazard The allocation is neither checked nor cleared, and mode is only written for controller modes 0 and 2.
 */
s32 ScenarioSetup_OpenResultsScreen(void *root) {
    char buffer[64];
    MenuWidget *item;
    MatchScoreScreen *screen;
    Shared_Game *game;
    Shared_Game *slot;
    PlayerSettings *config;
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
        if (game->counters.humanWon == 1) {
            g_matchResultBadgeScreen->mode = 0;
            Frontend_AwardResultMilestones();
            config = game->playerSettings;
            for (i = 0; i < 4; i++) {
                if (config[i].enabled == 1 && config[i].computer == 0) Achieve_MarkLevelPlayed(i);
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
 * Fills the up to four visible player rows of the results screen, starting at the scroll position.
 * @behavior Hides all rows, then per row shows portrait, name, rank title, two score columns, a team badge or hit
 *     percentage, a team badge or mode counter, and up to two achievement badges for human players. Computer
 *     players' names are upper cased in place in their settings record.
 */
void ScenarioSetup_FillResultRows(void) {
    s32 row, player, attempts, percent;
    PlayerSettings *record;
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
        pending->value = g_characterPortraitRecords[Key_FindKeyIndex(record->character)].portrait;

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[2]);
        Widget_SetWidgetFlag08(widget, 1);
        widget->alpha = 25;

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[4]);
        widget->alpha = 175;
        Widget_SetWidgetFlag08(widget, 1);
        if (record->computer == 0) {
            widget->text = g_localPlayerProfiles[player].name;
        } else {
            name = record->name;
            XPlus_CopyString(name, XPlus_UppercaseString(name));
            widget->text = name;
        }

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[6]);
        widget->alpha = 115;
        Widget_SetWidgetFlag08(widget, 1);
        if (record->computer == 0) widget->text = Match_UpdateRankText(player);
        else widget->text = resultsRankText(record->difficulty);

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[8]);
        widget->alpha = 175;
        Widget_SetWidgetFlag08(widget, 1);
        XStdio_FormatBuffer(g_matchResultBadgeScreen->killText[row], resultsNumberFormat(), record->score);
        widget->text = g_matchResultBadgeScreen->killText[row];

        widget = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, g_scenarioResultRowWidgetIds[row].ids[10]);
        widget->alpha = 175;
        Widget_SetWidgetFlag08(widget, 1);
        XStdio_FormatBuffer(g_matchResultBadgeScreen->scoreText[row], resultsNumberFormat(), record->totalDeaths + record->totalSuicide);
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
                XStdio_FormatBuffer(g_matchResultBadgeScreen->valueText[row], resultsNumberFormat(), record->resultAlternate);
                break;
            case 1:
                XStdio_FormatBuffer(g_matchResultBadgeScreen->valueText[row], resultsNumberFormat(), record->resultScore);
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
        if (record->computer == 0) {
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
 * Returns the game settings record.
 * @behavior No side effects.
 * @return address of g_gameSettings.
 */
static inline Shared_Game *resultsGame(void) { return &g_gameSettings; }

/**
 * Returns the current result mode record.
 * @behavior No side effects.
 * @return address of g_currentResultMode.
 */
static inline LevelGoal *levelGoal(void) { return &g_currentResultMode; }

/**
 * Returns the match status counters.
 * @behavior No side effects.
 * @return address of the counters block in g_gameSettings.
 */
static inline CGameStatus *gameStatus(void) { return &resultsGame()->counters; }

/**
 * Returns a team's total for the current result mode.
 * @behavior Reads the status counters.
 * @param group team index 0 to 4.
 * @return counts[group] in result mode kind 0, otherwise scores[group].
 */
static inline s32 resultsTeamTotal(s32 group) {
    if (levelGoal()->kind == 0) return gameStatus()->counts[group];
    return gameStatus()->scores[group];
}

/**
 * Returns the player settings array of the game settings.
 * @behavior No side effects.
 * @return the first player settings record.
 */
static inline PlayerSettings *playerSettings(void) { return resultsGame()->playerSettings; }

/* Swap two sort entries through the caller's temp. */
#define RESULTS_SWAP(x, y) do { temp = x; x = y; y = temp; } while (0)
/* Swap the joined players at slots n and n + 1. */
#define RESULTS_SWAP_PLAYERS(n) do { RESULTS_SWAP(g_matchResultBadgeScreen->players[n], g_matchResultBadgeScreen->players[(n) + 1]); } while (0)
/**
 * Lists the enabled players on the results screen in ranking order.
 * @behavior Rebuilds players and count and resets the scroll position. Result mode kinds 0 and 3 order teams by
 *     total, then players by team total and, within a team, by the end reason's score. Other kinds order players
 *     by that score. Ties fall back to the score field.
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
                leftTotal = resultsGame()->playerSettings[a].team;
                if (leftTotal >= 5) leftTotal = -1;
                else leftTotal = resultsTeamTotal(leftTotal);
                b = g_matchResultBadgeScreen->players[k + 1];
                rightTotal = resultsGame()->playerSettings[b].team;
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
                    if (resultsGame()->playerSettings[a].team == group && resultsGame()->playerSettings[b].team == group) {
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
 * Hides all player rows and badges of the results screen.
 * @behavior Hides the ten widgets of each of the four rows and both badge groups.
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
 * Shows the awarded item's model preview on the results screen.
 * @behavior Does nothing when selection is -1. Otherwise shows the preview item at alpha 175 with its caption
 *     text, sets the preview's scale, offset, rotation and spin speed and loads the model.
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
    if (g_matchResultBadgeScreen->selection != -1) {
#if defined(VERSION_DE)
        item = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, 611);
#elif defined(VERSION_EU_X)
        item = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, 620);
#else
        item = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, 616);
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
        ((void (*)(void *, s32, CVector3, CVector3))Frontend_InitModelPreviewTransform)(g_matchResultBadgeScreen->modelPreview, 0, scale, offset);
        ((void (*)(void *, CVector3))Frontend_SetPreviewRotation)(g_matchResultBadgeScreen->modelPreview, angle);
        ((void (*)(void *, CVector3))Frontend_SetPreviewRotationSpeed)(g_matchResultBadgeScreen->modelPreview, position);
        Model_SetPreviewModel(g_matchResultBadgeScreen->modelPreview, g_matchResultBadgeScreen->selection);
    }
}

#if defined(VERSION_US_REV1)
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
