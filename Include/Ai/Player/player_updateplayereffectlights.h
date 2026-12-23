#ifndef AI_PLAYER_PLAYER_UPDATEPLAYEREFFECTLIGHTS_H
#define AI_PLAYER_PLAYER_UPDATEPLAYEREFFECTLIGHTS_H
#include "Common/aiprofile.h"
struct Player;
void Playerai_DrawAimHud(struct Player *player, void *view);
extern void Player_UpdatePlayerEffectLights(struct Player *player, void *actor);

#endif
