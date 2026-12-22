<!-- cakeunbake:generated, do not edit by hand -->

[Prev](nav.md) | [Up](../../Home.md) | [Next](player_updateplayercamera.md)

# player

Source: `Source/Ai/player.c`

## Data

### struct Position

```c
struct Position
```

No docblock yet.

### struct TravelTarget

```c
struct TravelTarget
```

No docblock yet.

### struct PlayerModelDefinition

```c
struct PlayerModelDefinition
```

No docblock yet.

## Functions

### Playerai_HandlePlayerDeath

```c
void Playerai_HandlePlayerDeath(struct Player *player, void *attacker, s32 damageFlags, s32 state);
```

No docblock yet.

### Player_ApplyPlayerDamage

```c
void Player_ApplyPlayerDamage(void *player, void *attacker, s32 amount, s32 damageFlags, s32 kind);
```

No docblock yet.

### Playerai_ApplyProjectileStatus

```c
void Playerai_ApplyProjectileStatus(void *playerObject, void *linkedActor, s32 statusArg, void *projectileEvent);
```

No docblock yet.

### Player_DrawRedMarkerPrism

```c
void Player_DrawRedMarkerPrism(PlayerMarkerPrismView *player, void *camera);
```

No docblock yet.

### Player_DrawPlayerModel

```c
void Player_DrawPlayerModel(void *player, void *camera);
```

No docblock yet.

### Player_DrawHeldWeapon

```c
void Player_DrawHeldWeapon(void *player, GameplayCamera *camera);
```

No docblock yet.

### Weapons_TargetShielded

```c
static inline s32 Weapons_TargetShielded(TargetLockTargetView *target);
```

No docblock yet.

### Playerai_CanLockTarget

```c
s32 Playerai_CanLockTarget(TargetLockAttackerView *attacker, TargetLockTargetView *target);
```

No docblock yet.

### Playerai_ComputeAimRotation

```c
CQuatern Playerai_ComputeAimRotation(DraftAimPlayer *player, DraftAimPlayer **target, CVector3 *targetPosition);
```

No docblock yet.

### aimAbs

```c
static inline f32 aimAbs(f32 value);
```

No docblock yet.

### Player_BuildAimMarkerMatrices

```c
void Player_BuildAimMarkerMatrices(SharedPlayer *player, CVector3 *target, CVector3 *normal);
```

No docblock yet.

### Playerai_UpdateAimAndLockMarker

```c
void Playerai_UpdateAimAndLockMarker(AimPlayer *player);
```

No docblock yet.

### Playerai_DrawProjectedAimIcon

```c
void Playerai_DrawProjectedAimIcon(View *view, CVector3 *point, s32 icon, f32 frame, f32 scale, f32 size);
```

No docblock yet.

### Playerai_DrawAimHud

```c
void Playerai_DrawAimHud(SharedPlayer *player, void *view);
```

No docblock yet.

### placePlayerLight

```c
static inline void placePlayerLight(struct Player *player, CDLight *light, f32 offsetZ, const f32 *heightScale, const f32 *radius);
```

No docblock yet.

### Player_UpdatePlayerEffectLights

```c
void Player_UpdatePlayerEffectLights(struct Player *player, void *actor);
```

No docblock yet.

### Playerai_DrawAmmoCounters

```c
void Playerai_DrawAmmoCounters(PowerHudPlayer *player, Shared_HudView *view);
```

No docblock yet.

### try_jump_Player_UpdateFlyMode

```c
static inline s32 try_jump_Player_UpdateFlyMode(SharedPlayer *player, BodyPlayerUpdateStandingState *body);
```

No docblock yet.

### Player_UpdateFlyMode

```c
void Player_UpdateFlyMode(void *player, void *bodyActor);
```

No docblock yet.

### Player_UpdateStandingState

```c
void Player_UpdateStandingState(SharedPlayer *player, BodyPlayerUpdateStandingState *body);
```

No docblock yet.

### Playerai_UpdateWalkingMovement

```c
void Playerai_UpdateWalkingMovement(void *playerContext, void *bodyContext);
```

No docblock yet.

### try_jump_Player_UpdateWadingState

```c
static inline s32 try_jump_Player_UpdateWadingState(SharedPlayer *player, BodyPlayerUpdateWadingState *body);
```

