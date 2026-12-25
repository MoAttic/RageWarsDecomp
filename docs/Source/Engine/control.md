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

Completes the pending serial interface transaction chosen by the pak front end state.

Behavior:

- State 0 blocks for the pad read, feeds the four profiles and rebuilds g_combinedControllerProfile (ORed flags and buttons, stick sums scaled by g_controllerInputScale). State 1 blocks for the status query and refreshes all four connections. State 3 resets the controllers; state 2 does nothing.

### Control_PollControllerPaks

```c
void Control_PollControllerPaks(void);
```

Runs the once-per-frame controller and rumble update.

Behavior:

- Does nothing until g_controllerInputReady. Recycles finished rumble nodes and tries the read lock without waiting; with it, reads the controller states, updates all four rumble motors, then starts a status query (state 0 with a pak enabled, moving to state 1) or a pad read (other cases, returning to state 0), and releases the lock.

### Control_TrackControllerPakChanges

```c
void Control_TrackControllerPakChanges(void);
```

Tracks removal and reinsertion of controller paks.

Behavior:

- For each port with the pak enabled, a present pak is marked as seen and, if it had gone missing, raises the port's change state to 1; a seen pak that is now absent is marked for that. Ports without the pak enabled have all three flags cleared.

### Control_RefreshControllerConnection

```c
void Control_RefreshControllerConnection(ControllerProfile *profile);
```

Refreshes the connection state of a controller profile after a status query.

Behavior:

- A newly plugged controller has its mode, listener position, sticks, input buttons and button history cleared (repeat delay 48), its pak fields cleared and its rumble pool set up. The connected flag is always set to the plug state from the port's status byte.

Parameters:

- `profile`: Controller profile whose port is checked.

### Control_UpdateControllerInput

```c
void Control_UpdateControllerInput(ControllerProfile *state, s8 x, s8 y, u32 buttons);
```

Feeds one pad reading into a controller profile's latched input.

Behavior:

- Does nothing when not connected. Adds stick direction bits 0x10000..0x80000 beyond 30, shrinks the stick toward zero by 3 and clamps it to 80, then latches buttons and new presses. For 20 button bits it tracks double taps within 30 frames, a press with repeat after 48 frames then every 5, and releases after at most 8 held frames.

Parameters:

- `state`: Controller profile to update.
- `x`: Raw stick x.
- `y`: Raw stick y.
- `buttons`: Raw pad buttons; only the low 16 bits are used.

### Control_UpdateControllerRumble

```c
void Control_UpdateControllerRumble(ControllerProfile *profile);
```

Pulses the rumble motor of a controller according to its active effects.

Behavior:

- Acts only with an active pak. Zeroes the level and frees the effects when mode is 0, the clock is paused, the world is frozen or the game mode word is not 13; otherwise sums the global pool's level at the profile's position and its own pool. The level accumulates in pakTimer; reaching the update interval starts the motor, any other frame stops it.

Parameters:

- `profile`: Controller profile with rumble state.

### Control_ResetControllerPak

```c
void Control_ResetControllerPak(ControllerProfile *pakProfile);
```

Reinitializes the rumble pak of a connected controller.

Behavior:

- When input is ready and the controller is connected, waits for the read lock, reads the controller states, sets mode, level and timer to 0, rebuilds the rumble nodes, initializes the motor, stops it twice and initializes it again, setting pakActive on success. Leaves the front end state at 2 and releases the lock.

Parameters:

- `pakProfile`: Controller profile to reset.

Note: The profile mode is left 0, and pakActive is not cleared when the second initialization fails.

### Control_IsStartPressed

```c
int Control_IsStartPressed(struct ControllerProfile *object);
```

Tests whether START was newly pressed.

Behavior:

- Reads bit 0x1000 of the word at 0xB4, the pressed buttons of a controller profile.

Parameters:

- `object`: Controller profile of the player.

Returns: 1 when the bit is set, otherwise 0.

### Control_IsStartButtonSet

```c
int Control_IsStartButtonSet(struct ControllerProfile *effect);
```

Tests the START press bit; same test as Control_IsStartPressed.

Behavior:

- Reads bit 0x1000 of the word at 0xB4, the pressed buttons of a controller profile.

Parameters:

- `effect`: Controller profile of the player.

Returns: 1 when the bit is set, otherwise 0.

### Control_IsAButtonPressed

```c
unsigned int Control_IsAButtonPressed(struct ControllerProfile *profile);
```

