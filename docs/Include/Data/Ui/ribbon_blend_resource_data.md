<!-- cakeunbake:generated, do not edit by hand -->

[Prev](numeric_widget_event_table.md) | [Up](../../../Home.md) | [Next](type_text_event_table.md)

# ribbon_blend_resource_data

Source: `Include/Data/Ui/ribbon_blend_resource_data.h`

## Data

### struct RibbonBlendKeyData

```c
struct RibbonBlendKeyData
```

Morph indexes Key with stride 20. Graphu64_ScaleVector reads XYZ; the two remaining words are retained by the resource, not pointers.

Behavior:

- A ribbon blend reads the key position from three floats of this record.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [tsmos_setmodeoneflag](../../../Source/Data/tsmos_setmodeoneflag.md), [N64_Eng](../../../Source/Ui/Quag/N64_Eng.md)
- Related Blobs: none
