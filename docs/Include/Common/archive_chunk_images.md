<!-- cakeunbake:generated, do not edit by hand -->

[Prev](approachlocation.md) | [Up](../../Home.md) | [Next](argb_color.md)

# archive_chunk_images

Source: `Include/Common/archive_chunk_images.h`

## Data

### struct TimerFrontendUpdateImageReleaseTimers

```c
struct TimerFrontendUpdateImageReleaseTimers
```

No docblock yet.

Behavior:

- Timer record of the frontend image release update. Holds the owner id and the remaining delay.

### struct ArchiveImageReleasePool

```c
struct ArchiveImageReleasePool
```

No docblock yet.

Behavior:

- The texture part of the open menu resource: texture count, texture records, chroma keys and use timers.

### struct PoolFrontendReleaseActiveChunkImages

```c
struct PoolFrontendReleaseActiveChunkImages
```

No docblock yet.

Behavior:

- The font part of the open menu resource: font count, font table records and open fonts.

### struct Style

```c
struct Style
```

No docblock yet.

Behavior:

- Widget style. Holds horizontal and vertical scale factors and five style values.

### struct UiWidget

```c
struct UiWidget
```

No docblock yet.

Behavior:

- A widget as the resource loader and relocation code see it: links, id, type, transform and data words.

### struct ArchiveTextureEntry

```c
struct ArchiveTextureEntry
```

No docblock yet.

Behavior:

- Texture entry of an archive. Holds the image handle, flags, bit depth, width, height, palette count and pixel and palette offsets.

### struct FileHeader

```c
struct FileHeader
```

No docblock yet.

Behavior:

- The open menu resource seen from its file name onward: name, open flag, file header, texture count and texture records.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [archivedata](../Frontend/archivedata.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [Source/Frontend/widget](../../Source/Frontend/widget.md), [tsmos_scalewidgettree](../../Source/Ui/Tsmos/tsmos_scalewidgettree.md), [tsmos_updatefrontend](../../Source/Ui/Tsmos/tsmos_updatefrontend.md)
- Related Blobs: none
