<!-- cakeunbake:generated, do not edit by hand -->

[Prev](achieve.md) | [Up](../Home.md) | [Next](extra_options_menu.md)

# ai

Source: `Source/ai.c`

## Data

None.

## Functions

### Player_DrawTintedPlayer

```c
void Player_DrawTintedPlayer(LevelActor *actor, s32 animationContext, struct Draw *draw);
```

No docblock yet.

### Playerai_UpdateDamageTimers

```c
void Playerai_UpdateDamageTimers(void *actor);
```

No docblock yet.

### Player_TransferRandomInventoryItems

```c
void Player_TransferRandomInventoryItems(Inventory *inventory, Receiver *receiver);
```

No docblock yet.

### max_ammo

```c
static inline s32 max_ammo(SharedPlayer *player, s32 type);
```

No docblock yet.

### Player_GiveAmmoWithMessage

```c
void Player_GiveAmmoWithMessage(SharedPlayer *player, s32 type, s32 amount);
```

No docblock yet.

### Player_DrainReserveAndDamage

```c
void Player_DrainReserveAndDamage(void *actor, f32 amount, void *damageSource);
```

No docblock yet.

### Player_AddImpulse

```c
void Player_AddImpulse(void *actorView, f32 amount);
```

Adds the argument scaled by g_playerImpulseScale to the object's float and sets bit 0x2000 in its word.

### Playerai_PostMessageHistoryEntry

```c
void Playerai_PostMessageHistoryEntry(void *player, u8 *message, f32 size);
```

No docblock yet.

### Player_ReturnOne

```c
int Player_ReturnOne(void);
```

No docblock yet.

### Playerai_BeginHeldAlternateFire

```c
void Playerai_BeginHeldAlternateFire(struct SharedPlayer *actor);
```

No docblock yet.

### Playerai_EndHeldAlternateFire

```c
void Playerai_EndHeldAlternateFire(void *actor);
```

No docblock yet.

### Playerai_FindHighestScoringOtherPlayer

```c
void *Playerai_FindHighestScoringOtherPlayer(Context *context);
```

Return the linked record with the greatest eight-slot score excluding itself.

### Playerai_GetPlayerCount

```c
int Playerai_GetPlayerCount(void);
```

Read the global word.

### Playerai_UpdateGroundDeathSequenceWait

```c
void Playerai_UpdateGroundDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartViewSavingDrowningDeathSequence

```c
void Playerai_StartViewSavingDrowningDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateDrowningDeathSequenceWait

```c
void Playerai_UpdateDrowningDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartQuicksandDeathSequence

```c
void Playerai_StartQuicksandDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateQuicksandDeathSequenceWait

```c
void Playerai_UpdateQuicksandDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartLavaDeathSequence

```c
void Playerai_StartLavaDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateLavaDeathSequenceWait

```c
void Playerai_UpdateLavaDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartExplosiveDeathSequence

```c
void Playerai_StartExplosiveDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateExplosiveDeathSequenceWait

```c
void Playerai_UpdateExplosiveDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartDisabledCrawlDeathSequence

```c
void Playerai_StartDisabledCrawlDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateCrawlDeathSequenceWait

```c
void Playerai_UpdateCrawlDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartRunningDeathSequence

```c
void Playerai_StartRunningDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateRunningDeathSequenceWait

```c
void Playerai_UpdateRunningDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartBackwardMovingDeathSequence

```c
void Playerai_StartBackwardMovingDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateBackwardMovingDeathSequenceWait

```c
void Playerai_UpdateBackwardMovingDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartClimbingDeathSequence

```c
void Playerai_StartClimbingDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateClimbingDeathSequenceWait

```c
void Playerai_UpdateClimbingDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartFallingDeathSequence

```c
void Playerai_StartFallingDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateFallingDeathSequenceWait

```c
void Playerai_UpdateFallingDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartPrimagenDeathSequence

```c
void Playerai_StartPrimagenDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdatePrimagenDeathSequenceWait

```c
void Playerai_UpdatePrimagenDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartImpalementDeathSequence

```c
void Playerai_StartImpalementDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateImpalementDeathSequenceWait

```c
void Playerai_UpdateImpalementDeathSequenceWait(void *sequencePlayer);
```

No docblock yet.

### Playerai_StartChestbursterDeathSequence

```c
void Playerai_StartChestbursterDeathSequence(void *player, void *sequenceActor);
```

No docblock yet.

### Playerai_UpdateChestbursterDeathSequenceWait

