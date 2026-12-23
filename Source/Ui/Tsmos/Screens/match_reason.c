#include "Common/level_goal.h"
#include "Render/material_color_and_fog_views.h"
#include "Common/frontend_clock_state.h"
#include "Achieve/achieve.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/menuimage.h"
#include "Frontend/menu_image.h"
#include "Frontend/frontend.h"
#include "Ui/scenariosetupscreen.h"
#include "Common/statepair.h"
#include "Frontend/controllerpak_message_pool.h"
#include "Game/game.h"
#include "Frontend/widget_findwidgetatpoint.h"

/* Calls InitFrontendMenus and Tsmos_DeactivateControllerState, then SmXlate_SwitchScreen with 0x11. */

/* Clears the two round counters of g_gameSettings.counters, then calls SmXlate_SwitchScreen with 0x14
   unless ScenarioSetup_IsCupSelected and ScenarioSetup_StartRandomCupStage both report something, in which case it calls
   Stage_StartConfiguredMatch. */

/* Reports why a match ended: time running out on a timed match, the score limit (Player_CheckScoreLimit),
   the rule set's own target (Player_CheckTeamPointWin_PlayerUpdatefragtagselection for rule set 0, the Frag Tag limit Player_CheckTotalScoreWin_MatchReason for
   rule set 1), or otherwise whether the last-player-standing check reached its end. */





extern s32 Player_CheckScoreLimit(struct Round *world);

extern s32 Player_CheckTotalScoreWin(struct Root *world);

extern s32 Player_CheckTeamPointWin(Shared_World *world);

/* For each of the 8 occupied slots without the pending-remove flag, runs its two release callbacks. */

/* Refreshes each of 8 configured participants: for each slot, reads the slot's participant id
   from g_matchResultBadgeScreen; when it is not -1 and the id's 150-byte record in g_playerSettings_Achieve has
   its flag byte clear, stores Achieve_AwardMilestoneCompletion(id) in the milestone field of g_matchResultBadgeScreen, calls
   Achieve_AwardAllMilestoneAchievement(id, the participant's award slot of g_matchResultBadgeScreen), and calls Achieve_UpdateUnlockTiers(id). */

/* When the object g_matchResultBadgeScreen points to has a model target and its model-visible flag set, runs
   Preview_DrawMenuModelItem on its model item with g_menuModelFillEnabled set and g_menuModelFillColor[3] raised to g_resultBadgeDrawParameters[1],
   then clears g_menuModelFillEnabled and sets g_menuModelFillColor[3] to g_resultBadgeDefaultAlpha. */

/* Draws player p's badge on the screen g_matchResultBadgeScreen: looks up the group item the third argument
   names in the screen window, picks its child 0x26C, 0x26B or 0x26A for kinds 1 to 3 and 0x26D
   otherwise, shows it with alpha 0x96, and sets its animation frame from the rank byte of
   the player's 150-byte record in g_playerSettings_Achieve, the cartridge's jump table jtbl_Frontend_ShowResultRankBadge sending
   ranks 0 to 4 to frame 0x63, 0x62, 0x61 or 0x5F or to hiding it again with frame 0x60, which any
   higher rank also gets. */

/* Hides the four child items of a selected menu panel. */


#if defined(VERSION_DE)
enum { ITEM0 = 616, ITEM1 = 615, ITEM2 = 614, ITEM3 = 613 };
#elif defined(VERSION_EU_X)
enum { ITEM0 = 625, ITEM1 = 624, ITEM2 = 623, ITEM3 = 622 };
#else
enum { ITEM0 = 621, ITEM1 = 620, ITEM2 = 619, ITEM3 = 618 };
#endif

/* Releases the object g_matchResultBadgeScreen holds through Cache_FreeMemory, clears g_matchResultBadgeScreen and returns zero. */

/* Handles event 1 on the screen g_matchResultBadgeScreen: unless Frontend_GetMenuImageState reports its menu in state 1 it
   calls Frontend_DrawResultSelectionPreview; otherwise it advances the menu with Frontend_DrawMenuImage and Frontend_AdvanceMenuImageTransition and,
   once Frontend_GetMenuImageState reports 2, acts on the chosen option: choice 0 hides the window argument,
   calls MarkMenuEventHandled, clears g_resultReplayPending and g_resultExitPending and leaves for screen 0xF when option
   g_gameControllerMode is set, otherwise through Stage_StartConfiguredMatch when ScenarioSetup_IsCupSelected and ScenarioSetup_StartRandomCupStage both
   agree or for screen 0x14; choice 1 calls Frontend_RequestScreenMode_AchieveUpdateresultsscreen(0), shows the window, stops the objects
   at g_frontendScreenStatus and 0x48 before it, releases g_world_AchieveUpdateresultsscreen through Scene_LoadLevelResources and sets the word at
   0x17F0 of g_frontendScreenStatus to 8. Returns zero. */

/* Runs one frame of the screen g_matchResultBadgeScreen's confirmation prompt while g_selectionMessageStage is not positive:
   on the first frame it marks the prompt as open and asks Menu_SetFocusedElement for message 0x238,
   or 0x237 when Widget_ListHasFlag100_AchieveUpdateresultsscreen rejects the object loaded for 0x238, then calls Tsmos_ActivateControllerState. Once
   the choice word g_selectionMessageReply[1] reads one it clears it and either enables the prompt's object at
   0xE4 and records the choice at 0x328, when the pending action g_selectionMessageReply[0] is -1, or disables
   the object, clears 0x328 and hands the pending action to SmXlate_SwitchScreen through MarkMenuEventHandled.
   Returns zero. On eu-x both message ids are renumbered 5 higher. */

