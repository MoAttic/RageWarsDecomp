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

Fires a weapon effect for the player behind an event's actor.

Behavior:

- Calls Playerai_DispatchWeaponFireEffect with the target's player and effect, which can spend ammo, spawn particles and count the shot.

Parameters:

- `aiTarget`: Actor record whose player field fires.
- `behaviorFlags`: Unused.
- `effect`: Fire effect group id.

### Weapon_GetIndexedTableValue

```c
int Weapon_GetIndexedTableValue(int tableIndex);
```

Pointer hazard: tableIndex is not range checked.

Reads one value through the weapon value pointer table.

Behavior:

- Returns the word addressed by g_weaponIndexedValueTable[tableIndex]; the caller in ai.c appends it to a message as a string address.

Parameters:

- `tableIndex`: Table index.

Returns: The word read through the entry.

### Weapon_IsPrimarySwitchGroup

```c
s32 Weapon_IsPrimarySwitchGroup(s32 weaponType);
```

Tests whether a weapon belongs to the first switch group, weapons 3 to 6.

Behavior:

- Range test with no side effects; the switch code then sets the player's weaponChanged flag.

Parameters:

- `weaponType`: Weapon index.

Returns: 1 for 3 to 6, otherwise 0.

### Weapon_IsSecondarySwitchGroup

```c
s32 Weapon_IsSecondarySwitchGroup(s32 weaponType);
```

Tests whether a weapon belongs to the second switch group: 2, 7 to 9 and 13 to 15.

Behavior:

- Membership test with no side effects; the switch code then sets the player's secondaryChanged flag.

Parameters:

- `weaponType`: Weapon index.

Returns: 1 for a member, otherwise 0.

### Weapon_IsSpecialSwitchGroup

```c
s32 Weapon_IsSpecialSwitchGroup(s32 weaponType);
```

Tests whether a weapon belongs to the third switch group, weapons 10 to 12.

Behavior:

- Range test with no side effects; the switch code then sets the player's specialChanged flag.

Parameters:

- `weaponType`: Weapon index.

Returns: 1 for 10 to 12, otherwise 0.

### Weapon_CheckProfileFirePermission

```c
s32 Weapon_CheckProfileFirePermission(Player *pThis);
```

Decides whether a player may fire the selected weapon under profile unlock rules (European builds).

Behavior:

- A stunned player is refused; computer players and controller modes other than 1 are allowed. Otherwise returns the profile's unlock bit for the weapon; when it is 0 plays sound 3405 and posts the localized weapon notice to the player's view.

Parameters:

- `pThis`: Player to test.

Returns: Nonzero when firing is allowed, otherwise 0.

### Weapon_ApplySwitchAndRequestIdle

```c
void Weapon_ApplySwitchAndRequestIdle(void *actor, void *fireState);
```

Applies the pending weapon switch and requests weapon state 0 (European builds).

Behavior:

- Calls Weaponai_ApplyWeaponSwitch, then Actor_RequestActorState with state 0.

Parameters:

- `actor`: Weapon actor.
- `fireState`: Weapon fire state.

### Weapon_CheckSinglePlayerFirePermission

```c
int Weapon_CheckSinglePlayerFirePermission(Player *player);
```

Decides whether a lone human player may fire the selected weapon (non-European builds).

Behavior:

- A stunned player is refused; computer players, and any game where g_gameSettings.players is not 1, are allowed. Otherwise returns the profile's unlock bit for the weapon; when it is 0 plays sound 3405 and posts the weapon notice to the player's view.

Parameters:

- `player`: Player to test.

Returns: Nonzero when firing is allowed, otherwise 0.

### Weapon_InitializeChargeAndLoopSound

```c
void Weapon_InitializeChargeAndLoopSound(Player *actorView, WeaponFireState *fireState);
```

Starts the weapon's refire delay and, for weapon 5, its looping sound.

Behavior:

- Sets charge to the selected weapon's chargeRate times g_heldFireWeaponChargeRateScale. For weapon 5 with no secondary sound playing, starts sound 1130 on that handle.

Parameters:

- `actorView`: Weapon actor whose controller is the owning player.
- `fireState`: Fire state whose charge is set.

### Weapon_DrawWeaponLookupModel

```c
void Weapon_DrawWeaponLookupModel(void *actorStorage, Dest *weaponState, Lookup *lookup);
```

Draws the held weapon model in the owner's first-person view.

Behavior:

- Draws nothing without a camera, with live menu nodes on it in local matches, for weapon 1 while fireEnabled is 0, or for weapons 18 and up with no ammo. Otherwise draws lookup->value with the actor's matrices and lighting, passing fireFrame for weapons 0, 1 and 14 and -1 for others.

Parameters:

- `actorStorage`: Weapon level actor.
- `weaponState`: Fire state supplying fireEnabled.
- `lookup`: Holds the model resource.

### Weapon_InitializeFireStateCallbacks

```c
void Weapon_InitializeFireStateCallbacks(void *actor, void *fireState);
```

Initializes a weapon fire state with its callbacks and defaults and equips the pending weapon.

Behavior:

- Installs g_weaponFireStateCallbackTable and the enter and draw callbacks, clears counters and charge, sets fireMode and fireEnabled to 1 and initialCharge, clears actor->team, then calls the version's switch-and-idle routine (Weapon_ApplySwitchAndRequestIdle in European builds, otherwise Weaponai_InitializeSwitchAndRequestIdle).

Parameters:

- `actor`: Weapon actor.
- `fireState`: Fire state to initialize.

### Weapon_PickRandomArmedWeapon

```c
s32 Weapon_PickRandomArmedWeapon(void *player);
```

Picks a random weapon among those 0 to 15 that the player has ammo for.

Behavior:

- Draws 0 to 21 from Graphu64_NextRandom, then walks forward from the selected weapon, wrapping from 15 to 0, until that many plus one usable weapons have been passed.

Parameters:

- `player`: Player whose weapons are walked.

Returns: The weapon index reached; the selected weapon if the random remainder is negative.

### Weapon_ApplySwitchAndSetSingleRound

```c
void Weapon_ApplySwitchAndSetSingleRound(void *part, WeaponFireState *body);
```

Applies the pending weapon switch and resets the fire state to single fire (European builds).

Behavior:

- Calls Weaponai_ApplyWeaponSwitch, then sets mode and rounds to 1.

Parameters:

- `part`: Weapon actor.
- `body`: Weapon fire state.

### Weapon_ResetControllerAndSpin

```c
void Weapon_ResetControllerAndSpin(LevelActor *actor, WeaponFireState *fireState);
```

Resets the owner's controller mode and the weapon spin, then resolves a latched trigger.

Behavior:

- Sets controllerMode to 1, clears controllerOwner, controllerTimer, spin and spinStep. If triggerMode is set and Weaponai_TryRequestFiringState starts nothing, requests weapon state 2.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `fireState`: Weapon fire state.

### Weapon_IsTriggerReleasedOrBlocked

```c
s32 Weapon_IsTriggerReleasedOrBlocked(LevelActor *actor, void *unusedFireState, Player *actorView);
```

Tests whether sustained fire must stop.

Behavior:

- Returns 1 when the owner's cooldown exceeds g_weaponTriggerStunThreshold. For an AI-driven computer player it reads and clears the AI fire request and returns 1 if there was none. Otherwise returns 1 unless input flag 0x2000 is set, the player is not locked and has ammo.

Parameters:

- `actor`: Weapon actor.
- `unusedFireState`: Unused.
- `actorView`: Owning player.

Returns: 1 to stop, 0 to keep firing.

### Weapon_ReleaseLinkedActorHandles

```c
void Weapon_ReleaseLinkedActorHandles(void *weaponActor);
```

Silences the weapon owner's attached sounds.

Behavior:

- Calls Player_ReleaseObjectHandles on the actor's controller, stopping and clearing both handles.

Parameters:

- `weaponActor`: Weapon actor whose controller is the player.

### Weapon_InitializeChargeForWeaponEight

```c
void Weapon_InitializeChargeForWeaponEight(Player *actorView, WeaponFireState *fireState);
```

Starts the weapon's refire delay and, for weapon 8, its looping sound.

Behavior:

- Sets charge to the selected weapon's chargeRate times g_spinWeaponChargeRateScale. For weapon 8 with no secondary sound playing, starts sound 2620 on that handle.

Parameters:

- `actorView`: Weapon actor whose controller is the owning player.
- `fireState`: Fire state whose charge is set.

### Weapon_UpdateTriggerReleaseState

```c
void Weapon_UpdateTriggerReleaseState(void *actor, void *attack);
```

Resolves a latched trigger by firing or returning the weapon to rest.

Behavior:

- With triggerMode set, a successful Weaponai_TryRequestFiringState clears it and sets queuedAction to -1; otherwise requests state 2, first stopping the secondary sound for weapons 0, 8 and 14 (weapon 8 also plays sound 2622). Then resets the controller mode and timer. With it clear, weapon 12 with input 0x4000 releases the player's particle emitters.

