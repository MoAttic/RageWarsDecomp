#ifndef COMMON_SESSION_STATE_H
#define COMMON_SESSION_STATE_H
#include "types.h"

struct CMenu_t;
/**
 * @behavior Head of the on-screen message list that stores the first menu node, a flag and the list rotation.
 */
typedef struct MessageList {
    struct CMenu_t *head;
    char pad04[0x10 - 0x4];
    s32 flag;
    s16 rotation; /* 0x14 */
} MessageList;

/**
 * @behavior Roster record of one player slot that exposes the active flag at offset 0x78 and the team byte at offset 0x92.
 */
typedef struct RosterEntry {
    char pad0[0x78];
    u8 active;
    char pad79[0x92 - 0x79];
    u8 team;
    char pad93[0x96 - 0x93];
} RosterEntry;

/**
 * @behavior Session settings block that holds the trial kind, an allowed flag and a roster of eight player entries.
 */
typedef struct Settings580 {
    char pad0[0xD];
    u8 trialKind;
    char padE[0x1D - 0xE];
    u8 allowed;
    char pad1E[0xD0 - 0x1E];
    RosterEntry roster[8];
} Settings580;

struct GameRules;
typedef struct GameRules GameRules;
/**
 * @behavior Rules and running match state inside the owning GameSession, including time and score limits, team points, rounds and the human won flag.
 */
struct GameRules {
    char pad0[0x14];
    f32 timeLimit;
    s32 scoreLimit;
    s32 locked;
    char pad20[0x24 - 0x20];
    s32 teams;
    char pad28[0x40 - 0x28];
    s32 teamPoints[5];
    s32 sudden;
    s32 totalScoreTarget;
    char pad5C[0x78 - 0x5C];
    s32 teamRule;
    s32 pointTarget;
    char pad80[0x98 - 0x80];
    s32 lastStanding;
    s32 rounds;
    char padA0[0xA8 - 0xA0];
    s32 humanWon;
};
struct GameSessionState;
typedef struct GameSessionState GameSessionState;
/**
 * @behavior Game session record that combines the message list, session settings and match rules at their measured offsets.
 */
struct GameSessionState {
    MessageList messages;
    char pad18[0xCAC - sizeof(MessageList)];
    Settings580 settings;
    char pad122C[0x1278 - 0x122C];
    char padClockPaused[4]; /* GameSession.clockPaused owns this word. */
    char pad127C[0x1284 - 0x127C];
    GameRules rules[1];
};
#endif
