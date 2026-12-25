<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weapon.md) | [Up](../../Home.md) | [Next](weaponshake.md)

# weaponai

Source: `Source/Ai/weaponai.c`

## Data

None.

## Functions

### Weaponai_DrawRedMarkerQuad

```c
void Weaponai_DrawRedMarkerQuad(void *object, void *drawContext);
```

Draws a red translucent marker shape at a node's matrix.

Behavior:

- If the node's `overlayState` is set, appends matrix and render state commands to g_displayListCursor, rewrites the four g_weaponRedMarkerVertices and draws two triangles; when its `aimTarget` is set also draws a red particle quad. Uses the g_lightingBufferIndex matrix copy.

Parameters:

- `object`: Marker actor holding the node.
- `drawContext`: Unused.

### Weaponai_FindNextUsableWeapon

```c
s32 Weaponai_FindNextUsableWeapon(void *player);
```

Finds a replacement weapon with ammo, searching slot categories above the current one, then below.

Behavior:

- Takes the selected weapon's category (0 if outside 0 to 7), checks the first slot of each category from one higher up to 7, then from one lower down to 1. Slot 6 needs at least 11 ammo[0]. In the upward pass computer players skip slots 18 and up.

Parameters:

- `player`: Player to search.

Returns: The weapon index, or 0 when none qualifies.

### Weaponai_NextAvailableWeapon

```c
s32 Weaponai_NextAvailableWeapon(ObjectWeaponsNextAvailableWeapon *player);
```

Cycles to the next weapon with ammo in slot category order, wrapping around.

Behavior:

- Checks categories above the selected one up to 7, then from 1 up to below it. If none has ammo plays sound 3405.

Parameters:

- `player`: View of the player's weapon category table and selection.

Returns: The new weapon index, or the current selection when none qualifies.

### Weaponai_UpdateCallbacksAndTimers

```c
void Weaponai_UpdateCallbacksAndTimers(void *actorStorage, void *stateController);
```

Per-frame weapon update: ticks timers, handles a pending switch and runs the weapon callbacks.

Behavior:

- Returns while the owner is stunned. Reaction flag 0x2000 scales the frame time for this update. Counts down cooldown and charge, clears the actor's `team`, requests state 1 for action code 1 or a changed weapon, calls the hook and weapon callbacks, updates the held model and restores the frame time.

Parameters:

- `actorStorage`: Weapon marker actor with its owner.
- `stateController`: Weapon fire state.

### Weaponai_InitializeSwitchAndRequestIdle

```c
void Weaponai_InitializeSwitchAndRequestIdle(void *actor, void *weaponFireState);
```

Equips the pending weapon and requests weapon state 0 (non-European builds).

Behavior:

- Unless the weapon is unchanged and g_world.mode is 4, sets the switch group flag and selectedAction, loads the animation table and count, posts the weapon name after frame 5 and clears spin, charge and actor color. Always requests state 0.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `weaponFireState`: Weapon fire state.

### Weaponai_InitializeSwitchForSingleRound

```c
void Weaponai_InitializeSwitchForSingleRound(void *actor, WeaponFireState *fireState);
```

Equips the pending weapon and resets the fire state to single fire (non-European builds).

Behavior:

- Unless the weapon is unchanged and g_world.mode is 4, sets the switch group flag and selectedAction, loads the animation, posts the weapon name after frame 5 and clears spin, charge and actor color. Always sets mode and rounds to 1.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `fireState`: Weapon fire state.

### Weaponai_CanStartFiring

```c
s32 Weaponai_CanStartFiring(void *owner, void *slot);
```

Applies the general and weapon-specific conditions for starting a shot.

Behavior:

- Refuses while charge is positive, without ammo, when the player is the frag tag marked one, stunned or busy. Extra rules: weapon 1 needs rounds; weapon 9 limits mode 2 by cooldown and 50 ammo and mode 1 by 10; weapon 11 is blocked by flag 0x4000; weapon 12 allows under 3 live effects; weapon 18 needs controller mode 2.

Parameters:

- `owner`: Weapon actor whose controller is the player.
- `slot`: Weapon fire state.

Returns: 1 when firing may start, otherwise 0.

### can_fire_Weaponai_TryRequestFiringState

```c
static inline s32 can_fire_Weaponai_TryRequestFiringState(char *player);
```

Unlock gate used when a repeating shot is requested.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice for g_alternateFireMessageDuration.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_TryRequestFiringState

```c
s32 Weaponai_TryRequestFiringState(void *actor, void *attack);
```

Starts a firing state when the trigger is down and the weapon can fire.

Behavior:

- Returns 0 while cooldown exceeds g_weaponTriggerCooldownLimit. The trigger is the AI fire request (cleared on read) for AI-driven computer players, else the fire input. In repeat mode, if unlocked, requests the repeat state; otherwise requests the single state and clears triggerMode.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `attack`: Weapon fire state.

Returns: 2 for the repeat state, 1 for a single shot, 0 when nothing starts.

### can_toggle_mode

```c
static inline s32 can_toggle_mode(Player *player);
```

Unlock gate for toggling the fire mode.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_UpdateAlternateFire

```c
void Weaponai_UpdateAlternateFire(void *actor, void *attack);
```

Updates a two-mode weapon: ammo fallback, mode toggle, then firing.

Behavior:

- Without ammo, mode 2 drops to 1; if still empty or already in mode 1, selects the next weapon and returns. Action flag 0x4000 on weapons below 18, if unlocked, toggles modes 1 and 2, with a refusal notice when mode 2 lacks ammo; weapon flag 0x20 mirrors it into chargeEnabled. Then tries to fire, else requests the pose's action unless actor flag 0x400 is set.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `attack`: Weapon fire state.

### Weapon_UpdateIdleWeaponSelection

```c
void Weapon_UpdateIdleWeaponSelection(LevelActor *levelActor, void *weaponFireState);
```

Settles an idle weapon: ammo fallback, end held fire, then taunt or re-equip (non-European builds).

Behavior:

- With count set and no ammo in fire mode 2, drops to mode 1 and selects the next weapon if still empty. Ends held alternate fire and clears animation state, speed and fireCounter. A frag tag marked player plays a skin sound on action flag 0x2000; others, for action codes other than 1 and 7 with count set, go through Weaponai_InitializeSwitchAndRequestIdle.

Parameters:

- `levelActor`: Weapon actor whose controller is the player.
- `weaponFireState`: Weapon fire state.

### can_fire_Weaponai_UpdateSpinAndAlternateFire

```c
static inline s32 can_fire_Weaponai_UpdateSpinAndAlternateFire(char *player);
```

Unlock gate for the charged alternate shot.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### released_Weaponai_UpdateSpinAndAlternateFire

```c
static inline s32 released_Weaponai_UpdateSpinAndAlternateFire(void *actor, char *player);
```

Tests whether a charging weapon's trigger counts as released.

Behavior:

- Returns 1 when cooldown exceeds g_weaponAlternateStunLimit. AI-driven computer players read and clear the AI fire request. Others need input 0x2000, not locked, and ammo.

Parameters:

- `actor`: Weapon actor.
- `player`: Owning player.

Returns: 1 when released, otherwise 0.

### Weaponai_UpdateSpinAndAlternateFire

```c
void Weaponai_UpdateSpinAndAlternateFire(LevelActor *actor, WeaponFireState *fire);
```

Updates a spin-up weapon: charged alternate shot on demand, otherwise spin grows as it fires.

Behavior:

- Selects the next weapon if empty. Action flag 0x4000 in mode 1, if unlocked, requests state 5 and mode 2 with at least 50 ammo[1], else refuses with sound and notice. Otherwise, if a firing state starts, grows spin, sets the model animation speed (capped at 1), spinStep and mode 1; if not, requests the pose's action unless actor flag 0x400 is set.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fire`: Weapon fire state.

### Weaponai_SelectReleasedFireState

```c
void Weaponai_SelectReleasedFireState(Player *actor, void *stateController);
```

Picks the follow-up state once the fire input is released.

