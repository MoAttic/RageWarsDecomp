<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../System/timed_effect_and_item_menu_views.md) | [Up](../../Home.md) | [Next](cache_recycleloadrequest.md)

# archive_image_records

Source: `Include/Texture/archive_image_records.h`

## Data

### struct ArchiveTextureDataEntryView

```c
struct ArchiveTextureDataEntryView
```

Entry of the archive texture data.

Behavior:

- The texture loader reads the flags of an entry through this layout.

### struct ImageHeader

```c
struct ImageHeader
```

Header of an image.

Behavior:

- Texture code reads the shifts, scale, size, format and data of the image through this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [runtime_declarations](../Common/runtime_declarations.md), [fx](../../Source/fx.md)
- Related Blobs: none
