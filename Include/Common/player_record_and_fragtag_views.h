#ifndef COMMON_PLAYER_RECORD_AND_FRAGTAG_VIEWS_H
#define COMMON_PLAYER_RECORD_AND_FRAGTAG_VIEWS_H
struct ScreenRectangle;
#ifndef PLAYERAI_RECORD_AND_HUD_DECLARATIONS_H
#define PLAYERAI_RECORD_AND_HUD_DECLARATIONS_H
#include "types.h"
#include "Common/frag_tag_scores.h"
extern void *Playerai_ResetProfileState(void *actorObject);


extern float g_playerHudSprite1FCOffset;
extern float g_playerHudSprite1FBCenterScale;
extern float g_playerHudSprite1FBOffset;
extern float g_playerHudSprite201Offset;
extern float g_playerHudSprite201HeightScale;

struct Player;
extern int Playerai_SelectedWeaponUsesAmmo(struct Player *actor);









extern void *Playerai_GetEligiblePlayerByIndex(void *playerWorld, u32 eligiblePlayerIndex);

extern void Playerai_UpdateCountdown(void *player);

extern void Playerai_DrawHudSprite1FB(void *unusedPlayer, struct ScreenRectangle *viewport);









extern float g_playerJumpInputDelayLimit;

extern int Player_IsClockPaused(void);

extern float g_playerModelBlendRate;










struct Player;
extern void Playerai_UpdateHeldWeaponModel(struct Player *actor);



extern void Playerai_InitializeLivesAndRespawn(struct Player *player);





extern void Player_InitRecordDefaults(void * record);

extern void Playerai_ApplyDamageOverTime(struct Player *player, void *source);


extern int g_playerEyeMarkerAngle;

#endif
#endif