No docblock yet.

### Player_UpdateWadingState

```c
void Player_UpdateWadingState(SharedPlayer *player, BodyPlayerUpdateWadingState *body);
```

No docblock yet.

### Player_UpdateFloatingState

```c
void Player_UpdateFloatingState(SharedPlayer *player, BodyPlayerUpdateFloatingState *body);
```

No docblock yet.

### Player_UpdateSwimmingState

```c
void Player_UpdateSwimmingState(SharedPlayer *player, SharedPlayer *body);
```

No docblock yet.

### Playerai_ResetPlayerAfterDeath

```c
void Playerai_ResetPlayerAfterDeath(SharedPlayer *player, PlayerRespawnBodyView *body);
```

No docblock yet.

### Playerai_TryStartPlayerSequence

```c
void Playerai_TryStartPlayerSequence(PlayerSequenceActorView *playerActor, void *bodyActor, s32 sequenceType);
```

No docblock yet.

### Playerai_UpdateTravelSequence

```c
void Playerai_UpdateTravelSequence(Player *player, void *body);
```

No docblock yet.

### Playerai_UpdateMountedMovement

```c
void Playerai_UpdateMountedMovement(SharedPlayer *player, PlayerBodyPositionYawView *body);
```

No docblock yet.

### Playerai_UpdateHazardDamage

```c
void Playerai_UpdateHazardDamage(SharedPlayer *player);
```

No docblock yet.

### Playerai_UpdateTargetFacing

```c
void Playerai_UpdateTargetFacing(void *player, void *body);
```

No docblock yet.

### findModel

```c
static inline PlayerModelDefinition *findModel(s32 kind, s32 id);
```

No docblock yet.

### startHealth

```c
static inline s32 startHealth(Player *player);
```

No docblock yet.

### Playerai_InitializePlayerHealth

```c
void Playerai_InitializePlayerHealth(Player *player);
```

No docblock yet.

### Player_AllocPlayerList

```c
void Player_AllocPlayerList(PlayerList *list, int count);
```

Allocate and clear the player array and its per-player state blocks, linking each player to its block.

### Player_UpdateWorldPlayers

```c
void Player_UpdateWorldPlayers(struct WorldWeaponsUpdateWorldPlayers *world);
```

No docblock yet.

### Player_BuildPlayerOrientation

```c
void Player_BuildPlayerOrientation(Player *player, CQuatern *output);
```

No docblock yet.

### Player_BuildPlayerViewTransform

```c
void Player_BuildPlayerViewTransform(Player *player, f32 out[4][4]);
```

No docblock yet.

### Playerai_ApplyStun

```c
void Playerai_ApplyStun(SharedPlayer *player, f32 amount);
```

No docblock yet.

### Playerai_FindHighestScoringPlayerIndex

```c
s32 Playerai_FindHighestScoringPlayerIndex(struct CPlayerPool_t *game);
```

No docblock yet.

### Playerai_SelectCharacterSound

```c
s32 Playerai_SelectCharacterSound(struct Player *player, s32 baseSoundId);
```

Return the animation-table offset selected by the actor state.

### Playerai_DrawAimMarker

```c
void Playerai_DrawAimMarker(Player16C0 *player);
```

No docblock yet.

### Playerai_CreditDamageSource

```c
void Playerai_CreditDamageSource(TransientDamagePlayerView *damagedPlayer, TransientPlayerDamagePacket *damagePacket);
```

No docblock yet.

### Playerai_RotatePlayerPoseBuffers

```c
void Playerai_RotatePlayerPoseBuffers(struct CPlayerPool_t *playerPool);
```

No docblock yet.

### Playerai_UpdatePlayerRenderResources

```c
void Playerai_UpdatePlayerRenderResources(struct CPlayerPool_t *playerPool, void *world);
```

No docblock yet.

### Playerai_DrawPlayersForView

```c
void Playerai_DrawPlayersForView(void *world, void *view);
```

No docblock yet.

### Playerai_DrawViewPlayer

```c
void Playerai_DrawViewPlayer(void *world, void *view);
```

No docblock yet.

### Playerai_UpdateViewPlayerProjection

