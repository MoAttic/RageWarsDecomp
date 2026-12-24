#ifndef COMMON_GROUP_H
#define COMMON_GROUP_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
struct CollisionSweepWork;

struct Group;

extern void Cinema_ClearPlaybackFlag(void);

extern void Cinema_RequestSequenceFade(void);

extern void Cinema_ClearPlaybackPauseState(void);

extern int Cinema_HasSequenceResource(void);

struct VectorPair;

struct Group;

extern int g_collisionSweepCount;

extern float g_cinemaSequenceTimeScale;

struct VectorPair;

struct CollisionSweepWork;

struct CCollisionInfo2_t;

extern s32 Cinema_HasSequenceEnded(void);

struct GameState;
/**
 * The busy and paused flags of the game state block.
 * @behavior The cinema MUST NOT advance while either flag is set.
 */
struct GameState {
    /** Nonzero while the game is busy. @behavior MUST be cleared after a restore. */
    s32 busy;
    /** Game state globals reached through their own symbols. @behavior Readers MUST NOT use this member. */
    char pad4[0x18B0];
    /** Nonzero while the game is paused. @behavior Sequences MUST wait while it is set. */
    s32 paused;
};

extern int Cinema_IsSequenceFlagTwoSet(void);

struct GameState;
typedef struct GameState GameState;

extern int Cinema_IsFadeAllowed(void);

extern void Cinema_EndSequence(void);

extern int g_cinemaLastUpdatedFrame;

extern void Cinema_SetPlaybackFlag(void);

extern int g_collisionPeakSweepCount;

#endif
