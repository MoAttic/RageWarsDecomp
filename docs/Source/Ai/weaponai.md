<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weapon.md) | [Up](../../Home.md) | [Next](weaponshake.md)

# weaponai

Source: `Include/Ai/weaponai.h`, `Source/Ai/weaponai.c`

## Data

### struct WeaponAlternateFireFlagsView

```c
struct WeaponAlternateFireFlagsView
```

The alternate fire flag word of a weapon player.

Behavior:

- Alternate fire code reads the flag word through this layout.

### struct WeaponReleasedFireLevelView

```c
struct WeaponReleasedFireLevelView
```

The level value used when a weapon trigger is released.

Behavior:

- Released fire code reads the level value through this layout.

## Functions

### Weaponai_DrawRedMarkerQuad

```c
void Weaponai_DrawRedMarkerQuad(void *object, void *drawContext);
```

Draws a red marker quad at the node's matrix and an optional red particle quad.

Behavior:

- A red marker quad shows where the node sits, with a red particle quad when one is set.

Parameters:

- `object`: Marker actor with the node.
- `drawContext`: Draw context, unused.

### Weaponai_FindNextUsableWeapon

```c
s32 Weaponai_FindNextUsableWeapon(void *player);
```

Finds the next weapon category with ammo, searching upward then downward from the selected weapon.

Behavior:

- The caller gets the nearest weapon category that still has ammo, looking upward first and then downward.

Parameters:

- `player`: Player whose weapon slots and ammo are searched.

Returns: The weapon index found, or 0 when none.

### Weaponai_NextAvailableWeapon

```c
s32 Weaponai_NextAvailableWeapon(ObjectWeaponsNextAvailableWeapon *player);
```

Finds the next weapon with ammo by slot category after the selected one, or plays the refusal sound and keeps the selection.

Behavior:

- Cycling weapons skips empty ones, and when none has ammo the selection stays and a refusal sound plays.

Parameters:

- `player`: Player view with the weapon category table and selection.

Returns: The weapon index.

### Weaponai_UpdateCallbacksAndTimers

```c
void Weaponai_UpdateCallbacksAndTimers(void *actorStorage, void *stateController);
```

Counts down the weapon timers, requests state 1 on a weapon change and runs the owner and weapon callbacks, scaling the frame time by the reaction flag.

Behavior:

- Weapon timers run each frame at the reaction rate, a weapon change returns the player to rest, and the handlers run.

Parameters:

- `actorStorage`: Weapon marker actor with its owner.
- `stateController`: Controller with the timers and callback owner.

### Weaponai_InitializeSwitchAndRequestIdle

```c
void Weaponai_InitializeSwitchAndRequestIdle(void *actor, void *weaponFireState);
```

Applies a pending weapon switch to the owner, sets the animation and posts the weapon name, then requests state 0.

Behavior:

- A weapon swap takes effect with its animation and a message naming the new weapon, and the player returns to rest.

Parameters:

- `actor`: Weapon actor whose controller is the owner.
- `weaponFireState`: Fire state that receives the animation and cleared spin.

### Weaponai_InitializeSwitchForSingleRound

```c
void Weaponai_InitializeSwitchForSingleRound(void *actor, WeaponFireState *fireState);
```

Applies a pending weapon switch to the owner, sets the animation and posts the weapon name, then sets mode 1 with one round.

Behavior:

- A weapon swap takes effect with its animation and a message naming the new weapon, and the next shot fires once.

Parameters:

- `actor`: Weapon actor whose controller is the owner.
- `fireState`: Fire state that receives the animation, mode and rounds.

### Weaponai_CanStartFiring

```c
s32 Weaponai_CanStartFiring(void *owner, void *slot);
```

Reports whether the weapon may start firing, by its charge, ammo, recoil and weapon specific conditions.

Behavior:

- A nonzero result means the weapon may fire now, given its charge, ammo, recoil and its own special rules.

Parameters:

- `owner`: Weapon actor whose part controller is the player.
- `slot`: Fire state with the charge, mode and rounds.

Returns: 1 when firing may start, otherwise 0.

### can_fire_Weaponai_TryRequestFiringState

