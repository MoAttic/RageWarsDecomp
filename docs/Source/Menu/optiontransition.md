<!-- cakeunbake:generated, do not edit by hand -->

[Prev](optionscene.md) | [Up](../../Home.md) | [Next](pak.md)

# optiontransition

Source: `Source/Menu/optiontransition.c`

## Data

None.

## Functions

### Menu_CreateOptionsImageTransition

```c
s32 Menu_CreateOptionsImageTransition(void);
```

Allocates the image transition that leads from the options menu into a match.

Behavior:

- Allocates 36 bytes into g_optionsImageTransition (not freed here), clears the words at indices 7 and 8 (index 8 is the start request) and initialises the menu image with resource 103 and zero tints.

Returns: Always 0.

### Menu_DestroyOptionsImageTransition

```c
s32 Menu_DestroyOptionsImageTransition(void);
```

Releases the options image transition.

Behavior:

- Frees g_optionsImageTransition and sets it to null.

Returns: Always 0.

### Menu_DrawOptionsImageTransition

```c
s32 Menu_DrawOptionsImageTransition(s32 element, s32 eventId, s32 event);
```

Draws the running transition image and starts the match when it completes.

Behavior:

- While the image state is 1, draws the image and advances it one frame. When that completes the animation (state 2), releases the options scene, starts the configured match and sets controller mode 1.

Parameters:

- `element`: Not used.
- `eventId`: Not used.
- `event`: Draw event code; only 1 has an effect.

Returns: Always 0.

### Menu_StartOptionsImageTransition

```c
s32 Menu_StartOptionsImageTransition(void);
```

Per-frame handler that starts the image transition once it has been requested.

Behavior:

- Does nothing while the image is running. Otherwise activates controller handling, and if the request word is 1, deactivates it again, releases the cinema sequence and resets the scenario selection indicators when g_gameSettings.controllerMode is 0, then starts the image animation, which plays a sound.

Returns: Always 0.

Note: The request word is not cleared here.

### Menu_HandleOptionsTransitionRequest

```c
s32 Menu_HandleOptionsTransitionRequest(void *first, void *second, u32 event, s32 value);
```

Requests the transition when the reply value 11 arrives.

Behavior:

- On a match, marks the event handled and sets the start request word; otherwise does nothing.

Parameters:

- `first`: Not used.
- `second`: Not used.
- `event`: Packed event word; its high 16 bits MUST be 3 to take effect.
- `value`: Reply value; only 11 takes effect.

Returns: Always 0.

### Menu_RequestOptionsImageTransition

```c
s32 Menu_RequestOptionsImageTransition(void);
```

Requests that the image transition start on the next update.

Behavior:

- Sets the start request word of g_optionsImageTransition, which MUST be allocated.

Returns: Always 0.

### Menu_ConsumeOptionsTransitionEvent

```c
s32 Menu_ConsumeOptionsTransitionEvent(void);
```

Swallows an event so that nothing else reacts to it.

Behavior:

- Marks the current menu event handled.

Returns: Always 0.

### Menu_DispatchOptionsTransitionEvent

```c
s32 Menu_DispatchOptionsTransitionEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes a widget event to the options transition handler table.

Behavior:

- Calls the first table row whose event equals event and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `object`: Widget that received the event; its resource id is the actor kind.
- `event`: Event code.
- `eventData`: First handler argument, passed through.
- `eventValue`: Second handler argument, passed through.
- `eventContext`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [statepair](../../Include/Common/statepair.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [types](../../Include/types.md), [menuimage](../Frontend/menuimage.md)
- Used By: none
- Related Blobs: none
