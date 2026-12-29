#include "Ui/XFiles/x_plus.h"
#include "Common/level_goal.h"
#include "Common/player_join_requests.h"
#include "Frontend/frontend.h"
#include "XFiles/x_plus.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Frontend/random.h"

/* unit RANDOM_SETUPRANDOMTEAMS.CPP */
/**
 * Seats a preset opponent in the highest player slot that is not already enabled.
 * @behavior Sets the slot locked, enabled and numbered, resolves the character (a random one for byte value 20) and team (random for 3, capped at 2), copies the rank and writes the character's display name into the slot.
 * @param request three bytes: character index plus one, team (0 to 3) and rank.
 * @return the slot used.
 * @bug When slots 1 to 7 are all enabled the search ends at slot 0 and overwrites it, so the -1 result is never returned.
 */
s32 Random_AddStageOpponent(u8 *request) {
    s32 i;
    s32 kind;
    s32 team;
    u8 *name;
    s32 result;
    PlayerSettings *player;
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
        player->computer = 1;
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
            player->difficulty = Graphu64_NextRandom() % 3;
        } else {
            player->difficulty = team;
        }
        if ((u8)player->difficulty >= 3) {
            player->difficulty = 2;
        }
        player->variant = (u8)player->difficulty;
        player->team = request[2];
        switch (player->character) {
        case 15:
            name = joinName15();
            break;
        case 16:
            name = joinName16();
            break;
        default:
            name = joinTeamName((u8)player->difficulty * 17 + Key_FindKeyIndex(player->character));
            break;
        }
        XPlus_CopyString((u8 *)player->name, name);
        result = i;
    }
    return result;
}

/**
 * Sets up a random attract mode match of two to four players.
 * @behavior Disables all eight slots, then fills slots from 4 with characters shuffled from a set of four, random variants and names; one, two or four seats are left unlocked and the rest locked. Sets the game mode fields and a level goal of kind 2 with a random arena.
 */
void Random_SetupRandomTeams(void) {
    s32 characters[4];
    s32 arenas[4];
    LevelGoal *levelGoal;
    s32 i, firstIndex, secondIndex, swappedCharacter;
    s32 playerCount, unlockedCount;
    PlayerSettings *player;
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
        player->bossKind = 0;
        player->active = 0;
        player->enabled = 0;
        player->computer = 0;
    }
    for (i = 0; i < unlockedCount; i++) {
        player = &game->playerSettings[4 + i];
        player->enabled = 1;
        player->character = characters[i];
        player->computer = 0;
        player->difficulty = 2;
        player->variant = Graphu64_NextRandom() % 3;
        XPlus_CopyString((u8 *)player->name, joinTeamName((s8)player->variant * 17 + Key_FindKeyIndex(player->character)));
    }
    for (i = 0; i < playerCount - unlockedCount; i++) {
        player = &game->playerSettings[4 + unlockedCount + i];
        player->enabled = 1;
        player->character = characters[i + unlockedCount];
        player->computer = 1;
        player->difficulty = 2;
        player->variant = Graphu64_NextRandom() % 3;
        XPlus_CopyString((u8 *)player->name, joinTeamName((s8)player->variant * 17 + Key_FindKeyIndex(player->character)));
    }
    for (i = 0; i < 8; i++) {
        player = &game->playerSettings[i];
        if (player->enabled == 1) {
            firstIndex = i;
        }
    }
    g_gameSettings.counters.transitionActive = 1;
    game->local = 1;
    game->maxPlayers = 8;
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
 * Posts a menu choice for whoever is waiting on the selection reply.
 * @behavior Sets g_selectionMessageReply.ready to 1 and writes the value to the word before it.
 * @param value choice code to post.
 */
void Random_SetMenuChoiceResult(s32 value) {
    s32 *pair = &g_selectionMessageReply.ready;

    pair[0] = 1;
    pair[-1] = value;
}

/**
 * Records the stage chosen for the next match.
 * @behavior Writes second to g_selectedLevelId and first to the word immediately before it.
 * @param first companion value, such as the cup or category of the stage.
 * @param second level id of the stage.
 */
void Random_SetSelectedStage(s32 first, s32 second) {
    s32 *pair = &g_selectedLevelId;

    pair[0] = second;
    pair[-1] = first;
}

/**
 * Replaces every occurrence of a string within a text, in place.
 * @behavior Repeatedly finds the search string, rebuilds the text in a 200-byte stack buffer with the replacement and copies it back over the original, until no occurrence remains.
 * @param text NUL-terminated text to edit; MUST have room for the expanded result.
 * @param find NUL-terminated string to search for; SHOULD NOT be empty.
 * @param replacement NUL-terminated string written in place of each match; MUST NOT contain find.
 * @hazard Neither buffer is bounds checked: a result of 200 bytes or more overruns the stack, and a replacement that contains find never terminates.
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
 * Starts a frag tag match with its limits taken from the stage preset or from the menu settings.
 * @behavior Uses g_currentStagePreset when controllerMode is nonzero and the menu settings otherwise, initialises the match status with frag tag on and teams and capture the flag off, then starts the match transition with the stage transition resource.
 */
