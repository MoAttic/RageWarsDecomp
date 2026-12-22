<!-- cakeunbake:generated, do not edit by hand -->

[Prev](contpad.md) | [Up](../../Home.md) | [Next](curve.md)

# control

Source: `Include/Engine/control.h`, `Source/Engine/control.c`

## Data

### struct ControllerButtonHistory

```c
struct ControllerButtonHistory
```

No docblock yet.

### struct ControllerProfile

```c
struct ControllerProfile
```

No docblock yet.

### struct ActorList

```c
struct ActorList
```

No docblock yet.

### struct RandomCurve

```c
struct RandomCurve
```

No docblock yet.

### struct MenuMarker

```c
struct MenuMarker
```

No docblock yet.

### struct ScreenScenarioSetupSelectPreviousCatalogueCategory

```c
struct ScreenScenarioSetupSelectPreviousCatalogueCategory
```

No docblock yet.

### struct G

```c
struct G
```

No docblock yet.

### struct VersusResultsScreen

```c
struct VersusResultsScreen
```

No docblock yet.

### struct ScreenScenarioSetupSelectPreviousCatalogueItem

```c
struct ScreenScenarioSetupSelectPreviousCatalogueItem
```

No docblock yet.

### struct Cup

```c
struct Cup
```

No docblock yet.

### struct ScreenScenarioSetupRefreshSelectedArenaLabel

```c
struct ScreenScenarioSetupRefreshSelectedArenaLabel
```

No docblock yet.

### struct MenuRenderFill

```c
struct MenuRenderFill
```

No docblock yet.

## Functions

### Control_ReadControllerStates

```c
void Control_ReadControllerStates(void);
```

No docblock yet.

### Control_PollControllerPaks

```c
void Control_PollControllerPaks(void);
```

No docblock yet.

### Control_TrackControllerPakChanges

```c
void Control_TrackControllerPakChanges(void);
```

No docblock yet.

### Control_RefreshControllerConnection

```c
void Control_RefreshControllerConnection(ControllerProfile *profile);
```

No docblock yet.

### Control_UpdateControllerInput

```c
void Control_UpdateControllerInput(ControllerProfile *state, s8 x, s8 y, u32 buttons);
```

No docblock yet.

### Control_UpdateControllerRumble

```c
void Control_UpdateControllerRumble(ControllerRumbleView *profile);
```

No docblock yet.

### Control_ResetControllerPak

```c
void Control_ResetControllerPak(ControllerProfile *pakProfile);
```

No docblock yet.

### Control_IsStartPressed

```c
int Control_IsStartPressed(Shared_Effect *object);
```

Report whether flag 0x1000 is set in the word.

### Control_IsStartButtonSet

```c
int Control_IsStartButtonSet(Shared_Effect *effect);
```

No docblock yet.

### Control_IsAButtonPressed

```c
unsigned int Control_IsAButtonPressed(struct ControllerProfile *profile);
```

Return the high bit of the byte.

### Control_IsLeftPressed

```c
int Control_IsLeftPressed(struct ControllerProfile *object);
```

Report whether any of the selected object flag bytes are set.

### Control_IsRightPressed

```c
int Control_IsRightPressed(struct ControllerProfile *object);
```

Report whether any selected status bit is set.

### Control_IsNavUp

```c
int Control_IsNavUp(ControllerProfile *controllerProfile);
```

No docblock yet.

### Control_IsNavDown

```c
int Control_IsNavDown(ControllerProfile *controllerProfile);
```

No docblock yet.

### Control_IsButtonBSet

```c
int Control_IsButtonBSet(Shared_Effect *effect);
```

No docblock yet.

### Control_IsButtonAPressed

```c
int Control_IsButtonAPressed(struct ControllerProfile *controllerProfile);
```

No docblock yet.

### Control_CommitControllerInputs

```c
void Control_CommitControllerInputs(void);
```

No docblock yet.

### Control_CommitProfileInput

```c
void Control_CommitProfileInput(ControllerProfile *controllerProfile);
```

Shift the trailing state-history slots down and clear the newest slot.

### Control_AcquireControllerLock

```c
s32 Control_AcquireControllerLock(s32 block);
```

No docblock yet.

### Control_ReleasePakLock

