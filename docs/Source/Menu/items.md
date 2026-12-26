<!-- cakeunbake:generated, do not edit by hand -->

[Prev](identifier.md) | [Up](../../Home.md) | [Next](join.md)

# items

Source: `Source/Menu/items.c`

## Data

None.

## Functions

### Bound_ReadBoundValue

```c
f32 Bound_ReadBoundValue(MenuBuildEntry *item);
```

Reads the scalar a menu row is bound to and returns it as a float.

Behavior:

- Calls the binding's storage callback to obtain the address, then reads it. Writes nothing itself.

Parameters:

- `item`: Row whose binding is read; binding and its storage callback MUST be valid.

Returns: The stored value converted to float for binding types 0 (f32), 1, 2 and 5 (s32), 3 (s8), 4 (s16), 6 (u8), 7 (u16) and 8 (u32); 0.0f for any other type.

### Bound_WriteBoundValue

```c
void Bound_WriteBoundValue(MenuBuildEntry *item,float value);
```

Stores a float into the scalar a menu row is bound to, converted to the bound type.

Behavior:

- Calls the binding's storage callback and writes through the returned address using the binding type (0 f32; 1, 2, 5 s32; 3 s8; 4 s16; 6 u8; 7 u16; 8 u32). Other types write nothing.

Parameters:

- `item`: Row whose binding is written; binding and its storage callback MUST be valid.
- `value`: Value to store; integer types receive it converted to an integer.

Note: No range check is made before narrowing the value.

### Bound_DrawActorWithMenuLighting

```c
void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
```

Draws a masked actor model lit by the default menu lighting block.

Behavior:

- Calls Gobjinst_DrawMaskedModelWithLighting with g_defaultParticleLighting, which is copied into the actor's current lighting slot before the model is drawn.

Parameters:

- `first`: Actor to draw.
- `second`: Shadow context, forwarded and not used by the draw routine.
- `third`: Draw settings, forwarded.

### Bound_DrawActorWithRedMenuEffect

```c
void Bound_DrawActorWithRedMenuEffect(ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
```

Draws an actor model with a red fill at half the menu tint alpha, for this draw only.

Behavior:

- Sets g_menuModelFillEnabled to 3, copies g_defaultParticleLighting into the actor, sets g_menuModelFillColor to red 255, green and blue 0, alpha g_menuTintAlpha / 2 and element 4 to 0, draws, then clears g_menuModelFillEnabled. The color values stay set.

Parameters:

- `object`: Actor to draw; its view entry at g_lightingBufferIndex is overwritten.
- `context`: Draw context, forwarded.
- `lookup`: Draw lookup table, forwarded.

### Items_InvokeHandlerAndClearItemState

```c
void Items_InvokeHandlerAndClearItemState(struct MenuBuildState *object);
```

Runs a menu's finalize callback, if any, then clears its controller's button state.

Behavior:

- Calls definition->finalize(object) when set, then zeroes the controller's buttons, pressedButtons and history[1]. The menu is not removed or released.

Parameters:

- `object`: Menu whose definition and input controller MUST be valid.

### Items_CreateMenu

```c
void *Items_CreateMenu(struct MessageList *owner, MenuBuildDefinition *list, s32 a, struct Player *b, struct ControllerProfile *c, void *d);
```

Allocates a menu sized for a definition, initializes it and prepends it to a message list.

Behavior:

- Allocates 472 bytes plus 40 per entry, plus 1152 per entry of type 3, from the resource cache; calls Menu_InitializeMenu, links it into owner and advances owner->rotation modulo 4.

Parameters:

- `owner`: Message list that will own the menu.
- `list`: Dialog definition giving the entry count and entry types.
- `a`: Open mode stored in the menu.
- `b`: Player value stored in the menu.
- `c`: Controller profile address stored as the menu's input.
- `d`: Extra argument stored in the menu.

Returns: The new menu, or 0 when the allocation or its data pointer is null.

### Items_DestroyMenu

```c
void Items_DestroyMenu(void *list, struct MenuBuildState *item);
```

Runs a menu's finalize callback, clears its controller's buttons, unlinks the menu and releases it.

Behavior:

- Calls definition->finalize(item, list) when set, zeroes the controller's buttons, pressedButtons and history[1], removes the menu from list and releases its cache allocation.

Parameters:

- `list`: Message list that holds the menu.
- `item`: Menu to destroy; it MUST NOT be used after this call.

### Items_MenuCreationNoOpUsRevisionOne

```c
void Items_MenuCreationNoOpUsRevisionOne(void);
```

Empty menu creation hook present in the US revision 1 build.

Behavior:

- Does nothing.

---

## Related

- Uses: [bound](../../Include/Menu/bound.md), [pak_load](../../Include/Menu/pak_load.md), [pak_records](../../Include/Menu/pak_records.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md)
- Used By: none
- Related Blobs: none
