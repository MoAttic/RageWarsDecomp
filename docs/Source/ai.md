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

Draws a player's model with its status tint, which fades out over the tint time.

Behavior:

- A tinted player flashes yellow and fades back to normal, and the tint never affects other models.

Parameters:

- `actor`: actor whose player model is drawn.
- `animationContext`: animation context passed to the actor parts draw.
- `draw`: draw context holding the model.

### Playerai_UpdateDamageTimers

```c
void Playerai_UpdateDamageTimers(void *actor);
```

Applies one frame of each running damage over time effect to a player.

Behavior:

- Poison style damage reaches a player in small steps every frame, and the last step makes the total match what was promised.

Parameters:

- `actor`: player carrying up to five damage timers.

### Player_TransferRandomInventoryItems

```c
void Player_TransferRandomInventoryItems(Inventory *inventory, Receiver *receiver);
```

Moves a random batch of items from an inventory into an empty receiver slot.

Behavior:

- A receiver with nothing takes up to fifteen items of one random kind, and the inventory loses what moved.

Parameters:

- `inventory`: source inventory with three item counts.
- `receiver`: receiver whose slot is filled, left alone when already holding items.

### max_ammo

```c
static inline s32 max_ammo(Player *player, s32 type);
```

Returns the ammunition capacity of a type.

Behavior:

- The ammunition capacity of the player is looked up for the type.

Parameters:

- `player`: Player whose capacity is read.
- `type`: Ammunition type.

Returns: Capacity under the same rule as Player_IsAmmoPickupBelowCapacity.

### Player_GiveAmmoWithMessage

```c
void Player_GiveAmmoWithMessage(Player *player, s32 type, s32 amount);
```

Adds ammo to a player up to its cap and posts a pickup message.

Behavior:

- A pickup tops the ammo up to the player's cap and shows a message naming the requested amount, plural for two or more.

Parameters:

- `player`: player receiving ammo.
- `type`: ammo kind.
- `amount`: ammo requested, zero does nothing.

### Player_DrainReserveAndDamage

```c
void Player_DrainReserveAndDamage(void *actor, f32 amount, void *damageSource);
```

Lowers a player's reserve and damages the player once the reserve is empty.

Behavior:

- A drained reserve never goes below its floor, and an empty reserve starts to cost health.

Parameters:

- `actor`: player whose reserve drains.
- `amount`: reserve removed.
- `damageSource`: source credited with the damage.

### Player_AddImpulse

```c
void Player_AddImpulse(void *actorView, f32 amount);
```

Adds a scaled push to a player's impulse and flags the player as pushed.

Behavior:

- A hit or blast shoves the player's view, and repeated pushes add up.

Parameters:

- `actorView`: player receiving the impulse.
- `amount`: raw strength of the push.

### Playerai_PostMessageHistoryEntry

```c
void Playerai_PostMessageHistoryEntry(void *player, u8 *message, f32 size);
```

Stores a message in the player's history ring of five and shows it on the player's screen.

Behavior:

- The player sees the message at once, and the five newest messages stay available.

Parameters:

- `player`: player who gets the message.
- `message`: text of the message.
- `size`: display scale of the message.

### Player_ReturnOne

```c
int Player_ReturnOne(void);
```

Reports yes to every caller.

Behavior:

- A state table entry that uses it always answers yes.

Returns: always 1.

### Playerai_BeginHeldAlternateFire

```c
void Playerai_BeginHeldAlternateFire(struct Player *actor);
```

Starts held alternate fire for a player who is not already holding it.

Behavior:

- Alternate fire starts once per hold, and holding it again does nothing.

Parameters:

- `actor`: player whose alternate fire begins.

### Playerai_EndHeldAlternateFire

```c
void Playerai_EndHeldAlternateFire(void *actor);
```

Ends held alternate fire and returns a living player to the standing state.

Behavior:

- Letting go of alternate fire puts a living player back to standing, and a player not holding it is left alone.

Parameters:

- `actor`: player whose alternate fire ends.

### Playerai_FindHighestScoringOtherPlayer

```c
void *Playerai_FindHighestScoringOtherPlayer(Context *context);
```

Finds the player with the greatest total score earned against the other players.

Behavior:

- The leader is the player with the highest score against everyone but itself.

Parameters:

- `context`: list of player score records.

Returns: the leading record, or null for an empty list.

### Playerai_GetPlayerCount

```c
int Playerai_GetPlayerCount(void);
```

Returns the number of players in the match.

Behavior:

- Callers learn how many players the match has.