```c
void Playerai_UpdateViewPlayerProjection(void *roundContext, void *entity);
```

No docblock yet.

### Playerai_DrawViewMatchCountdown

```c
void Playerai_DrawViewMatchCountdown(void *roundContext, void *viewState);
```

No docblock yet.

### Playerai_GetFirstPlayer

```c
int Playerai_GetFirstPlayer(void *world);
```

No docblock yet.

### Playerai_FindTransientPlayer

```c
void *Playerai_FindTransientPlayer(struct Context *context);
```

No docblock yet.

### Playerai_FindNearestPlayer

```c
void *Playerai_FindNearestPlayer(void *world, CVector3 point);
```

Return the capacity for an item slot: the player's own value, or in mode 1 the base value plus the character's bonus.

### Playerai_FindNearestLivePlayer

```c
void *Playerai_FindNearestLivePlayer(struct Context *context, CVector3 position, void *excludedPlayer);
```

No docblock yet.

### Player_GetPlayerIndex

```c
s32 Player_GetPlayerIndex(void *world, unsigned int playerAddress);
```

No docblock yet.

### Playerai_FindPlayerByController

```c
void *Playerai_FindPlayerByController(char *object, s32 controllerAddress);
```

No docblock yet.

### Playerai_GetPlayerByIndex

```c
void *Playerai_GetPlayerByIndex(void *world, u32 playerIndex);
```

No docblock yet.

### Playerai_GetPlayerByViewIndex

```c
void *Playerai_GetPlayerByViewIndex(struct Context *context, u32 viewPlayerIndex);
```

No docblock yet.

### Playerai_BeginRoundEnd

```c
int Playerai_BeginRoundEnd(char *forcePlayerList);
```

No docblock yet.

### Playerai_EndRound

```c
void Playerai_EndRound(void *roundContext);
```

No docblock yet.

### Playerai_FindPlayerWithMarker

```c
void *Playerai_FindPlayerWithMarker(char *object);
```

Find the first linked record whose nested flags include either type marker.

### Playerai_ResetPlayerControllers

```c
void Playerai_ResetPlayerControllers(struct Context *object);
```

No docblock yet.

### Playerai_SetAllPlayerTimeScales

```c
void Playerai_SetAllPlayerTimeScales(char *object, f32 timeScale);
```

No docblock yet.

### Playerai_CountLocalActivePlayers

```c
s32 Playerai_CountLocalActivePlayers(struct Context *context);
```

No docblock yet.

### Playerai_SetTrackedRecordValue

```c
void Playerai_SetTrackedRecordValue(TrackedRecordValueView *record, int newValue);
```

No docblock yet.

### Playerai_StopActiveEffect

```c
void Playerai_StopActiveEffect(Shared_Effect *effect);
```

No docblock yet.

### Playerai_UpdateHeldWeaponPose

```c
void Playerai_UpdateHeldWeaponPose(void *player);
```

No docblock yet.

### Playerai_GetSequenceFade

```c
f32 Playerai_GetSequenceFade(PlayerSequenceFadeView *rampState);
```

No docblock yet.

### Playerai_GetWeaponFireMode

```c
s32 Playerai_GetWeaponFireMode(AimPlayer *aimPlayer, s32 weaponId);
```

No docblock yet.

### Playerai_GetWeaponClassId

```c
s32 Playerai_GetWeaponClassId(Player *player, s32 weaponId);
```

No docblock yet.

### Playerai_GetWeaponAmmo

```c
s32 Playerai_GetWeaponAmmo(void *actor, s32 weaponId);
```

No docblock yet.

### Playerai_GetSelectedAmmoIcon

```c
s32 Playerai_GetSelectedAmmoIcon(void *player);
```

No docblock yet.

### Player_GetMaxHealth

```c
s32 Player_GetMaxHealth(void *player);
```

No docblock yet.

### Player_GetAmmoCapacity

```c
int Player_GetAmmoCapacity(PlayerWeaponsGetAmmoCapacity *player, int slot);
```

No docblock yet.

### Playerai_IsHealthBelowThreshold

```c
int Playerai_IsHealthBelowThreshold(struct SharedPlayer *object, s32 choiceId);
```

Report whether the signed word is below 0x6400.