Behavior:

- Does nothing while input 0x2000 is held. Weapon 0, and weapon 2 outside modes 1 and 2, use state 5 if releaseLevel exceeds g_weaponAlternateFireDelayLimit, else 9. Weapon 2 uses 5 in mode 1 and 9 in mode 2. Other weapons use 7 when exactly 1 ammo remains, else 5.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `stateController`: Weapon fire state.

### Weaponai_UpdateChargeAndRepeatCue

```c
void Weaponai_UpdateChargeAndRepeatCue(LevelActor *actor, WeaponFireState *attack);
```

Sustains a charge weapon, repeating its fire effect until the trigger is released.

Behavior:

- On release requests state 2, stops both attached sounds, plays sound 1940 and eases charge toward the first alternate scale. Otherwise eases it toward the second and, each time cueTimer runs out, adds the interval back and dispatches effect 1017 (human with class mode 1) or 1227.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `attack`: Weapon fire state.

### can_fire_Weaponai_DecaySpinAndActivateEffect

```c
static inline s32 can_fire_Weaponai_DecaySpinAndActivateEffect(char *player);
```

Unlock gate for activating the spin weapon's effect.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_DecaySpinAndActivateEffect

```c
void Weaponai_DecaySpinAndActivateEffect(LevelActor *actor, WeaponFireState *weapon);
```

Winds down the barrel spin and activates the timed player effect on the alternate input.

Behavior:

- Decays spin unless variant is 4, advances spinStep and sets the model animation speed (capped at 1). With input 0x4000, permission and ammo[1] above 0, plays sound 1980 if the effect is off, sets reactionFlags 0x18400 and fxTime 25. No ammo is deducted here.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `weapon`: Weapon fire state.

### can_fire_Weaponai_ToggleFiringModeWithAmmoCheck

```c
static inline s32 can_fire_Weaponai_ToggleFiringModeWithAmmoCheck(char *player);
```

Unlock gate for toggling between two fire modes.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_ToggleFiringModeWithAmmoCheck

```c
void Weaponai_ToggleFiringModeWithAmmoCheck(LevelActor *actor, WeaponFireState *fireState);
```

Updates a two-mode weapon: ammo fallback, mode toggle, then firing.

Behavior:

- Without ammo, mode 2 drops to 1; if still empty or already in mode 1, selects the next weapon and returns. Action flag 0x4000, if unlocked, toggles modes 1 and 2, refusing with sound and notice when mode 2 lacks ammo. Then tries to fire, else requests the pose's action unless actor flag 0x400 is set.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Weapon fire state.

### released_Weaponai_UpdateSpinAndRepeatCue

```c
static inline s32 released_Weaponai_UpdateSpinAndRepeatCue(void *actor, Player *player);
```

Tests whether a spin-charge weapon's trigger counts as released.

Behavior:

- Returns 1 when cooldown exceeds g_weaponChargeCooldownLimit. AI-driven computer players read and clear the AI fire request. Others need input 0x2000, not locked, and ammo.

Parameters:

- `actor`: Weapon actor.
- `player`: Owning player.

Returns: 1 when released, otherwise 0.

### Weaponai_UpdateSpinAndRepeatCue

```c
void Weaponai_UpdateSpinAndRepeatCue(LevelActor *actor, WeaponFireState *attack);
```

Sustains a spin-charge weapon, repeating its fire effect until the trigger is released.

Behavior:

- On release requests state 2, stops both attached sounds and plays sound 2424. Otherwise eases spin toward g_weaponChargeSpinTarget times its scale and, each time cueTimer runs out, restarts it and dispatches effect 1019 (human with class mode 1) or 1229.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `attack`: Weapon fire state.

### Weaponai_SettleSpinToThirdTurn

```c
void Weaponai_SettleSpinToThirdTurn(LevelActor *actor, WeaponFireState *fireState);
```

Spins down a three-barrel style spin and parks its angle on a third of a turn.

Behavior:

- Unless variant is 4, decays a positive spin; once spin is not positive, zeroes it, wraps spinStep below 2 pi and eases it to the nearest of 0, 2pi/3, 4pi/3 or 2pi. Then advances spinStep by the spin and sets the controller record's speed from the spin magnitude, capped at 1.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Weapon fire state.

### can_fire_Weaponai_UpdateSpinAndRepeatCue

```c
static inline s32 can_fire_Weaponai_UpdateSpinAndRepeatCue(Player *player);
```

Unlock gate used by the animated fire mode toggle.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_UpdateAnimatedFiringMode

```c
void Weaponai_UpdateAnimatedFiringMode(LevelActor *actor, WeaponFireState *fireState);
```

Updates a rotating-frame weapon with single and fast fire modes.

Behavior:

- Falls back to mode 1 or the next weapon when out of ammo. Action flag 0x4000 with rounds left, if unlocked, toggles mode and sets rounds to 1. Eases fireSpin down to 1 (mode 1) or up to 2 (mode 2), advances fireFrame modulo 8, then tries to fire, else requests the pose's action unless WEAPON_FLAG_HOLD_ACTION is set.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Weapon fire state.

### can_fire_Weaponai_TryEnterAmmoCostState

```c
static inline s32 can_fire_Weaponai_TryEnterAmmoCostState(char *player);
```

Unlock gate for the 25-ammo shot.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice for g_ammoCostScreenMessageDuration.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_TryEnterAmmoCostState

```c
void Weaponai_TryEnterAmmoCostState(LevelActor *actor, WeaponFireState *fireState);
```

Starts a shot that requires 25 ammo on the alternate input.

Behavior:

- Sets mode 1; without ammo selects the next weapon and returns. With input 0x4000, permission and health, at least 25 ammo[0] plays sound 1070 and requests state 11; less refuses with sound and notice when the input is newly in actionFlags. Without that input, tries to fire, else requests the pose's action unless flag 0x400 is set.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Weapon fire state.

### can_fire_Weaponai_TryEnterAlternateFireState

```c
static inline s32 can_fire_Weaponai_TryEnterAlternateFireState(char *player);
```

Unlock gate for alternate fire state 8.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the version's weapon notice for g_alternateFireLockedNoticeDuration.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_TryEnterAlternateFireState

```c
void Weaponai_TryEnterAlternateFireState(LevelActor *actor, void *attack);
```

Enters alternate fire state 8 on the alternate input, otherwise handles ordinary firing.

Behavior:

- Without ammo selects the next weapon and returns. Action flag 0x4000, if unlocked, requests state 8. Otherwise tries to fire, else requests the pose's action unless actor flag 0x400 is set.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `attack`: Weapon fire state.

### can_fire_Weaponai_TryEnterAlternateAmmoMode

```c
static inline s32 can_fire_Weaponai_TryEnterAlternateAmmoMode(char *player);
```

Unlock gate for switching to the second fire mode.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice for g_alternateAmmoScreenMessageDuration.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_TryEnterAlternateAmmoMode

```c
void Weaponai_TryEnterAlternateAmmoMode(LevelActor *actor, WeaponFireState *fireState);
```

Starts the second fire mode on the alternate input, requiring 48 ammo for weapon 4.

Behavior:

- Selects the next weapon if empty. Action flag 0x4000 in mode 1, if unlocked, requests state 5 and mode 2, or for weapon 4 with ammo[0] under 48 refuses with sound and notice. Otherwise a started firing state sets mode 1; else requests the pose's action unless actor flag 0x400 is set.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Weapon fire state.

### can_fire_Weaponai_TryEnterChargedAlternateMode

```c
static inline s32 can_fire_Weaponai_TryEnterChargedAlternateMode(char *player);
```

Unlock gate for the 50-ammo alternate shot.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice for g_chargedAlternateScreenMessageDuration.

Parameters:

- `player`: Player to test.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_TryEnterChargedAlternateMode

```c
void Weaponai_TryEnterChargedAlternateMode(LevelActor *actor, WeaponFireState *fireState);
```

Starts an alternate shot requiring 50 ammo on the alternate input.

Behavior:

- Selects the next weapon if empty. Action flag 0x4000 in mode 1, if unlocked: with ammo[1] at least 50 sets mode 2, plays sound 2851 and requests state 5; else refuses with sound and notice. Otherwise a started firing state sets mode 1 and clears spinStep; else requests the pose's action unless actor flag 0x400 is set.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Weapon fire state.

### can_fire_Weaponai_UpdateForceMarkerTrigger

```c
static inline s32 can_fire_Weaponai_UpdateForceMarkerTrigger(char *player, f32 *scale);
```

Unlock gate with a caller-supplied notice duration.

Behavior:

- Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise checks the profile unlock bit, and when clear plays sound 3405 and posts the version's weapon notice.

Parameters:

- `player`: Player to test.
- `scale`: Pointer to the notice display duration.

Returns: Nonzero when allowed, otherwise 0.

### Weaponai_UpdateForceMarkerTrigger

```c
void Weaponai_UpdateForceMarkerTrigger(LevelActor *actor, WeaponFireState *attack);
```

Turns alternate-input gestures into force marker placement, then handles ordinary firing.

Behavior:

- Selects the next weapon if empty. While input 0x4000 is held and unlocked, arms triggered; action flag 0x2000 then toggles a repulse marker. Releasing without that toggles an attract marker. EU_X builds use the European toggle. Then tries to fire, else requests the pose's action unless actor flag 0x400 is set.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `attack`: Weapon fire state.

### Weaponai_UpdateHeldFire

```c
void Weaponai_UpdateHeldFire(LevelActor *actor, WeaponFireState *attack);
```

Resolves a latched trigger according to the weapon, firing or ending the action.

Behavior:

- With triggerMode set: weapons 4, 14 and 15 always end; weapon 10 succeeds with input 0x4000 and ammo[2]; weapon 3 with inputs 0x6000, ammo[0] and ammo[1]; others try the firing state. Success clears triggerMode. Failure requests state 2 (weapon 5 first silences and plays sound 1120), or for an unlocked weapon 3 with gear 2 state 11 and held alternate fire. Then resets the controller mode and timer.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `attack`: Weapon fire state.

### Weaponai_ForwardActorStateRequest

```c
void Weaponai_ForwardActorStateRequest(void *actor, void *stateController, s32 action);
```

Passes a weapon state request through to the actor state system.

Behavior:

- Calls Actor_RequestActorState with the same arguments and discards its result.

Parameters:

- `actor`: Actor to change.
- `stateController`: State controller.
- `action`: State to request.

### Weaponai_ApplyWeaponSwitch

```c
void Weaponai_ApplyWeaponSwitch(void *part, void *body);
```

Equips the owner's pending weapon without requesting a state.

Behavior:

- Unless the weapon is unchanged and g_world.mode is 4, sets the switch group flag and selectedAction, loads the animation table and count, posts the weapon name (localized in European builds) after frame 5 and clears spin, charge and actor color.

Parameters:

- `part`: Weapon actor whose controller is the player.
- `body`: Weapon fire state.

### Weaponai_UpdateAfterAmmoModeChange

```c
void Weaponai_UpdateAfterAmmoModeChange(LevelActor *levelActor, void *weaponSlot);
```

Settles an idle weapon: ammo fallback, end held fire, then taunt or re-equip (European builds).

Behavior:

- With count set and no ammo in fire mode 2, drops to mode 1 and selects the next weapon if still empty. Ends held alternate fire and clears animation state, speed and fireCounter. A frag tag marked player plays a skin sound on action flag 0x2000; others, for action codes other than 1 and 7 with count set, apply the switch and request state 0.

Parameters:

- `levelActor`: Weapon actor whose controller is the player.
- `weaponSlot`: Weapon fire state.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [actorresourceheader](../../Include/Common/actorresourceheader.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [rec](../../Include/Common/rec.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector4f](../../Include/Common/vector4f.md), [pak_load](../../Include/Menu/pak_load.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md), [types](../../Include/types.md), [channel](../Engine/Audio/channel.md)
- Used By: none
- Related Blobs: none
