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

Builds the controller pak profile screen and puts its four player panels in the starting state of the requested phase.

Behavior:

- Allocates g_pakProfileScreenState, creates its overlay and sprites, resets panels, links and records, enables the controller paks, probes paks where the phase needs it, requests screen mode 0, deactivates controller input and plays sound 3704.

Parameters:

- `screen`: root widget of the screen.

Returns: always 0.

Note: The phase comes from g_pakProfileRequestedPhase (0 to 7). Phase 1 first releases local profiles marked fresh. The EU, German and EU-X builds compile this under suffixed names.

### Frontend_UpdatePakScreenExit

```c
s32 Frontend_UpdatePakScreenExit(void *element, void *eventId, s32 event);
```

Services pending pak checks on the pak profile screen and finishes its exit once phase 5 has animated out.

Behavior:

- On event 1, in screen state 3 counts down each panel's delay and on expiry probes its port and resolves its state. It draws and advances an active menu image; on completion in phase 5 consumes the event and opens the next screen by controller mode.

Parameters:

- `element`: unused.
- `eventId`: unused.
- `event`: menu event; only 1 acts.

Returns: always 0.

### Frontend_UpdatePakScreenPanels

```c
s32 Frontend_UpdatePakScreenPanels(s32 element, s32 eventId, s32 event);
```

Runs the pak profile screen's slide, flicker and close states for one frame.

Behavior:

- While no screen mode change is pending it slides the two side sprites in or out, waits on the title flicker, activates controller input and animates the player panels in state 3, and consumes the event and switches to the focus screen after closing. Plays sounds 3704 and 3705.

Parameters:

- `element`: unused.
- `eventId`: unused.
- `event`: frame step forwarded to the player panel animation.

Returns: always 0.

### Frontend_HandlePakProfileInput

```c
s32 Frontend_HandlePakProfileInput(s32 a,s32 b,u32 event,s32 key);
```

Advances one player panel in response to its input, according to the screen phase.

Behavior:

- Acts on event kind 3 only. An accepted key consumes the menu event and, for the current phase and panel state, refreshes the panel into the two-frame pak check (state 2) with its follow-up state, or into transfer wait (state 14).

Parameters:

- `a`: unused.
- `b`: unused.
- `event`: event word: low 16 bits the player index 0 to 3, high 16 bits the event kind.
- `key`: input code; 10, 11 and 13 are handled.

Returns: always 0.

### Frontend_ResetLinkedLocalProfile

```c
void Frontend_ResetLinkedLocalProfile(s32 index);
```

Discards the local profile held by an active link slot.

Behavior:

- When the link is in state 1, clears local profile index, sets the link state to 2 and relabels the slot rows.

Parameters:

- `index`: link and local profile index, 0 to 3.

### Frontend_FindProfileOwner

```c
s32 Frontend_FindProfileOwner(s32 id, s32 kind);
```

Finds the local profile that already holds a given pak profile.

Behavior:

- Compares the four local profile records by id and kind. Changes no state.

Parameters:

- `id`: profile id to match.
- `kind`: profile kind to match.

Returns: the local profile index 0 to 3, or -1 when none matches.

### Frontend_CheckOwnedProfileIds

```c
s32 Frontend_CheckOwnedProfileIds(s32 player);
```

Checks that a player's loaded local profiles all come from the pak profile selected on that player's panel.

Behavior:

- Scans the four local profiles; those owned by the player whose fresh flag is clear must carry the panel's profile id. Changes no state.

Parameters:

- `player`: player index 0 to 3.

Returns: 1 when no such profile has a different id, otherwise 0.

### Frontend_SetPlayerProfileLink

```c
void Frontend_SetPlayerProfileLink(s32 first, s32 second, s32 index);
```

Links a player's pak record to a local profile slot.

Behavior:

- Writes the player and entry into the link and sets its state to 1.

Parameters:

- `first`: player index stored in the link.
- `second`: record entry stored in the link.
- `index`: link slot to fill, 0 to 3.

### Frontend_ReturnProfileEventZero

```c
s32 Frontend_ReturnProfileEventZero(void);
```

Fills a handler slot that takes no action.

Behavior:

- Changes no state and does not mark the event as handled.

Returns: always 0.

### Frontend_DestroyPakProfileScreen

```c
s32 Frontend_DestroyPakProfileScreen(void);
```

Releases the pak profile screen and restores menu input.

Behavior:

- Frees g_pakProfileScreenState, clears the pointer, activates controller input and sets the timer state to 1.

Returns: always 0.

### Frontend_ResetNameRepeatOnEvent

```c
int Frontend_ResetNameRepeatOnEvent(int element, int eventId, unsigned int message, int arg);
```

Stops the name character auto-repeat of a player when the direction input ends.

Behavior:

- For a panel in name entry (state 12) and an event of kind 3 with argument 4 or 5, sets its name phase to 2 (no repeat) and clears its repeat timer.

Parameters:

- `element`: unused.
- `eventId`: unused.
- `message`: event word: low 16 bits the player index, high 16 bits the event kind.
- `arg`: input code; only 4 and 5 act.

Returns: always 0.

### Frontend_DispatchPakProfileEvent

```c
s32 Frontend_DispatchPakProfileEvent(void *eventTarget, s32 event, s32 eventValue, s32 eventData, s32 eventContext);
```

Routes a pak profile screen event to the first table handler that matches it.

Behavior:

- Walks the parallel tables g_pakProfileHandlerEvents, g_pakProfileHandlerKinds and g_pakProfileHandlers until a null handler. A row matches on equal event id and on the widget's resource or the wildcard 30000; its handler is called, with that handler's side effects.

Parameters:

- `eventTarget`: menu widget the event targets; MUST NOT be null.
- `event`: event identifier to match.
- `eventValue`: first argument forwarded to the handler.
- `eventData`: second argument forwarded to the handler.
- `eventContext`: third argument forwarded to the handler.

Returns: the handler's result, or 0 when no row matches.

---

## Related

- Uses: [archivedata](../../Include/Frontend/archivedata.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