```c
static inline s32 can_fire_Weaponai_TryRequestFiringState(char *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_TryRequestFiringState

```c
s32 Weaponai_TryRequestFiringState(void *actor, void *attack);
```

Requests the firing state when the trigger is down: from the AI's fire request for computer players, or the fire input bit for humans.

Behavior:

- Holding the trigger moves the player into the firing state when the weapon allows it. A nonzero result means it did.

Parameters:

- `actor`: Weapon actor whose controller is the owning player.
- `attack`: Fire state of the weapon.

Returns: 2 for a repeating fire request, 1 for a single shot, 0 for none.

### can_toggle_mode

```c
static inline s32 can_toggle_mode(Player *player);
```

Reports whether the player may toggle the fire mode, playing a refusal sound and posting a locked notice when the weapon is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when allowed, otherwise 0.

### Weaponai_UpdateAlternateFire

```c
void Weaponai_UpdateAlternateFire(void *actor, void *attack);
```

Updates alternate fire: switches weapon when out of ammo, toggles the fire mode on input and then processes the fire trigger.

Behavior:

- Alternate fire switches weapons when ammo runs out, flips the fire mode on input and handles the trigger.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `attack`: Fire state with the mode.

### Weapon_UpdateIdleWeaponSelection

```c
void Weapon_UpdateIdleWeaponSelection(LevelActor *levelActor, void *weaponFireState);
```

Handles the idle weapon: drops the alternate mode and switches weapon when out of ammo, ends held fire and plays the flag carrier sound or requests idle.

Behavior:

- An idle weapon leaves alternate mode, swaps to another weapon when empty and ends held fire.

Parameters:

- `levelActor`: Weapon actor whose controller is the player.
- `weaponFireState`: Fire state with the count and fire mode.

### can_fire_Weaponai_UpdateSpinAndAlternateFire

```c
static inline s32 can_fire_Weaponai_UpdateSpinAndAlternateFire(char *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### released_Weaponai_UpdateSpinAndAlternateFire

```c
static inline s32 released_Weaponai_UpdateSpinAndAlternateFire(void *actor, char *player);
```

Reports whether the trigger counts as released by stun, the AI fire latch, the input flag, a lock or missing ammo.

Parameters:

- `actor`: Weapon actor.
- `player`: Owning player.

Returns: 1 when released, otherwise 0.

### Weaponai_UpdateSpinAndAlternateFire

```c
void Weaponai_UpdateSpinAndAlternateFire(Shared_Actor *actor, WeaponFireState *fire);
```

Runs a charge weapon's fire: enters state 5 once charged to 50, otherwise grows the barrel spin and drives the model animation speed.

Behavior:

- A charge weapon winds its barrel up while firing, and the model animation speeds up with the spin until the charge is full.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fire`: Fire state with the mode and spin.

### Weaponai_SelectReleasedFireState

```c
void Weaponai_SelectReleasedFireState(struct WeaponActorStateView *actor, void *stateController);
```

Chooses the next fire state of a released trigger from the weapon class, fire mode and ammo.

Behavior:

- Letting go of the trigger sends the player to the state its weapon class, fire mode and ammo call for.

Parameters:

- `actor`: Weapon actor state view.
- `stateController`: Fire state controller.

### Weaponai_UpdateChargeAndRepeatCue

```c
void Weaponai_UpdateChargeAndRepeatCue(LevelActor *actor, Dest *attack);
```

Ends the charge on release with a sound and effect, otherwise eases the charge and repeats the charge cue on a timer.

Behavior:

- A charging weapon ends its charge with a sound and effect on release, and repeats its charge cue while it builds.

Parameters:

- `actor`: Weapon actor whose controller is the player.
- `attack`: Fire state with the charge and cue timer.

### can_fire_Weaponai_DecaySpinAndActivateEffect

```c
static inline s32 can_fire_Weaponai_DecaySpinAndActivateEffect(char *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_DecaySpinAndActivateEffect

```c
void Weaponai_DecaySpinAndActivateEffect(Shared_Actor *actor, WeaponFireState *weapon);
```

Decays the barrel spin, drives the animation speed from it and sets the firing flags while the fire input is held with charge.

Behavior:

- The barrel slows down after firing, the animation follows it, and holding fire with charge shows the weapon effect.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `weapon`: Fire state with the spin values.

### can_fire_Weaponai_ToggleFiringModeWithAmmoCheck

```c
static inline s32 can_fire_Weaponai_ToggleFiringModeWithAmmoCheck(char *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_ToggleFiringModeWithAmmoCheck

```c
void Weaponai_ToggleFiringModeWithAmmoCheck(Shared_Actor *actor, WeaponFireState *fireState);
```

Toggles between fire modes 1 and 2 on the alternate input with an ammo check, then fires the state's action unless the fire request handles it.

Behavior:

- The alternate input switches between two fire modes only when ammo allows, and otherwise the weapon fires as it was.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Fire state with the mode.

### released_Weaponai_UpdateSpinAndRepeatCue

```c
static inline s32 released_Weaponai_UpdateSpinAndRepeatCue(void *actor, Player *player);
```

Reports whether the trigger counts as released by stun, the AI fire latch, the input flag, a lock or missing ammo.

Parameters:

- `actor`: Weapon actor.
- `player`: Owning player.

Returns: 1 when released, otherwise 0.

### Weaponai_UpdateSpinAndRepeatCue

```c
void Weaponai_UpdateSpinAndRepeatCue(Shared_Actor *actor, WeaponFireState *attack);
```

Ends the charge on release with a sound, otherwise eases the spin and repeats the charge cue on a timer.

Behavior:

- A spinning weapon ends its charge with a sound on release, and repeats its charge cue while the spin builds.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `attack`: Fire state with the spin and cue timer.

### Weaponai_SettleSpinToThirdTurn

```c
void Weaponai_SettleSpinToThirdTurn(Shared_Actor *actor, WeaponFireState *fireState);
```

Decays the spin and settles its step angle to one of the third turn positions, then sets the animation speed from the spin.

Behavior:

- A spinning barrel slows down and comes to rest on one of three evenly spaced positions.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Fire state with the spin and spin step.

### can_fire_Weaponai_UpdateSpinAndRepeatCue

```c
static inline s32 can_fire_Weaponai_UpdateSpinAndRepeatCue(Player *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_UpdateAnimatedFiringMode

```c
void Weaponai_UpdateAnimatedFiringMode(Shared_Actor *actor, WeaponFireState *fireState);
```

Updates a weapon with an animated fire mode: switches weapon when out of ammo, toggles single and repeating fire on the mode button, eases the fire spin toward its mode's rate, advances the fire frame, then requests the firing state.

Behavior:

- A weapon with an animated fire mode switches weapons when empty and fires with its animation.

Parameters:

- `actor`: Weapon actor whose entity is the owning player.
- `fireState`: Fire state holding the mode and round count.

### can_fire_Weaponai_TryEnterAmmoCostState

```c
static inline s32 can_fire_Weaponai_TryEnterAmmoCostState(char *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_TryEnterAmmoCostState

```c
void Weaponai_TryEnterAmmoCostState(Shared_Actor *actor, WeaponFireState *fireState);
```

Enters state 11 when the fire input is held and the player has at least 25 ammo, otherwise reports the shortage or starts the state's action.

Behavior:

- A shot that costs 25 ammo starts only when the player has that much, and otherwise the player is told about the shortage.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Fire state whose mode is set to 1.

### can_fire_Weaponai_TryEnterAlternateFireState

```c
static inline s32 can_fire_Weaponai_TryEnterAlternateFireState(char *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_TryEnterAlternateFireState

```c
void Weaponai_TryEnterAlternateFireState(Shared_Actor *actor, void *attack);
```

Enters state 8 when the fire input is held and the weapon may fire, otherwise starts the state's action unless the fire request handles it.

Behavior:

- Holding fire starts alternate fire when the weapon may fire, and otherwise the state continues as before.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `attack`: Fire state.

### can_fire_Weaponai_TryEnterAlternateAmmoMode

```c
static inline s32 can_fire_Weaponai_TryEnterAlternateAmmoMode(char *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_TryEnterAlternateAmmoMode

```c
void Weaponai_TryEnterAlternateAmmoMode(Shared_Actor *actor, WeaponFireState *fireState);
```

Enters state 5 and fire mode 2 on the alternate input when the ammo allows, otherwise reports the shortage or starts the state's action.

Behavior:

- The alternate input switches to the second fire mode when ammo allows, and otherwise the player is told about the shortage.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Fire state with the mode.

### can_fire_Weaponai_TryEnterChargedAlternateMode

```c
static inline s32 can_fire_Weaponai_TryEnterChargedAlternateMode(char *player);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice when it is not unlocked.

Parameters:

- `player`: Player to test.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_TryEnterChargedAlternateMode

```c
void Weaponai_TryEnterChargedAlternateMode(Shared_Actor *actor, WeaponFireState *fireState);
```

Enters state 5 and fire mode 2 once the charge reaches 50, otherwise reports the shortage or starts the state's action.

Behavior:

- The second fire mode starts once the charge is full, and otherwise the player is told about the shortage.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `fireState`: Fire state with the mode and spin step.

### can_fire_Weaponai_UpdateForceMarkerTrigger

```c
static inline s32 can_fire_Weaponai_UpdateForceMarkerTrigger(char *player, f32 *scale);
```

Reports whether the player may fire the selected weapon, playing a refusal sound and posting a locked notice of the given duration when it is not unlocked.

Parameters:

- `player`: Player to test.
- `scale`: Display duration of the locked notice.

Returns: 1 when firing is allowed, otherwise 0.

### Weaponai_UpdateForceMarkerTrigger

```c
void Weaponai_UpdateForceMarkerTrigger(Shared_Actor *actor, WeaponFireState *attack);
```

Tracks the aim trigger: sets it on the fire input and toggles the force marker on release, then starts the state's action unless the fire request handles it.

Behavior:

- Holding fire aims the force marker, and releasing it places or removes the marker.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `attack`: Fire state with the trigger flags.

### Weaponai_UpdateHeldFire

```c
void Weaponai_UpdateHeldFire(Shared_Actor *actor, WeaponFireState *attack);
```

Resolves a held trigger: tries the firing state or ends it with weapon specific sounds and state requests, then resets the controller mode.

Behavior:

- A held trigger either starts the firing state or ends the fire with the weapon's own sounds, and the controller mode resets.

Parameters:

- `actor`: Weapon actor whose entity is the player.
- `attack`: Fire state with the trigger mode.

### Weaponai_ForwardActorStateRequest

```c
void Weaponai_ForwardActorStateRequest(void *actor, void *stateController, s32 action);
```

Forwards a state request to Actor_RequestActorState.

Behavior:

- The actor is asked to enter the requested state.

Parameters:

- `actor`: Actor to change.
- `stateController`: State controller passed on.
- `action`: State to request.

### Weaponai_ApplyWeaponSwitch

```c
void Weaponai_ApplyWeaponSwitch(void *part, void *body);
```

Applies a pending weapon switch to the owner, sets the animation and posts the weapon name.

Behavior:

- A weapon swap takes effect with its animation and a message naming the new weapon.

Parameters:

- `part`: Weapon part whose controller is the owner.
- `body`: Fire state that receives the animation and cleared spin.

### Weaponai_UpdateAfterAmmoModeChange

```c
void Weaponai_UpdateAfterAmmoModeChange(LevelActor *levelActor, void *weaponSlot);
```

Handles the idle weapon after an ammo mode change: switches weapon when out of ammo, ends held fire and plays the flag carrier sound or applies the switch.

Behavior:

- After an ammo mode change the idle weapon swaps when empty and ends held fire.

Parameters:

- `levelActor`: Weapon actor whose controller is the player.
- `weaponSlot`: Fire state with the count and fire mode.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [gameplay_round_rules](../../Include/Common/gameplay_round_rules.md), [measured_storage](../../Include/Common/measured_storage.md), [player_record_and_fragtag_views](../../Include/Common/player_record_and_fragtag_views.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [pak_load](../../Include/Menu/pak_load.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [channel](../Engine/Audio/channel.md)
- Used By: [Source/Ai/weapon](weapon.md), [ai_tables](../Data/Ai/ai_tables.md), [Source/Data/Frontend/J/constants](../Data/Frontend/J/constants.md), [sky_postscaledscreenmessage_encoded_words](../Data/sky_postscaledscreenmessage_encoded_words.md)
- Related Blobs: none