Parameters:

- `actor`: Weapon actor.
- `attack`: Weapon fire state.

### Weapon_ReleaseHandlesAndExitState39

```c
void Weapon_ReleaseHandlesAndExitState39(void *weaponActor);
```

Silences the owner and ends held alternate fire state 39.

Behavior:

- Stops both attached sounds; if the player state is 39, switches the player to state 2.

Parameters:

- `weaponActor`: Weapon actor whose controller is the player.

### Weapon_PlayStartupCue9E2

```c
void Weapon_PlayStartupCue9E2(void *weaponActor);
```

Starts attached sound 2530 (0x9E2) if the owner has no secondary sound.

Behavior:

- Calls Playerai_StartSecondaryAttachedSound only when secondHandle is 0.

Parameters:

- `weaponActor`: Weapon actor whose controller is the player.

### Weapon_AdvanceSpinAndTriggerMode

```c
void Weapon_AdvanceSpinAndTriggerMode(Player *actor, WeaponFireState *attack);
```

Advances the weapon spin, drives the controller record's spin rate and resolves a latched trigger.

Behavior:

- Adds twice spin times frame time to spinStep and writes a rate proportional to the spin magnitude, or a clamp value past the limit, to the owner's controller698 record. With triggerMode set, sets mode 2 and tries the firing state; on success sets mode 1 and stops the secondary sound.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `attack`: Weapon fire state.

### Weapon_ApplyScaledSideYaw

```c
void Weapon_ApplyScaledSideYaw(void *obj, Event *event);
```

Yaws a matrix opposite to an event source's speed when the event side matches the weapon class mode.

Behavior:

- Turns by minus speed times g_weaponSideYawSpeedScale when g_playerWeaponClassMode is 1 and side is 2, or the mode is not 1 and side is 0.

Parameters:

- `obj`: Matrix to turn.
- `event`: Event with source speed and side.

### Weapon_UpdateNormalFireAction

```c
void Weapon_UpdateNormalFireAction(void *actor, WeaponFireState *attack);
```

Runs the ordinary fire update: switch when empty, otherwise try to fire or continue the pose's action.

Behavior:

- Without ammo selects Weaponai_FindNextUsableWeapon into weapon. Otherwise sets mode 1 and, if no firing state starts and the actor lacks WEAPON_FLAG_HOLD_ACTION, requests the state from g_weaponActionRecords for the player's pose.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `attack`: Weapon fire state.

### Weapon_InitializeChargeAndStartupCues

```c
void Weapon_InitializeChargeAndStartupCues(Player *actorView, WeaponFireState *fireState);
```

Fires the startup effect and sounds of a charge weapon and starts its refire delay.

Behavior:

- Clears cueTimer, dispatches effect 1017 (human with class mode 1) or 1227, starts sounds 1930 and 1920, and sets charge from the weapon's chargeRate times g_weaponStartupChargeRateScale. Weapon 8 without a secondary sound also starts 2620.

Parameters:

- `actorView`: Weapon actor whose controller is the player.
- `fireState`: Fire state whose cueTimer and charge are set.

### Weapon_ApplySideDependentYaw

```c
void Weapon_ApplySideDependentYaw(void *object, Event *event);
```

Yaws a matrix by an event source's speed with a sign and scale chosen by event side and weapon class mode.

Behavior:

- In class mode 1, side 1 turns by -speed and side 2 by 2*speed; otherwise only side 0 turns, by -2*speed.

Parameters:

- `object`: Matrix to turn.
- `event`: Event with source speed and side.

### Weapon_EnterChargeStateWithCues

```c
void Weapon_EnterChargeStateWithCues(Player *actor, WeaponFireState *fireState);
```

Enters the weapon charge state with its effect and sounds, unless the fire mode is 2.

Behavior:

- Mode 2 switches the player to state 2. Otherwise sets cueTimer, dispatches effect 1019 (human with class mode 1) or 1229, requests weapon state 4, starts sounds 2423 and 2420 and sets charge from the weapon's chargeRate. Weapon 8 without a secondary sound also starts 2620.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `fireState`: Weapon fire state.

### Weapon_EmptyChargeStateHook

```c
void Weapon_EmptyChargeStateHook(void);
```

Fills a charge state callback slot with no work.

Behavior:

- Does nothing.

### Weapon_SetDelayAndRequestAlternateFireState

```c
void Weapon_SetDelayAndRequestAlternateFireState(void *actor, struct Shared_Particle *particle);
```

