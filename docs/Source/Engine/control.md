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

Reads the controller state from the serial interface.

Behavior:

- By the pak front end state. State 0 waits for the pad read, updates each of the four profiles from its stick and buttons and builds the combined profile by merging them, scaling the sticks. State 1 waits for the status query and refreshes every profile's connection. State 3 resets the controllers and state 2 does nothing.

### Control_PollControllerPaks

```c
void Control_PollControllerPaks(void);
```

Per frame controller update.

Behavior:

- Does nothing until input is ready. It recycles finished rumble nodes and tries to take the read lock without waiting. With the lock it reads the controller states and updates the rumble of the four profiles. Then it starts a status query when state is 0 and some pak is enabled, otherwise a pad read, returning states 1 to 3 to state 0. It releases the lock.

### Control_TrackControllerPakChanges

```c
void Control_TrackControllerPakChanges(void);
```

Tracks the insertion and removal of controller paks.

Behavior:

- For each of the four ports with the pak enabled it marks a present pak as seen and, if a reinitialize was pending, sets its state to 1. A pak that disappeared is flagged for reinitialize. Ports without the pak enabled are cleared.

### Control_RefreshControllerConnection

```c
void Control_RefreshControllerConnection(ControllerProfile *profile);
```

Refreshes the connection state of a controller profile.

Behavior:

- Reads the plugged status of the profile's port. A newly plugged controller is reset, its pak data cleared and its rumble pool set up. The connected flag is set to the current plug state.

Parameters:

- `profile`: Controller profile to refresh.

### Control_UpdateControllerInput

```c
void Control_UpdateControllerInput(ControllerProfile *state, s8 x, s8 y, u32 buttons);
```

Feeds the stick and buttons of a controller into its profile.

Behavior:

- Returns when the profile is not connected. It adds the stick direction bits to the button mask beyond a dead zone of 30, shifts the stick toward zero by 3 and updates the button history, press and repeat tracking with a repeat of 48 frames.

Parameters:

- `state`: Controller profile.
- `x`: Stick x.
- `y`: Stick y.
- `buttons`: Button bits.

### Control_UpdateControllerRumble

```c
void Control_UpdateControllerRumble(ControllerRumbleView *profile);
```

Steps the rumble motor of a controller.

Behavior:

- For an active profile it clears the rumble amount and frees its effect nodes when the state is 0, the clock is paused, the world is frozen or the game is not in the playing mode. Otherwise it recycles finished effects and sums the spatial rumble levels into the amount. It adds the amount to the timer and starts the motor when the timer passes the update interval, and stops the motor otherwise.

Parameters:

- `profile`: Controller profile with rumble state.

### Control_ResetControllerPak

```c
void Control_ResetControllerPak(ControllerProfile *pakProfile);
```

Resets a controller pak profile.

Behavior:

- When input is ready and the profile has flags, it takes the read lock, reads the controller states and clears the rumble state, amount and timer. It sets up the rumble effect nodes, initializes the motor, stops it twice and initializes it again, marking the pak active when that succeeds. It releases the lock.

Parameters:

- `pakProfile`: Controller profile to reset.

### Control_IsStartPressed

```c
int Control_IsStartPressed(Shared_Effect *object);
```

Report whether flag 0x1000 is set in the word.

Behavior:

- Returns whether flag 0x1000 is set in the state.

Parameters:

- `object`: Controller state.

Returns: 1 or 0.

### Control_IsStartButtonSet

```c
int Control_IsStartButtonSet(Shared_Effect *effect);
```

Tests the start button state.

Behavior:

- Returns whether flag 0x1000 is set in the state.

Parameters:

- `effect`: Controller state.

Returns: 1 or 0.

### Control_IsAButtonPressed

```c
unsigned int Control_IsAButtonPressed(struct ControllerProfile *profile);
```

Return the high bit of the byte.

Behavior:

- Returns the top bit of the second byte of the pressed buttons.

Parameters:

- `profile`: Controller profile.

Returns: 1 or 0.

### Control_IsLeftPressed

```c
int Control_IsLeftPressed(struct ControllerProfile *object);
```

Report whether any of the selected object flag bytes are set.

Behavior:

- Returns whether any of the left bits 0x20202 is set in the button state.

Parameters:

- `object`: Controller profile.

Returns: 1 or 0.

### Control_IsRightPressed

```c
int Control_IsRightPressed(struct ControllerProfile *object);
```

Report whether any selected status bit is set.

Behavior:

- Returns whether any of the right bits 0x40101 is set in the button state.

Parameters:

- `object`: Controller profile.

Returns: 1 or 0.

### Control_IsNavUp

```c
int Control_IsNavUp(ControllerProfile *controllerProfile);
```

Tests the up direction.

Behavior:

- Returns whether any of the up bits 0x10808 is set in the button state.

Parameters:

- `controllerProfile`: Controller profile.

Returns: 1 or 0.

### Control_IsNavDown

```c
int Control_IsNavDown(ControllerProfile *controllerProfile);
```

Tests the down direction.

Behavior:

- Returns whether any of the down bits 0x80404 is set in the button state.

Parameters:

- `controllerProfile`: Controller profile.

Returns: 1 or 0.

### Control_IsButtonBSet

```c
int Control_IsButtonBSet(Shared_Effect *effect);
```

Tests the B button state.

Behavior:

- Returns whether flag 0x4000 is set in the state.

Parameters:

- `effect`: Controller state.

Returns: 1 or 0.

### Control_IsButtonAPressed

```c
int Control_IsButtonAPressed(struct ControllerProfile *controllerProfile);
```

Tests the A button press.

Behavior:

- Returns the top bit of the second byte of the pressed buttons.

Parameters:

- `controllerProfile`: Controller profile.

Returns: 1 or 0.

### Control_CommitControllerInputs

```c
void Control_CommitControllerInputs(void);
```

Commits the inputs of all controllers for the frame.

Behavior:

- When input is ready it commits each of the four profiles, dispatches profile changes unless the front end is active in the way that suppresses them, and then commits the combined profile.

### Control_CommitProfileInput

```c
void Control_CommitProfileInput(ControllerProfile *controllerProfile);
```

Shift the trailing state-history slots down and clear the newest slot.

Behavior:

- Moves the current stick and buttons to the previous values, computes the new pressed buttons and history from the raw state and stores the buttons, pressed buttons, history and button state.

Parameters:

- `controllerProfile`: Profile to commit.

### Control_AcquireControllerLock

```c
s32 Control_AcquireControllerLock(s32 block);
```

Takes the controller read lock.

Behavior:

- Receives from the read queue, blocking when asked, and records the audio thread id on success.

Parameters:

- `block`: Nonzero to wait for the lock.

Returns: 1 when the lock was taken, otherwise 0.

### Control_ReleasePakLock

```c
void Control_ReleasePakLock(void);
```

Releases the controller read lock.

Behavior:

- Clears the audio thread id and sends the lock message back to the read queue.

### Control_TakePakChange

```c
s32 Control_TakePakChange(s32 controllerPort);
```

Fetch-and-clear: return the old slot value, then zero it.

Behavior:

- Returns 0 when the port's pak is not enabled. Otherwise it returns the pak state and clears it.

Parameters:

- `controllerPort`: Controller port.

Returns: The previous pak state.

### Control_PeekPakChange

```c
s32 Control_PeekPakChange(s32 controllerPort);
```

Reads the pak change state of a port.

Behavior:

- Returns 0 when the port's pak is not enabled, otherwise the pak state without clearing it.

Parameters:

- `controllerPort`: Controller port.

Returns: The pak state.

### Control_IsControllerConnected

```c
int Control_IsControllerConnected(int controllerPort);
```

Tests whether a controller is plugged in.

Behavior:

- Reads the inverse of the not-connected bit of the port's status byte.

