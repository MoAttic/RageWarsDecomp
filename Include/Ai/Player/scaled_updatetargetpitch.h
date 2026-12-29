#ifndef AI_PLAYER_SCALED_UPDATETARGETPITCH_H
#define AI_PLAYER_SCALED_UPDATETARGETPITCH_H
#include "Ai/nav_symbols.h"
struct AiBehaviourTable;
struct AiController;
struct Brain;
struct Player;
struct AiController;
#include "Common/brain.h"
#include "Common/ai_behaviour_types.h"
#include "Common/sharedplayer.h"
struct Player;

void Playerai_ApplyProjectileStatus(void *playerObject, void *linkedActor, s32 statusArg, void *projectileEvent);

void Playerai_SetInheritedMotionFlags(void *player, void *source, s32 enabled);
#endif