Tests whether A was newly pressed.

Behavior:

- Reads bit 0x8000 of the pressed buttons.

Parameters:

- `profile`: Controller profile.

Returns: 1 when the bit is set, otherwise 0.

### Control_IsLeftPressed

```c
int Control_IsLeftPressed(struct ControllerProfile *object);
```

Tests for a left press or repeat from any left input.

Behavior:

- Tests buttonState against 0x20202 (D-pad, C and stick left).

Parameters:

- `object`: Controller profile.

Returns: 1 or 0.

### Control_IsRightPressed

```c
int Control_IsRightPressed(struct ControllerProfile *object);
```

Tests for a right press or repeat from any right input.

Behavior:

- Tests buttonState against 0x40101 (D-pad, C and stick right).

Parameters:

- `object`: Controller profile.

Returns: 1 or 0.

### Control_IsNavUp

```c
int Control_IsNavUp(ControllerProfile *controllerProfile);
```

Tests for an up press or repeat from any up input.

Behavior:

- Tests buttonState against 0x10808 (D-pad, C and stick up).

Parameters:

- `controllerProfile`: Controller profile.

Returns: 1 or 0.

### Control_IsNavDown

```c
int Control_IsNavDown(ControllerProfile *controllerProfile);
```

Tests for a down press or repeat from any down input.

Behavior:

- Tests buttonState against 0x80404 (D-pad, C and stick down).

Parameters:

- `controllerProfile`: Controller profile.

Returns: 1 or 0.

### Control_IsButtonBSet

```c
int Control_IsButtonBSet(struct ControllerProfile *effect);
```

Tests the B press bit.

Behavior:

- Reads bit 0x4000 of the word at 0xB4, the pressed buttons of a controller profile.

Parameters:

- `effect`: Controller profile of the player.

Returns: 1 when the bit is set, otherwise 0.

### Control_IsButtonAPressed

```c
int Control_IsButtonAPressed(struct ControllerProfile *controllerProfile);
```

Tests the A press bit; same test as Control_IsAButtonPressed.

Behavior:

- Reads bit 0x8000 of the pressed buttons.

Parameters:

- `controllerProfile`: Controller profile.

Returns: 1 when the bit is set, otherwise 0.

### Control_CommitControllerInputs

```c
void Control_CommitControllerInputs(void);
```

Commits the latched input of all controllers for the frame.

Behavior:

- When input is ready, commits each of the four profiles and, only when both Tsmos_IsFrontendActive and Tsmos_IsControllerStateActive return 1, dispatches that profile's changes. Then commits g_combinedControllerProfile.

### Control_CommitProfileInput

```c
void Control_CommitProfileInput(ControllerProfile *controllerProfile);
```

Moves a profile's latched input into the fields the game reads.

Behavior:

- Saves buttons as previousButtons, copies stickX and stickY to previousStickX and previousStickY, copies the input buttons, presses and three history words to buttons, pressedButtons, history and buttonState, and clears the latched presses and histories.

Parameters:

- `controllerProfile`: Profile to commit.

### Control_AcquireControllerLock

```c
s32 Control_AcquireControllerLock(s32 block);
```

Takes the controller read lock.

Behavior:

- Receives from g_controllerReadMessageQueue and records the calling thread id on success.

Parameters:

- `block`: Message queue flag: 1 waits for the lock, 0 returns at once.

Returns: 1 when the lock was taken, otherwise 0.

### Control_ReleasePakLock

```c
void Control_ReleasePakLock(void);
```

Releases the controller read lock.

Behavior:

- Sets the recorded thread id to -1 and sends the token back to the read queue, waiting if it is full.

### Control_TakePakChange

```c
s32 Control_TakePakChange(s32 controllerPort);
```

Reads and clears the pak reinsertion state of a port.

Behavior:

- Returns 0 without touching anything when the port's pak is not enabled. Otherwise clears the port's g_controllerPakState.

Parameters:

- `controllerPort`: Controller port, 0..3.

Returns: The state before clearing.

### Control_PeekPakChange

```c
s32 Control_PeekPakChange(s32 controllerPort);
```

Reads the pak reinsertion state of a port without clearing it.

Behavior:

- Reads g_controllerPakState; writes nothing.

Parameters:

- `controllerPort`: Controller port, 0..3.

Returns: The state, or 0 when the port's pak is not enabled.

### Control_IsControllerConnected

```c
int Control_IsControllerConnected(int controllerPort);
```

