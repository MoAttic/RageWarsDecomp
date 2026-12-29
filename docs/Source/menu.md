<!-- cakeunbake:generated, do not edit by hand -->

[Prev](linkdata.md) | [Up](../Home.md) | [Next](multi.md)

# menu

Source: `Include/menu.h`, `Source/menu.c`

## Data

### struct MenuDrawEventArgs

```c
struct MenuDrawEventArgs
```

Arguments of a menu draw event.

Behavior:

- Draw handlers MUST place and clip their output by the position, scale, alpha and clip region held here.

### struct GameOptionsScreen

```c
struct GameOptionsScreen
```

State of the game options screen, 0x10 bytes.

Behavior:

- The screen handlers MUST read their widgets from this record while the screen is open.

## Functions

### Menu_SelectPakOperationActionLabel

```c
s32 Menu_SelectPakOperationActionLabel(struct MenuBuildEntry *labelItem);
```

Chooses the action label of the pak operation row.

Behavior:

- Sets the row text to the label of the current load stage, and to the default label for a stage outside the known ones.

Parameters:

- `labelItem`: row to label.

Returns: zero.

### Menu_CreateEuJoinOptions

```c
s32 Menu_CreateEuJoinOptions(void *handle);
```

Creates the join options screen of the European build.

Behavior:

- Allocates the course options state and builds the option widgets of the join screen.

Parameters:

- `handle`: screen that hosts the options.

Returns: zero.

### tabRes_menuAnimatetaboptionsmenu

```c
static inline s32 tabRes_menuAnimatetaboptionsmenu(s32 id);
```

Converts a resource id of this screen to the one of the version built. Relative to the US ids, DE subtracts 10 and EU X adds 4.

Parameters:

- `id`: Resource id in the US builds.

Returns: Resource id in this build.

### Menu_AnimateTabOptionsMenu

```c
s32 Menu_AnimateTabOptionsMenu(void);
```

Animates the tabbed options menu each frame.

Behavior:

- Runs the open and close animation of the pages and moves to the chosen page once the transition ends.

Returns: zero.

### Menu_ReturnZeroEuropean

```c
int Menu_ReturnZeroEuropean(void);
```

Placeholder menu hook of the European build.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Menu_ReturnZeroGerman

```c
int Menu_ReturnZeroGerman(void);
```

Placeholder menu hook of the German build.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Menu_DrawClippedWidgetSiblings

```c
void Menu_DrawClippedWidgetSiblings(void *widget, sm_dldc args);
```

Draws the visible siblings of a widget inside its clip.

Behavior:

- Draws nothing when the bounds are off screen, narrows the clip rectangle to the widget when it asks for clipping, and restores the clip after drawing.

Parameters:

- `widget`: parent widget.
- `args`: draw context of the parent.

### Menu_DispatchGermanJoinOptionsEvent

```c
s32 Menu_DispatchGermanJoinOptionsEvent(MenuWidget *pThis, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes an event to the join options handlers of the German build.

Behavior:

- Calls the first handler whose event matches and whose actor kind matches or is the wildcard 30000.

Parameters:

- `pThis`: widget that received the event.
- `event`: event kind.
- `eventData`: first event value.
- `eventValue`: second event value.
- `eventContext`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_CreateEuropeanSettingsPage

```c
s32 Menu_CreateEuropeanSettingsPage(void);
```

Builds the settings page of the European build.

Behavior:

- Creates the lists, slider and title of the page and sets them to the saved game settings.

Returns: zero.

### Menu_CreateSessionSettingsControls

```c
s32 Menu_CreateSessionSettingsControls(void);
```

Builds the controls of the session settings page.

Behavior:

- Creates the two lists and the slider and sets them to the saved game settings.

Returns: zero.

### Menu_OpenLocalizedGameOptions

```c
s32 Menu_OpenLocalizedGameOptions(void *node);
```

Opens the game options page in the selected language.

Behavior:

- Creates the option widgets of the page and sets each one to the saved game settings.

Parameters:

- `node`: screen that hosts the page.

Returns: zero.

### Selection_DestroyUsCharacterSelectionMenu

```c
s32 Selection_DestroyUsCharacterSelectionMenu(void);
```

Destroys the character selection menu of the North American build.

Behavior:

- Frees the menu state, activates the controller state and sets the menu model flag to 2.

Returns: zero.

### Selection_ActivateCharacterSelectionMode

```c
s32 Selection_ActivateCharacterSelectionMode(void);
```

Switches on the character selection mode.

Behavior:

- Sets the menu model flag to 1 and plays the selection sound.

Returns: zero.

### Selection_DestroyCharacterSelectionMenu

```c
s32 Selection_DestroyCharacterSelectionMenu(void);
```

Destroys the character selection menu.

Behavior:

- Frees the menu state, activates the controller state and sets the menu model flag to 2.

Returns: zero.

### Selection_HandleCharacterVariantCycle

```c
int Selection_HandleCharacterVariantCycle(int element, int eventId, unsigned int message, int extra);
```

Handles the variant cycle message of the character selection.

Behavior:

- Reacts only to message type 3 with extra value 0 and moves the entry to its next character variant.

Parameters:

- `element`: menu element, not used.
- `eventId`: event id, not used.
- `message`: message word.
- `extra`: extra value.

Returns: nonzero when the message was handled.

### Selection_ReturnCharacterEventZeroA

```c
s32 Selection_ReturnCharacterEventZeroA(void);
```

Placeholder character selection event handler.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Selection_ReturnCharacterEventZeroB

```c
s32 Selection_ReturnCharacterEventZeroB(void);
```

Placeholder character selection event handler.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Selection_ReturnCharacterEventZeroC

```c
s32 Selection_ReturnCharacterEventZeroC(void);
```

Placeholder character selection event handler.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Selection_ReturnCharacterEventZeroD

```c
s32 Selection_ReturnCharacterEventZeroD(void);
```

Placeholder character selection event handler.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Selection_CancelCharacterConfirmation

```c
s32 Selection_CancelCharacterConfirmation(s32 element, s32 eventId, s32 entryId);
```

Cancels the character choice that waits for confirmation.

Behavior:

- Returns the entry to its choosing state so the player can pick again.

Parameters:

- `element`: menu element, not used.
- `eventId`: event id, not used.
- `entryId`: id of the entry to cancel.

Returns: zero.

### Selection_ReadSelectionSlot

```c
s32 Selection_ReadSelectionSlot(s32 unusedFirst, s32 unusedSecond, s32 packedPlayer);
```

Reads the selected slot of a player.

Behavior:

- Reads the current choice only and changes nothing.

Parameters:

- `unusedFirst`: argument, not used.
- `unusedSecond`: argument, not used.
- `packedPlayer`: packed player word.

Returns: the choice of the player.

### Selection_DispatchCharacterSelectionEvent

```c
s32 Selection_DispatchCharacterSelectionEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes an event to the character selection handlers.

