<!-- cakeunbake:generated, do not edit by hand -->

[Prev](identifier.md) | [Up](../../Home.md) | [Next](join.md)

# items

Source: `Source/Menu/items.c`

## Data

### struct OptionRowEu

```c
struct OptionRowEu
```

No docblock yet.

## Functions

### Bound_ReadBoundValue

```c
f32 Bound_ReadBoundValue(MenuBindingItemView *item);
```

Reads the value that a menu row is bound to.

Behavior:

- Reads the storage of the binding as its declared scalar type and converts it to a float. An unknown type reads as zero.

Parameters:

- `item`: bound row.

Returns: the value as a float.

### Bound_WriteBoundValue

```c
void Bound_WriteBoundValue(MenuBindingItemView *item,float value);
```

Writes a number into the storage that a menu row is bound to.

Behavior:

- Converts the float to the declared scalar type of the binding and stores it there. An unknown type stores nothing.

Parameters:

- `item`: bound row.
- `value`: value to store.

### Bound_DrawActorWithMenuLighting

```c
void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
```

Draws a masked actor model with the default menu lighting.

Behavior:

- Draws the model lit by the default particle lighting table.

Parameters:

- `first`: draw argument passed on.
- `second`: draw argument passed on.
- `third`: draw argument passed on.

### Bound_DrawActorWithRedMenuEffect

```c
void Bound_DrawActorWithRedMenuEffect(ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
```

Draws an actor model with a red tint for the menu.

Behavior:

- Fills the model with red at half the menu alpha for this draw only, and turns the fill off again afterward.

Parameters:

- `object`: actor to draw.
- `context`: draw context.
- `lookup`: draw lookup table.

### Items_InvokeHandlerAndClearItemState

```c
void Items_InvokeHandlerAndClearItemState(struct MenuItemCallbackAndStateView *object);
```

Runs the close handler of a menu item and clears its state.

Behavior:

- Calls the item callback when it has one and then clears the input state of the item.

Parameters:

- `object`: menu item.

### Items_CreateMenu

```c
void *Items_CreateMenu(struct MessageList *owner, struct Dialog *list, s32 a, s32 b, s32 c, s32 d);
```

Creates a menu from a dialog list.

Behavior:

- Allocates a block sized for the entries of the list, builds the menu in it and adds it to the owner.

Parameters:

- `owner`: message list that owns the menu.
- `list`: dialog definition.
- `a`: first creation value.
- `b`: second creation value.
- `c`: third creation value.
- `d`: fourth creation value.

Returns: the new menu.

### Items_DestroyMenu

```c
void Items_DestroyMenu(void *list, struct MenuResourceItemView *item);
```

Destroys one menu item of a list.

Behavior:

- Calls the item callback with the list when it has one and then clears the input state of the item.

Parameters:

- `list`: owner list.
- `item`: item to destroy.

### Items_MenuCreationNoOpUsRevisionOne

```c
void Items_MenuCreationNoOpUsRevisionOne(void);
```

Menu creation hook that does nothing.

Behavior:

- Returns at once and changes nothing.

---

## Related

- Uses: [bound](../../Include/Menu/bound.md), [Include/Menu/menu](../../Include/Menu/menu.md), [pak_load](../../Include/Menu/pak_load.md), [pak_records](../../Include/Menu/pak_records.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md)
- Used By: none
- Related Blobs: none
