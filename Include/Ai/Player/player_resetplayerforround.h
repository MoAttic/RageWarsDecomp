#ifndef AI_PLAYER_PLAYER_RESETPLAYERFORROUND_H
#define AI_PLAYER_PLAYER_RESETPLAYERFORROUND_H
#include "types.h"

struct Player;
void Player_InitActorHudState(struct Player *actor);
struct RespawnPlayer;
void Player_ResetRespawnedPlayer(struct RespawnPlayer *player);
#endif
