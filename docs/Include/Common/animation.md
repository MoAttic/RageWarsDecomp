<!-- cakeunbake:generated, do not edit by hand -->

[Prev](alsequenceplayer.md) | [Up](../../Home.md) | [Next](animation_pool.md)

# animation

Source: `Include/Common/animation.h`

## Data

### struct FlickerUpdateState

```c
struct FlickerUpdateState
```

A flicker controller widget of kind 2914.

Behavior:

- Makes the alpha of its target widget flicker around a resting value with up to five timed entries.

### struct MenuFadeWidget

```c
struct MenuFadeWidget
```

A fade controller widget of kind 2912, also the view of the frame and colour widgets it works on.

Behavior:

- The controller zooms its frame widget open and closed and keeps a copy of the item's colours.

### struct Animation

```c
struct Animation
```

A frame animation controller widget of kind 2911.

Behavior:

- Shows a -1 terminated list of frame handles on a target widget, one frame at a time.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [teammenu](../Menu/teammenu.md)
- Related Blobs: none