Parameters:

- `controllerPort`: Controller port.

Returns: 1 or 0.

### Control_IsControllerPakPresent

```c
int Control_IsControllerPakPresent(int controllerPort);
```

Tests whether a controller pak is inserted.

Behavior:

- Reads the low bit of the port's pak status byte.

Parameters:

- `controllerPort`: Controller port.

Returns: 1 or 0.

### Control_AnyControllerConnected

```c
s32 Control_AnyControllerConnected(void);
```

Tests whether any controller is plugged in.

Behavior:

- Scans the four ports and returns 1 at the first connected one.

Returns: 1 or 0.

### Control_CountConnectedControllers

```c
s32 Control_CountConnectedControllers(void);
```

Counts the plugged controllers.

Behavior:

- Counts the connected ports of the four.

Returns: The number of connected controllers.

### Control_FindConnectedControllerPort

```c
s32 Control_FindConnectedControllerPort(s32 connectedOrdinal);
```

Finds the port of the nth connected controller.

Behavior:

- Scans the ports in order counting the connected ones and returns the port of the requested ordinal, or -1.

Parameters:

- `connectedOrdinal`: Zero based position among the connected controllers.

Returns: The port, or -1.

### Control_IsAnyControllerPakEnabled

```c
s32 Control_IsAnyControllerPakEnabled(void);
```

Tests whether any controller pak is enabled.

Behavior:

- Scans the four enabled bytes and returns 1 at the first set one.

Returns: 1 or 0.

### Control_IsControllerPakEnabled

```c
int Control_IsControllerPakEnabled(int controllerPort);
```

Tests whether the pak of a port is enabled.

Behavior:

- Reads the enabled byte of the port.

Parameters:

- `controllerPort`: Controller port.

Returns: The enabled flag.

### Control_EnableControllerPak

```c
void Control_EnableControllerPak(int controllerPort);
```

Enables the pak of a port.

Behavior:

- Sets the enabled byte of the port to 1.

Parameters:

- `controllerPort`: Controller port.

### Control_DisableControllerPak

```c
void Control_DisableControllerPak(int controllerPort);
```

Disables the pak of a port.

Behavior:

- Sets the enabled byte of the port to 0.

Parameters:

- `controllerPort`: Controller port.

### Control_EnableAllControllerPaks

```c
void Control_EnableAllControllerPaks(void);
```

Enables the paks of all four ports.

Behavior:

- Sets the enabled byte of each port to 1.

### Control_DisableAllControllerPaks

```c
void Control_DisableAllControllerPaks(void);
```

Disables the paks of all four ports.

Behavior:

- Sets the enabled byte of each port to 0.

### Control_SetProfileMode

```c
void Control_SetProfileMode(ControllerProfile *slot, s32 profileMode);
```

Sets the mode of one controller profile.

Behavior:

- Stores the mode and resets the profile's pak when the mode is 0.

Parameters:

- `slot`: Controller profile.
- `profileMode`: New mode.

### Control_ResetControllerProfiles

```c
void Control_ResetControllerProfiles(void);
```

Resets the pak of every controller profile.

Behavior:

- Calls Control_ResetControllerPak on the four profiles.

### Control_SetControllerMode

```c
void Control_SetControllerMode(s32 a);
```

Sets the mode of all controller profiles.

Behavior:

- Stores the mode in the four profiles and resets their paks when the mode is 0, in which case it also frees all rumble pool nodes.

Parameters:

- `a`: New mode.

### Control_SaveControllerSetup

```c
void Control_SaveControllerSetup(void);
```

Saves the controller mode setup.

Behavior:

- Copies the mode value of each profile into the snapshot array, resets each profile's pak and marks the setup as saved.

### Control_RestoreControllerSetup

```c
void Control_RestoreControllerSetup(void);
```

Restores the saved controller mode setup.

Behavior:

- Does nothing unless a setup was saved. It resets each profile's pak, writes the saved mode values back, frees all rumble pool nodes and clears the saved flag.

