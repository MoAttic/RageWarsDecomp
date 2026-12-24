#include "Ui/XFiles/x_plus.h"
#include "Common/level_goal.h"
#include "Common/player_join_requests.h"
#include "Frontend/frontend.h"
#include "XFiles/x_plus.h"
#include "Rsp/random_direction_and_affine_math.h"

/* unit RANDOM_SETUPRANDOMTEAMS.CPP */
/**
 * Seats a joining opponent in the highest free player slot, choosing a random character for kind 20 and a random team for team 3, and copies its name.
 * @param request three bytes: character kind plus one, team and rank.
 * @return the slot used, or -1 when no slot is free.
 * @behavior Seats a joining opponent in the highest free player slot, with a random character or team when the request asks for one, and copies the opponent's name.
 */
s32 Random_AddStageOpponent(u8 *request) {
    s32 i;
    s32 kind;
    s32 team;
    u8 *name;
    s32 result;
    Shared_PlayerSettingsRecord *player;
    Shared_Game *settings;

    for (i = 7; i > 0; i--) {
        settings = &g_gameSettings;
        if (settings->playerSettings[i].enabled != 1) {
            break;
        }
    }
    result = -1;
    if (i >= 0) {
        player = &g_gameSettings.playerSettings[i];
        player->locked = 1;
        player->enabled = 1;
        player->slot = i;
        kind = request[0] - 1;
        if (kind == 19) {
            player->character = Random_ChooseRandomCharacter();
        } else {
            player->character = kind;
        }
        team = request[1];
        if (team == 3) {
            player->team = Graphu64_NextRandom() % 3;
        } else {
            player->team = team;
        }
        if ((u8)player->team >= 3) {
            player->team = 2;
        }
        player->variant = (u8)player->team;
        player->rank = request[2];
        switch (player->character) {
        case 15:
            name = joinName15();
            break;
        case 16:
            name = joinName16();
            break;
        default:
            name = joinTeamName((u8)player->team * 17 + Key_FindKeyIndex(player->character));
            break;
        }
        XPlus_CopyString(player->name, name);
        result = i;
    }
    return result;
}

/**
 * Sets up the attract mode match: shuffles characters, seats two to four random players with random costumes and names, and picks the level goal.
 * @behavior Fills the attract mode match with two to four random players, each with a random costume and name, and picks the level goal.
 */
void Random_SetupRandomTeams(void) {
    s32 characters[4];
    s32 arenas[4];
    LevelGoal *levelGoal;
    s32 i, firstIndex, secondIndex, swappedCharacter;
    s32 playerCount, unlockedCount;
    Shared_PlayerSettingsRecord *player;
    Shared_Game *game;
    characters[0] = 0;
    characters[1] = 3;
    characters[2] = 8;
    characters[3] = 5;
    arenas[0] = 0;
    arenas[1] = 3;
    arenas[2] = 27;
    arenas[3] = 1;
    for (i = 0; i < 100; i++) {
        firstIndex = Graphu64_NextRandom() % 4;
        secondIndex = Graphu64_NextRandom() % 4;
        swappedCharacter = characters[firstIndex];
        characters[firstIndex] = characters[secondIndex];
        characters[secondIndex] = swappedCharacter;
    }
    playerCount = Graphu64_NextRandom() % 3 + 2;
    unlockedCount = Graphu64_NextRandom() % playerCount + 1;
    if (unlockedCount == 3) {
        unlockedCount = 2;
    }
    game = &g_gameSettings;
    for (i = 0; i < 8; i++) {
        player = &game->playerSettings[i];
        player->controlMode = 0;
        player->active = 0;
        player->enabled = 0;
        player->locked = 0;
    }
    for (i = 0; i < unlockedCount; i++) {
        player = &game->playerSettings[4 + i];
        player->enabled = 1;
        player->character = characters[i];
        player->locked = 0;
        player->team = 2;
        player->variant = Graphu64_NextRandom() % 3;
        XPlus_CopyString(player->name, joinTeamName((s8)player->variant * 17 + Key_FindKeyIndex(player->character)));
    }
    for (i = 0; i < playerCount - unlockedCount; i++) {
        player = &game->playerSettings[4 + unlockedCount + i];
        player->enabled = 1;
        player->character = characters[i + unlockedCount];
        player->locked = 1;
        player->team = 2;
        player->variant = Graphu64_NextRandom() % 3;
        XPlus_CopyString(player->name, joinTeamName((s8)player->variant * 17 + Key_FindKeyIndex(player->character)));
    }
    for (i = 0; i < 8; i++) {
        player = &game->playerSettings[i];
        if (player->enabled == 1) {
            firstIndex = i;
        }
    }
    g_gameSettings.counters.transitionActive = 1;
    game->local = 1;
    game->mode1E = 8;
    game->controllerMode = 0;
    game->laps = 0;
    game->players = 0;
    levelGoal = &g_currentResultMode;
    levelGoal->kind = 2;
    levelGoal->goal = arenas[Graphu64_NextRandom() % 4];
}

