#include "Common/level_goal.h"
#include "Render/material_color_and_fog_views.h"
#include "Common/frontend_clock_state.h"
#include "Achieve/achieve.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/menuimage.h"
#include "Frontend/menu_image.h"
#include "Frontend/frontend.h"
#include "Common/player_settings.h"
#include "types.h"
#include "Common/statepair.h"
#include "Frontend/controllerpak_message_pool.h"
#include "Game/game.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "MatchReason/match_reason.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* ITEM0 to ITEM3: award badge widget ids of result rows 0 to 3 in each version's menu resources. */
#if defined(VERSION_DE)
enum { ITEM0 = 616, ITEM1 = 615, ITEM2 = 614, ITEM3 = 613 };
#elif defined(VERSION_EU_X)
enum { ITEM0 = 625, ITEM1 = 624, ITEM2 = 623, ITEM3 = 622 };
#else
enum { ITEM0 = 621, ITEM1 = 620, ITEM2 = 619, ITEM3 = 618 };
#endif

/* Prompt widget ids of the results screen: CONFIRM_MESSAGE is used unless it carries widget flag 0x100. */
#if defined(VERSION_DE)
enum { CONFIRM_MESSAGE = 564, FALLBACK_MESSAGE = 563 };
#elif defined(VERSION_EU_X)
enum { CONFIRM_MESSAGE = 573, FALLBACK_MESSAGE = 572 };
#else
enum { CONFIRM_MESSAGE = 568, FALLBACK_MESSAGE = 567 };
#endif

/**
 * Starts the frontend and opens the match results screen.
 * @behavior Initializes the frontend menus (the European variant on EU), turns frontend controller handling off
 *     and switches to screen 17.
 */
void Frontend_InitMatchResultsMenu(void) {

#if defined(VERSION_EU)
Tsmos_InitializeEuropeanFrontend
#else
InitFrontendMenus
#endif
();
    Tsmos_DeactivateControllerState();
    SmXlate_SwitchScreen(17);
}

/**
 * Continues a running cup with its next stage, or opens the scenario setup screen.
 * @behavior Clears the capture the flag and frag tag switches. When a cup is selected and a new stage can be drawn
 *     it starts the match; otherwise it switches to screen 20.
 */
void Frontend_ContinueCupOrOpenResults(void) {
    CGameStatus *state = &g_gameSettings.counters;

    state->m_bCTFOn = 0;
    state->m_bFragTagOn = 0;
    if (ScenarioSetup_IsCupSelected() == 0 || ScenarioSetup_StartRandomCupStage() == 0) {
        SmXlate_SwitchScreen(20);
    } else {
        Stage_StartConfiguredMatch();
    }
}

/**
 * Clears the match mode switches and switches to screen 15.
 * @behavior Clears the capture the flag and frag tag switches, then switches screens.
 */
void Frontend_OpenControllerModeResults(void) {
    CGameStatus *state = &g_gameSettings.counters;

    state->m_bCTFOn = 0;
    state->m_bFragTagOn = 0;
    SmXlate_SwitchScreen(15);
}

/**
 * Determines why the finished match ended.
 * @behavior Tests in order: time up (laps setting positive and the first rule's time limit at 0), score limit,
 *     then the point target for result mode kind 0 or the tag limit for kind 1.
 * @return MATCH_END_TIME_UP, MATCH_END_SCORE_LIMIT, MATCH_END_TAG_LIMIT or MATCH_END_POINT_TARGET; when none
 *     applies, 1 if the first rule's lastStanding is 1 and 0 otherwise.
 * @bug The score limit is tested before the Frag Tag limit and always passes for Frag Tag, so the tag limit reason
 *     is never returned and results rank by frags instead of tags.
 */