Starts a timed delay and moves the weapon to state 8.

Behavior:

- Writes g_weaponDelayStateLifetime (300) to the record's lifetime field and requests weapon state 8, passing the same record as the state controller.

Parameters:

- `actor`: Weapon actor.
- `particle`: Record used both for the timer and as the state controller.

### Weapon_EmptyAlternateFireHook

```c
void Weapon_EmptyAlternateFireHook(void);
```

Fills an alternate fire callback slot with no work.

Behavior:

- Does nothing.

### Weapon_UpdateHeldAlternateFire

```c
void Weapon_UpdateHeldAlternateFire(void *weaponActor, void *attack);
```

Sustains a held alternate fire while input, health and ammo allow.

Behavior:

- Sets mode 2; without ammo selects the next usable weapon and returns. Once animationTime reaches the threshold begins held alternate fire. Without input 0x4000 or with health 0, requests state 2, ends it and sets mode 1. A successful firing request also ends it.

Parameters:

- `weaponActor`: Weapon actor whose controller is the player.
- `attack`: Weapon fire state.

### Weapon_UpdateSpecialFireAndAmmo

```c
void Weapon_UpdateSpecialFireAndAmmo(void *weaponActor, void *attack);
```

Updates a particle-emitting weapon: releases emitters, switches when empty, otherwise fires or continues.

Behavior:

- When not stunned, input 0x4000 releases the player's emitters unless a set profile flag coincides with frag tag. Without ammo it selects the next weapon once no list-one effects remain. Otherwise, if no firing state starts and actor flag 0x400 is clear, requests the pose's action.

Parameters:

- `weaponActor`: Weapon actor whose controller is the player.
- `attack`: Weapon fire state.

### Weapon_RequestReleaseOnEnabledEvent

```c
void Weapon_RequestReleaseOnEnabledEvent(void *actor, struct WeaponEventSource *eventSource);
```

Returns the weapon to state 2 when the record's event flag is enabled.

Behavior:

- Requests state 2 if eventEnabled is nonzero, passing the record as the state controller.

Parameters:

- `actor`: Weapon actor.
- `eventSource`: Fire state record holding the flag.

### Weapon_PlayStartupCue80C

```c
void Weapon_PlayStartupCue80C(void *weaponActor);
```

Starts attached sound 2060 (0x80C) if the owner has no secondary sound.

Behavior:

- Calls Playerai_StartSecondaryAttachedSound only when secondHandle is 0.

Parameters:

- `weaponActor`: Weapon actor whose controller is the player.

### Weapon_UpdateAlternateTriggerCompletion

```c
void Weapon_UpdateAlternateTriggerCompletion(LevelActor *actor, WeaponFireState *fireState);
```

Fires in mode 2 once a trigger has been latched.

Behavior:

- With triggerMode set, sets mode 2 and tries the firing state; on success sets mode 1 and stops the owner's secondary sound.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `fireState`: Weapon fire state.

### Weapon_EaseSpinAndUpdateFeedback

```c
void Weapon_EaseSpinAndUpdateFeedback(Player *actor, void *fireState);
```

Eases the weapon spin toward its variant's target and drives the controller record's spin rate from it.

Behavior:

- Variant 5 eases spin toward g_weaponEasedSpinSpinTarget times its scale, others toward 0, at rate 0.4. Writes a rate proportional to the spin magnitude, or a clamp value past the limit, to the owner's controller698 record.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `fireState`: Weapon fire state.

### Weapon_ApproachSpinPhaseAndRelease

```c
void Weapon_ApproachSpinPhaseAndRelease(void *actor, struct WeaponFireState *fireState);
```

Winds the spin step toward its release target and returns the weapon to rest on arrival.

Behavior:

- Moves spinStep toward g_weaponReleaseSpinTarget (600) by frame time and requests state 2 once it is at or above the target.

Parameters:

- `actor`: Weapon actor.
- `fireState`: Weapon fire state.

### Weapon_TranslateEventSixByPitch

```c
void Weapon_TranslateEventSixByPitch(void *matrix, void *eventStorage);
```

Shifts a matrix vertically by the actor's pitch for pose event index 6.

Behavior:

- When the event index is 6, applies a local translation of (0, actor pitch, 0); otherwise nothing.

Parameters:

- `matrix`: Matrix to translate.
- `eventStorage`: Pose context with the index and actor.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [actorresourceheader](../../Include/Common/actorresourceheader.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [rec](../../Include/Common/rec.md), [rangenode](../../Include/Render/rangenode.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md)
- Used By: none
- Related Blobs: none