/* unit RANDOM_CHOOSERANDOMCHARACTER.CPP */
/* Returns 0xBC2 plus ten times either the halfword at offset 2 of what Scene_GetBlLevelData finds for
   g_selectedLevelId in g_world_AchieveUpdateresultsscreen, when the option byte g_gameControllerMode is one, or g_selectedLevelId itself. */

/* unit RANDOM_REPLACETEXTOCCURRENCES.CPP */
/**
 * Stores a menu choice value and marks the reply as ready.
 * @param value choice value to store.
 * @behavior Stores the menu choice for the caller to read and flags that a reply is ready.
 */
void Random_SetMenuChoiceResult(s32 value) {
    s32 *pair = &g_selectionMessageReply.ready;

    pair[0] = 1;
    pair[-1] = value;
}

/**
 * Stores a pair of values, the second as the selected level id and the first in the word before it.
 * @param first value stored before the level id.
 * @param second selected level id.
 * @behavior Records the stage chosen for the next match, with its companion value stored beside it.
 */
void Random_SetSelectedStage(s32 first, s32 second) {
    s32 *pair = &g_selectedLevelId;

    pair[0] = second;
    pair[-1] = first;
}

/**
 * Replaces every occurrence of one string in a text with another, in place, through a 200-byte buffer.
 * @param text text to edit.
 * @param find string to search for.
 * @param replacement string written in place of each match.
 * @behavior Rewrites the text so every copy of the search string becomes the replacement. The result is limited to a 200 byte buffer.
 */
void Random_ReplaceTextOccurrences(char *text, char *find, char *replacement) {
    char buffer[200];
    char *match;
    s32 findLength;
    s32 length;
    s32 before;
    s32 copied;
    s32 i;
    s32 end;

    match = (char *)XPlus_FindPatternEnd((u8 *)text, (u8 *)find);
    findLength = XPlus_StringLength(find);
    while (match != 0) {
        length = XPlus_StringLength(text);
        before = match - text - findLength;
        i = 0;
        if (i < before) {
            do {
                buffer[i] = text[i];
                i++;
            } while (i < before);
        }
        buffer[before] = 0;
        XPlus_AppendString((u8 *)buffer, (u8 *)replacement);
        end = XPlus_StringLength(buffer);
        i = before + findLength;
        if (i < length) {
            /* A goto loop, as in the ROM: GCC 2.8 does not loop-optimize it, so end stays an index. */
        copyRest:
            buffer[end] = text[i];
            end++;
            i++;
            buffer[end] = 0;
            if (i < length) {
                goto copyRest;
            }
        }
        copied = XPlus_StringLength(buffer);
        i = 0;
        if (i < copied) {
            do {
                text[i] = buffer[i];
                i++;
            } while (i < copied);
        }
        text[copied] = 0;
        match = (char *)XPlus_FindPatternEnd((u8 *)text, (u8 *)find);
    }
}

/* Applies the selected rule settings and refreshes the menu state. */

#include "types.h"
#include "Common/stagepreset.h"
#include "Ovlgame/match.h"
#include "Common/stagepreset.h"
/**
 * Starts the match status for a frag tag game from the stage preset or the menu settings and begins the match transition.
 * @behavior Sets up a frag tag game from the stage preset or the menu settings and starts the transition into the match.
 */
void Random_StartFragTagMatch(void) {
 Shared_Game *g=&g_gameSettings;
 if(g->controllerMode != 0) Random_InitGameStatus((f32)g_currentStagePreset->time,0,g_currentStagePreset->score,g_currentStagePreset->other,1,0,0);
 else Random_InitGameStatus((f32)g->laps,0,g->trialScore,g->trialOther,1,0,0);
 Match_StartMatchTransition(&g_gameSession,Random_GetStageTransitionResource());
}

/**
 * Starts the match status for a capture the flag game from the stage preset or the menu settings and begins the match transition.
 * @behavior Sets up a capture the flag game from the stage preset or the menu settings and starts the transition into the match.
 */
void Random_StartCaptureTheFlagMatch(void) {
 Shared_Game *g=&g_gameSettings;
 if(g->controllerMode != 0) Random_InitGameStatus((f32)g_currentStagePreset->time,0,g_currentStagePreset->score,g_currentStagePreset->other,0,1,1);
 else Random_InitGameStatus((f32)g->laps,0,g->trialScore,g->trialOther,0,1,1);
 Match_StartMatchTransition(&g_gameSession,Random_GetStageTransitionResource());
}

/**
 * Starts the match status for a team game from the stage preset or the menu settings and begins the match transition.
 * @behavior Sets up a team game from the stage preset or the menu settings and starts the transition into the match.
 */
