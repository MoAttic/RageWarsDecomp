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

No docblock yet.

### Weapon_GetIndexedTableValue

```c
int Weapon_GetIndexedTableValue(int tableIndex);
```

Return the value pointed to by the indexed pointer table entry.

### Weapon_IsPrimarySwitchGroup

```c
s32 Weapon_IsPrimarySwitchGroup(s32 weaponType);
```

No docblock yet.

### Weapon_IsSecondarySwitchGroup

```c
s32 Weapon_IsSecondarySwitchGroup(s32 weaponType);
```

Return whether the encoded type belongs to this caller's accepted set.

### Weapon_IsSpecialSwitchGroup

```c
s32 Weapon_IsSpecialSwitchGroup(s32 weaponType);
```

No docblock yet.

### Weapon_CheckProfileFirePermission

```c
s32 Weapon_CheckProfileFirePermission(WeaponPlayerPermissionView *pThis);
```

No docblock yet.

### Weapon_ApplySwitchAndRequestIdle

```c
void Weapon_ApplySwitchAndRequestIdle(void *actor, void *fireState);
```

No docblock yet.

### Weapon_CheckSinglePlayerFirePermission

```c
int Weapon_CheckSinglePlayerFirePermission(WeaponPlayerPermissionView *player);
```

Check whether a human player in mode 1 may select a weapon; when refused play the refusal sound and post a notice.

### Weapon_InitializeChargeAndLoopSound

```c
void Weapon_InitializeChargeAndLoopSound(Player *actorView, WeaponFireState *fireState);
```

No docblock yet.

### Weapon_DrawWeaponLookupModel

```c
void Weapon_DrawWeaponLookupModel(void *actorStorage, Dest *weaponState, Lookup *lookup);
```

No docblock yet.

### Weapon_InitializeFireStateCallbacks

```c
void Weapon_InitializeFireStateCallbacks(void *actor, void *fireState);
```

No docblock yet.

### Weapon_PickRandomArmedWeapon

```c
s32 Weapon_PickRandomArmedWeapon(void *player);
```

No docblock yet.

### Weapon_ApplySwitchAndSetSingleRound

```c
void Weapon_ApplySwitchAndSetSingleRound(void *part, WeaponSwitchActionView *body);
```

No docblock yet.

### Weapon_ResetControllerAndSpin

```c
void Weapon_ResetControllerAndSpin(LevelActor *actor, WeaponFireState *fireState);
```

No docblock yet.

### Weapon_IsTriggerReleasedOrBlocked

```c
s32 Weapon_IsTriggerReleasedOrBlocked(LevelActor *actor, void *unusedFireState, Player *actorView);
```

No docblock yet.

### Weapon_ReleaseLinkedActorHandles

```c
void Weapon_ReleaseLinkedActorHandles(void *weaponActor);
```

No docblock yet.

### Weapon_InitializeChargeForWeaponEight

```c
void Weapon_InitializeChargeForWeaponEight(Player *actorView, WeaponFireState *fireState);
```

No docblock yet.

### Weapon_UpdateTriggerReleaseState

```c
void Weapon_UpdateTriggerReleaseState(void *actor, void *attack);
```

No docblock yet.

### Weapon_ReleaseHandlesAndExitState39

```c
void Weapon_ReleaseHandlesAndExitState39(void *weaponActor);
```

No docblock yet.

### Weapon_PlayStartupCue9E2

```c
void Weapon_PlayStartupCue9E2(void *weaponActor);
```

No docblock yet.

### Weapon_AdvanceSpinAndTriggerMode

```c
void Weapon_AdvanceSpinAndTriggerMode(struct WeaponActorStateView *actor, void *attack);
```

No docblock yet.

### Weapon_ApplyScaledSideYaw

```c
void Weapon_ApplyScaledSideYaw(void *obj, Event *event);
```

No docblock yet.

### Weapon_UpdateNormalFireAction

```c
void Weapon_UpdateNormalFireAction(void *actor, WeaponNormalFireActionView *attack);
```

Updates a weapon with the normal fire action: switches weapon when out of ammo, otherwise flags a fire request and requests the firing state or the pose's default action.

Parameters:

- `actor`: Weapon actor whose first part's controller is the owning player.
- `attack`: Fire action state of the weapon.

### Weapon_InitializeChargeAndStartupCues

```c
void Weapon_InitializeChargeAndStartupCues(Player *actorView, WeaponFireState *fireState);
```

No docblock yet.

### Weapon_ApplySideDependentYaw

```c
void Weapon_ApplySideDependentYaw(void *object, Event *event);
```

No docblock yet.

### Weapon_EnterChargeStateWithCues

```c
void Weapon_EnterChargeStateWithCues(Player *actor, WeaponFireState *fireState);
```

No docblock yet.

### Weapon_EmptyChargeStateHook

```c
void Weapon_EmptyChargeStateHook(void);
```

No docblock yet.

### Weapon_SetDelayAndRequestAlternateFireState

```c
void Weapon_SetDelayAndRequestAlternateFireState(void *actor, struct Shared_Particle *particle);
```

No docblock yet.

### Weapon_EmptyAlternateFireHook

```c
void Weapon_EmptyAlternateFireHook(void);
```

Perform the no-op callback.

### Weapon_UpdateHeldAlternateFire

```c
void Weapon_UpdateHeldAlternateFire(void *weaponActor, void *attack);
```

No docblock yet.

### Weapon_UpdateSpecialFireAndAmmo

```c
void Weapon_UpdateSpecialFireAndAmmo(void *weaponActor, void *attack);
```

No docblock yet.

### Weapon_RequestReleaseOnEnabledEvent

```c
void Weapon_RequestReleaseOnEnabledEvent(void *actor, struct WeaponEventSource *eventSource);
```

No docblock yet.

### Weapon_PlayStartupCue80C

```c
void Weapon_PlayStartupCue80C(void *weaponActor);
```

No docblock yet.

### Weapon_UpdateAlternateTriggerCompletion

```c
void Weapon_UpdateAlternateTriggerCompletion(LevelActor *actor, WeaponFireState *fireState);
```

No docblock yet.

### Weapon_EaseSpinAndUpdateFeedback

```c
void Weapon_EaseSpinAndUpdateFeedback(struct WeaponActorStateView *actor, void *fireState);
```

No docblock yet.

### Weapon_ApproachSpinPhaseAndRelease

```c
void Weapon_ApproachSpinPhaseAndRelease(void *actor, struct WeaponFireState *fireState);
```

No docblock yet.

### Weapon_TranslateEventSixByPitch

```c
void Weapon_TranslateEventSixByPitch(void *matrix, void *eventStorage);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [ai_behaviour_types](../../Include/Common/ai_behaviour_types.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [rangenode](../../Include/Render/rangenode.md), [weapon_charge_latch](../../Include/Weapons/weapon_charge_latch.md), [weaponai](weaponai.md)
- Used By: none
- Related Blobs: none
