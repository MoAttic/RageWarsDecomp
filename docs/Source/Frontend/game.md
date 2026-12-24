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

Builds the German options screen over the running session and pauses the game clock.

Behavior:

- Allocates the screen state, enables music and stops other audio, sets up the sliding tabs, resolution list, gamma slider and buttons, disables widgets according to the controller mode, starts the menu image transition, hides the root and aims the options camera.

Parameters:

- `node`: root widget of the options menu.

Returns: always zero.

Note: In controller mode 0 one widget is disabled outside a cup and another unless a slot is enabled with controller 1. Modes 1 to 4 disable both.
Note: The high resolution and letterbox entries are offered only when memory size is not 4 MiB.

### Frontend_CloseSettingsPage

```c
s32 Frontend_CloseSettingsPage(void);
```

Tears down the German options page.

Behavior:

- Frees the page state, clears the pointer and loads the strings of language 0 when the archive has languages.

Returns: always zero.

### Frontend_UpdateOptionsPageExit

```c
s32 Frontend_UpdateOptionsPageExit(void);
```

Leaves the options page once its closing transition has finished.

Behavior:

- Does nothing until the page's menu reaches transition mode 4. It then marks the event handled and switches to the stored screen, or returns to the previous screen when the stored value is -1.

Returns: always zero.

### Frontend_HandleOptionsPageShortcut

```c
s32 Frontend_HandleOptionsPageShortcut(void);
```

Turns a confirmed options button into an exit destination and starts leaving the page.

Behavior:

- Marks the event handled. For one of the three exit buttons it stores -1, 6 or 5 as the destination, saves the settings from the page and starts transition mode 2. Other elements change nothing.

Returns: always zero.

### Frontend_CloseOptionsPage

```c
s32 Frontend_CloseOptionsPage(void);
```

Backs out of the options page while keeping the chosen settings.

Behavior:

- Marks the event handled, stores -1 so the exit returns to the previous screen, starts transition mode 2 and saves the settings from the page.

Returns: always zero.

### Frontend_ReturnOptionsEventZeroA

```c
s32 Frontend_ReturnOptionsEventZeroA(void);
```

Placeholder options event handler on the US builds.

Behavior:

- Has no effects, so the event is left unhandled.

Returns: always zero.

### Frontend_ReturnOptionsEventZeroB

```c
s32 Frontend_ReturnOptionsEventZeroB(void);
```

Second placeholder options event handler on the US builds.

Behavior:

- Has no effects, so the event is left unhandled.

Returns: always zero.

### Frontend_ReturnGermanOptionsEventZeroA

```c
s32 Frontend_ReturnGermanOptionsEventZeroA(void);
```

Placeholder options event handler on the German build.

Behavior:

- Has no effects, so the event is left unhandled.

Returns: always zero.

### Frontend_ReturnGermanOptionsEventZeroB

```c
s32 Frontend_ReturnGermanOptionsEventZeroB(void);
```

Second placeholder options event handler on the German build.

Behavior:

- Has no effects, so the event is left unhandled.

Returns: always zero.

### Frontend_ReturnEuOptionsEventZeroA

```c
s32 Frontend_ReturnEuOptionsEventZeroA(void);
```

Placeholder options event handler on the EU build.

Behavior:

- Has no effects, so the event is left unhandled.

Returns: always zero.

### Frontend_ReturnEuOptionsEventZeroB

```c
s32 Frontend_ReturnEuOptionsEventZeroB(void);
```

Second placeholder options event handler on the EU build.

Behavior:

- Has no effects, so the event is left unhandled.

Returns: always zero.

### Frontend_DispatchOptionsPageEvent

```c
s32 Frontend_DispatchOptionsPageEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Routes an options page event to the handler registered for it.

Behavior:

- Walks the handler table and calls the first row whose event kind matches and whose widget kind is the widget's resource id or the 30000 wildcard.

Parameters:

- `menuActor`: widget the event targets.
- `eventKind`: event identifier to match.
- `eventDataOne`: first event argument, passed through.
- `eventDataTwo`: second event argument, passed through.
- `eventDataThree`: third event argument, passed through.

Returns: the handler's result, or zero when no row matches.

### Frontend_CreateGameOptionsScreen

```c
s32 Frontend_CreateGameOptionsScreen(void);
```

Builds the compact game options screen shown from within a session.

Behavior:

- Allocates the screen state, creates the blood mode list where this version has one, the resolution list and the gamma slider showing the current settings, wraps the buttons and deactivates the controller state.

Returns: always zero.

Note: The high resolution and letterbox entries are offered only when memory size is not 4 MiB.

### Frontend_DestroyCompactOptionsPage

```c
s32 Frontend_DestroyCompactOptionsPage(void);
```

Tears down the compact options screen and gives control back to play.

Behavior:

- Frees the screen state, activates the controller state and clears the pointer.

Returns: always zero.

### Frontend_ActivateCompactOptionsPage

```c
s32 Frontend_ActivateCompactOptionsPage(void);
```

Lets controller input through once the compact options screen is up.

Behavior:

- On the first call activates the controller state and records that it did. Later calls change nothing.

Returns: always zero.

### Frontend_HandleCompactOptionsShortcut

```c
s32 Frontend_HandleCompactOptionsShortcut(void);
```

Carries out a confirmed button of the compact options screen.

Behavior:

- Marks the event handled. Four element ids, numbered per version, report menu choice -1, 13, 12 or 14, save the settings and return to the previous screen. Other elements change nothing.

Returns: always zero.

### Frontend_CloseCompactOptionsPage

```c
s32 Frontend_CloseCompactOptionsPage(void);
```

Backs out of the compact options screen while keeping the chosen settings.

Behavior:

- Marks the event handled, reports menu choice -1, saves the settings and returns to the previous screen.

Returns: always zero.

### Frontend_DispatchCompactOptionsEvent

```c
s32 Frontend_DispatchCompactOptionsEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Routes a compact options event to the handler registered for it.