```c
void Playerai_UpdateChestbursterDeathSequenceWait(void *sequencePlayer);
```

Thin wrapper around Playerai_UpdateSequenceWait.

### Playerai_StartSwimmingChestbursterDeathSequence

```c
void Playerai_StartSwimmingChestbursterDeathSequence(void *player, void *sequenceActor);
```

Thin wrapper around Playerai_TryStartPlayerSequence with player fixed third argument.

### Playerai_UpdateSwimmingChestbursterDeathSequenceWait

```c
void Playerai_UpdateSwimmingChestbursterDeathSequenceWait(void *sequencePlayer);
```

Thin wrapper around Playerai_UpdateSequenceWait.

### Playerai_StartRaptorChestbursterDeathSequence

```c
void Playerai_StartRaptorChestbursterDeathSequence(void *player, void *sequenceActor);
```

Thin wrapper around Playerai_TryStartPlayerSequence with player fixed third argument.

### Playerai_UpdateRaptorChestbursterDeathSequenceWait

```c
void Playerai_UpdateRaptorChestbursterDeathSequenceWait(void *sequencePlayer);
```

Thin wrapper around Playerai_UpdateSequenceWait.

### Playerai_StartSwimmingRaptorChestbursterDeathSequence

```c
void Playerai_StartSwimmingRaptorChestbursterDeathSequence(void *player, void *sequenceActor);
```

Thin wrapper around Playerai_TryStartPlayerSequence with player fixed third argument.

### Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait

```c
void Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait(void *sequencePlayer);
```

Thin wrapper around Playerai_UpdateSequenceWait.

### Playerai_InitializeActorModelEffect

```c
void Playerai_InitializeActorModelEffect(void *effectPlayerState, void *sourceActor);
```

No docblock yet.

### Playerai_ClearPlayerWeaponLock

```c
void Playerai_ClearPlayerWeaponLock(void *lockedPlayerState);
```

No docblock yet.

### Playerai_EnterMovingSequenceState

```c
void Playerai_EnterMovingSequenceState(void *player, void *body);
```

No docblock yet.

### Playerai_ResetPlayerWeaponLock

```c
void Playerai_ResetPlayerWeaponLock(void *lockedPlayerState);
```

No docblock yet.

### Playerai_EnterStoppedSequenceState

```c
void Playerai_EnterStoppedSequenceState(void *player, void *body);
```

No docblock yet.

### Playerai_OffsetActorForForceMarker

```c
void Playerai_OffsetActorForForceMarker(Actor126 *actor, Object126 *positionedObject);
```

No docblock yet.

### Playerai_EvaluateCubicComplement

```c
f32 Playerai_EvaluateCubicComplement(f32 curveInput);
```

No docblock yet.

### Playerai_InitializeStateBlendTarget

```c
void Playerai_InitializeStateBlendTarget(Player *player);
```

No docblock yet.

### Playerai_InitializeStateBlendToZero

```c
void Playerai_InitializeStateBlendToZero(Player *player);
```

No docblock yet.

### Playerai_EmptyHandlerAfterInitializeStateBlendToZero_de

```c
void Playerai_EmptyHandlerAfterInitializeStateBlendToZero_de(void);
```

Perform the no-op hook.

### Playerai_IsSpeedAboveThreshold

```c
s32 Playerai_IsSpeedAboveThreshold(Player *actor);
```

No docblock yet.

### Playerai_UpdateCrouchClearance

```c
void Playerai_UpdateCrouchClearance(Player *player, LevelActor *actor, s32 eventArg, s32 *flags);
```

No docblock yet.

### Playerai_UpdateActionTransitionBlend

```c
void Playerai_UpdateActionTransitionBlend(Player *actor);
```

No docblock yet.

### Playerai_AdjustHeightForCollision

```c
void Playerai_AdjustHeightForCollision(Player *player, LevelActor *actor);
```

No docblock yet.

### Playerai_UpdateWeaponEffectBlend

```c
void Playerai_UpdateWeaponEffectBlend(void *player);
```

No docblock yet.

### Playerai_ApplyRangedPitchToMatrix

```c
void Playerai_ApplyRangedPitchToMatrix(void *matrix, void *poseEvent);
```

No docblock yet.

### Playerai_HasLinkedWorldFlagSix

```c
s32 Playerai_HasLinkedWorldFlagSix(struct LinkedWorldFlagsView *object);
```

No docblock yet.

### Playerai_UpdateTeamScore

