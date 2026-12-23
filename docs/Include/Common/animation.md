<!-- cakeunbake:generated, do not edit by hand -->

[Prev](alsequenceplayer.md) | [Up](../../Home.md) | [Next](animation_pool.md)

# animation

Source: `Include/Common/animation.h`

## Data

### struct FlickerUpdateState

```c
struct FlickerUpdateState
```

No docblock yet.

Behavior:

- Update state of a flicker widget. Holds up to five value and hold count entries, the current entry index, timer, restore value and armed flag.

### struct MenuFadeWidget

```c
struct MenuFadeWidget
```

No docblock yet.

Behavior:

- Menu widget that fades its colours. Holds kinds, flags, progress values, four colours with copies, frame and item links, scale, phase and step values.

### struct FlickerStartView

```c
struct FlickerStartView
```

No docblock yet.

Behavior:

- View of a flicker widget used when starting a flicker. Exposes the busy flag, the entry list, the entry index and the target widget.

### struct Animation

```c
struct Animation
```

No docblock yet.

Behavior:

- Menu animation record. Holds kinds, flags, the widget, the frame array pointer and the frame count.

### struct FlickerActivityView

```c
struct FlickerActivityView
```

No docblock yet.

Behavior:

- View of a flicker widget used to test activity. Exposes the busy flag at offset 0x44 and the pending flag at offset 0x84.

### struct FlickerRestoreView

```c
struct FlickerRestoreView
```

No docblock yet.

Behavior:

- View of a flicker widget used to restore its value. Exposes the target widget, the stored value byte and the pending flag.

### struct MenuResourceWidget

```c
struct MenuResourceWidget
```

No docblock yet.

Behavior:

- Menu widget that references a resource. Holds its size shorts, the resource pointer and an owner value readable as an int or as four bytes.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [teammenu](../Menu/teammenu.md)
- Related Blobs: none
