<!-- cakeunbake:generated, do not edit by hand -->

[Prev](extra_options_menu.md) | [Up](../Home.md) | [Next](fx.md)

# frontend

Source: `Source/frontend.c`

## Data

### struct VideoInterval

```c
struct VideoInterval
```

VI vertical start register, first line in the high half and last line in the low half.

Behavior:

- A little endian host MUST keep the low half at the first address.

### struct VideoHorizontal

```c
struct VideoHorizontal
```

VI horizontal start register, signed first pixel in the high half and last pixel in the low half.

Behavior:

- A little endian host MUST keep the low half at the first address.

## Functions

### slotRes

```c
static inline s32 slotRes(s32 id);
```

Converts a resource id of this screen to the one of the version built. Relative to the US ids, DE subtracts 4 and EU X adds 4.

Parameters:

- `id`: Resource id in the US builds.

Returns: Resource id in this build.

### Frontend_CreateSlotSelectionMenu

```c
s32 Frontend_CreateSlotSelectionMenu(void *menuTree);
```

Builds the player record screen with its panels, overlay slots and item windows.

Behavior:

- Opens the profile statistics screen with its panels sliding in and the item windows snapped to the pixel grid.

Parameters:

- `menuTree`: root of the menu tree the screen is built in.

Returns: 0.

### Frontend_AnimateSlotSelectionMenu

```c
s32 Frontend_AnimateSlotSelectionMenu(s32 element, s32 eventId, s32 animationStep);
```

Steps the player record screen once per frame.

Behavior:

- Slides the two panels in and out and swaps the visible item groups as each phase ends. While idle the cursor pulses and follows the focus.

Parameters:

- `element`: menu element the event targets.
- `eventId`: event the handler was called for.
- `animationStep`: frame step of the animation.

Returns: 0.

### CScenarioSetup_OpenScenarioSetupScreen

```c
s32 CScenarioSetup_OpenScenarioSetupScreen(void *window);
```

Opens the scenario setup screen with its model previews and option items.

Behavior:

- Shows the scenario setup screen with the player previews posed and the opponent options filled from the game settings.

Parameters:

- `window`: window the screen is built in.

Returns: 0.

### Frontend_DrawSetupResultPanels

```c
s32 Frontend_DrawSetupResultPanels(void *element, void *eventId, s32 event);
```

Draws and updates the result panels of the scenario setup screen.

Behavior:

- Draws the player previews and winner banner on the draw event. On the update event it times the winner voice and banner blink and fades the banner out.

Parameters:

- `element`: menu element the event targets.
- `eventId`: event the handler was called for.
- `event`: draw event 1 or update event 0.

Returns: 0.

### Stage_StartConfiguredMatch

```c
void Stage_StartConfiguredMatch(void);
```

Starts the match configured on the setup screens.

Behavior:

- Closes the frontend, fills the match status from the player settings and level data, and begins the transition into the match. A random arena may be picked when music playback allows.

### Stage_PlaceStageOpponents

```c
void Stage_PlaceStageOpponents(void);
```

Seats the opponents the chosen stage asks for.

Behavior:

- Gives each opponent slot its role for the stage. Bosses, escorted allies and plain opponents are enabled or left idle according to their kind.

### Frontend_ApplyVideoConfig

```c
static inline void Frontend_ApplyVideoConfig(int a,int b,int c,int d,int e);
```

Stores the five video options.

Parameters:

- `a`: Dither filter switch.
- `b`: Antialiasing switch.
- `c`: Variant bit of the video mode.
- `d`: Texture filter override.
- `e`: Texture perspective override.

### Frontend_ApplyHudReferenceViewport

```c
static inline void Frontend_ApplyHudReferenceViewport(s32 *videoMode);
```

Applies a video mode: stores its size as the HUD reference and sets the mode and viewports.

Parameters:

- `videoMode`: Six words with the size and the viewport of the mode.

### Frontend_ApplyVideoMode

```c
void Frontend_ApplyVideoMode(void);
```

Applies the chosen screen mode to the video hardware.

Behavior:

- Picks the default mode from the memory size when none is set, then sets the video mode and viewports for the chosen mode.

### Frontend_SetVideoViewport

```c
void Frontend_SetVideoViewport(s32 width, s32 height, s32 x, s32 y, s32 borderX, s32 borderY);
```

Resizes the selected video mode to a viewport and applies it.

Behavior:

- The screen shows the chosen viewport size and position. The result never exceeds the original video mode.

Parameters:

- `width`: viewport width in pixels.
- `height`: viewport height in pixels.
- `x`: horizontal shift of the viewport centre.
- `y`: vertical shift of the viewport centre.
- `borderX`: horizontal border removed from the active area.
- `borderY`: vertical border removed from the active area.

### Frontend_AdvanceVideoMode

```c
void Frontend_AdvanceVideoMode(void);
```

Moves to the next video mode that fits the memory budget.

Behavior:

- Chooses a video mode for the console's TV type. Its buffer size is large enough for both active frame buffers and the viewport size follows it.

### Frontend_ApplyScreenModeValue

```c
void Frontend_ApplyScreenModeValue(s32 value);
```

Sets the screen mode to a value and applies it.

Behavior:

- The screen switches to the given mode at once.

Parameters:

- `value`: screen mode index.

### Frontend_StartScreenModeFade

