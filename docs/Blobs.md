# Blobs

Binary asset spans and their formats.

## Overlay code image tail

`Source/Data/overlay_code_image.c` holds `k_overlayCodeImageTailBytes[2344]`.

- The array carries `aligned(4)`.
- A zero halfword follows the tail. No instruction reads it.
- Hazard: ports MUST NOT use `sizeof` of a struct that holds pointers as a ROM layout size.
- Hazard: ports MUST use fixed width fields for ROM resident structs.

## Resource blobs

A resource is a blob addressed by byte offsets, not by pointers.

- `Defs_ReadResourceWord(s32 byteOffset)` in `Source/Engine/defs.c` reads `*(s32 *)((u8 *)*resource + byteOffset)`.
- `Source/Engine/geometry.c` rebuilds resource offsets in place.
- `Source/fx.c` and `Source/Engine/Audio/channel.c` cast an unsigned offset to a pointer.
- Reads at an offset respect word alignment.

Hazard on every offset read:

- Ports MUST keep offsets as 32 bit values until a base is added.
- Ports MUST add the base in pointer width arithmetic.
- Ports MUST NOT cast an offset directly to a pointer.

## Cached resource headers

`Source/Engine/Cache/cache.c` stores state in the header of each cached resource.

- `resource->nextOffset` holds the flags.
- `resource->prevOffset` holds the reference count.
- Both fields are offsets, not pointers.
- Hazard: ports MUST NOT widen those fields to pointers.

## Pak dialog addresses

- `Source/Data/gfxdata.c` casts `(unsigned int)g_SmpOverlay_*PakDialogAddress`.
- The values are guest addresses into overlay data.
- Hazard: ports MUST store them as 32 bit guest addresses and resolve them through a guest address map.

## Overlay data spans

- `Source/Data/Overlays/` holds one span of data per overlay: Credits, Portal, Playerstate, Patrol, Debug, Menu and Playerai.
- The tables that point into these spans are on [Data](Data).