```c
void Playerai_UpdateTeamScore(TargetSelectionObj *scoringPlayer, TargetSelectionObj *otherPlayer, s32 mode);
```

No docblock yet.

### Player_InitializeProfile

```c
void Player_InitializeProfile(void *profileStorage);
```

No docblock yet.

### Player_ResetProfileSlotMetadata

```c
static inline void Player_ResetProfileSlotMetadata(s32 profileSlot);
```

No docblock yet.

### Player_InitializeProfileSlot

```c
void Player_InitializeProfileSlot(s32 profileSlot);
```

No docblock yet.

### Player_SetProfileValue14

```c
void Player_SetProfileValue14(void *profileStorage, unsigned char value);
```

No docblock yet.

### Player_AddTenToProfileValue14

```c
void Player_AddTenToProfileValue14(void *object);
```

Advance the byte by ten.

### Player_GetProfileValue14

```c
unsigned char Player_GetProfileValue14(Profile *profileStorage);
```

Read the byte.

### Player_SetProfileValue15

```c
void Player_SetProfileValue15(void *object, unsigned char value);
```

Store a byte in the object field.

### Player_AddFiftyToProfileValue15

```c
int Player_AddFiftyToProfileValue15(void *player);
```

No docblock yet.

### Player_GetProfileValue15

```c
unsigned char Player_GetProfileValue15(Profile *profileStorage);
```

No docblock yet.

### Player_SetProfileValue16

```c
void Player_SetProfileValue16(void *object, unsigned char value);
```

Store the supplied byte.

### Player_AddFiftyToProfileValue16

```c
int Player_AddFiftyToProfileValue16(void *player);
```

No docblock yet.

### Player_GetProfileValue16

```c
unsigned char Player_GetProfileValue16(Profile *object);
```

Read the object byte.

### Player_SetProfileProgress

```c
void Player_SetProfileProgress(void *profileStorage, int progress);
```

No docblock yet.

### Player_AdvanceProfileProgress

```c
void Player_AdvanceProfileProgress(void *object);
```

Advance the word by 0x500.

### Player_GetProfileProgress

```c
unsigned int Player_GetProfileProgress(Profile *object);
```

Return the word stored.

### Player_SetProfileSlotValue

```c
void Player_SetProfileSlotValue(Profile *profile, int index, char value);
```

No docblock yet.

### Player_IncrementLevelProgress

```c
void Player_IncrementLevelProgress(Profile *profile, int index);
```

No docblock yet.

### Player_GetLevelProgress

```c
s32 Player_GetLevelProgress(Profile *profile, s32 index);
```

No docblock yet.

### Player_SetAchievementFlag2F

```c
void Player_SetAchievementFlag2F(Profile *player, s32 achievementIndex);
```

No docblock yet.

### Player_HasProfileUnlockFlag

```c
s32 Player_HasProfileUnlockFlag(u8 *profileBytes, s32 unlockIndex);
```

No docblock yet.

### Player_SetAchievementFlagByIndex

```c
void Player_SetAchievementFlagByIndex(Profile *player, s32 achievementIndex);
```

No docblock yet.

### Player_GetProfileAchievementFlag

```c
s32 Player_GetProfileAchievementFlag(Profile *profile, s32 achievementIndex);
```

No docblock yet.

### Player_SetAchievementFlag7

```c
void Player_SetAchievementFlag7(Profile *record, s32 achievementIndex);
```

No docblock yet.

### Player_TestAchievementFlag7

```c
s32 Player_TestAchievementFlag7(Profile *record, s32 index);
```

Tests bit index of the profile achievement flags at +7 (the character unlocks).

### Player_BuildWeaponHandTransform

```c
void Player_BuildWeaponHandTransform(char *weaponActor);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../Include/Ai/Weapon/weapon.md), [playerai_updatedelayeddamage__player](../Include/Ai/playerai_updatedelayeddamage__player.md), [player_action_and_pose_views](../Include/Common/player_action_and_pose_views.md), [player_sequence_state](../Include/Common/player_sequence_state.md), [material_color_and_fog_views](../Include/Render/material_color_and_fog_views.md), [weapon_initializechargeandstartupcues_data](../Include/Render/weapon_initializechargeandstartupcues_data.md), [cteamselect](Ai/cteamselect.md), [PLTFMCOL](Engine/Unicol/PLTFMCOL.md), [instcol](Engine/Unicol/instcol.md), [defs](Engine/defs.md), [Source/Engine/session](Engine/session.md)
- Used By: none
- Related Blobs: none