s32 Frontend_GetMatchEndReason(void) {
    Shared_Game *settings;
    settings = &g_gameSession.match.settings;
    if (settings->laps > 0 && g_gameSession.match.settings.counters.timeLimit == 0.0f) {
        return MATCH_END_TIME_UP;
    }
    if (Player_CheckScoreLimit((struct Round *)&g_playerViewRenderContext) != 0) {
        return MATCH_END_SCORE_LIMIT;
    }
    switch (g_currentResultMode.kind) {
    case 0:
        if (Player_CheckTeamPointWin((Shared_World *)&g_playerViewRenderContext) != 0) {
            return MATCH_END_POINT_TARGET;
        }
        break;
    case 1:
        if (Player_CheckTotalScoreWin((struct Root *)&g_playerViewRenderContext) != 0) {
            return MATCH_END_TAG_LIMIT;
        }
        break;
    }
    return g_gameSession.match.settings.counters.enabled == 1;
}

/**
 * Awards the match achievements to each listed human player.
 * @behavior For each of the 8 result entries that names a player without the computer byte set, grants the newly
 *     earned achievements, records up to two in the screen's icons row and updates the player's unlock tiers.
 */
void Frontend_AwardResultAchievements(void)
{
  s32 i;
  MatchScoreScreen *obj;
  int absentPlayer;
  PlayerSettings *recs;
  for (i = 0; i < 8; i++)
  {
    s32 val;
    absentPlayer = -1;
    obj = g_matchResultBadgeScreen;
    recs = g_playerSettings;
    val = obj->players[i];
    if (val == absentPlayer)
    {
      continue;
    }
    if ((recs + val)->computer != 0)
    {
      continue;
    }
    Frontend_AwardMatchAchievements(val, obj->icons[val]);
    recs = g_playerSettings;
    Achieve_UpdateUnlockTiers(val);
  }

}

/**
 * Awards the stage milestone to each listed human player.
 * @behavior For each listed player without the computer byte set, awards the milestone, stores the result in the
 *     screen's selection, awards the all milestones achievement into the player's icons row and updates the unlock
 *     tiers.
 * @note Each player overwrites selection, so it holds the result of the last one processed, even when an earlier
 *     player earned the milestone.
 */
void Frontend_AwardResultMilestones(void) {
    s32 id;
    s32 i;
    PlayerSettings *record;

    for (i = 0; i < 8; i += 1) {
        id = g_matchResultBadgeScreen->players[i];
        if (id == -1) {
            continue;
        }
        record = &g_playerSettings[id];
        if (record->computer != 0) {
            continue;
        }
        g_matchResultBadgeScreen->selection = Achieve_AwardMilestoneCompletion(id);
        Achieve_AwardAllMilestoneAchievement(id, g_matchResultBadgeScreen->icons[id]);
        Achieve_UpdateUnlockTiers(id);
    }
}

/**
 * Draws the awarded item's model preview over the results screen.
 * @behavior Acts only when selection is not -1 and dirty is set. Draws the preview with model fill enabled at the
 *     badge alpha, then turns fill off and restores the default alpha.
 */
void Frontend_DrawResultSelectionPreview(void) {
    MatchScoreScreen *state = g_matchResultBadgeScreen;
    f32 *level;

    if (state->selection != -1 && state->dirty != 0) {
        level = &g_menuModelFillColor[3];
        g_menuModelFillEnabled = 1;
        *level = g_resultBadgeDrawParameters[1];
#if defined(VERSION_DE)
        Frontend_DrawResultModelPreviewDe(state->modelPreview);
#else
        Preview_DrawMenuModelItem((struct MenuModelItem *)state->modelPreview);
#endif
        g_menuModelFillEnabled = 0;
        *level = g_resultBadgeDefaultAlpha;
    }
}

/**
 * Shows a player's badge in one row of a badge group.
 * @behavior Shows the row's item with alpha 150 and sets its frame from the player's byte at offset 0x92: 0 to 4
 *     give frames 99, 98, 97, 95 and 96; any other value hides the item again.
 * @param player player index into g_playerSettings.
 * @param kind result row 0 to 3; other values use row 0.
 * @param group resource id of the group holding the four row items.
 * @hazard The group and item lookups are not checked for null.
 */
