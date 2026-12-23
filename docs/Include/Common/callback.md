<!-- cakeunbake:generated, do not edit by hand -->

[Prev](breakable_hits.md) | [Up](../../Home.md) | [Next](camera_shake.md)

# callback

Source: `Include/Common/callback.h`

## Data

### struct ControllerAxisState

```c
struct ControllerAxisState
```

No docblock yet.

Behavior:

- Stores the previous and current x, y and z readings of one controller axis group.

### struct Callback

```c
struct Callback
```

No docblock yet.

Behavior:

- Holds the controller event dispatch state, with a callback pointer, the per device axis table and sixteen groups of four dispatch flags.

### struct ScreenEventTreeNode

```c
struct ScreenEventTreeNode
```

No docblock yet.

Behavior:

- Forms one binary tree node of screen events, with a header word, left and right children, a value, a type, alpha and flags.

### struct StreamBuffer

```c
struct StreamBuffer
```

No docblock yet.

Behavior:

- Holds a sequential read and write byte buffer with a capacity and independent read and append cursors, allocated by StreamBufferAllocate and freed by StreamBufferFree.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [menu_screen_elements](menu_screen_elements.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