### Playerai_GetObjectOwnerHeight

```c
f32 Playerai_GetObjectOwnerHeight(void *actorObject);
```

No docblock yet.

### Playerai_GetDefinedActorHeight

```c
f32 Playerai_GetDefinedActorHeight(LevelActor *actor);
```

No docblock yet.

### Playerai_SetPositionAndFloor

```c
int Playerai_SetPositionAndFloor(void *player, void *newPosition);
```

No docblock yet.

### Playerai_StartPrimaryAttachedSound

```c
void Playerai_StartPrimaryAttachedSound(Player *actor, s32 soundId);
```

No docblock yet.

### Playerai_StopPrimaryAttachedSound

```c
void Playerai_StopPrimaryAttachedSound(void *player);
```

No docblock yet.

### Playerai_StartSecondaryAttachedSound

```c
void Playerai_StartSecondaryAttachedSound(Player *actor, s32 soundId);
```

No docblock yet.

### Playerai_StopSecondaryAttachedSound

```c
void Playerai_StopSecondaryAttachedSound(void *player);
```

No docblock yet.

### Playerai_StartTransitionState

```c
void Playerai_StartTransitionState(void *player, s32 transitionParameter);
```

No docblock yet.

### Player_SetPlayerResetPosition

```c
void Player_SetPlayerResetPosition(void *actorObject, CVector3 *newResetPosition);
```

No docblock yet.

### Player_TransformPointByViewOrOwnerMatrix

```c
void Player_TransformPointByViewOrOwnerMatrix(void *player, CVector3 *point);
```

No docblock yet.

### Playerai_AddCappedEventCounter

```c
void Playerai_AddCappedEventCounter(void *player, s32 increment);
```

No docblock yet.

### Player_GetPlayerViewTranslation

```c
void Player_GetPlayerViewTranslation(void *player, f32 *origin);
```

No docblock yet.

### Playerai_IsPlayerInactive

```c
int Playerai_IsPlayerInactive(struct SharedPlayer *player);
```

Report whether the word is zero.

### Playerai_IsAlternateFireHeld

```c
int Playerai_IsAlternateFireHeld(struct SharedPlayer *object);
```

Return the word0.

### Player_ReleasePlayerParticleEmitters

```c
void Player_ReleasePlayerParticleEmitters(s32 actor);
```

No docblock yet.

### buildForceMarkerTransform

```c
static inline void buildForceMarkerTransform(Player *player, s32 attract, CVector3 *normal);
```

No docblock yet.

### Playerai_ToggleForceMarker

```c
void Playerai_ToggleForceMarker(Player *player, s32 attract);
```

No docblock yet.

### Playerai_FindNearestForceMarker

```c
void *Playerai_FindNearestForceMarker(ForcePlayerList *forcePlayerList, void *position);
```

No docblock yet.

### Playerai_BuildForceMarkerTransform

```c
void Playerai_BuildForceMarkerTransform(char *actorView, s32 markerContext, CVector3 *direction);
```

No docblock yet.

### Playerai_HasForceMarker

```c
int Playerai_HasForceMarker(char *object);
```

Report whether the floating fieldC is positive.

### Playerai_DrawForceMarker

```c
void Playerai_DrawForceMarker(char *player);
```

No docblock yet.

### Playerai_ClearDamageTimers

```c
void Playerai_ClearDamageTimers(s32 player);
```

No docblock yet.

### Playerai_ResetDamageTimers

```c
void Playerai_ResetDamageTimers(s32 playerAddress);
```

No docblock yet.

### Playerai_StartDamageTimer

```c
void Playerai_StartDamageTimer(PlayerEffectTimerSet *obj, float target, float rate, int kind, int tag);
```

No docblock yet.

### Playerai_UpdateReactionReserve

```c
void Playerai_UpdateReactionReserve(void *player);
```

No docblock yet.

### Playerai_AddReactionReserve

```c
void Playerai_AddReactionReserve(void *actorObject, f32 amount, void *source);
```

No docblock yet.

### Player_StartSourceEffect

```c
void Player_StartSourceEffect(void *actor, void *effectSource);
```

Start the actor effect and attach optional source-specific resources; the European cartridges pick each resource from a per-language table.

### Playerai_UpdateDelayedDamage

