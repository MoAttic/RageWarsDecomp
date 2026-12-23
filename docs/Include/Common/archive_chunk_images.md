<!-- cakeunbake:generated, do not edit by hand -->

[Prev](approachlocation.md) | [Up](../../Home.md) | [Next](argb_color.md)

# archive_chunk_images

Source: `Include/Common/archive_chunk_images.h`

## Data

### struct ArchiveChunkImageSlot

```c
struct ArchiveChunkImageSlot
```

No docblock yet.

Behavior:

- Image slot of an archive chunk. Holds a flag half word and 32 bytes of slot data.

### struct ArchiveChunkImageEntry

```c
struct ArchiveChunkImageEntry
```

No docblock yet.

Behavior:

- Entry of loaded chunk images. Holds an active flag, 96 image buffers, the slot page array and the font record pointer.

### struct PoolFrontendReleaseChunkImages

```c
struct PoolFrontendReleaseChunkImages
```

No docblock yet.

Behavior:

- Pool of chunk image entries released by the frontend. Holds the entry count and the entry array pointer.

### struct ArchiveOwnedImageSlot

```c
struct ArchiveOwnedImageSlot
```

No docblock yet.

Behavior:

- Image slot that records its owner. Holds the owner id, a flag half word and 32 bytes of slot data.

### struct ResourceFrontendUpdateImageReleaseTimers

```c
struct ResourceFrontendUpdateImageReleaseTimers
```

No docblock yet.

Behavior:

- Resource record visited by the frontend image release timer update. Holds a data pointer and a flag word.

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

- Pool of pending image releases. Holds a resource array with its count and a timer array with its count.

### struct WidgetRecordValueQuadView

```c
struct WidgetRecordValueQuadView
```

No docblock yet.

Behavior:

- View of a widget record exposing four 32 bit values at offset 0x2C.

### struct ArchiveOwnedImageEntry

```c
struct ArchiveOwnedImageEntry
```

No docblock yet.

Behavior:

- Entry of loaded images with owned slots. Holds an active flag, 96 image buffers, the slot page array, the font record pointer and a reference count.

### struct PoolFrontendReleaseActiveChunkImages

```c
struct PoolFrontendReleaseActiveChunkImages
```

No docblock yet.

Behavior:

- Pool of active image entries released by the frontend. Holds the entry count and the entry array pointer.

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

- Node of the user interface widget tree. Holds the name, sibling and child links, type, flags and four value words.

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

- Header of an archive file. Exposes the texture entry array pointer at offset 0x25C.

### struct Pair2C

```c
struct Pair2C
```

No docblock yet.

Behavior:

- View of a record exposing two consecutive bytes at offset 0x2C.

### struct ButtonWidget

```c
struct ButtonWidget
```

No docblock yet.

Behavior:

- Button widget. Holds pointers to the normal, highlighted and pressed image pairs at offset 0x2C.

### struct FileState

```c
struct FileState
```

No docblock yet.

Behavior:

- State of an open archive file. Holds the stream handle, texture data offset, texture entries, timer resources, the image pool anchor and the chunk list.

### struct ChunkFrontendEvictExpiredImages

```c
struct ChunkFrontendEvictExpiredImages
```

No docblock yet.

Behavior:

- Chunk record checked when the frontend evicts expired images. Holds the active pointer, the slot page array, the font header and a live flag.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [archivedata](../Frontend/archivedata.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md)
- Related Blobs: none