Tests whether a controller is plugged in.

Behavior:

- Reads bit 3 of the port's status byte; a clear bit means connected.

Parameters:

- `controllerPort`: Controller port, 0..3.

Returns: 1 or 0.

### Control_IsControllerPakPresent

```c
int Control_IsControllerPakPresent(int controllerPort);
```

Tests whether a controller pak is inserted.

Behavior:

- Reads bit 0 of the port's pak status byte.

Parameters:

- `controllerPort`: Controller port, 0..3.

Returns: 1 or 0.

### Control_AnyControllerConnected

```c
s32 Control_AnyControllerConnected(void);
```

Tests whether any controller is plugged in.

Behavior:

- Scans the four status bytes and stops at the first connected port.

Returns: 1 or 0.

### Control_CountConnectedControllers

```c
s32 Control_CountConnectedControllers(void);
```

Counts the plugged controllers.

Behavior:

- Reads the four status bytes; writes nothing.

Returns: Number of connected ports, 0..4.

### Control_FindConnectedControllerPort

```c
s32 Control_FindConnectedControllerPort(s32 connectedOrdinal);
```

Finds the port of the nth connected controller.

Behavior:

- Scans the ports in order, counting the connected ones.

Parameters:

- `connectedOrdinal`: Zero-based position among connected controllers; MUST NOT be negative.

Returns: The port 0..3, or -1 when there are not that many controllers.

### Control_IsAnyControllerPakEnabled

```c
s32 Control_IsAnyControllerPakEnabled(void);
```

Tests whether the pak of any port is enabled.

Behavior:

- Scans the four enable bytes.

Returns: 1 or 0.

### Control_IsControllerPakEnabled

```c
int Control_IsControllerPakEnabled(int controllerPort);
```

Reads whether the pak of a port is enabled.

Behavior:

- Reads the port's enable byte.

Parameters:

- `controllerPort`: Controller port, 0..3.

Returns: The enable byte.

### Control_EnableControllerPak

```c
void Control_EnableControllerPak(int controllerPort);
```

Enables the pak of a port.

Behavior:

- Sets the port's enable byte to 1.

Parameters:

- `controllerPort`: Controller port, 0..3.

### Control_DisableControllerPak

```c
void Control_DisableControllerPak(int controllerPort);
```

Disables the pak of a port.

Behavior:

- Sets the port's enable byte to 0.

Parameters:

- `controllerPort`: Controller port, 0..3.

### Control_EnableAllControllerPaks

```c
void Control_EnableAllControllerPaks(void);
```

Enables the paks of all four ports.

Behavior:

- Sets the four enable bytes to 1, from port 3 down.

### Control_DisableAllControllerPaks

```c
void Control_DisableAllControllerPaks(void);
```

Disables the paks of all four ports.

Behavior:

- Sets the four enable bytes to 0, from port 3 down.

### Control_SetProfileMode

```c
void Control_SetProfileMode(ControllerProfile *slot, s32 profileMode);
```

Sets the rumble mode of one controller profile.

Behavior:

- Stores the mode; mode 0 also reinitializes the profile's pak through Control_ResetControllerPak.

Parameters:

- `slot`: Controller profile.
- `profileMode`: New mode; 0 disables rumble.

### Control_ResetControllerProfiles

```c
void Control_ResetControllerProfiles(void);
```

Reinitializes the pak of every controller profile.

Behavior:

- Calls Control_ResetControllerPak on the four profiles.

### Control_SetControllerMode

```c
void Control_SetControllerMode(s32 a);
```

Sets the rumble mode of all four controller profiles.

Behavior:

- Stores the mode in each profile. Mode 0 also reinitializes each pak and frees all global rumble nodes.

Parameters:

- `a`: New mode; 0 disables rumble.

### Control_SaveControllerSetup

```c
void Control_SaveControllerSetup(void);
```

Saves the four rumble modes and resets the paks.

Behavior:

- Copies each profile's mode into g_controllerSnapshotProfileValues, frees all global rumble nodes, reinitializes the four paks (which leaves connected profiles at mode 0) and sets g_controllerSetupSaved.

### Control_RestoreControllerSetup

```c
void Control_RestoreControllerSetup(void);
```

Restores the saved rumble modes.

Behavior:

- Does nothing unless a setup was saved. Reinitializes the four paks, then writes the saved modes back, frees all global rumble nodes and clears g_controllerSetupSaved.

### Control_ClearMenuControlFlag

```c
void Control_ClearMenuControlFlag(void);
```

