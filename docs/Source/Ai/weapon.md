<!-- cakeunbake:generated, do not edit by hand -->

[Prev](playerai.md) | [Up](../../Home.md) | [Next](weaponai.md)

# weapon

Source: `Source/Ai/weapon.c`

## Data

None.

## Functions

### Weapon_SpawnTargetPlayerFireEffect

```c
void Weapon_SpawnTargetPlayerFireEffect(void *aiTarget, s32 behaviorFlags, s32 effect);
```

Dispatches a weapon fire effect for the target's player.

Behavior:

- A shot from the computer player shows its weapon effect at the target player.

Parameters:

- `aiTarget`: AI target whose player fires the effect.
- `behaviorFlags`: Behavior flags, unused.
- `effect`: Fire effect id.

### Weapon_GetIndexedTableValue

```c
int Weapon_GetIndexedTableValue(int tableIndex);
```

Returns the value pointed to by the indexed entry of the weapon value table.

Behavior:

- The caller reads one value of the weapon value table by its index.

Parameters:

- `tableIndex`: Index into the table.

Returns: The value read through the entry.

### Weapon_IsPrimarySwitchGroup

```c
s32 Weapon_IsPrimarySwitchGroup(s32 weaponType);
```

Reports whether a weapon type is in the primary switch group, types 3 to 6.

Behavior:

- A nonzero result means the weapon belongs to the first group that shares one switch behavior.

Parameters:

- `weaponType`: Weapon type to test.

Returns: 1 when in the group, otherwise 0.

### Weapon_IsSecondarySwitchGroup

```c
s32 Weapon_IsSecondarySwitchGroup(s32 weaponType);
```

Reports whether a weapon type is in the secondary switch group, types 2, 7 to 9 and 13 to 15.

Behavior:

- A nonzero result means the weapon belongs to the second group that shares one switch behavior.

Parameters:

- `weaponType`: Weapon type to test.

Returns: 1 when in the group, otherwise 0.

### Weapon_IsSpecialSwitchGroup

```c
s32 Weapon_IsSpecialSwitchGroup(s32 weaponType);
```

Reports whether a weapon type is in the special switch group, types 10 to 12.

Behavior:

- A nonzero result means the weapon belongs to the special group that shares one switch behavior.

Parameters:

- `weaponType`: Weapon type to test.

Returns: 1 when in the group, otherwise 0.

### Weapon_CheckProfileFirePermission

```c
s32 Weapon_CheckProfileFirePermission(WeaponPlayerPermissionView *pThis);
```

Checks whether the player may fire the weapon in a profile controlled game, playing a refusal sound and posting a notice when it is locked.

Behavior:

- A player whose profile locks the weapon cannot fire it, hears a refusal sound and sees a notice.

Parameters:

- `pThis`: Player permission view with the shield, bot flag, character and weapon.

Returns: 1 when firing is allowed, otherwise 0.

### Weapon_ApplySwitchAndRequestIdle

```c
void Weapon_ApplySwitchAndRequestIdle(void *actor, void *fireState);
```

Applies the weapon switch and requests actor state 0.

Behavior:

- The weapon swap takes effect and the player returns to the idle weapon state.

Parameters:

- `actor`: Weapon actor.
- `fireState`: Fire state passed to the requests.

### Weapon_CheckSinglePlayerFirePermission

```c
int Weapon_CheckSinglePlayerFirePermission(WeaponPlayerPermissionView *player);
```

Checks whether a single human player may fire the weapon, playing a refusal sound and posting a notice when it is locked.

Behavior:

- A single player who has not unlocked the weapon cannot fire it, hears a refusal sound and sees a notice.

Parameters:

- `player`: Player permission view with the shield, bot flag, character and weapon.

Returns: 1 when firing is allowed, otherwise 0.

### Weapon_InitializeChargeAndLoopSound

```c
void Weapon_InitializeChargeAndLoopSound(Player *actorView, WeaponFireState *fireState);
```

Sets the fire state's charge from the weapon's charge rate and starts the looping sound for weapon 5.

Behavior:

- A charging weapon starts at its own charge rate and plays its charge loop.

Parameters:

- `actorView`: Weapon part whose controller is the owning player.
- `fireState`: Fire state whose charge is set.

### Weapon_DrawWeaponLookupModel

```c
void Weapon_DrawWeaponLookupModel(void *actorStorage, Dest *weaponState, Lookup *lookup);
```

Draws the weapon's model for the player's camera unless a menu is open or the weapon is out of ammo.

Behavior:

- The weapon appears in the player's view, but not while a menu is open or when the weapon is out of ammo.

Parameters:

- `actorStorage`: Weapon actor with the matrices and lighting.
- `weaponState`: Weapon fire state with the fire enabled flag.
- `lookup`: Lookup holding the model resource.

### Weapon_InitializeFireStateCallbacks

```c
void Weapon_InitializeFireStateCallbacks(void *actor, void *fireState);
```

Installs the fire state callbacks and default values and requests the idle state.

Behavior:

- A weapon's fire state gets its handlers and default values, and the player begins in the idle weapon state.

Parameters:

- `actor`: Weapon actor whose team is cleared.
- `fireState`: Fire state to initialize.

### Weapon_PickRandomArmedWeapon

```c
s32 Weapon_PickRandomArmedWeapon(void *player);
```

Steps through the weapons from the current one a random number of armed steps and returns the weapon reached.

Behavior:

- The caller gets a randomly chosen weapon that the player holds ammo for.

Parameters:

- `player`: Player whose weapons are walked.

Returns: The chosen weapon index.

### Weapon_ApplySwitchAndSetSingleRound

```c
void Weapon_ApplySwitchAndSetSingleRound(void *part, WeaponSwitchActionView *body);
```

Applies the weapon switch and sets both single round flags.

Behavior:

- The weapon swap takes effect and both single round flags are raised, so the next shot fires once.

Parameters:

- `part`: Weapon part passed to the switch.
- `body`: Switch action view whose single round flags are set.

### Weapon_ResetControllerAndSpin

```c
void Weapon_ResetControllerAndSpin(LevelActor *actor, WeaponFireState *fireState);
```

Resets the owner's controller state and the spin, then requests state 2 when the trigger is held and no firing state starts.

Behavior:

- The weapon stops spinning and its controller resets, and a held trigger moves the player on to the next weapon state.

Parameters:

- `actor`: Weapon actor whose controller is reset.
- `fireState`: Fire state whose spin is cleared.

### Weapon_IsTriggerReleasedOrBlocked

```c
s32 Weapon_IsTriggerReleasedOrBlocked(LevelActor *actor, void *unusedFireState, Player *actorView);
```

Reports whether the trigger counts as released or firing is blocked by a stun, a missing ammo supply or an input flag.

Behavior:

- A nonzero result means the weapon should stop firing, because the trigger came up or stun, empty ammo or an input flag blocks it.

Parameters:

- `actor`: Weapon actor.
- `unusedFireState`: Fire state, unused.
- `actorView`: Weapon owner player.

Returns: 1 when released or blocked, otherwise 0.

### Weapon_ReleaseLinkedActorHandles

```c
void Weapon_ReleaseLinkedActorHandles(void *weaponActor);
```

Releases the sound handles of the weapon actor's controller.

Behavior:

- The weapon's sounds are cut and its sound handles are free.

Parameters:

- `weaponActor`: Weapon actor whose controller is released.

### Weapon_InitializeChargeForWeaponEight

```c
void Weapon_InitializeChargeForWeaponEight(Player *actorView, WeaponFireState *fireState);
```

Sets the fire state's charge from the weapon's charge rate and starts the looping sound for weapon 8.

Behavior:

- A charging weapon starts at its own charge rate and plays its charge loop.

Parameters:

- `actorView`: Weapon part whose controller is the owning player.
- `fireState`: Fire state whose charge is set.

### Weapon_UpdateTriggerReleaseState

```c
void Weapon_UpdateTriggerReleaseState(void *actor, void *attack);
```

On trigger release, tries the firing state or requests state 2 with weapon specific sounds, and resets the controller mode.

Behavior:

- Letting go of the trigger either fires the held shot or returns the weapon to rest, with each weapon's own sounds.