#if defined(VERSION_DE)
enum { CONFIRM_MESSAGE = 564, FALLBACK_MESSAGE = 563 };
#elif defined(VERSION_EU_X)
enum { CONFIRM_MESSAGE = 573, FALLBACK_MESSAGE = 572 };
#else
enum { CONFIRM_MESSAGE = 568, FALLBACK_MESSAGE = 567 };
#endif

/**
 * Initializes the frontend menus, deactivates the controller state and switches to screen 17.
 * @behavior Opens the match results screen as the next frontend screen, with the controller state cleared.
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
 * Clears the capture the flag and frag tag switches, then starts the next cup stage when a cup is selected, otherwise switches to screen 20.
 * @behavior Moves on after a match. A cup in progress starts its next stage and any other match opens the results screen.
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
 * Clears the capture the flag and frag tag switches and switches to screen 15.
 * @behavior Opens the controller mode results screen after clearing the match mode switches.
 */
void Frontend_OpenControllerModeResults(void) {
    CGameStatus *state = &g_gameSettings.counters;

    state->m_bCTFOn = 0;
    state->m_bFragTagOn = 0;
    SmXlate_SwitchScreen(15);
}

/**
 * Returns why the current match ended.
 *
 * @note Retail bug: the score limit is tested before the Frag Tag tag limit and
 *       always passes for Frag Tag, so the tag limit reason is never reached
 *       and results rank by frags instead of tags.
 * @return A MATCH_END_* reason, or the last standing flag when none applies.
 * @behavior Reports the cause that ended the last match, such as a score limit or a time limit, for the results screen to explain.
 */
s32 Frontend_GetMatchEndReason(void) {
    MatchTimeSettingView *settings;
    settings = &((MatchResultsGameSettingsView *)&g_gameSession.match)->settings;
    if (settings->timeSetting > 0 && ((MatchResultsGameSettingsView *)&g_gameSession.match)->rules.timeLeft == 0.0f) {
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
    return ((MatchResultsGameSettingsView *)&g_gameSession.match)->rules.lastStanding == 1;
}

/**
 * Awards the match achievements and updates the unlock tiers of each player listed on the results screen.
 * @behavior Grants the achievements earned in the match to the players on the results screen and refreshes their unlock tiers.
 */
void Frontend_AwardResultAchievements(void)
{
  s32 i;
  MatchScoreScreen *obj;
  int absentPlayer;
  Shared_Rec3 *recs;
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
    if ((recs + val)->flag != 0)
    {
      continue;
    }
    Frontend_AwardMatchAchievements(val, obj->icons[val]);
    recs = g_playerSettings;
    Achieve_UpdateUnlockTiers(val);
  }

}

/**
 * Awards the milestone completion of each listed player, stores the result as the selection and updates the unlock tiers.
 * @behavior Records milestone completion for every listed player and makes that result the screen's selection.
 */
void Frontend_AwardResultMilestones(void) {
    s32 id;
    s32 i;
    Shared_Rec3 *record;

    for (i = 0; i < 8; i += 1) {
        id = g_matchResultBadgeScreen->players[i];
        if (id == -1) {
            continue;
        }
        record = &g_playerSettings[id];
        if (record->flag != 0) {
            continue;
        }
        g_matchResultBadgeScreen->selection = Achieve_AwardMilestoneCompletion(id);
        Achieve_AwardAllMilestoneAchievement(id, g_matchResultBadgeScreen->icons[id]);
        Achieve_UpdateUnlockTiers(id);
    }
}

/**
 * When a selection exists and the preview is dirty, draws its model preview in fill mode at the badge alpha.
 * @behavior Redraws the model preview of the selected result when it changed, and draws nothing without a selection.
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
 * Shows the badge item for a player's rank in a group, picking the item id by badge kind and the frame by rank.
 * @param player player index.
 * @param kind badge kind from 0 to 3.
 * @param group resource id of the group holding the badge items.
 * @behavior Reveals the badge that shows how a player ranked in a result group, using the frame that matches the rank.
 */
void Frontend_ShowResultRankBadge(s32 player, s32 kind, unsigned short group) {
    MenuWidget *item;
    MenuWidget *parent;
    Shared_Rec3 *record;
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
    rank = record->rank;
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
 * Hides the four badge items of a result group.
 * @param screenAddress resource id of the group, in its low 16 bits.
 * @behavior Hides all four rank badges of one result group.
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
 * Frees the match results screen and clears the pointer to it.
 * @return always zero.
 * @behavior Releases the match results screen so a later visit builds it fresh.
 */
s32 Frontend_DestroyMatchResults(void) {
    Cache_FreeMemory(g_matchResultBadgeScreen);
    g_matchResultBadgeScreen = 0;
    return 0;
}

/**
 * On event 1, advances the results screen transition and, when it ends, either reloads the level resources for the next match or switches to screen 15 or 20.
 * @param window root widget of the screen.
 * @param eventKind unused event identifier.
 * @param event event value, only 1 acts.
 * @return always zero.
 * @behavior Runs the results screen exit transition each frame. When it ends the game reloads for the next match or returns to a results screen.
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
 * Opens the confirmation prompt once and then waits for its reply, either leaving through the chosen screen or showing the screen buttons again.
 * @param context widget tree holding the confirmation message.
 * @return always zero.
 * @behavior Asks the player to confirm leaving the results and acts on the answer, either leaving or restoring the buttons.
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