```c
void Playerai_UpdateDelayedDamage(void *player);
```

No docblock yet.

### Playerai_HasActiveView

```c
int Playerai_HasActiveView(void *object);
```

Report whether the nested pointer's word is nonzero.

### Player_IsClockPaused

```c
int Player_IsClockPaused(void);
```

Report whether the global state word is nonzero.

### Playerai_LoadActorModel

```c
void Playerai_LoadActorModel(void *actor);
```

No docblock yet.

### Playerai_UpdateCharacterModel

```c
void Playerai_UpdateCharacterModel(void *actor);
```

No docblock yet.

### Playerai_UpdateHeldWeaponModel

```c
void Playerai_UpdateHeldWeaponModel(Player *actor);
```

No docblock yet.

### Playerai_DrawCachedModelAndShadow

```c
void Playerai_DrawCachedModelAndShadow(void *actorIn, s32 shadowMode);
```

No docblock yet.

### Playerai_SetInheritedMotionFlags

```c
void Playerai_SetInheritedMotionFlags(void *player, void *source, s32 enabled);
```

No docblock yet.

### Playerai_ApplyDamageOverTime

```c
void Playerai_ApplyDamageOverTime(Player *player, void *source);
```

No docblock yet.

### Playerai_SelectedWeaponUsesAmmo

```c
int Playerai_SelectedWeaponUsesAmmo(Player *actor);
```

No docblock yet.

### Playerai_NoopDamageSourceCallback_de

```c
void Playerai_NoopDamageSourceCallback_de(void *player, void *damageSource);
```

Perform the no-op callback.

### Playerai_ApplyPeriodicDamage

```c
void Playerai_ApplyPeriodicDamage(void *player, s32 damageSource, s32 period, s32 kind);
```

No docblock yet.

### getEye

```c
static inline void getEye(Player1680 *player, CVector3 *pos);
```

Set up a player's starting lives from the game mode and character, then reset its respawn state.

### getYaw

```c
static inline float getYaw(void);
```

No docblock yet.

### Playerai_ApplyPeriodicHazardDamage

```c
void Playerai_ApplyPeriodicHazardDamage(s32 player, s32 damageSource);
```

No docblock yet.

### Playerai_UpdateModelBlend

```c
void Playerai_UpdateModelBlend(void *actorView, void *bodyActor);
```

No docblock yet.

### Playerai_UpdateCountdown

```c
void Playerai_UpdateCountdown(void *player);
```

No docblock yet.

### Playerai_InitializeLivesAndRespawn

```c
void Playerai_InitializeLivesAndRespawn(PlayerFragTagSelectionView *player);
```

No docblock yet.

### Playerai_DrawHudSprite1FC

```c
void Playerai_DrawHudSprite1FC(char *player, char *view);
```

No docblock yet.

### Playerai_DrawHudSprite1FB

```c
void Playerai_DrawHudSprite1FB(void *unusedPlayer, struct ScreenRectangle *viewport);
```

No docblock yet.

### Playerai_DrawHudSprite201

```c
void Playerai_DrawHudSprite201(char *player, char *view);
```

No docblock yet.

### Playerai_ResetProfileState

```c
void *Playerai_ResetProfileState(void *actorObject);
```

No docblock yet.

### Playerai_IsRoundEndState

```c
s32 Playerai_IsRoundEndState(void *actorObject);
```

No docblock yet.

### Playerai_BuildEyeMarkerTransform

```c
void Playerai_BuildEyeMarkerTransform(Player1680 *player);
```

No docblock yet.

### Playerai_GetEligiblePlayerByIndex

```c
void *Playerai_GetEligiblePlayerByIndex(void *playerWorld, u32 eligiblePlayerIndex);
```

No docblock yet.

### Playerai_ClearPlayerResetFlags

```c
void Playerai_ClearPlayerResetFlags(char *object);
```

No docblock yet.

### Playerai_ResetAllPlayerHealth

```c
void Playerai_ResetAllPlayerHealth(void *object);
```

No docblock yet.

### Playerai_CountEligiblePlayers

```c
s32 Playerai_CountEligiblePlayers(char *object);
```

No docblock yet.

### Playerai_CountActivePlayers