```c
void Frontend_StartScreenModeFade(void);
```

Starts the countdown that confirms a screen mode change.

Behavior:

- Begins the confirmation countdown unless one is already running.

### Frontend_UpdateScreenMode

```c
void Frontend_UpdateScreenMode(void);
```

Keeps the applied video mode in step with the chosen screen mode.

Behavior:

- Picks a default screen mode on first use and applies the chosen mode whenever it differs from the active one, outside the confirmation countdown.

### Frontend_GetScreenModePalette

```c
int *Frontend_GetScreenModePalette(void);
```

Returns the label palette that matches the current screen mode.

Behavior:

- Gives the palette the options screen uses to draw the mode label.

Returns: palette of the current mode, or the default palette for mode 0 and unknown modes.

### Frontend_RequestScreenMode

```c
void Frontend_RequestScreenMode(s32 value);
```

Asks for a new screen mode.

Behavior:

- Switches to the requested mode and starts the confirmation countdown. A request is ignored while a change is pending or when the mode is already in use.

Parameters:

- `value`: requested screen mode index.

### Frontend_GetScreenMode

```c
s32 Frontend_GetScreenMode(void);
```

Returns the current screen mode.

Behavior:

- Reports the screen mode in use.

Returns: screen mode index.

### Frontend_SetVideoModeAndViewports

```c
void Frontend_SetVideoModeAndViewports(unsigned width, int viewportHeight, int offsetX, int offsetY, int borderX, int borderY);
```

Selects the video mode for the TV type and viewport width, then resizes every screen view.

Behavior:

- MUST apply the viewport and MUST reset origin and size of the default camera and every linked camera to the HUD reference size. Writes g_frontendVideoModeId.

Parameters:

- `width`: viewport width in pixels; above 320 selects a high resolution mode
- `viewportHeight`: viewport height in pixels
- `offsetX`: horizontal shift in pixels
- `offsetY`: vertical shift in pixels
- `borderX`: horizontal border removed from the active area
- `borderY`: vertical border removed from the active area

### Frontend_HandleSliderMessage

```c
s32 Frontend_HandleSliderMessage(Slider *slider, s32 msg, s32 valueOrUpperBound, s32 notifyOrLowerBound);
```

Handles a message sent to a slider widget.

Behavior:

- Keeps the slider value inside its range, answers read requests and moves the value one step on a step message. Changes are posted to the parent when requested.

Parameters:

- `slider`: slider that receives the message.
- `msg`: message code that asks to read or change the value, range, step or user word.
- `valueOrUpperBound`: new value or upper bound for the message.
- `notifyOrLowerBound`: lower bound, or nonzero to notify the parent.

Returns: result of the message.

### Frontend_ReturnWithoutAction

```c
void Frontend_ReturnWithoutAction(void);
```

Does nothing.

Behavior:

- Returns at once and changes nothing.

### Frontend_UpdateSliderGeometry

```c
void Frontend_UpdateSliderGeometry(Slider *slider);
```

Lays out the fill and thumb of a slider from its value.

Behavior:

- Sizes the fill to the share of the track the value covers and centres the thumb on its edge, for vertical and horizontal sliders alike.

Parameters:

- `slider`: slider to lay out.

### Key_FindKeyIndex

```c
s32 Key_FindKeyIndex(s32 key);
```

Finds a key in the key unlock table.

Behavior:

- Reports which of the seventeen unlock slots holds the key.

Parameters:

- `key`: key identifier to look up.

Returns: slot index of the key, or 0 when it is absent.

### Key_FindCharacterPreviewRow

```c
s32 Key_FindCharacterPreviewRow(s32 key);
```

Finds a key in the character preview table.

Behavior:

- Reports which of the seventeen preview rows holds the key.

Parameters:

- `key`: key identifier to look up.

Returns: row index of the key, or 0 when it is absent.

### Key_GetCharacterPreviewModel

```c
s32 Key_GetCharacterPreviewModel(s32 key);
```

Returns the preview model of a key.

Behavior:

- Reports the model shown for the key in the character preview.

Parameters:

- `key`: key identifier to look up.

Returns: model value of the key, or 0 when it is absent.

### Frontend_DispatchPakProfileEventUs

```c
s32 Frontend_DispatchPakProfileEventUs(ActorDefinitionHeader *actor, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a pak profile event to its handler.

Behavior:

- Runs the first handler that matches the event for this actor. Handlers that name the wildcard kind accept any actor.

Parameters:

- `actor`: actor the event targets.
- `event`: event code.
- `eventPayload`: first event argument.
- `eventValue`: second event argument.
- `eventExtra`: third event argument.

Returns: result of the handler, or 0 when none matches.

---

## Related

- Uses: [Include/Achieve/achieve](../Include/Achieve/achieve.md), [level_goal](../Include/Common/level_goal.md), [osviscale](../Include/Common/osviscale.md), [stagepreset](../Include/Common/stagepreset.md), [Include/Frontend/frontend](../Include/Frontend/frontend.md), [material_color_and_fog_views](../Include/Render/material_color_and_fog_views.md), [rangenode](../Include/Render/rangenode.md), [types](../Include/types.md), [scenariosetupscreen](Ui/Tsmos/Screens/scenariosetupscreen.md), [TSMOS](Ui/Tsmos/TSMOS.md), [Source/menu](menu.md)
- Used By: none
- Related Blobs: none
