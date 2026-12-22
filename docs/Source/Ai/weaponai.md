<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weapon.md) | [Up](../../Home.md) | [Next](weaponshake.md)

# weaponai

Source: `Include/Ai/weaponai.h`, `Source/Ai/weaponai.c`

## Data

### struct WeaponAlternateFireFlagsView

```c
struct WeaponAlternateFireFlagsView
```

No docblock yet.

### struct WeaponReleasedFireLevelView

```c
struct WeaponReleasedFireLevelView
```

No docblock yet.

## Functions

### Weaponai_DrawRedMarkerQuad

```c
void Weaponai_DrawRedMarkerQuad(void *object, void *drawContext);
```

No docblock yet.

### Weaponai_FindNextUsableWeapon

```c
s32 Weaponai_FindNextUsableWeapon(void *player);
```

No docblock yet.

### Weaponai_NextAvailableWeapon

```c
s32 Weaponai_NextAvailableWeapon(ObjectWeaponsNextAvailableWeapon *player);
```

No docblock yet.

### Weaponai_UpdateCallbacksAndTimers

```c
void Weaponai_UpdateCallbacksAndTimers(void *actorStorage, void *stateController);
```

No docblock yet.

### Weaponai_InitializeSwitchAndRequestIdle

```c
void Weaponai_InitializeSwitchAndRequestIdle(void *actor, void *weaponFireState);
```

No docblock yet.

### Weaponai_InitializeSwitchForSingleRound

```c
void Weaponai_InitializeSwitchForSingleRound(void *actor, WeaponFireState *fireState);
```

No docblock yet.

### Weaponai_CanStartFiring

```c
s32 Weaponai_CanStartFiring(void *owner, void *slot);
```

No docblock yet.

### can_fire_Weaponai_TryRequestFiringState

```c
static inline s32 can_fire_Weaponai_TryRequestFiringState(char *player);
```

No docblock yet.

### Weaponai_TryRequestFiringState

```c
s32 Weaponai_TryRequestFiringState(void *actor, void *attack);
```

Requests the firing state when the trigger is down: from the AI's fire request for computer players, or the fire input bit for humans.

Parameters:

- `actor`: Weapon actor whose controller is the owning player.
- `attack`: Fire state of the weapon.

Returns: 2 for a repeating fire request, 1 for a single shot, 0 for none.

### can_toggle_mode

```c
static inline s32 can_toggle_mode(Player *player);
```

No docblock yet.

### Weaponai_UpdateAlternateFire

```c
void Weaponai_UpdateAlternateFire(void *actor, void *attack);
```

No docblock yet.

### Weapon_UpdateIdleWeaponSelection

```c
void Weapon_UpdateIdleWeaponSelection(LevelActor *levelActor, void *weaponFireState);
```

No docblock yet.

### can_fire_Weaponai_UpdateSpinAndAlternateFire

```c
static inline s32 can_fire_Weaponai_UpdateSpinAndAlternateFire(char *player);
```

No docblock yet.

### released_Weaponai_UpdateSpinAndAlternateFire

```c
static inline s32 released_Weaponai_UpdateSpinAndAlternateFire(void *actor, char *player);
```

No docblock yet.

### Weaponai_UpdateSpinAndAlternateFire

```c
void Weaponai_UpdateSpinAndAlternateFire(Shared_Actor *actor, WeaponFireState *fire);
```

No docblock yet.

### Weaponai_SelectReleasedFireState

```c
void Weaponai_SelectReleasedFireState(struct WeaponActorStateView *actor, void *stateController);
```

No docblock yet.

### Weaponai_UpdateChargeAndRepeatCue

```c
void Weaponai_UpdateChargeAndRepeatCue(LevelActor *actor, Dest *attack);
```

No docblock yet.

### can_fire_Weaponai_DecaySpinAndActivateEffect

```c
static inline s32 can_fire_Weaponai_DecaySpinAndActivateEffect(char *player);
```

No docblock yet.

### Weaponai_DecaySpinAndActivateEffect

```c
void Weaponai_DecaySpinAndActivateEffect(Shared_Actor *actor, WeaponFireState *weapon);
```

No docblock yet.

### can_fire_Weaponai_ToggleFiringModeWithAmmoCheck

```c
static inline s32 can_fire_Weaponai_ToggleFiringModeWithAmmoCheck(char *player);
```

No docblock yet.

### Weaponai_ToggleFiringModeWithAmmoCheck

```c
void Weaponai_ToggleFiringModeWithAmmoCheck(Shared_Actor *actor, WeaponFireState *fireState);
```

No docblock yet.

### released_Weaponai_UpdateSpinAndRepeatCue

