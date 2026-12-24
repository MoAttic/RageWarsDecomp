<!-- cakeunbake:generated, do not edit by hand -->

[Prev](focus.md) | [Up](../../Home.md) | [Next](image.md)

# game

Source: `Source/Frontend/game.c`

## Data

None.

## Functions

### Menu_OpenGameOptionsScreen

```c
s32 Menu_OpenGameOptionsScreen(void *node);
```

Builds the German options screen: allocates its state, slides in the tabs, wraps the buttons, creates the resolution list and gamma slider, and locks widgets by controller mode.

Behavior:

- Opens the German options screen with sliding tabs, a resolution list and a gamma slider. Some widgets are locked depending on the controller mode.

Parameters:

- `node`: root widget of the options menu.

Returns: always zero.

### Frontend_CloseSettingsPage

```c
s32 Frontend_CloseSettingsPage(void);
```

Frees the German options page, clears its pointer and reloads the default language strings.

Behavior:

- Closes the German options page, releases its memory and reloads the default language strings.

Returns: always zero.

### Frontend_UpdateOptionsPageExit

```c
s32 Frontend_UpdateOptionsPageExit(void);
```

Leaves the options page once its menu transition reaches mode 4, either switching to the stored screen or returning to the previous one.

Behavior:

- Waits for the options page closing transition to finish, then opens the stored screen or returns to the previous one.

Returns: always zero.

### Frontend_HandleOptionsPageShortcut

```c
s32 Frontend_HandleOptionsPageShortcut(void);
```

Maps the focused element to an exit value (reset, 6 or 5), then commits the options page and starts its closing transition.

Behavior:

- Turns the focused element into an exit choice, saves the options page and starts its closing transition.

Returns: always zero.

### Frontend_CloseOptionsPage

```c
s32 Frontend_CloseOptionsPage(void);
```

Closes the options page with exit value -1, starting the transition and committing the page.

Behavior:

- Cancels out of the options page. The options are saved and the closing transition starts with a cancel result.

Returns: always zero.

### Frontend_ReturnOptionsEventZeroA