Behavior:

- Calls the first handler whose event and actor kind match, with the wildcard kind matching any actor.

Parameters:

- `widget`: widget that received the event.
- `eventId`: event kind.
- `eventData0`: first event value.
- `eventData1`: second event value.
- `eventData2`: third event value.

Returns: the result of the handler that took the event, or zero.

### Menu_FinishTabOptionsTransition

```c
s32 Menu_FinishTabOptionsTransition(void *item, s32 eventId, s32 event);
```

Finishes the transition of the tabbed options menu.

Behavior:

- Applies the choices of the page to the game settings and the human players when the transition ends.

Parameters:

- `item`: menu item.
- `eventId`: event id.
- `event`: event code.

Returns: zero.

### Menu_SwitchToOptionsScreen

```c
void Menu_SwitchToOptionsScreen(void);
```

Switches to the options screen.

Behavior:

- Turns off the controller state and moves the screen manager to screen 22.

### Menu_CommitOptionsPage

```c
void Menu_CommitOptionsPage(void);
```

Saves the options page into the game settings.

Behavior:

- Writes the two player screen preference and the other list choices of the page back to the settings.

### Menu_CommitCompactOptionsPage

```c
void Menu_CommitCompactOptionsPage(void);
```

Saves the compact options page into the game settings.

Behavior:

- Writes the list choices of the compact page back to the settings.

### Menu_CommitTabOptionsPage

```c
void Menu_CommitTabOptionsPage(void);
```

Saves the tabbed options page into the game settings.

Behavior:

- Writes the list choices of the tabbed page back to the settings.

### Menu_CreateSettingsPage

```c
s32 Menu_CreateSettingsPage(void);
```

Builds the settings page.

Behavior:

- Creates the lists, slider and title of the page and sets them to the saved game settings.

Returns: zero.

### Menu_DestroyOptionsPage

```c
s32 Menu_DestroyOptionsPage(void);
```

Destroys the options page.

Behavior:

- Frees the page state so no state remains.

Returns: zero.

---

## Related

- Uses: [callback](../Include/Common/callback.md), [game_session](../Include/Common/game_session.md), [osviscale](../Include/Common/osviscale.md), [player_join_requests](../Include/Common/player_join_requests.md), [statepair](../Include/Common/statepair.md), [widget_tree](../Include/Common/widget_tree.md), [frontend_drawmodelpreview](../Include/Frontend/frontend_drawmodelpreview.md), [game_options_labels](../Include/Frontend/game_options_labels.md), [text_render](../Include/Frontend/text_render.md), [built_menu](../Include/Menu/built_menu.md), [scroll](../Include/Menu/scroll.md), [rangenode](../Include/Render/rangenode.md), [types](../Include/types.md), [menuimage](Frontend/menuimage.md), [N64_Eng](Ui/Quag/N64_Eng.md), [TSMOS](Ui/Tsmos/TSMOS.md)
- Used By: [statepair](../Include/Common/statepair.md), [SM_Xlate_layouts](../Include/Ui/Smos/SM_Xlate_layouts.md), [Source/Frontend/menu](Frontend/menu.md), [Source/Frontend/player](Frontend/player.md), [slider](Menu/Event/slider.md), [Source/Menu/Event/widget](Menu/Event/widget.md), [N64_Eng](Ui/Quag/N64_Eng.md), [math_controller_events](Ui/Smos/Controller/math_controller_events.md), [SM_SMngr](Ui/Smos/SM_SMngr.md), [Source/Ui/Smos/menu](Ui/Smos/menu.md), [smp_overlay](Ui/Tsmos/Smp/smp_overlay.md), [tsmos_updatefrontend](Ui/Tsmos/tsmos_updatefrontend.md), [smos_screen_events](Ui/smos_screen_events.md), [Source/frontend](frontend.md)
- Related Blobs: none