Clears the menu control flag.

Behavior:

- Sets g_controlMenuControlFlag to 0.

### Control_SetMenuControlFlag

```c
void Control_SetMenuControlFlag(void);
```

Sets the menu control flag.

Behavior:

- Sets g_controlMenuControlFlag to 1.

### Control_CycleActorSnapshotMode

```c
void Control_CycleActorSnapshotMode(void);
```

Cycles the actor snapshot through its modes.

Behavior:

- When SetN64_IsModeThirteen and g_sessionOptionResetMode allow, steps the mode 0, 1, 2, 0, saves the actors and records the active actor kind; with game.local 0 it records the first player's model instead and turns mode 1 into 2 when that model differs from the active kind or the pose is 22..33. Otherwise the mode is 0. A nonzero mode arms a 240-frame countdown and activates the snapshot.

Note: A test of the address of g_world.mode against zero never fires.

### Control_ResetActorSnapshot

```c
void Control_ResetActorSnapshot(void);
```

Clears the actor snapshot state.

Behavior:

- Sets the snapshot's active flag, mode and countdown to 0.

### Control_GetSnapshotActorId

```c
s32 Control_GetSnapshotActorId(void);
```

Returns the actor id recorded with the snapshot.

Behavior:

- Reads savedActorId; writes nothing.

Returns: The saved actor id.

### Control_IsSnapshotActive

```c
int Control_IsSnapshotActive(void);
```

Tests whether the actor snapshot is active.

Behavior:

- Reads the active flag; writes nothing.

Returns: The active flag, 1 or 0.

### Control_DeactivateActorSnapshot

```c
void Control_DeactivateActorSnapshot(void);
```

Deactivates the actor snapshot.

Behavior:

- Sets the active flag to 0, leaving mode and countdown.

### Control_RestoreActorSnapshot

```c
void Control_RestoreActorSnapshot(void);
```

Pointer hazard: The snapshot holds 8 entries and the actor count is not checked against it.

Restores the actors from the snapshot.

Behavior:

- Copies each listed actor's saved state block back. In snapshot mode 1 it also restores position and heading and sets the first actor part's model from the saved section index.

### Control_TickSnapshotCountdown

```c
void Control_TickSnapshotCountdown(void);
```

Counts down the snapshot timer.

Behavior:

- Lowers a nonzero countdown by one and sets the snapshot mode to 0 when it reaches zero.

### Control_SaveActorSnapshot

```c
void Control_SaveActorSnapshot(void);
```

Pointer hazard: The snapshot holds 8 entries and the actor count is not checked against it.

Saves the actors into the snapshot.

Behavior:

- For each listed actor stores its state block, position, heading and the model section index of its first part.

### Control_InitializeCurvePlayer

```c
void Control_InitializeCurvePlayer(unsigned int *record, unsigned int value);
```

Binds a curve player to a curve and rewinds it.

Behavior:

- Writes value to the first word and zeroes the time and value words.

Parameters:

- `record`: Curve player of three words.
- `value`: Address of the curve.

### Control_AdvanceEffectCurve

```c
s32 Control_AdvanceEffectCurve(SampledEffectCurveState *curvePlayer);
```

Advances an effect curve player by one frame.

Behavior:

- Type 0 adds a frame step, divided by the refresh rate, to the time. Type 1 subtracts a step and, at or below zero, adds the period and picks a new random value between the scaled minimum and maximum. Other types do nothing.

Parameters:

- `curvePlayer`: Curve player.

Returns: 1 when a type 0 curve's time has reached its length, otherwise 0.

### Control_SampleEffectCurve

```c
float Control_SampleEffectCurve(SampledEffectCurveState *p);
```

Pointer hazard: A type 0 player whose time has reached length indexes past the samples; callers MUST drop it once Control_AdvanceEffectCurve returns 1.

Returns the current value of an effect curve.

Behavior:

- Type 0 indexes its 16 byte samples by time * 16 / length and scales by 1/255. Type 1 returns the player's random value. Writes nothing.

Parameters:

- `p`: Curve player.

Returns: The curve value, or 0 for other types.

---

## Related

- Uses: [contreadformat](../../Include/Common/contreadformat.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [types](../../Include/types.md), [rumble](rumble.md), [SM_SMngr](../Ui/Smos/SM_SMngr.md)
- Used By: [navigation_actor_search_views](../../Include/Common/navigation_actor_search_views.md)
- Related Blobs: none
