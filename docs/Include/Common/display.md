<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ctx.md) | [Up](../../Home.md) | [Next](effect_slot_pool.md)

# display

Source: `Include/Common/display.h`

## Data

### struct Frame

```c
struct Frame
```

No docblock yet.

Behavior:

- Represents one 0x140-byte frame of the three-frame display ring, with its RSP tasks, completion message, color image and display lists.

### struct Display

```c
struct Display
```

No docblock yet.

Behavior:

- Holds the ring of three display frames at the start of the game session, plus a pointer to the current frame.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [vector](vector.md), [types](../types.md)
- Used By: [game_session](game_session.md), [Source/Engine/session](../../Source/Engine/session.md)
- Related Blobs: none