```c
static inline s32 released_Weaponai_UpdateSpinAndRepeatCue(void *actor, Player *player);
```

No docblock yet.

### Weaponai_UpdateSpinAndRepeatCue

```c
void Weaponai_UpdateSpinAndRepeatCue(Shared_Actor *actor, WeaponFireState *attack);
```

No docblock yet.

### Weaponai_SettleSpinToThirdTurn

```c
void Weaponai_SettleSpinToThirdTurn(Shared_Actor *actor, WeaponFireState *fireState);
```

No docblock yet.

### can_fire_Weaponai_UpdateSpinAndRepeatCue

```c
static inline s32 can_fire_Weaponai_UpdateSpinAndRepeatCue(Player *player);
```

No docblock yet.

### Weaponai_UpdateAnimatedFiringMode

```c
void Weaponai_UpdateAnimatedFiringMode(Shared_Actor *actor, WeaponFireState *fireState);
```

Updates a weapon with an animated fire mode: switches weapon when out of ammo, toggles single and repeating fire on the mode button, eases the fire spin toward its mode's rate, advances the fire frame, then requests the firing state.

Parameters:

- `actor`: Weapon actor whose entity is the owning player.
- `fireState`: Fire state holding the mode and round count.

### can_fire_Weaponai_TryEnterAmmoCostState

```c
static inline s32 can_fire_Weaponai_TryEnterAmmoCostState(char *player);
```

No docblock yet.

### Weaponai_TryEnterAmmoCostState

```c
void Weaponai_TryEnterAmmoCostState(Shared_Actor *actor, WeaponFireState *fireState);
```

No docblock yet.

### can_fire_Weaponai_TryEnterAlternateFireState

```c
static inline s32 can_fire_Weaponai_TryEnterAlternateFireState(char *player);
```

No docblock yet.

### Weaponai_TryEnterAlternateFireState

```c
void Weaponai_TryEnterAlternateFireState(Shared_Actor *actor, void *attack);
```

No docblock yet.

### can_fire_Weaponai_TryEnterAlternateAmmoMode

```c
static inline s32 can_fire_Weaponai_TryEnterAlternateAmmoMode(char *player);
```

No docblock yet.

### Weaponai_TryEnterAlternateAmmoMode

```c
void Weaponai_TryEnterAlternateAmmoMode(Shared_Actor *actor, WeaponFireState *fireState);
```

No docblock yet.

### can_fire_Weaponai_TryEnterChargedAlternateMode

```c
static inline s32 can_fire_Weaponai_TryEnterChargedAlternateMode(char *player);
```

No docblock yet.

### Weaponai_TryEnterChargedAlternateMode

```c
void Weaponai_TryEnterChargedAlternateMode(Shared_Actor *actor, WeaponFireState *fireState);
```

No docblock yet.

### can_fire_Weaponai_UpdateForceMarkerTrigger

```c
static inline s32 can_fire_Weaponai_UpdateForceMarkerTrigger(char *player, f32 *scale);
```

No docblock yet.

### Weaponai_UpdateForceMarkerTrigger

```c
void Weaponai_UpdateForceMarkerTrigger(Shared_Actor *actor, WeaponFireState *attack);
```

No docblock yet.

### Weaponai_UpdateHeldFire

```c
void Weaponai_UpdateHeldFire(Shared_Actor *actor, WeaponFireState *attack);
```

No docblock yet.

### Weaponai_ForwardActorStateRequest

```c
void Weaponai_ForwardActorStateRequest(void *actor, void *stateController, s32 action);
```

Thin wrapper around Actor_RequestActorState_Damageai.

### Weaponai_ApplyWeaponSwitch

```c
void Weaponai_ApplyWeaponSwitch(void *part, void *body);
```

No docblock yet.

### Weaponai_UpdateAfterAmmoModeChange

```c
void Weaponai_UpdateAfterAmmoModeChange(LevelActor *levelActor, void *weaponSlot);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [gameplay_round_rules](../../Include/Common/gameplay_round_rules.md), [measured_storage](../../Include/Common/measured_storage.md), [player_record_and_fragtag_views](../../Include/Common/player_record_and_fragtag_views.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [pak_load](../../Include/Menu/pak_load.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [channel](../Engine/Audio/channel.md)
- Used By: [Source/Ai/weapon](weapon.md), [ai_tables](../Data/Ai/ai_tables.md), [Source/Data/Frontend/J/constants](../Data/Frontend/J/constants.md), [sky_postscaledscreenmessage_encoded_words](../Data/sky_postscaledscreenmessage_encoded_words.md)
- Related Blobs: none