void Random_StartFragTagMatch(void) {
 Shared_Game *g=&g_gameSettings;
 if(g->controllerMode != 0) Random_InitGameStatus((f32)g_currentStagePreset->time,0,g_currentStagePreset->score,g_currentStagePreset->other,1,0,0);
 else Random_InitGameStatus((f32)g->laps,0,g->trialScore,g->trialOther,1,0,0);
 Match_StartMatchTransition(&g_gameSession,Random_GetStageTransitionResource());
}

/**
 * Starts a capture the flag match with its limits taken from the stage preset or from the menu settings.
 * @behavior Uses g_currentStagePreset when controllerMode is nonzero and the menu settings otherwise, initialises the match status with teams and capture the flag on, then starts the match transition with the stage transition resource.
 */
void Random_StartCaptureTheFlagMatch(void) {
 Shared_Game *g=&g_gameSettings;
 if(g->controllerMode != 0) Random_InitGameStatus((f32)g_currentStagePreset->time,0,g_currentStagePreset->score,g_currentStagePreset->other,0,1,1);
 else Random_InitGameStatus((f32)g->laps,0,g->trialScore,g->trialOther,0,1,1);
 Match_StartMatchTransition(&g_gameSession,Random_GetStageTransitionResource());
}

/**
 * Starts a team match with its limits taken from the stage preset or from the menu settings.
 * @behavior Uses g_currentStagePreset when controllerMode is nonzero and the menu settings otherwise, initialises the match status with team play on, then starts the match transition with the stage transition resource.
 */
void Random_StartTeamMatch(void) {
 Shared_Game *g=&g_gameSettings;
 if(g->controllerMode != 0) Random_InitGameStatus((f32)g_currentStagePreset->time,g_currentStagePreset->limit,g_currentStagePreset->score,g_currentStagePreset->other,0,1,0);
 else Random_InitGameStatus((f32)g->laps,g_gameSettings.players,g->trialScore,g->trialOther,0,1,0);
 Match_StartMatchTransition(&g_gameSession,Random_GetStageTransitionResource());
}

/**
 * Starts an individual match with its limits taken from the stage preset or from the menu settings.
 * @behavior Uses g_currentStagePreset when controllerMode is nonzero and the menu settings otherwise, initialises the match status with frag tag, teams and capture the flag off, then starts the match transition with the stage transition resource.
 */
void Random_StartIndividualMatch(void) {
 Shared_Game *g=&g_gameSettings;
 if(g->controllerMode != 0) Random_InitGameStatus((f32)g_currentStagePreset->time,g_currentStagePreset->score,g_currentStagePreset->score,g_currentStagePreset->other,0,0,0);
 else Random_InitGameStatus((f32)g->laps,g_gameSettings.players,g->trialScore,g->trialOther,0,0,0);
 Match_StartMatchTransition(&g_gameSession,Random_GetStageTransitionResource());
}

/**
 * Gives the match status block held in the game settings.
 * @behavior Returns the address of g_gameSettings.counters. Changes no state.
 * @return the match status block.
 */
static inline CGameStatus *GameCounters(void) { return &g_gameSettings.counters; }
/**
 * Resets the match status block to the given limits and mode switches.
 * @behavior Writes the limits and switches to g_gameSettings.counters, sets the time limit to duration times 900 (15 in controller modes 2 and 3, -1 for zero), sets mask to 0xA00 and clears the elapsed time, round, flag carrier, scores and counts.
 * @param duration time limit before scaling; 0 means no limit.
 * @param mode value stored in the status mode field.
 * @param fragTagLimit frag tag limit.
 * @param otherLimit second score limit.
 * @param fragTagOn nonzero switches frag tag on.
 * @param teams nonzero switches team play on.
 * @param ctfOn nonzero switches capture the flag on.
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
 * Computes the resource id of the transition into the selected stage.
 * @behavior Returns 3010 plus ten times an index: the second halfword of the selected level's data in controller mode 1, and g_selectedLevelId otherwise. Changes no state.
 * @return the transition resource id.
 */
s32 Random_GetStageTransitionResource(void) {
    return (g_gameSettings.controllerMode == 1 ? ((u16 *)Scene_GetBlLevelData(&g_world, g_selectedLevelId))[1] : g_selectedLevelId) * 10 + 3010;
}


/**
 * Tells whether a character can be assigned without duplicating one of the two exclusive characters.
 * @behavior Scans the eight player slots only for an exclusive character; every other character is always available.
 * @param character character to test.
 * @param firstUniqueCharacter first character that only one enabled player may use.
 * @param secondUniqueCharacter second character that only one enabled player may use.
 * @return 1 when the character is available, otherwise 0.
 */
static inline s32 characterAvailable(s32 character, s32 firstUniqueCharacter, s32 secondUniqueCharacter) {
    s32 available;
    s32 i;
    PlayerSettings *players = g_playerSettings;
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
 * Picks a random character from the first eleven.
 * @behavior Draws random indices 0 to 10 until one is available. Characters 0 and 5 are rejected while an enabled player uses them; others may repeat.
 * @return the chosen character index.
 */
s32 Random_ChooseRandomCharacter(void) {
    s32 character;
    do {
        character = Graphu64_NextRandom() % 11;
    } while (!characterAvailable(character, 0, 5));
    return character;
}