Returns: the player count.

### Playerai_UpdateGroundDeathSequenceWait

```c
void Playerai_UpdateGroundDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the ground death sequence.

Behavior:

- The player waits out the ground death scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartViewSavingDrowningDeathSequence

```c
void Playerai_StartViewSavingDrowningDeathSequence(void *player, void *sequenceActor);
```

Starts the drowning death sequence that keeps the view.

Behavior:

- A drowned player plays the drowning scene, and the camera stays on it.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateDrowningDeathSequenceWait

```c
void Playerai_UpdateDrowningDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the drowning death sequence.

Behavior:

- The player waits out the drowning scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartQuicksandDeathSequence

```c
void Playerai_StartQuicksandDeathSequence(void *player, void *sequenceActor);
```

Starts the quicksand death sequence.

Behavior:

- A player sunk in quicksand plays the quicksand death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateQuicksandDeathSequenceWait

```c
void Playerai_UpdateQuicksandDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the quicksand death sequence.

Behavior:

- The player waits out the quicksand scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartLavaDeathSequence

```c
void Playerai_StartLavaDeathSequence(void *player, void *sequenceActor);
```

Starts the lava death sequence.

Behavior:

- A player burned in lava plays the lava death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateLavaDeathSequenceWait

```c
void Playerai_UpdateLavaDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the lava death sequence.

Behavior:

- The player waits out the lava scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartExplosiveDeathSequence

```c
void Playerai_StartExplosiveDeathSequence(void *player, void *sequenceActor);
```

Starts the explosive death sequence.

Behavior:

- A player killed by a blast plays the explosion death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateExplosiveDeathSequenceWait

```c
void Playerai_UpdateExplosiveDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the explosive death sequence.

Behavior:

- The player waits out the explosion scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartDisabledCrawlDeathSequence

```c
void Playerai_StartDisabledCrawlDeathSequence(void *player, void *sequenceActor);
```

Starts the death sequence of a disabled player who crawls.

Behavior:

- A disabled player plays the crawling death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateCrawlDeathSequenceWait

```c
void Playerai_UpdateCrawlDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the crawling death sequence.

Behavior:

- The player waits out the crawling scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartRunningDeathSequence

```c
void Playerai_StartRunningDeathSequence(void *player, void *sequenceActor);
```

Starts the death sequence of a running player.

Behavior:

- A player killed while running plays the running death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateRunningDeathSequenceWait

```c
void Playerai_UpdateRunningDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the running death sequence.

Behavior:

- The player waits out the running scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartBackwardMovingDeathSequence

```c
void Playerai_StartBackwardMovingDeathSequence(void *player, void *sequenceActor);
```

Starts the death sequence of a player moving backward.

Behavior:

- A player killed while moving backward plays the backward death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateBackwardMovingDeathSequenceWait

```c
void Playerai_UpdateBackwardMovingDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the backward death sequence.

Behavior:

- The player waits out the backward scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartClimbingDeathSequence

```c
void Playerai_StartClimbingDeathSequence(void *player, void *sequenceActor);
```

Starts the death sequence of a climbing player.

Behavior:

- A player killed while climbing plays the climbing death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateClimbingDeathSequenceWait

```c
void Playerai_UpdateClimbingDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the climbing death sequence.

Behavior:

- The player waits out the climbing scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartFallingDeathSequence

```c
void Playerai_StartFallingDeathSequence(void *player, void *sequenceActor);
```

Starts the falling death sequence.

Behavior:

- A player killed by a fall plays the falling death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateFallingDeathSequenceWait

```c
void Playerai_UpdateFallingDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the falling death sequence.

Behavior:

- The player waits out the falling scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartPrimagenDeathSequence

```c
void Playerai_StartPrimagenDeathSequence(void *player, void *sequenceActor);
```

Starts the Primagen death sequence.

Behavior:

- A player killed by the Primagen plays the Primagen death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdatePrimagenDeathSequenceWait

```c
void Playerai_UpdatePrimagenDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the Primagen death sequence.

Behavior:

- The player waits out the Primagen scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartImpalementDeathSequence

```c
void Playerai_StartImpalementDeathSequence(void *player, void *sequenceActor);
```

Starts the impalement death sequence.

Behavior:

- A player impaled on spikes plays the impalement death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateImpalementDeathSequenceWait

```c
void Playerai_UpdateImpalementDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the impalement death sequence.

Behavior:

- The player waits out the impalement scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartChestbursterDeathSequence

```c
void Playerai_StartChestbursterDeathSequence(void *player, void *sequenceActor);
```

Starts the chestburster death sequence.

Behavior:

- A player killed by a chestburster plays the chestburster death scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateChestbursterDeathSequenceWait

```c
void Playerai_UpdateChestbursterDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the chestburster death sequence.

Behavior:

- The player waits out the chestburster scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartSwimmingChestbursterDeathSequence

```c
void Playerai_StartSwimmingChestbursterDeathSequence(void *player, void *sequenceActor);
```

Starts the chestburster death sequence of a swimming player.

Behavior:

- A swimming player killed by a chestburster plays the swimming chestburster scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateSwimmingChestbursterDeathSequenceWait

```c
void Playerai_UpdateSwimmingChestbursterDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the swimming chestburster death sequence.

Behavior:

- The player waits out the swimming chestburster scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartRaptorChestbursterDeathSequence

```c
void Playerai_StartRaptorChestbursterDeathSequence(void *player, void *sequenceActor);
```

Starts the raptor chestburster death sequence.

Behavior:

- A player killed by a raptor chestburster plays the raptor scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateRaptorChestbursterDeathSequenceWait

```c
void Playerai_UpdateRaptorChestbursterDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the raptor chestburster death sequence.

Behavior:

- The player waits out the raptor scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_StartSwimmingRaptorChestbursterDeathSequence

```c
void Playerai_StartSwimmingRaptorChestbursterDeathSequence(void *player, void *sequenceActor);
```

Starts the raptor chestburster death sequence of a swimming player.

Behavior:

- A swimming player killed by a raptor chestburster plays the swimming raptor scene.

Parameters:

- `player`: player who died.
- `sequenceActor`: actor that plays the sequence.

### Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait

```c
void Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait(void *sequencePlayer);
```

Runs the wait of the swimming raptor chestburster death sequence.

Behavior:

- The player waits out the swimming raptor scene.

Parameters:

- `sequencePlayer`: player in the sequence.

### Playerai_InitializeActorModelEffect

```c
void Playerai_InitializeActorModelEffect(void *effectPlayerState, void *sourceActor);
```

Binds a model effect to a player from a source actor and sets its facing.

Behavior:

- A player with a model effect starts it at the source actor's position, facing along the model's effect offset.

Parameters:

- `effectPlayerState`: player that receives the effect.
- `sourceActor`: actor whose model supplies the effect.

### Playerai_ClearPlayerWeaponLock

```c
void Playerai_ClearPlayerWeaponLock(void *lockedPlayerState);
```

Frees a player's weapon wheel and unlocks the player.

Behavior:

- The player can change weapons again.

Parameters:

- `lockedPlayerState`: player whose lock is cleared.

### Playerai_EnterMovingSequenceState

```c
void Playerai_EnterMovingSequenceState(void *player, void *body);
```

Moves a mounted player and enters the moving sequence state once the player moves.

Behavior:

- A mounted player switches to the moving state as soon as its speed is nonzero.

Parameters:

- `player`: player in the sequence.
- `body`: body that carries the player.

### Playerai_ResetPlayerWeaponLock

```c
void Playerai_ResetPlayerWeaponLock(void *lockedPlayerState);
```

Frees a player's weapon wheel and unlocks the player.

Behavior:

- The player can change weapons again.

Parameters:

- `lockedPlayerState`: player whose lock is cleared.

### Playerai_EnterStoppedSequenceState

```c
void Playerai_EnterStoppedSequenceState(void *player, void *body);
```

Moves a mounted player and enters the stopped sequence state once the player halts.

Behavior:

- A mounted player switches to the stopped state as soon as its speed reaches zero.

Parameters:

- `player`: player in the sequence.
- `body`: body that carries the player.

### Playerai_OffsetActorForForceMarker

```c
void Playerai_OffsetActorForForceMarker(Actor126 *actor, Object126 *positionedObject);
```

Offsets a player drawn with a force marker and nudges the marker along its tilt.

Behavior:

- MUST set the player render flag and marker hold time. While the previous pose is 15 it MUST move and turn the marker actor and MUST clear the kick yaw.

Parameters:

- `actor`: player that carries the marker
- `positionedObject`: marker actor; its ground position and yaw in radians are changed

### Playerai_EvaluateCubicComplement

```c
f32 Playerai_EvaluateCubicComplement(f32 curveInput);
```

Evaluates a smooth curve that rises quickly and settles at one.

Behavior:

- Eased motion uses this curve, which starts fast and flattens as the input nears one.

Parameters:

- `curveInput`: position along the curve.

Returns: the curve value.

### Playerai_InitializeStateBlendTarget

```c
void Playerai_InitializeStateBlendTarget(Player *player);
```

Starts a pitch blend from the current bias toward the standard target.

Behavior:

- The player's pitch eases from where it is to the standard target.

Parameters:

- `player`: player whose pitch blend starts.

### Playerai_InitializeStateBlendToZero

```c
void Playerai_InitializeStateBlendToZero(Player *player);
```

Starts a pitch blend from the current bias back to zero.

Behavior:

- The player's pitch eases from where it is back to level.

Parameters:

- `player`: player whose pitch blend starts.

### Playerai_EmptyHandlerAfterInitializeStateBlendToZero_de

```c
void Playerai_EmptyHandlerAfterInitializeStateBlendToZero_de(void);
```

Empty handler that follows the pitch blend start.

Behavior:

- Does nothing, which keeps the state handler table complete.

### Playerai_IsSpeedAboveThreshold

```c
s32 Playerai_IsSpeedAboveThreshold(Player *actor);
```

Reports whether the player's crouch depth is beyond its threshold.

Behavior:

- A nonzero result means the player has crouched deep enough to count as crouching.

Parameters:

- `actor`: player to test.

Returns: 1 when beyond the threshold, otherwise 0.

### Playerai_UpdateCrouchClearance

```c
void Playerai_UpdateCrouchClearance(Player *player, LevelActor *actor, s32 eventArg, s32 *flags);
```

Eases a player's crouch depth toward its target and flags whether the player can stand under the ceiling.

Behavior:

- The player sinks smoothly while crouch is held or forced, rises smoothly when released, and the flag tells whether a stand fits.

Parameters:

- `player`: player whose crouch depth changes.
- `actor`: actor carrying the motion input.
- `eventArg`: unused event argument.
- `flags`: flag word whose clearance bit is set or cleared.

### Playerai_UpdateActionTransitionBlend

```c
void Playerai_UpdateActionTransitionBlend(Player *actor);
```

Eases the eye offset toward its target while the player is in one of the four action poses.

Behavior:

- The view dips smoothly during an action pose and recovers smoothly afterward.

Parameters:

- `actor`: player whose eye offset changes.

### Playerai_AdjustHeightForCollision

```c
void Playerai_AdjustHeightForCollision(Player *player, LevelActor *actor);
```

Raises a player back toward full height, stopping at any ceiling in the way.

Behavior:

- A player who stands up rises as far as the ceiling allows and never clips into it.

Parameters:

- `player`: player whose height offset changes.
- `actor`: actor swept upward.

### Playerai_UpdateWeaponEffectBlend

```c
void Playerai_UpdateWeaponEffectBlend(void *player);
```

Updates a player's weapon charge effect level.

Behavior:

- A charge effect builds while the button is held and the weapon has ammo, and it fades out and ends when charging stops.

Parameters:

- `player`: player whose charge effect changes.

### Playerai_ApplyRangedPitchToMatrix

```c
void Playerai_ApplyRangedPitchToMatrix(void *matrix, Shared_PoseContext *poseEvent);
```

Pitches a pose matrix by the player's ranged aim for the events in a limit range.

Behavior:

- A player's body tilts up or down with its aim during the events the limits cover, and other events are left alone.

Parameters:

- `matrix`: pose matrix that is pitched.
- `poseEvent`: pose event naming the actor and the limits.

### Playerai_HasLinkedWorldFlagSix

```c
s32 Playerai_HasLinkedWorldFlagSix(struct LevelActor *object);
```

Tests material bit 0x40 on the area record of an actor.

Behavior:

- MUST report zero for an actor without a model key or without a matching area record. Changes no state.

Parameters:

- `object`: actor whose model key selects the area record

Returns: 1 when the bit is set, otherwise 0.

### Playerai_UpdateTeamScore

```c
void Playerai_UpdateTeamScore(TargetSelectionObj *scoringPlayer, TargetSelectionObj *otherPlayer, s32 mode);
```

Adjusts the team scores for one scoring event.

Behavior:

- Team scores rise for kills across teams and fall for friendly fire, and solo matches keep no team score.

Parameters:

- `scoringPlayer`: player who scored.
- `otherPlayer`: player on the other side of the event.
- `mode`: kind of event, zero for a self kill, one for a kill, two for a kill that costs a point on the same team and three for a loss count.

### Player_InitializeProfile

```c
void Player_InitializeProfile(void *profileStorage);
```

Resets a profile to the state of a brand new one.

Behavior:

- A fresh profile has no progress, times or unlocks, and starts with the default control settings.

Parameters:

- `profileStorage`: profile record to reset.

### Player_ResetProfileSlotMetadata

```c
static inline void Player_ResetProfileSlotMetadata(s32 profileSlot);
```

Resets the metadata of a profile slot: no time, no owner, its own player number and marked fresh.

Parameters:

- `profileSlot`: Profile slot.

### Player_InitializeProfileSlot

```c
void Player_InitializeProfileSlot(s32 profileSlot);
```

Resets a local profile slot, names it and copies in the player's control settings.

Behavior:

- A slot starts as a fresh profile named by its number, using the control settings the player chose.

Parameters:

- `profileSlot`: slot number of the profile.

### Player_SetProfileValue14

```c
void Player_SetProfileValue14(void *profileStorage, unsigned char value);
```

Stores a profile's third ammo bonus.

Behavior:

- The profile's third ammo bonus becomes the given value.

Parameters:

- `profileStorage`: profile record.
- `value`: bonus to store.

### Player_AddTenToProfileValue14

```c
void Player_AddTenToProfileValue14(void *object);
```

Raises a profile's third ammo bonus by ten.

Behavior:

- Each call gives the profile ten more of the third ammo capacity.

Parameters:

- `object`: profile record.

### Player_GetProfileValue14

```c
unsigned char Player_GetProfileValue14(Profile *profileStorage);
```

Reads a profile's third ammo bonus.

Behavior:

- Callers learn how much extra third ammo capacity the profile earned.

Parameters:

- `profileStorage`: profile record.

Returns: the bonus.

### Player_SetProfileValue15

```c
void Player_SetProfileValue15(void *object, unsigned char value);
```

Stores a profile's first ammo bonus.

Behavior:

- The profile's first ammo bonus becomes the given value.

Parameters:

- `object`: profile record.
- `value`: bonus to store.

### Player_AddFiftyToProfileValue15

```c
int Player_AddFiftyToProfileValue15(void *player);
```

Raises a profile's first ammo bonus by fifty.

Behavior:

- Each call gives the profile fifty more of the first ammo capacity.

Parameters:

- `player`: profile record.

Returns: the raised bonus before it is stored as a byte.

### Player_GetProfileValue15

```c
unsigned char Player_GetProfileValue15(Profile *profileStorage);
```

Reads a profile's first ammo bonus.

Behavior:

- Callers learn how much extra first ammo capacity the profile earned.

Parameters:

- `profileStorage`: profile record.

Returns: the bonus.

### Player_SetProfileValue16

```c
void Player_SetProfileValue16(void *object, unsigned char value);
```

Stores a profile's second ammo bonus.

Behavior:

- The profile's second ammo bonus becomes the given value.

Parameters:

- `object`: profile record.
- `value`: bonus to store.

### Player_AddFiftyToProfileValue16

```c
int Player_AddFiftyToProfileValue16(void *player);
```

Raises a profile's second ammo bonus by fifty.

Behavior:

- Each call gives the profile fifty more of the second ammo capacity.

Parameters:

- `player`: profile record.

Returns: the raised bonus before it is stored as a byte.

### Player_GetProfileValue16

```c
unsigned char Player_GetProfileValue16(Profile *object);
```

Reads a profile's second ammo bonus.

Behavior:

- Callers learn how much extra second ammo capacity the profile earned.

Parameters:

- `object`: profile record.

Returns: the bonus.

### Player_SetProfileProgress

```c
void Player_SetProfileProgress(void *profileStorage, int progress);
```

Stores a profile's overall progress.

Behavior:

- The profile's progress becomes the given value.

Parameters:

- `profileStorage`: profile record.
- `progress`: progress value to store.

### Player_AdvanceProfileProgress

```c
void Player_AdvanceProfileProgress(void *object);
```

Advances a profile's overall progress by one step.

Behavior:

- Each call moves the profile one fixed step further.

Parameters:

- `object`: profile record.

### Player_GetProfileProgress

```c
unsigned int Player_GetProfileProgress(Profile *object);
```

Reads a profile's overall progress.

Behavior:

- Callers learn how far the profile has come.

Parameters:

- `object`: profile record.

Returns: the progress value.

### Player_SetProfileSlotValue

```c
void Player_SetProfileSlotValue(Profile *profile, int index, char value);
```

Stores a level progress byte for a level of a profile.

Behavior:

- A level number outside the valid set is ignored, and the bonus levels use the last two slots.

Parameters:

- `profile`: profile record.
- `index`: level number, zero to ten or the two bonus levels seventeen and eighteen.
- `value`: progress value to store.

### Player_IncrementLevelProgress

```c
void Player_IncrementLevelProgress(Profile *profile, int index);
```

Raises a level's progress byte by one.

Behavior:

- Finishing a stage step adds one to the level's progress, and an invalid level number changes nothing.

Parameters:

- `profile`: profile record.
- `index`: level number, zero to ten or the two bonus levels seventeen and eighteen.

### Player_GetLevelProgress

```c
s32 Player_GetLevelProgress(Profile *profile, s32 index);
```

Reads a level's progress byte.

Behavior:

- Callers learn the progress of a level, and an invalid level reports as locked.

Parameters:

- `profile`: profile record.
- `index`: level number, zero to ten or the two bonus levels seventeen and eighteen.

Returns: the progress value, or 2 for an invalid level number.

### Player_SetAchievementFlag2F

```c
void Player_SetAchievementFlag2F(Profile *player, s32 achievementIndex);
```

Sets one unlock bit of a profile.

Behavior:

- The profile counts the unlock as earned.

Parameters:

- `player`: profile record.
- `achievementIndex`: bit to set.

### Player_HasProfileUnlockFlag

```c
s32 Player_HasProfileUnlockFlag(u8 *profileBytes, s32 unlockIndex);
```

Reports whether a profile has an unlock bit.

Behavior:

- Two unlocks are always on, and every other unlock follows the profile's saved bit.

Parameters:

- `profileBytes`: profile record bytes.
- `unlockIndex`: bit to test.

Returns: 1 when unlocked, otherwise 0.

### Player_SetAchievementFlagByIndex

```c
void Player_SetAchievementFlagByIndex(Profile *player, s32 achievementIndex);
```

Sets an achievement bit of a profile, routing two special indices to the reset byte.

Behavior:

- The profile counts the achievement as earned.

Parameters:

- `player`: profile record.
- `achievementIndex`: achievement to set.

### Player_GetProfileAchievementFlag

```c
s32 Player_GetProfileAchievementFlag(Profile *profile, s32 achievementIndex);
```

Reports whether a profile has earned an achievement.

Behavior:

- Callers learn whether the profile holds the achievement.

Parameters:

- `profile`: profile record.
- `achievementIndex`: achievement to test.

Returns: nonzero when earned, otherwise 0.

### Player_SetAchievementFlag7

```c
void Player_SetAchievementFlag7(Profile *record, s32 achievementIndex);
```

Sets one character unlock bit of a profile.

Behavior:

- The profile counts the character as unlocked.

Parameters:

- `record`: profile record.
- `achievementIndex`: bit to set.

### Player_TestAchievementFlag7

```c
s32 Player_TestAchievementFlag7(Profile *record, s32 index);
```

Reports whether a profile has a character unlock bit.

Behavior:

- Callers learn whether the character is unlocked for the profile.

Parameters:

- `record`: profile record.
- `index`: bit to test.

Returns: nonzero when unlocked, otherwise 0.

### Player_BuildWeaponHandTransform

```c
void Player_BuildWeaponHandTransform(char *weaponActor);
```

Builds the transform that places a held weapon in the player's hand.

Behavior:

- The weapon sits at the player's hand offset in front of the camera, mirrored for left handed settings.

Parameters:

- `weaponActor`: weapon actor that receives the transform.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../Include/Ai/Weapon/weapon.md), [Include/Ai/player_layouts](../Include/Ai/player_layouts.md), [playerai_updatedelayeddamage__player](../Include/Ai/playerai_updatedelayeddamage__player.md), [fade_and_color_blend_views](../Include/Camera/fade_and_color_blend_views.md), [player_action_and_pose_views](../Include/Common/player_action_and_pose_views.md), [material_color_and_fog_views](../Include/Render/material_color_and_fog_views.md), [weapon_initializechargeandstartupcues_data](../Include/Render/weapon_initializechargeandstartupcues_data.md), [resmgr_string_memory](../Include/Resmgr/resmgr_string_memory.md), [cteamselect](Ai/cteamselect.md), [player_updateplayercamera](Ai/player_updateplayercamera.md), [PLTFMCOL](Engine/Unicol/PLTFMCOL.md), [instcol](Engine/Unicol/instcol.md), [Source/Engine/session](Engine/session.md)
- Used By: none
- Related Blobs: none
