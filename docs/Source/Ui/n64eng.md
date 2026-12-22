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

No docblock yet.

### N64Eng_GetNumericWidgetValue

```c
int N64Eng_GetNumericWidgetValue(void *object);
```

Return the current value of a numeric widget.

### N64Eng_SetNumericWidgetValue

```c
void N64Eng_SetNumericWidgetValue(RecordN64EngCreateNumericWidget *widget, s32 value);
```

No docblock yet.

---

## Related

- Uses: [record](../../Include/Common/record.md), [texture](../../Include/Common/texture.md), [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