Behavior:

- Walks the handler table and calls the first row whose event kind matches and whose widget kind is the widget's resource id or the 30000 wildcard.

Parameters:

- `menuActor`: widget the event targets.
- `eventKind`: event identifier to match.
- `eventDataOne`: first event argument, passed through.
- `eventDataTwo`: second event argument, passed through.
- `eventDataThree`: third event argument, passed through.

Returns: the handler's result, or zero when no row matches.

### Frontend_DestroyTabOptionsPage

```c
s32 Frontend_DestroyTabOptionsPage(void);
```

Tears down the tabbed options screen.

Behavior:

- Frees the screen state, activates the controller state, clears the pointer and releases the cinema sequence context.

Returns: always zero.

### Frontend_ReopenTabOptionsShortcut

```c
static inline void Frontend_ReopenTabOptionsShortcut(void);
```

Slides the tabbed options screen back into view.

Behavior:

- Deactivates the controller state, restarts the menu image transition, marks the screen shown with its timer at -1, shows both windows and releases the cinema sequence context.

### Frontend_RetryTabOptionsShortcut

```c
static inline void Frontend_RetryTabOptionsShortcut(void);
```

Moves on to another stage of the current cup from the options screen.

Behavior:

- Deactivates the controller state and starts a random unplayed cup stage. On success it restarts the menu image transition. When no stage is left it sets message mode 5, next mode 4 and a timer of 20.

### Frontend_HandleTabOptionsShortcut

```c
s32 Frontend_HandleTabOptionsShortcut(void);
```

Carries out a confirmed button of the tabbed options screen.

Behavior:

- Marks the event handled. By element id, numbered per version, it reopens the screen, starts another cup stage or reports menu choice 23, 13, 12 or 14. For any of these it then saves the settings from the page.

Returns: always zero.

### Frontend_ConsumeTabOptionsEvent

```c
s32 Frontend_ConsumeTabOptionsEvent(void);
```

Swallows an event on the tabbed options screen.

Behavior:

- Marks the menu event handled and does nothing else.

Returns: always zero.

### Frontend_DispatchTabOptionsEvent

```c
s32 Frontend_DispatchTabOptionsEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree);
```

Routes a tabbed options event to the handler registered for it.

Behavior:

- Walks the handler table and calls the first row whose event kind matches and whose widget kind is the widget's resource id or the 30000 wildcard.

Parameters:

- `menuActor`: widget the event targets.
- `eventKind`: event identifier to match.
- `eventDataOne`: first event argument, passed through.
- `eventDataTwo`: second event argument, passed through.
- `eventDataThree`: third event argument, passed through.

Returns: the handler's result, or zero when no row matches.

### Menu_CreateLocalizedSettingsPage

```c
s32 Menu_CreateLocalizedSettingsPage(void *node);
```

Builds the eu-x options page with all labels in the selected language.

Behavior:

- Allocates the page state, creates the blood, two player screen layout and resolution lists showing the current settings, the gamma slider, buttons, caption and title, and sets the exit destination to -1.

Parameters:

- `node`: root widget used to find the caption item.

Returns: always zero.

Note: The high resolution and letterbox entries are offered only when memory size is not 4 MiB.

### Menu_DestroyEuxOptionsAndReloadLanguage

```c
int Menu_DestroyEuxOptionsAndReloadLanguage(void);
```

Tears down the eu-x options page and applies the chosen language.

Behavior:

- Frees the page state, clears the pointer and reloads the strings of the current language when the archive has languages.

Returns: always zero.

### Frontend_SelectPreviousLanguage

```c
s32 Frontend_SelectPreviousLanguage(void *window, s32 b, s32 c, s32 press);
```

Steps the eu-x language setting back to the previous of its three languages.

Behavior:

- Marks the event handled. On a press state of 1 it decrements the language with wrap from 0 to 2, updates the caption and plays sound 3713.

Parameters:

- `window`: widget tree holding the caption item.
- `b`: unused.
- `c`: unused.
- `press`: press state. Only 1 acts.

Returns: always zero.

### Frontend_SelectNextLanguage

```c
s32 Frontend_SelectNextLanguage(void *window, s32 b, s32 c, s32 press);
```

Steps the eu-x language setting on to the next of its three languages.

Behavior:

- Marks the event handled. On a press state of 1 it increments the language with wrap from 2 to 0, updates the caption and plays sound 3713.

Parameters:

- `window`: widget tree holding the caption item.
- `b`: unused.
- `c`: unused.
- `press`: press state. Only 1 acts.

Returns: always zero.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [menulistscreen](../../Include/Common/menulistscreen.md), [osviscale](../../Include/Common/osviscale.md), [widget_texture_retention](../../Include/Common/widget_texture_retention.md), [widget_tree](../../Include/Common/widget_tree.md), [game_options_labels](../../Include/Frontend/game_options_labels.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [types](../../Include/types.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