```c
s32 Frontend_ReturnOptionsEventZeroA(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled.

Returns: always zero.

### Frontend_ReturnOptionsEventZeroB

```c
s32 Frontend_ReturnOptionsEventZeroB(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled.

Returns: always zero.

### Frontend_ReturnGermanOptionsEventZeroA

```c
s32 Frontend_ReturnGermanOptionsEventZeroA(void);
```

German event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled. It serves the German options page.

Returns: always zero.

### Frontend_ReturnGermanOptionsEventZeroB

```c
s32 Frontend_ReturnGermanOptionsEventZeroB(void);
```

German event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled. It serves the German options page.

Returns: always zero.

### Frontend_ReturnEuOptionsEventZeroA

```c
s32 Frontend_ReturnEuOptionsEventZeroA(void);
```

European event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled. It serves the European options page.

Returns: always zero.

### Frontend_ReturnEuOptionsEventZeroB

```c
s32 Frontend_ReturnEuOptionsEventZeroB(void);
```

European event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled. It serves the European options page.

Returns: always zero.

### Frontend_DispatchOptionsPageEvent

```c
s32 Frontend_DispatchOptionsPageEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Calls the options page handler whose event kind matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes an options page event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `menuActor`: widget the event targets.
- `eventKind`: event identifier to match.
- `eventDataOne`: first event argument passed to the handler.
- `eventDataTwo`: second event argument passed to the handler.
- `eventDataThree`: third event argument passed to the handler.

Returns: the handler's result, or zero when no row matches.

### Frontend_CreateGameOptionsScreen

```c
s32 Frontend_CreateGameOptionsScreen(void);
```

Builds the compact game options screen: the blood mode list when present, the resolution list limited by memory size, the gamma slider and wrapped buttons.

Behavior:

- Opens the compact options screen with its blood mode list, a resolution list sized to the available memory, the gamma slider and buttons.

Returns: always zero.

### Frontend_DestroyCompactOptionsPage

```c
s32 Frontend_DestroyCompactOptionsPage(void);
```

Frees the compact options screen state, reactivates the controller state and clears the pointer.

Behavior:

- Closes the compact options screen, releases its memory and returns control to the menu.

Returns: always zero.

### Frontend_ActivateCompactOptionsPage

```c
s32 Frontend_ActivateCompactOptionsPage(void);
```

Reactivates the controller state the first time it is called for the compact options page.

Behavior:

- Hands control to the menu the first time the compact options page runs. Later calls change nothing.

Returns: always zero.

### Frontend_HandleCompactOptionsShortcut

```c
s32 Frontend_HandleCompactOptionsShortcut(void);
```

Maps the focused element to a menu choice result (-1, 13, 12 or 14), then commits the compact options and returns to the previous screen.

Behavior:

- Turns the focused element into a menu choice, saves the compact options and returns to the previous screen.

Returns: always zero.

### Frontend_CloseCompactOptionsPage

```c
s32 Frontend_CloseCompactOptionsPage(void);
```

Closes the compact options page with choice result -1, committing it and returning to the previous screen.

Behavior:

- Cancels out of the compact options page. The options are saved and the previous screen returns with a cancel result.

Returns: always zero.

### Frontend_DispatchCompactOptionsEvent

```c
s32 Frontend_DispatchCompactOptionsEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Calls the compact options handler whose event kind matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a compact options event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `menuActor`: widget the event targets.
- `eventKind`: event identifier to match.
- `eventDataOne`: first event argument passed to the handler.
- `eventDataTwo`: second event argument passed to the handler.
- `eventDataThree`: third event argument passed to the handler.

Returns: the handler's result, or zero when no row matches.

### Frontend_DestroyTabOptionsPage

```c
s32 Frontend_DestroyTabOptionsPage(void);
```

Frees the tab options screen, reactivates the controller state and releases the cinema sequence context.

Behavior:

- Closes the tab options screen, returns control to the menu and releases the cinema sequence it held.

Returns: always zero.

### Frontend_ReopenTabOptionsShortcut

```c
static inline void Frontend_ReopenTabOptionsShortcut(void);
```

Deactivates the controller state and brings the shortcut menu image and its windows back on screen.

### Frontend_RetryTabOptionsShortcut

```c
static inline void Frontend_RetryTabOptionsShortcut(void);
```

Starts a random cup stage, or shows a message for 20 ticks when none can start.

### Frontend_HandleTabOptionsShortcut

```c
s32 Frontend_HandleTabOptionsShortcut(void);
```

Maps the focused element of the tab options screen to reopening, retrying a random cup stage or a menu choice result, and commits the page when handled.

Behavior:

- Acts on the focused element of the tab options screen. It reopens the screen, retries a random cup stage or reports a menu choice, and saves the page when the element was handled.

Returns: always zero.

### Frontend_ConsumeTabOptionsEvent

```c
s32 Frontend_ConsumeTabOptionsEvent(void);
```

Marks the menu event as handled.

Behavior:

- Swallows the event so no other handler sees it.

Returns: always zero.

### Frontend_DispatchTabOptionsEvent

```c
s32 Frontend_DispatchTabOptionsEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Calls the tab options handler whose event kind matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a tab options event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `menuActor`: widget the event targets.
- `eventKind`: event identifier to match.
- `eventDataOne`: first event argument passed to the handler.
- `eventDataTwo`: second event argument passed to the handler.
- `eventDataThree`: third event argument passed to the handler.

Returns: the handler's result, or zero when no row matches.

### Menu_CreateLocalizedSettingsPage

```c
s32 Menu_CreateLocalizedSettingsPage(void *node);
```

Builds the European options page: fade widget, per-language blood, screen layout and resolution lists, gamma slider, buttons and caption text.

Behavior:

- Opens the European options page with per language blood, screen layout and resolution lists, a gamma slider, buttons and caption text.

Parameters:

- `node`: root widget used to find the caption item.

Returns: always zero.

### Menu_DestroyEuxOptionsAndReloadLanguage

```c
int Menu_DestroyEuxOptionsAndReloadLanguage(void);
```

Frees the options page, clears its pointer and reloads the strings of the current language.

Behavior:

- Closes the options page, releases its memory and reloads the strings of the current language.

Returns: always zero.

### Frontend_SelectPreviousLanguage

```c
s32 Frontend_SelectPreviousLanguage(void *window, s32 b, s32 c, s32 press);
```

On a confirm press steps the language setting down with wrap, shows its label and plays a sound.

Behavior:

- Switches the language setting to the previous language on a confirm press, wrapping at the first. The label updates and a sound plays.

Parameters:

- `window`: widget tree holding the label item.
- `b`: unused.
- `c`: unused.
- `press`: press state, only 1 acts.

Returns: always zero.

### Frontend_SelectNextLanguage

```c
s32 Frontend_SelectNextLanguage(void *window, s32 b, s32 c, s32 press);
```

On a confirm press steps the language setting up with wrap, shows its label and plays a sound.

Behavior:

- Switches the language setting to the next language on a confirm press, wrapping at the last. The label updates and a sound plays.

Parameters:

- `window`: widget tree holding the label item.
- `b`: unused.
- `c`: unused.
- `press`: press state, only 1 acts.

Returns: always zero.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [menulistscreen](../../Include/Common/menulistscreen.md), [osviscale](../../Include/Common/osviscale.md), [widget_texture_retention](../../Include/Common/widget_texture_retention.md), [widget_tree](../../Include/Common/widget_tree.md), [game_options_labels](../../Include/Frontend/game_options_labels.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [types](../../Include/types.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