void Frontend_ShowResultRankBadge(s32 player, s32 kind, unsigned short group) {
    MenuWidget *item;
    MenuWidget *parent;
    PlayerSettings *record;
    u32 rank;
    s32 id;
    s32 frame;
    record = &g_playerSettings[player];
    parent = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, group);
    switch (kind) {
    case 0:
    default:
#if defined(VERSION_DE)
        id = 616;
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
        id = 621;
#elif defined(VERSION_EU_X)
        id = 625;
#endif
        break;
    case 1:
#if defined(VERSION_DE)
        id = 615;
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
        id = 620;
#elif defined(VERSION_EU_X)
        id = 624;
#endif
        break;
    case 2:
#if defined(VERSION_DE)
        id = 614;
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
        id = 619;
#elif defined(VERSION_EU_X)
        id = 623;
#endif
        break;
    case 3:
#if defined(VERSION_DE)
        id = 613;
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
        id = 618;
#elif defined(VERSION_EU_X)
        id = 622;
#endif
        break;
    }
    item = Node_FindWidgetByResourceId(parent, id);
    Widget_SetWidgetFlag08(item, 1);
    item->alpha = 150;
    rank = record->team;
    switch (rank) {
    case 0:
        frame = 99;
        break;
    case 1:
        frame = 98;
        break;
    case 2:
        frame = 97;
        break;
    case 3:
        frame = 95;
        break;
    case 4:
        frame = 96;
        break;
    default:
        Widget_SetWidgetFlag08(item, 0);
        frame = 96;
        break;
    }
    item->value = frame;
}

/**
 * Hides the four row badges of one badge group.
 * @behavior Looks the group up in the results window and clears the visible flag of its four items.
 * @param screenAddress resource id of the group; only the low 16 bits are used.
 */
void Frontend_HideResultBadgeGroup(s32 screenAddress) {
    MenuWidget *root;
    s32 badgeIndex;
    s32 playerIndex;

    root = Node_FindWidgetByResourceId(g_matchResultBadgeScreen->window, screenAddress & 0xFFFF);
    playerIndex = 0;
    do {
        switch(playerIndex) {
        case 0: badgeIndex=ITEM0; break;
        case 1: badgeIndex=ITEM1; break;
        case 2: badgeIndex=ITEM2; break;
        case 3: badgeIndex=ITEM3; break;
        default: badgeIndex=ITEM0; break;
        }
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(root, badgeIndex), 0);
        playerIndex += 1;
    } while (playerIndex < 4);
}

/**
 * Releases the results screen state.
 * @behavior Frees g_matchResultBadgeScreen and clears the pointer.
 * @return always 0.
 */
s32 Frontend_DestroyMatchResults(void) {
    Cache_FreeMemory(g_matchResultBadgeScreen);
    g_matchResultBadgeScreen = 0;
    return 0;
}

/**
 * Runs the results screen's sliding image transition and acts when it completes.
 * @behavior Acts only for event 1. While no transition is running it draws the award preview. Otherwise it draws
 *     and advances the image; on completion with active 1 (opening) it requests screen mode 0, shows the window,
 *     rebuilds the actor and player pools empty, loads level 0 and sets a frontend status word to 8. With active 0
 *     (leaving) it hides the window, consumes the event, clears the replay and exit flags and then starts the next
 *     cup stage, or switches to screen 20, or to screen 15 when a controller mode is set.
 * @param window root widget of the results screen.
 * @param eventKind not read.
 * @param event draw pass value of the screen draw event; only 1, the pass after drawing, acts.
 * @return always 0.
 */
