<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Math/shared_widgetide.md) | [Up](../../Home.md) | [Next](built_menu.md)

# bound

Source: `Include/Menu/bound.h`

## Data

### struct MenuBindingItemView

```c
struct MenuBindingItemView
```

Partial view of a menu item whose binding pointer sits at offset 0x14.

Behavior:

- Lets menu code reach the control binding an item edits.

### struct ObjectItemsDrawActorWithRedMenuEffect

```c
struct ObjectItemsDrawActorWithRedMenuEffect
```

Partial view of an actor object whose lighting record starts at offset 0x140.

Behavior:

- Gives the red menu effect draw the lighting it replaces while the actor draws.

## Functions

None.

---

## Related

- Uses: [particle_lighting](../Common/particle_lighting.md), [types](../types.md)
- Used By: [runtime_declarations](../Common/runtime_declarations.md), [Source/Menu/Items/player](../../Source/Menu/Items/player.md), [items](../../Source/Menu/items.md), [Source/Menu/pak](../../Source/Menu/pak.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Related Blobs: none