Parameters:

- `actor`: Weapon actor with its owning entity.
- `attack`: Fire state with the trigger mode.

### Weapon_ReleaseHandlesAndExitState39

```c
void Weapon_ReleaseHandlesAndExitState39(void *weaponActor);
```

Releases the owner's handles and returns it to state 2 when it is in state 39.

Behavior:

- The weapon's sounds stop, and a player in the special firing state returns to rest.

Parameters:

- `weaponActor`: Weapon actor whose controller is released.

### Weapon_PlayStartupCue9E2

```c
void Weapon_PlayStartupCue9E2(void *weaponActor);
```

Starts the startup sound 2530 when the owner has none playing.

Behavior:

- The weapon plays its startup sound unless one is already playing.

Parameters:

- `weaponActor`: Weapon actor whose controller is the owner.

### Weapon_AdvanceSpinAndTriggerMode

```c
void Weapon_AdvanceSpinAndTriggerMode(struct WeaponActorStateView *actor, void *attack);
```

Advances the spin charge, sets the spin feedback rate on the controller and, when the trigger is latched, tries the firing state.

Behavior:

- A spinning weapon winds up while the trigger is held, the controller rumbles with the spin, and a latched trigger starts firing.

Parameters:

- `actor`: Weapon actor state view.
- `attack`: Fire state with the spin and trigger values.

### Weapon_ApplyScaledSideYaw

```c
void Weapon_ApplyScaledSideYaw(void *obj, Event *event);
```

Applies a yaw by the negated scaled event speed when the event side matches the weapon class mode.

Behavior:

- A weapon event turns the player sideways, scaled by the event speed, when the event side suits the weapon.

Parameters:

- `obj`: Matrix to turn.
- `event`: Event with the source speed and side.

### Weapon_UpdateNormalFireAction

```c
void Weapon_UpdateNormalFireAction(void *actor, WeaponNormalFireActionView *attack);
```

Updates a weapon with the normal fire action: switches weapon when out of ammo, otherwise flags a fire request and requests the firing state or the pose's default action.

Behavior:

- A normal weapon fires while the trigger is held and switches to another weapon when its ammo runs out.

Parameters:

- `actor`: Weapon actor whose first part's controller is the owning player.
- `attack`: Fire action state of the weapon.

### Weapon_InitializeChargeAndStartupCues

```c
void Weapon_InitializeChargeAndStartupCues(Player *actorView, WeaponFireState *fireState);
```

Dispatches the startup fire effect and sounds and sets the fire state's charge from the weapon's charge rate.

Behavior:

- A charging weapon shows its startup effect and sounds and starts at its own charge rate.

Parameters:

- `actorView`: Weapon part whose controller is the owning player.
- `fireState`: Fire state whose charge and cue timer are set.

### Weapon_ApplySideDependentYaw

```c
void Weapon_ApplySideDependentYaw(void *object, Event *event);
```

Applies a yaw by the event speed, the scale depending on the event side and the weapon class mode.

Behavior:

- A weapon event turns the player sideways, with a strength that depends on the event side and the weapon mode.

Parameters:

- `object`: Matrix to turn.
- `event`: Event with the source speed and side.

### Weapon_EnterChargeStateWithCues

```c
void Weapon_EnterChargeStateWithCues(Player *actor, WeaponFireState *fireState);
```

Enters the charge state with its effect and sounds, or returns the owner to state 2 when the mode is 2.

Behavior:

- The weapon begins charging with its effect and sounds, or drops back to rest in the mode that cannot charge.

Parameters:

- `actor`: Weapon part whose controller is the owning player.
- `fireState`: Fire state whose cue timer and charge are set.

### Weapon_EmptyChargeStateHook

```c
void Weapon_EmptyChargeStateHook(void);
```

Empty charge state hook.

Behavior:

- Does nothing, so the charge state has no extra step.

### Weapon_SetDelayAndRequestAlternateFireState

```c
void Weapon_SetDelayAndRequestAlternateFireState(void *actor, struct Shared_Particle *particle);
```

Sets the particle lifetime and requests actor state 8.

Behavior:

- The particle lives for the given delay and the player enters the alternate fire state.

Parameters:

- `actor`: Weapon actor.
- `particle`: Particle whose lifetime is set.

### Weapon_EmptyAlternateFireHook

```c
void Weapon_EmptyAlternateFireHook(void);
```

Empty hook of the alternate fire state.

Behavior:

- Does nothing, so the alternate fire state has no extra step.

### Weapon_UpdateHeldAlternateFire

```c
void Weapon_UpdateHeldAlternateFire(void *weaponActor, void *attack);
```

Runs held alternate fire: switches weapon when out of ammo, begins and ends the held fire by the animation time and input, and tries the firing state.

Behavior:

- Held alternate fire runs for as long as the input and the animation allow, and the weapon switches when it runs dry.

Parameters:

- `weaponActor`: Weapon actor whose controller is the owner.
- `attack`: Fire state whose mode is set.

### Weapon_UpdateSpecialFireAndAmmo

```c
void Weapon_UpdateSpecialFireAndAmmo(void *weaponActor, void *attack);
```

Releases the owner's particle emitters when the special fire ends, then picks the next weapon when out of ammo or requests the fire action state.

Behavior:

- When the special fire ends its particles stop, and the player moves to the next weapon when out of ammo or fires again.

Parameters:

- `weaponActor`: Weapon actor with the owner.
- `attack`: Fire state.

### Weapon_RequestReleaseOnEnabledEvent

```c
void Weapon_RequestReleaseOnEnabledEvent(void *actor, struct WeaponEventSource *eventSource);
```

Requests actor state 2 when the event source is enabled.

Behavior:

- An enabled event source returns the player to the rest state.

Parameters:

- `actor`: Weapon actor.
- `eventSource`: Event source whose enabled flag is read.

### Weapon_PlayStartupCue80C

```c
void Weapon_PlayStartupCue80C(void *weaponActor);
```

Starts the startup sound 2060 when the owner has none playing.

Behavior:

- The weapon plays its startup sound unless one is already playing.

Parameters:

- `weaponActor`: Weapon actor whose controller is the owner.

### Weapon_UpdateAlternateTriggerCompletion

```c
void Weapon_UpdateAlternateTriggerCompletion(LevelActor *actor, WeaponFireState *fireState);
```

Sets mode 2 while the trigger is held and stops the secondary sound when the firing state is entered.

Behavior:

- While the trigger is held the weapon stays in its firing mode, and the secondary sound stops when firing starts.

Parameters:

- `actor`: Weapon actor whose controller is the owner.
- `fireState`: Fire state with the trigger mode.

### Weapon_EaseSpinAndUpdateFeedback

```c
void Weapon_EaseSpinAndUpdateFeedback(struct WeaponActorStateView *actor, void *fireState);
```

Eases the spin toward its target by mode and sets the controller's spin feedback rate.

Behavior:

- A spinning weapon speeds up or slows down smoothly, and the controller rumbles in step with the spin.

Parameters:

- `actor`: Weapon actor state view.
- `fireState`: Fire state with the mode, spin and spin step.

### Weapon_ApproachSpinPhaseAndRelease

```c
void Weapon_ApproachSpinPhaseAndRelease(void *actor, struct WeaponFireState *fireState);
```

Approaches the release spin target and requests state 2 once it is reached.

Behavior:

- The spin winds down to its release target, and the player returns to rest when it gets there.

Parameters:

- `actor`: Weapon actor.
- `fireState`: Fire state whose spin step is advanced.

### Weapon_TranslateEventSixByPitch

```c
void Weapon_TranslateEventSixByPitch(void *matrix, void *eventStorage);
```

Translates the matrix by the actor's pitch for effect event 6.

Behavior:

- Effect event six lands shifted by the actor's pitch, so the effect follows where the weapon points.

Parameters:

- `matrix`: Matrix to translate.
- `eventStorage`: Effect event with the index and actor.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [rangenode](../../Include/Render/rangenode.md), [weapon_charge_latch](../../Include/Weapons/weapon_charge_latch.md), [weaponai](weaponai.md)
- Used By: none
- Related Blobs: none