```c
s32 Playerai_CountActivePlayers(char *object);
```

No docblock yet.

### Player_InitRecordDefaults

```c
void Player_InitRecordDefaults(void *recordMemory);
```

No docblock yet.

### Playerai_TryEnterMotionFlagState

```c
s32 Playerai_TryEnterMotionFlagState(void *player, void *bodyActor);
```

No docblock yet.

### Playerai_TryEnterBodyFlagState

```c
s32 Playerai_TryEnterBodyFlagState(void *player, void *bodyActor);
```

No docblock yet.

### Player_TryStartJump

```c
s32 Player_TryStartJump(void *player, LevelActor *actor);
```

No docblock yet.

### Player_ReturnZeroStub

```c
int Player_ReturnZeroStub(void *player, void *actor, s32 *stateFlags);
```

Return zero.

### Player_ZeroBodyVelocity

```c
void Player_ZeroBodyVelocity(void *unusedPlayer, LevelActor *actor);
```

No docblock yet.

### Player_StartMovingOnStickInput

```c
void Player_StartMovingOnStickInput(struct SharedPlayer *player, void *bodyActor);
```

No docblock yet.

### Player_EmptyHandlerAfterStartMovingOnStickInput_de

```c
void Player_EmptyHandlerAfterStartMovingOnStickInput_de(void);
```

No docblock yet.

### Player_EmptyHandlerBeforeUpdateGroundMoveState_de

```c
void Player_EmptyHandlerBeforeUpdateGroundMoveState_de(void);
```

No docblock yet.

### Player_UpdateGroundMoveState

```c
void Player_UpdateGroundMoveState(struct SharedPlayer *player, void *bodyActor);
```

No docblock yet.

### Player_BeginJump

```c
void Player_BeginJump(Player *player, void *bodyActor);
```

No docblock yet.

### Player_UpdateJumpAscent

```c
void Player_UpdateJumpAscent(void *player, LevelActor *actor);
```

No docblock yet.

### Player_UpdateJumpAirMotion

```c
void Player_UpdateJumpAirMotion(void *player, void *body);
```

No docblock yet.

### Player_BeginLateralLeap

```c
void Player_BeginLateralLeap(void *movementState, void *actorMotion);
```

No docblock yet.

### Player_UpdateLateralLeap

```c
void Player_UpdateLateralLeap(void *player, LevelActor *actor);
```

No docblock yet.

### Player_UpdateLeapMotion

```c
void Player_UpdateLeapMotion(s32 player, s32 body);
```

No docblock yet.

### Player_ClearGlobalFlagBit

```c
void Player_ClearGlobalFlagBit(void);
```

No docblock yet.

### Player_AbsorbImpact

```c
void Player_AbsorbImpact(void *player, LevelActor *actor);
```

No docblock yet.

### Player_DampMotion

```c
void Player_DampMotion(void *actorState, void *levelActor);
```

Scales the floats of the first object and the float of the second by g_playerMotionDamping.

### Player_UpdateFloatPose

```c
void Player_UpdateFloatPose(void *playerState, LevelActor *actor);
```

No docblock yet.

### Player_ResetMovementInput

```c
void Player_ResetMovementInput(void *motionPlayerState, LevelActor *actor);
```

No docblock yet.

### Player_ResetObjectVelocity

```c
void Player_ResetObjectVelocity(void *ownerActor, void *object);
```

No docblock yet.

### Player_EmptyHandlerAfterResetObjectVelocity_de

```c
void Player_EmptyHandlerAfterResetObjectVelocity_de(void);
```

Perform no operation.

### Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de

```c
void Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de(void);
```

Perform no operation.

### Player_AimPreviousPositionAtReset

```c
void Player_AimPreviousPositionAtReset(void *aimPlayerState);
```

No docblock yet.

### Player_EmptyHandlerAfterAimPreviousPositionAtReset_de

```c
void Player_EmptyHandlerAfterAimPreviousPositionAtReset_de(void);
```

No docblock yet.

### Player_ResetStunAndReleaseHandles

```c
void Player_ResetStunAndReleaseHandles(void *widget);
```

No docblock yet.

### Player_EmptyHandlerAfterResetStunAndReleaseHandles_de