### Control_ClearMenuControlFlag

```c
void Control_ClearMenuControlFlag(void);
```

Clears the menu control flag.

Behavior:

- Sets the flag to 0.

### Control_SetMenuControlFlag

```c
void Control_SetMenuControlFlag(void);
```

Sets the menu control flag.

Behavior:

- Sets the flag to 1.

### Control_CycleActorSnapshotMode

```c
void Control_CycleActorSnapshotMode(void);
```

Cycles the actor snapshot between its modes from the debug input.

Behavior:

- When the mode test and the session option allow it, it steps the snapshot mode through 0, 1 and 2, saves the actors and records the actor id. In single player mode 1 falls back to mode 2 when the player's model differs from the active kind or its pose is in the range 22 to 33. A nonzero mode sets the countdown to 240 and activates the snapshot, otherwise both are cleared.

### Control_ResetActorSnapshot

```c
void Control_ResetActorSnapshot(void);
```

Clears the actor snapshot state.

Behavior:

- Sets the active flag, mode and countdown to 0.

### Control_GetSnapshotActorId

```c
s32 Control_GetSnapshotActorId(void);
```

Returns the saved actor id of the snapshot.

Behavior:

- Reads the saved actor id.

Returns: The actor id.

### Control_IsSnapshotActive

```c
int Control_IsSnapshotActive(void);
```

Tests whether the actor snapshot is active.

Behavior:

- Returns the active flag.

Returns: The active flag.

### Control_DeactivateActorSnapshot

```c
void Control_DeactivateActorSnapshot(void);
```

Deactivates the actor snapshot.

Behavior:

- Sets the active flag to 0.

### Control_RestoreActorSnapshot

```c
void Control_RestoreActorSnapshot(void);
```

Restores the actors from the snapshot.

Behavior:

- For each actor of the player view list it restores the saved block, and in mode 1 also the position, yaw and the model record looked up from the saved handle.

### Control_TickSnapshotCountdown

```c
void Control_TickSnapshotCountdown(void);
```

Counts down the snapshot timer.

Behavior:

- Lowers a nonzero countdown by one and clears the snapshot mode when it reaches zero.

### Control_SaveActorSnapshot

```c
void Control_SaveActorSnapshot(void);
```

Saves the actors into the snapshot.

Behavior:

- For each actor of the player view list it saves the block, position, yaw and the handle of its model section.

### Control_InitializeCurvePlayer

```c
void Control_InitializeCurvePlayer(unsigned int *record, unsigned int value);
```

Initialize a three-word record with a value and two zero words.

Behavior:

- Stores the curve in the first word and clears the second and third words.

Parameters:

- `record`: Curve player record.
- `value`: Curve pointer value.

### Control_AdvanceEffectCurve

```c
s32 Control_AdvanceEffectCurve(SampledEffectCurveState *curvePlayer);
```

Advances a sampled effect curve by one frame.

Behavior:

- A sampled curve of type 0 advances its time by one frame and returns 1 when the time reaches its length. A random curve of type 1 counts its time down and, at zero, adds its period and picks a new random value between its minimum and maximum. Both return 0 otherwise.

Parameters:

- `curvePlayer`: Curve player.

Returns: 1 when a sampled curve ended, otherwise 0.

### Control_SampleEffectCurve

```c
float Control_SampleEffectCurve(SampledEffectCurveState *p);
```

Samples the current value of an effect curve.

Behavior:

- A type 0 curve returns the sample at the current time position scaled to 0 to 1. A type 1 curve returns its current random value and other types return 0.

Parameters:

- `p`: Curve player.

Returns: The curve value.

---

## Related

- Uses: [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [contreadformat](../../Include/Common/contreadformat.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [types](../../Include/types.md), [rumble](rumble.md), [SM_SMngr](../Ui/Smos/SM_SMngr.md)
- Used By: none
- Related Blobs: none
