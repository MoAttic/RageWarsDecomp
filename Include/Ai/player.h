#ifndef AI_PLAYER_H
#define AI_PLAYER_H
#include "types.h"
#include "Common/vector.h"

struct Context;

extern void Player_SetPlayerResetPosition(void *actorObject, CVector3 *newResetPosition);
extern void Playerai_ResetPlayerControllers(struct Context *);
#include "Engine/Audio/voice.h"
#include "types.h"
extern void SoundVoicePool_Resume(struct SoundVoicePool *);
#endif

extern void Playerai_UpdateRoundEndWait(struct Player *player);
extern void Playerai_LoadActorModel(void *actor);
extern void Playerai_UpdateCharacterModel(void *actor);
extern void Playerai_UpdateModelBlend(void *actorView, void *bodyActor);
extern void Playerai_EndRound(void *roundContext);
