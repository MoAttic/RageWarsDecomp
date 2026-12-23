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

Replaces a widget with a numeric widget of kind 2917 that shows its value in a child text widget, within a minimum and maximum, optionally wrapping.

Behavior:

- Swaps the source widget for a new numeric widget that starts at the minimum and drives the child text widget. The new widget takes the source's place in the screen tree.

Parameters:

- `sourceResourceId`: resource id of the widget replaced.
- `childResourceId`: resource id of the child widget that shows the value.
- `minimumValue`: lowest value.
- `maximumValue`: highest value.
- `wrapEnabled`: nonzero wraps at the ends.

Returns: the new numeric widget.

### N64Eng_GetNumericWidgetValue

```c
int N64Eng_GetNumericWidgetValue(void *object);
```

Returns the current value of a numeric widget.

Behavior:

- Reports the number the widget currently holds without changing it.

Parameters:

- `object`: numeric widget.

Returns: the value.

### N64Eng_SetNumericWidgetValue

```c
void N64Eng_SetNumericWidgetValue(RecordN64EngCreateNumericWidget *widget, s32 value);
```

Stores a numeric widget's value and formats it into its text buffer.

Behavior:

- Changes the number the widget holds and refreshes the text it shows to match.

Parameters:

- `widget`: numeric widget.
- `value`: value to store.

---

## Related

- Uses: [record](../../Include/Common/record.md), [texture](../../Include/Common/texture.md), [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
