<!-- cakeunbake:generated, do not edit by hand -->

[Prev](input_event.md) | [Up](../../Home.md) | [Next](../Menu/bound.md)

# shared_widgetide

Source: `Include/Math/shared_widgetide.h`

## Data

### struct Shared_WidgetIdE

```c
struct Shared_WidgetIdE
```

Widget id field.

Behavior:

- Widget code reads the id of a widget through this layout.

## Functions

### Menu_FindKindDrawHandler

```c
static inline WidgetCallback Menu_FindKindDrawHandler(s32 id);
```

Looks up the draw handler registered for a widget id among the 64 screen manager handler entries.

Parameters:

- `id`: Widget id to find.

Returns: The draw handler, or 0 when no entry has the id.

---

## Related

- Uses: [menu_screen_elements](../Common/menu_screen_elements.md), [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md)
- Used By: [SM_SMngr](../../Source/Ui/Smos/SM_SMngr.md), [smos](../../Source/Ui/smos.md)
- Related Blobs: none
