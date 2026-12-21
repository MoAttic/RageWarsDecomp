# Data

Global tables, structs and memory layouts.

## Layout

- `Source/Data/` holds the ROM data tables.
- `Source/Data/Overlays/` holds data per overlay: Credits, Portal, Playerstate, Patrol, Debug, Menu and Playerai.
- `Include/` and `Leftover/Include/` hold the headers.

## Overlay pointer tables

- `Source/Data/rsp.c` and `Source/Data/gfxdata.c` hold `(void *)&addrLow_SmpOverlay_*_de` and `_us` tables.
- `g_overlayObjectLinkWords` in `Source/ovlgame.c` holds the link words of the overlays.

Hazard:

- Ports MUST store overlay addresses as 32 bit guest addresses.
- Ports MUST NOT cast a function pointer to `unsigned int` on a 64 bit host.
- Ports MUST resolve overlay tables through a guest address map.

## List headers

Files: `Source/Engine/lists.c` and `Source/Engine/Cache/cache.c`.

- A list header holds `head`, `tail` and `count`.
- `Lists_ClearHeader` zeroes all three, so a zeroed header is an empty list.
- Pool list headers reset the same way.

Hazard:

- Ports MUST treat a zeroed header as empty.
- Ports MUST NOT rely on a null pointer equal to guest address 0.

## Overlay scissor rectangle

`OverlayScissorRect` in `Source/fx.c` holds `unusedPointer1` and `unusedPointer2`.

- Each member is 4 bytes on MIPS and 8 bytes on LP64.

Hazard:

- Ports MUST NOT use `sizeof` of a struct that holds pointers as a ROM layout size.
- Ports MUST use fixed width fields for ROM resident structs.

## World trigger records

The trigger range lookup reads these world fields: `actors`, `recordIndex`, `recordArray` and `alternateRecordArray`.

- `Scene_FindActorTriggerRange` casts `levelActor`, `world->actors`, `world->recordIndex` and `world->recordArray` to `u32` or `s32`.
- `Scene_GetIndexedModelResource` narrows `alternateRecordArray` to `s32`.

Hazard:

- Ports MUST NOT store a host pointer in `s32`, `u32` or `int`.
- Ports MUST pass a 32 bit guest handle or a typed pointer.

## Cached resource flags

`resource->nextOffset` holds flags and `resource->prevOffset` holds a reference count. See [Blobs](Blobs).