s32 Frontend_UpdateMatchResultsTransition(void *window, void *eventKind, s32 event) {
    s32 state;
    char *object;
    s32 next;

    if (event != 1) {
        return 0;
    }
    state = Frontend_GetMenuImageState(g_matchResultBadgeScreen);
    if (state == event) {
        Frontend_DrawMenuImage(g_matchResultBadgeScreen);
        Frontend_AdvanceMenuImageTransition(g_matchResultBadgeScreen);
        if (Frontend_GetMenuImageState(g_matchResultBadgeScreen) != 2) {
            return 0;
        }
        if (g_matchResultBadgeScreen->active != 0) {
            if (g_matchResultBadgeScreen->active != state) {
                return 0;
            }
            Frontend_RequestScreenMode(0);
            Widget_SetWidgetFlag08(window, 1);
            object = &g_frontendScreenStatus;
            Pools_ResetActorPools(object, 0);
            Player_InitializePlayerPool((char *)object - offsetof(Shared_MenuData, object), 0, 0);
            Scene_LoadLevelResources(&g_world, 0, 0);
            ((MatchMenuObjects *)(object))->transition = 8;
        } else {
            Widget_SetWidgetFlag08(window, 0);
            MarkMenuEventHandled();
            if (g_gameSettings.controllerMode == 0) {
                g_resultReplayPending = 0;
                g_resultExitPending = 0;
                if (ScenarioSetup_IsCupSelected() != 0 && ScenarioSetup_StartRandomCupStage() != 0) {
                    Stage_StartConfiguredMatch();
                    return 0;
                }
                next = 20;
            } else {
                g_resultReplayPending = 0;
                g_resultExitPending = 0;
                next = 15;
            }
            SmXlate_SwitchScreen(next);
            return 0;
        }
    } else {
        Frontend_DrawResultSelectionPreview();
    }
    return 0;
}

/**
 * Focuses the results screen's default button once, then applies the reply of a sub screen opened from it.
 * @behavior Does nothing while a video mode change is counting down. The first time, focuses the confirm element,
 *     or the fallback when the confirm element's list has flag 0x100, and turns controller handling on. When a
 *     reply is ready it is consumed: a screen number hides the stored widget, stops the preview and switches
 *     there; -1 shows both again.
 * @param context root widget of the results screen.
 * @return always 0.
 */
s32 Frontend_HandleResultsConfirmation(s32 context) {
    s32 *choice;
    s32 taken;
    s32 message;

    if (g_selectionMessageStage <= 0) {
        if (g_matchResultBadgeScreen->phase == 0) {
            g_matchResultBadgeScreen->phase = 1;
            if (Widget_ListHasFlag100(Node_FindWidgetByResourceId(context, CONFIRM_MESSAGE)) == 0) {
                message = CONFIRM_MESSAGE;
            } else {
                message = FALLBACK_MESSAGE;
            }
            Menu_SetFocusedElement(message);
            Tsmos_ActivateControllerState();
        }
        choice = &g_selectionMessageReply.ready;
        taken = choice[0];
        if (taken == 1) {
            choice[0] = 0;
            if (choice[-1] != -1) {
                Widget_SetWidgetFlag08(g_matchResultBadgeScreen->buttonAddress, 0);
                g_matchResultBadgeScreen->dirty = 0;
                MarkMenuEventHandled();
                SmXlate_SwitchScreen(choice[-1]);
                return 0;
            }
            Widget_SetWidgetFlag08(g_matchResultBadgeScreen->buttonAddress, 1);
            g_matchResultBadgeScreen->dirty = taken;
        }
    }
    return 0;
}

#if defined(VERSION_US)
unsigned int k_MatchReasonData[1] = {
    0x10000B00,
};
#endif

#if defined(VERSION_EU)
unsigned int g_matchReasonLabelIdPair[1] = {
    0x00CC00CD,
};
#endif

#if defined(VERSION_DE)
#if defined(VERSION_DE)
void *g_matchReasonAfterResumedSoundHandlePointerDe[1] = {
    (void *)(&g_lastResumedPoolSoundHandle + 1),
};
#endif
#endif