```c
void Player_EmptyHandlerAfterResetStunAndReleaseHandles_de(void);
```

No docblock yet.

### Player_ResetStunFlags

```c
void Player_ResetStunFlags(void *actorState);
```

Reset two object fields and replace the control word's mode bit.

### Player_EmptyHandlerAfterResetStunFlags_de

```c
void Player_EmptyHandlerAfterResetStunFlags_de(void);
```

Perform the no-op callback.

### Playerai_BeginRoundEndWait

```c
void Playerai_BeginRoundEndWait(Player *widget);
```

No docblock yet.

### Playerai_UpdateRoundEndWait

```c
void Playerai_UpdateRoundEndWait(Player *player);
```

No docblock yet.

### Playerai_NoopRoundEndWaitFirst_de

```c
void Playerai_NoopRoundEndWaitFirst_de(void);
```

No docblock yet.

### Playerai_NoopRoundEndWaitSecond_de

```c
void Playerai_NoopRoundEndWaitSecond_de(void);
```

No docblock yet.

### Playerai_UpdateRoundEndViewAngles

```c
void Playerai_UpdateRoundEndViewAngles(s32 player, s32 body);
```

No docblock yet.

### Playerai_NoopRoundEndViewAngles_de

```c
void Playerai_NoopRoundEndViewAngles_de(void);
```

Perform no operation.

### Playerai_UpdateShortSequenceWait

```c
void Playerai_UpdateShortSequenceWait(void *player);
```

No docblock yet.

### Playerai_NoopBastilleSquatStart

```c
void Playerai_NoopBastilleSquatStart(void);
```

No docblock yet.

### Playerai_NoopBastilleSquatUpdate

```c
void Playerai_NoopBastilleSquatUpdate(void);
```

No docblock yet.

### Playerai_SetRunEndFlag

```c
void Playerai_SetRunEndFlag(struct SharedPlayer *player);
```

Set bit 0x20 in the wordC.

### Playerai_UpdateRunEndTransition

```c
void Playerai_UpdateRunEndTransition(void *runEndPlayer);
```

No docblock yet.

### Playerai_RequestLifeRegenerationTrack

```c
void Playerai_RequestLifeRegenerationTrack(s32 requestValue);
```

No docblock yet.

### Playerai_UpdateSequenceWait

```c
void Playerai_UpdateSequenceWait(void *player);
```

No docblock yet.

### Playerai_StartGroundDeathSequence

```c
void Playerai_StartGroundDeathSequence(void *player, void *body);
```

No docblock yet.

### Playerai_ApplyLinkedProjectileStatus

```c
void Playerai_ApplyLinkedProjectileStatus(void *linkedActor, s32 statusArg, s32 projectileEvent);
```

No docblock yet.

### Playerai_ResetControllerMotion

```c
void Playerai_ResetControllerMotion(void *player);
```

No docblock yet.

### Playerai_HasWeaponClassType

```c
s32 Playerai_HasWeaponClassType(Player *player, s32 weaponId, s32 classType);
```

No docblock yet.

### Playerai_ProbeCollisionAdjustedPosition

```c
s32 Playerai_ProbeCollisionAdjustedPosition(LevelActor *actor, CVector3 *position);
```

No docblock yet.

### Playerai_SumActivePlayerDistances

```c
f32 Playerai_SumActivePlayerDistances(void *roundContext, f32 *position);
```

No docblock yet.

### Playerai_IsStateThreeUpperAnimationGroup

```c
s32 Playerai_IsStateThreeUpperAnimationGroup(struct SharedPlayer *player);
```

No docblock yet.

### Playerai_IsStateThreeLowerAnimationGroup

```c
s32 Playerai_IsStateThreeLowerAnimationGroup(struct SharedPlayer *player);
```

No docblock yet.

### Playerai_IsStateFifteen

```c
int Playerai_IsStateFifteen(struct SharedPlayer *player);
```

No docblock yet.

### Playerai_RecoverOutOfBoundsActor

```c
void Playerai_RecoverOutOfBoundsActor(Player *player, LevelActor *actor);
```

No docblock yet.

### Playerai_GetImpactSoundEnabled

```c
u8 Playerai_GetImpactSoundEnabled(s32 soundContext, s32 soundId);
```

No docblock yet.

