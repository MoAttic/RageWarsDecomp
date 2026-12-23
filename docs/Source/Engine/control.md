<!-- cakeunbake:generated, do not edit by hand -->

[Prev](contpad.md) | [Up](../../Home.md) | [Next](curve.md)

# control

Source: `Include/Engine/control.h`, `Source/Engine/control.c`

## Data

### struct ControllerButtonHistory

```c
struct ControllerButtonHistory
```

Counters of one controller button.

Behavior:

- Holds the tap, age, repeat and hold counters that the input update consumes.

### struct ControllerProfile

```c
struct ControllerProfile
```

State of one controller.

Behavior:

- Holds the connection flag and port, the button masks and per-button histories of the input update, the stick values, the controller pak state and effect pool, and the reset flag.

### struct ActorList

```c
struct ActorList
```

List of actors captured for a snapshot.

Behavior:

- Holds the pointer to the first actor record and the number of actors.

### struct RandomCurve

```c
struct RandomCurve
```

Curve that picks a random value.

Behavior:

- Holds the curve type, its period and the minimum and maximum of the value. A type 1 curve chooses a new random value each period.

### struct MenuMarker

```c
struct MenuMarker
```

Marker widget of a menu.

Behavior:

- Holds the marker alpha and its x position.

### struct ScreenScenarioSetupSelectPreviousCatalogueCategory

```c
struct ScreenScenarioSetupSelectPreviousCatalogueCategory
```

Scenario setup screen as the previous catalogue category step sees it.

Behavior:

- Holds the screen view, the current category and selection, and the item and marker widgets of the catalogue.

### struct G

```c
struct G
```

Scenario setup screen words that the flicker widget code reads.

Behavior:

- Holds the reserved words around offsets 0x3DC and 0x3EC and the flicker widget pointer at the end of the screen record.

### struct VersusResultsScreen

```c
struct VersusResultsScreen
```

Versus results screen.

Behavior:

- Holds the four player panels, the tie area, the screen state, the winner slot and winner, the banner and its shadow, and the frame and blink counters of the banner.

### struct ScreenScenarioSetupSelectPreviousCatalogueItem

```c
struct ScreenScenarioSetupSelectPreviousCatalogueItem
```

Scenario setup screen as the previous catalogue item step sees it.

Behavior:

- Holds the screen view, the current category and selection, and the item, left, right and marker widgets of the catalogue.

### struct Cup

```c
struct Cup
```

Progress through a cup.

Behavior:

- Holds the cup index, the number of stages and which of the four stages were played.

### struct ScreenScenarioSetupRefreshSelectedArenaLabel

```c
struct ScreenScenarioSetupRefreshSelectedArenaLabel
```

Scenario setup screen as the arena label refresh sees it.

Behavior:

- Holds the window, the arena label and its text, the current category and selection, and the item and companion widgets of the selected arena.

### struct MenuRenderFill

```c
struct MenuRenderFill
```

Fill state of a menu element.

Behavior:

- Holds the fill mode and the four color floats the element draws with.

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
