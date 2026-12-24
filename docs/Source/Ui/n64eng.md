<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Pickup/early_definitions.md) | [Up](../../Home.md) | [Next](smos.md)

# n64eng

Source: `Source/Ui/n64eng.c`

## Data

None.

## Functions

### N64Eng_CreateNumericWidget

```c
RecordN64EngCreateNumericWidget *N64Eng_CreateNumericWidget(s32 sourceResourceId, s32 childResourceId, s32 minimumValue, s32 maximumValue, s32 wrapEnabled);
```

Pointer hazard: The allocation and both lookups are not checked for null.

Replaces a widget of the current screen with a numeric widget that displays its value through a child text widget.

Behavior:

- Allocates and zeroes 108 bytes, copies the source widget's header, sets kind 2917, points the child's text at the value buffer, starts at the minimum, puts the new widget in the source's place with the source as its child, sets the source's replacedMarker to -1 and redirects tree references to the new widget.

Parameters:

- `sourceResourceId`: Resource id of the widget to replace; low 16 bits used, MUST exist on the screen.
- `childResourceId`: Resource id of the text widget; low 16 bits used, MUST exist.
- `minimumValue`: Lowest value and the starting value.
- `maximumValue`: Highest value.
- `wrapEnabled`: Stored as the wrap flag used when the value is stepped.

Returns: The new numeric widget.

### N64Eng_GetNumericWidgetValue

```c
int N64Eng_GetNumericWidgetValue(void *object);
```

Reads the value of a numeric widget.

Behavior:

- No side effects.

Parameters:

- `object`: Numeric widget, MUST NOT be null.

Returns: The stored value.

### N64Eng_SetNumericWidgetValue

```c
void N64Eng_SetNumericWidgetValue(RecordN64EngCreateNumericWidget *widget, s32 value);
```

Sets the value of a numeric widget and updates its text.

Behavior:

- Writes value and formats it as a decimal into valueText.

Parameters:

- `widget`: Numeric widget, MUST NOT be null.
- `value`: New value; not clamped to the widget's limits.

---

## Related

- Uses: [record](../../Include/Common/record.md), [texture](../../Include/Common/texture.md), [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