void Random_StartTeamMatch(void) {
 Shared_Game *g=&g_gameSettings;
 if(g->controllerMode != 0) Random_InitGameStatus((f32)g_currentStagePreset->time,g_currentStagePreset->limit,g_currentStagePreset->score,g_currentStagePreset->other,0,1,0);
 else Random_InitGameStatus((f32)g->laps,g_gameSettings.players,g->trialScore,g->trialOther,0,1,0);
 Match_StartMatchTransition(&g_gameSession,Random_GetStageTransitionResource());
}

/**
 * Starts the match status for an individual game from the stage preset or the menu settings and begins the match transition.
 * @behavior Sets up an individual game from the stage preset or the menu settings and starts the transition into the match.
 */
void Random_StartIndividualMatch(void) {
 Shared_Game *g=&g_gameSettings;
 if(g->controllerMode != 0) Random_InitGameStatus((f32)g_currentStagePreset->time,g_currentStagePreset->score,g_currentStagePreset->score,g_currentStagePreset->other,0,0,0);
 else Random_InitGameStatus((f32)g->laps,g_gameSettings.players,g->trialScore,g->trialOther,0,0,0);
 Match_StartMatchTransition(&g_gameSession,Random_GetStageTransitionResource());
}

/**
 * Gives the game status counters held in the game settings.
 * @return the counters block.
 */
static inline CGameStatus *GameCounters(void) { return &g_gameSettings.counters; }
/**
 * Starts the match status block with the limits and mode switches given, scales the time limit by 900 (15 in controller modes 2 and 3, -1 when zero) and clears the score and count rows.
 * @param duration time limit before scaling.
 * @param mode mode value stored in the status.
 * @param fragTagLimit frag tag limit.
 * @param otherLimit second score limit.
 * @param fragTagOn nonzero switches frag tag on.
 * @param teams nonzero switches team play on.
 * @param ctfOn nonzero switches capture the flag on.
 * @behavior Starts a fresh match status with the given time and score limits and mode switches. Scores and counts begin at zero.
 */
void Random_InitGameStatus(f32 duration, s32 mode, s32 fragTagLimit, s32 otherLimit,
                     s32 fragTagOn, s32 teams, s32 ctfOn) {
    s32 i;
    GameCounters()->m_FragTagLimit = fragTagLimit;
    GameCounters()->m_CTFPlayerWithFlag = 0;
    GameCounters()->otherLimit = otherLimit;
    GameCounters()->m_bFragTagOn = fragTagOn;
    GameCounters()->teams = teams;
    GameCounters()->m_bCTFOn = ctfOn;
    if ((u32)(g_gameSettings.controllerMode - 2) < 2) {
        GameCounters()->timeLimit = duration * 15.0f;
    } else {
        GameCounters()->timeLimit = duration * 900.0f;
    }
    GameCounters()->mask = 0xA00;
    GameCounters()->mode = mode;
    GameCounters()->elapsed = 0;
    for (i = 0; i < 5; i++) {
        GameCounters()->scores[i] = 0;
        GameCounters()->counts[i] = 0;
    }
    GameCounters()->round = 0;
    if (GameCounters()->timeLimit == 0.0f) {
        GameCounters()->timeLimit = -1.0f;
    }
}

/**
 * Gives the resource used for the stage transition: the level data's second value in controller mode 1, otherwise the selected level id.
 * @return the transition resource id.
 * @behavior Returns the resource the stage transition loads. It comes from the level data in controller mode 1 and from the selected level otherwise.
 */
s32 Random_GetStageTransitionResource(void) {
    return (g_gameSettings.controllerMode == 1 ? ((u16 *)Scene_GetBlLevelData(&g_world, g_selectedLevelId))[1] : g_selectedLevelId) * 10 + 3010;
}


/**
 * Tells whether a character may still be picked: the two unique characters are refused when an enabled player already uses them.
 * @param character character to test.
 * @param firstUniqueCharacter first character that may appear only once.
 * @param secondUniqueCharacter second character that may appear only once.
 * @return 1 when the character is available, otherwise 0.
 */
static inline s32 characterAvailable(s32 character, s32 firstUniqueCharacter, s32 secondUniqueCharacter) {
    s32 available;
    s32 i;
    Shared_PlayerSettingsRecord *players = g_playerSettings;
    if (character == firstUniqueCharacter || character == secondUniqueCharacter) {
        for (available = 1, i = 0; i < 8; i++) {
            if (players[i].enabled && players[i].character == character) {
                available = 0;
            }
        }
    } else {
        available = 1;
    }
    return available;
}

/**
 * Picks a random character from 0 to 10 that is still available.
 * @return the chosen character.
 * @behavior Returns a random character index that no other player has taken yet.
 */
s32 Random_ChooseRandomCharacter(void) {
    s32 character;
    do {
        character = Graphu64_NextRandom() % 11;
    } while (!characterAvailable(character, 0, 5));
    return character;
}
