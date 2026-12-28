<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gameplay_reactions.md) | [Up](../../Home.md) | [Next](gameplay_transition.md)

# gameplay_sound_table

Source: `Include/Common/gameplay_sound_table.h`

## Data

### struct GameplaySoundEntry

```c
struct GameplaySoundEntry
```

No docblock yet.

Behavior:

- Sound table entry pairing a pointer to the sound value with a hook value for one gameplay event.

## Functions

### gameplaySoundHook

```c
static inline s32 gameplaySoundHook(s32 index);
```

Returns the hook value of a gameplay sound entry, from the message table in the PAL builds and the sound table elsewhere.

Parameters:

- `index`: Sound entry index.

Returns: The hook value of the entry.

### gameplaySoundWeight

```c
static inline f32 gameplaySoundWeight(void);
```

Returns the gameplay sound weight, a table value in the PAL builds and a fixed constant elsewhere.

Returns: The gameplay sound weight.

### triggerSoundWeight

```c
static inline f32 triggerSoundWeight(void);
```

Returns the trigger sound weight, a PAL table value or the fixed constant of the other builds.

Returns: The trigger sound weight.

---

## Related

- Uses: [menu_match_globals](menu_match_globals.md), [types](../types.md)
- Used By: [actionai](../../Source/Ai/Devices/actionai.md), [events](../../Source/Engine/events.md), [link](../../Source/Engine/link.md), [trigger_links](../../Source/Engine/trigger_links.md), [volume](../../Source/Engine/volume.md)
- Related Blobs: none
