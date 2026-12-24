#ifndef FRONTEND_SYMBOLS_H
#define FRONTEND_SYMBOLS_H
#include "Engine/lighting.h"
#include "Engine/Unicol/unicol.h"
#include "Ai/nav_symbols.h"
#include "Ai/ai_shared_symbols.h"
#include "Engine/Instance/gobjinst.h"
#include "Ai/player_symbols.h"
#include "types.h"
#include "Common/ccollisioninfo2_t.h"
struct CollisionInfoSlot;
/**
 * A 32 byte slot holding one collision response.
 * @behavior Sweeps MUST write only the response.
 */
typedef struct CollisionInfoSlot {
    /** Collision response. @behavior MUST be filled by a sweep. */
    CCollisionInfo2_t info;
    /** Bytes no code reads. @behavior Readers MUST NOT depend on them. */
    u8 unusedAfterInfo[4];
} CollisionInfoSlot;
extern struct CollisionInfoSlot g_particleCollisionProbeResult[17];
#if (defined(VERSION_US))
extern struct CollisionInfoSlot g_collisionInfoSlotsB[17];
extern s32 g_globalGameplayFlags[];
#endif
#endif
extern char g_ResourcesEncodedWords[];
