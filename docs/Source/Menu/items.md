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

No docblock yet.

### Bound_WriteBoundValue

```c
void Bound_WriteBoundValue(MenuBindingItemView *item,float value);
```

No docblock yet.

### Bound_DrawActorWithMenuLighting

```c
void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
```

No docblock yet.

### Bound_DrawActorWithRedMenuEffect

```c
void Bound_DrawActorWithRedMenuEffect(ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
```

No docblock yet.

### Items_InvokeHandlerAndClearItemState

```c
void Items_InvokeHandlerAndClearItemState(struct MenuItemCallbackAndStateView *object);
```

No docblock yet.

### Items_CreateMenu

```c
void *Items_CreateMenu(struct MessageList *owner, struct Dialog *list, s32 a, s32 b, s32 c, s32 d);
```

No docblock yet.

### Items_DestroyMenu

```c
void Items_DestroyMenu(void *list, struct MenuResourceItemView *item);
```

No docblock yet.

### Items_MenuCreationNoOpUsRevisionOne

```c
void Items_MenuCreationNoOpUsRevisionOne(void);
```

No docblock yet.

---

## Related

- Uses: [bound](../../Include/Menu/bound.md), [Include/Menu/menu](../../Include/Menu/menu.md), [pak_load](../../Include/Menu/pak_load.md), [pak_records](../../Include/Menu/pak_records.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md)
- Used By: none
- Related Blobs: none
