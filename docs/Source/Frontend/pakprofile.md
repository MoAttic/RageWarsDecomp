<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak.md) | [Up](../../Home.md) | [Next](player.md)

# pakprofile

Source: `Source/Frontend/pakprofile.c`

## Data

None.

## Functions

### Frontend_CreatePakProfileScreen

```c
s32 Frontend_CreatePakProfileScreen(void *screen);
```

Builds the pak profile screen: allocates its state, shows the overlay slots and panels, reveals the sprite of the requested phase, resets the four player panels and sets their starting states for the phase.

Behavior:

- Builds the pak profile screen. Its four player panels start in the states that fit the requested phase.

Parameters:

- `screen`: root widget of the screen.

Returns: always zero.

### Frontend_UpdatePakScreenExit

```c
s32 Frontend_UpdatePakScreenExit(void *element, void *eventId, s32 event);
```

On event 1, counts down the player panel timers and re-resolves their pak state, advances the menu image transition and, when it ends in phase 5, moves on to the screen chosen by controller mode.

Behavior:

- Runs the screen's leaving animation each frame. When it ends in the final phase the game moves to the screen that fits the controller mode.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `event`: event value, only 1 acts.

Returns: always zero.

### Frontend_UpdatePakScreenPanels

```c
s32 Frontend_UpdatePakScreenPanels(s32 element, s32 eventId, s32 event);
```

Animates the two screen panels through their open, close and countdown states, switching screens when the close finishes, and updates the player panel animations once ready.

Behavior:

- Animates the two screen panels open and closed each frame. Once the close finishes the game switches screens.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `event`: event passed on to the panel animation update.

Returns: always zero.

### Frontend_HandlePakProfileInput

```c
s32 Frontend_HandlePakProfileInput(s32 a,s32 b,u32 event,s32 key);
```

Handles a confirm or back key for a player panel by phase: marks the event handled and moves the panel to its next state, as the phase's flow requires.

Behavior:

- Moves a player panel to its next state when confirm or back is pressed. Which state follows depends on the current phase.

Parameters:

- `a`: unused.
- `b`: unused.
- `event`: event word, low 16 bits the player index and high 16 bits the event kind.
- `key`: key code, such as 10, 11 or 13.

Returns: always zero.

### Frontend_ResetLinkedLocalProfile

```c
void Frontend_ResetLinkedLocalProfile(s32 index);
```

Resets the local profile linked to a slot and relabels the slot rows when the link is in state 1.

Behavior:

- Clears the local profile linked to a slot and refreshes the slot's row labels.

Parameters:

- `index`: slot index.

### Frontend_FindProfileOwner

```c
s32 Frontend_FindProfileOwner(s32 id, s32 kind);
```

Finds the profile slot whose id and kind match.

Behavior:

- Returns the profile slot that holds the given id and kind.

Parameters:

- `id`: profile id to match.
- `kind`: profile kind to match.

Returns: the slot index 0 to 3, or -1 when none matches.

### Frontend_CheckOwnedProfileIds

```c
s32 Frontend_CheckOwnedProfileIds(s32 player);
```

Checks that every disabled profile slot owned by the given player carries that player's profile id.

Behavior:

- Tells whether every disabled slot owned by the player carries that player's profile id.

Parameters:

- `player`: player whose slots are checked.

Returns: 1 when no such slot has a different id, otherwise 0.

### Frontend_SetPlayerProfileLink

```c
void Frontend_SetPlayerProfileLink(s32 first, s32 second, s32 index);
```

Fills a link entry of the pak profile screen with two values and marks it set.

Behavior:

- Records a link between a player and a profile slot and marks the link as set.

Parameters:

- `first`: value stored as the link's player.
- `second`: value stored as the link's entry.
- `index`: link entry to fill.

### Frontend_ReturnProfileEventZero

```c
s32 Frontend_ReturnProfileEventZero(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Does nothing and reports the event as not handled.

Returns: always zero.

### Frontend_DestroyPakProfileScreen

```c
s32 Frontend_DestroyPakProfileScreen(void);
```

Frees the pak profile screen state, reactivates the controller state and sets the timer state to 1.

Behavior:

- Closes the pak profile screen, releases its memory and returns control to the menu.

Returns: always zero.

### Frontend_ResetNameRepeatOnEvent

```c
int Frontend_ResetNameRepeatOnEvent(int element, int eventId, unsigned int message, int arg);
```

For a player in state 12 on an event of type 3 with an argument of 4 or 5, sets the panel to phase 2 with a zero timer.

Behavior:

- Sends a player who is entering a name back to the earlier phase with a cleared timer when the matching control event arrives.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `message`: event word, low 16 bits the player index and high 16 bits the event kind.
- `arg`: event argument.

Returns: always zero.

### Frontend_DispatchPakProfileEvent

```c
s32 Frontend_DispatchPakProfileEvent(void *eventTarget, s32 event, s32 eventValue, s32 eventData, s32 eventContext);
```

Calls the pak profile handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a pak profile event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `eventTarget`: widget the event targets.
- `event`: event identifier to match.
- `eventValue`: first event argument passed to the handler.
- `eventData`: second event argument passed to the handler.
- `eventContext`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: [archivedata](../../Include/Frontend/archivedata.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