### Playerai_UpdateOffsetMarker

```c
void Playerai_UpdateOffsetMarker(Player *actor, CDLight **slot, s32 kind, f32 distance);
```

No docblock yet.

### Playerai_ReleaseMarkerSlot

```c
void Playerai_ReleaseMarkerSlot(void *ownerActor, s32 *markerSlot);
```

No docblock yet.

### Playerai_HasWeaponModeFlag

```c
int Playerai_HasWeaponModeFlag(short id, int mode);
```

No docblock yet.

### Playerai_EmptyImpactSoundHook

```c
void Playerai_EmptyImpactSoundHook(void);
```

No docblock yet.

### Playerai_ToggleActionFlagMode

```c
void Playerai_ToggleActionFlagMode(Player *player);
```

No docblock yet.

### Playerai_SelectAlternateWeapon

```c
void Playerai_SelectAlternateWeapon(Player *player);
```

No docblock yet.

### Playerai_UpdateSurfaceHeightEffect

```c
void Playerai_UpdateSurfaceHeightEffect(void *surface, CVector3 *position);
```

No docblock yet.

### Playerai_EmptySurfaceHeightEffectHook

```c
void Playerai_EmptySurfaceHeightEffectHook(void);
```

Perform no work for callers.

### Playerai_PlayerHasAmmoForWeapon

```c
s32 Playerai_PlayerHasAmmoForWeapon(void *player, s32 requestedWeaponType);
```

Test whether an actor satisfies the condition selected by an entry type.

### Playerai_ReturnZero

```c
int Playerai_ReturnZero(void);
```

No docblock yet.

### Playerai_TryEnterLandedState

```c
s32 Playerai_TryEnterLandedState(void *player, LevelActor *actor);
```

No docblock yet.

### Playerai_SelectMovementAnimation

```c
void Playerai_SelectMovementAnimation(Player *object);
```

Update the object's state code from identity, mode, and height bounds.

### Playerai_EmptyMovementAnimationHook

```c
void Playerai_EmptyMovementAnimationHook(void);
```

Empty adjacent entry point included in Playerai_SelectMovementAnimation's Splat span.

### Playerai_AdvanceCurrentRunEndState

```c
void Playerai_AdvanceCurrentRunEndState(void);
```

No docblock yet.

### Playerai_UpdateStoredRunEndPlayer

```c
void Playerai_UpdateStoredRunEndPlayer(void);
```

No docblock yet.

### Playerai_ResetMotionAndSelectIdleAnimation

```c
void Playerai_ResetMotionAndSelectIdleAnimation(Player *player);
```

No docblock yet.

### Playerai_ReleasePlayerResource

```c
void Playerai_ReleasePlayerResource(ResourceLoadState *resourceLoadState);
```

No docblock yet.

### Playerai_EmptyPlayerResourceHook

```c
void Playerai_EmptyPlayerResourceHook(void);
```

Preserve the empty hook.

### Playerai_RespawnFragTagPlayer

```c
void Playerai_RespawnFragTagPlayer(void *player);
```

No docblock yet.

### Playerai_CountTrailingSpaces

```c
s32 Playerai_CountTrailingSpaces(s32 textAddress, s32 length);
```

No docblock yet.

---

## Related

- Uses: [roam](../../Include/Ai/Nav/roam.md), [player_updatefragtagselection_data_player_updatefragtagselection_data](../../Include/Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.md), [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [playerai_updatedelayeddamage__player](../../Include/Ai/playerai_updatedelayeddamage__player.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [output](../../Include/Common/output.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_action_and_pose_views](../../Include/Common/player_action_and_pose_views.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [track_spline](../../Include/Common/track_spline.md), [audio](../../Include/Engine/Audio/audio.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [player_updatefragtagselection_data](../../Include/Gfx/player_updatefragtagselection_data.md), [pak_load](../../Include/Menu/pak_load.md), [shared_reactioninteraction](../../Include/Render/shared_reactioninteraction.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [cbarrel](cbarrel.md), [cteamselect](cteamselect.md), [player_updateplayercamera](player_updateplayercamera.md), [instcol](../Engine/Unicol/instcol.md), [contpad](../Engine/contpad.md), [gregion](../Engine/gregion.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