```c
void Control_ReleasePakLock(void);
```

No docblock yet.

### Control_TakePakChange

```c
s32 Control_TakePakChange(s32 controllerPort);
```

Fetch-and-clear: return the old slot value, then zero it.

### Control_PeekPakChange

```c
s32 Control_PeekPakChange(s32 controllerPort);
```

No docblock yet.

### Control_IsControllerConnected

```c
int Control_IsControllerConnected(int controllerPort);
```

No docblock yet.

### Control_IsControllerPakPresent

```c
int Control_IsControllerPakPresent(int controllerPort);
```

No docblock yet.

### Control_AnyControllerConnected

```c
s32 Control_AnyControllerConnected(void);
```

No docblock yet.

### Control_CountConnectedControllers

```c
s32 Control_CountConnectedControllers(void);
```

No docblock yet.

### Control_FindConnectedControllerPort

```c
s32 Control_FindConnectedControllerPort(s32 connectedOrdinal);
```

No docblock yet.

### Control_IsAnyControllerPakEnabled

```c
s32 Control_IsAnyControllerPakEnabled(void);
```

No docblock yet.

### Control_IsControllerPakEnabled

```c
int Control_IsControllerPakEnabled(int controllerPort);
```

No docblock yet.

### Control_EnableControllerPak

```c
void Control_EnableControllerPak(int controllerPort);
```

No docblock yet.

### Control_DisableControllerPak

```c
void Control_DisableControllerPak(int controllerPort);
```

No docblock yet.

### Control_EnableAllControllerPaks

```c
void Control_EnableAllControllerPaks(void);
```

No docblock yet.

### Control_DisableAllControllerPaks

```c
void Control_DisableAllControllerPaks(void);
```

No docblock yet.

### Control_SetProfileMode

```c
void Control_SetProfileMode(ControllerProfile *slot, s32 profileMode);
```

No docblock yet.

### Control_ResetControllerProfiles

```c
void Control_ResetControllerProfiles(void);
```

No docblock yet.

### Control_SetControllerMode

```c
void Control_SetControllerMode(s32 a);
```

No docblock yet.

### Control_SaveControllerSetup

```c
void Control_SaveControllerSetup(void);
```

No docblock yet.

### Control_RestoreControllerSetup

```c
void Control_RestoreControllerSetup(void);
```

No docblock yet.

### Control_ClearMenuControlFlag

```c
void Control_ClearMenuControlFlag(void);
```

No docblock yet.

### Control_SetMenuControlFlag

```c
void Control_SetMenuControlFlag(void);
```

No docblock yet.

### Control_CycleActorSnapshotMode

```c
void Control_CycleActorSnapshotMode(void);
```

No docblock yet.

### Control_ResetActorSnapshot

```c
void Control_ResetActorSnapshot(void);
```

No docblock yet.

### Control_GetSnapshotActorId

```c
s32 Control_GetSnapshotActorId(void);
```

No docblock yet.

### Control_IsSnapshotActive

```c
int Control_IsSnapshotActive(void);
```

No docblock yet.

### Control_DeactivateActorSnapshot

```c
void Control_DeactivateActorSnapshot(void);
```

No docblock yet.

### Control_RestoreActorSnapshot

```c
void Control_RestoreActorSnapshot(void);
```

No docblock yet.

### Control_TickSnapshotCountdown

```c
void Control_TickSnapshotCountdown(void);
```

No docblock yet.

### Control_SaveActorSnapshot

```c
void Control_SaveActorSnapshot(void);
```

No docblock yet.

### Control_InitializeCurvePlayer

```c
void Control_InitializeCurvePlayer(unsigned int *record, unsigned int value);
```

Initialize a three-word record with a value and two zero words.

### Control_AdvanceEffectCurve

```c
s32 Control_AdvanceEffectCurve(SampledEffectCurveState *curvePlayer);
```

No docblock yet.

### Control_SampleEffectCurve

```c
float Control_SampleEffectCurve(SampledEffectCurveState *p);
```

No docblock yet.

---

## Related

- Uses: [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [contreadformat](../../Include/Common/contreadformat.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [types](../../Include/types.md), [rumble](rumble.md), [SM_SMngr](../Ui/Smos/SM_SMngr.md)
- Used By: none
- Related Blobs: none
