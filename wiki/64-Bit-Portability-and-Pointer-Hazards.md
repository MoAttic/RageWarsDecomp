# 64 Bit Portability and Pointer Hazards

This page catalogs every original game UB and 64 bit pointer pattern found so far. MonkeyWars and CakeUnbakeFramework static checks SHOULD reuse the pattern names below.

## Rules

- Matched functions MUST NOT be rewritten when the rewrite changes ROM bytes.
- Each hazard site MUST keep a source comment beside the matched code.
- Native ports MUST apply the guard named in the pattern.
- Native builds MUST NOT assume an evaluation order for call arguments.
- Native builds MUST NOT assume a pointer fits in 32 bits.

## Scope

The original toolchain is `gcc_2_8_1_sn64` on MIPS o32. Pointers are 32 bits. Arguments evaluate right to left. Float to integer casts wrap.

Targets that break these assumptions are x86_64, AArch64, and Clang ports.

## Pattern P1: unsequenced comma arguments

Sites:

- `Source/Engine/scene.c`: `Scene_GetIndexedModelResource`
- `Source/Engine/scene.c`: `Scene_FindActorTriggerRange`

Both pass uninitialized locals as arguments 1 and 2 of `Defs_FindSortedGroupRange`. The same call assigns those locals in argument 4 with a comma expression.

- SN64 and GCC evaluate right to left and mask the bug.
- Clang on AArch64 evaluates left to right and reads garbage. The result is SIGSEGV.
- Ports MUST hoist the assignments before the call.
- Checks MUST build with `-Werror=unsequenced -Wuninitialized`.
- A check SHOULD flag any comma expression inside a call argument list.

## Pattern P2: s32 and u32 pointer truncation

Trigger links in `Source/Engine/trigger_links.c`:

- `Link_DispatchObjectLinks(s32 actorAddress, s32 event, void *actor)`
- `Link_DispatchActorLinks`
- `Link_RequestOwnerTrack`
- `Link_RequestGlobalTrack`

Trigger ranges in `Source/Engine/scene.c`:

- `Scene_FindActorTriggerRange` casts `levelActor`, `world->actors`, `world->recordIndex`, and `world->recordArray` to `u32` or `s32`.
- `Scene_GetIndexedModelResource` narrows `alternateRecordArray` to `s32`.

Callers that pass object pointers as `s32`:

- `Source/Ai/player.c`
- `Source/Ai/player_updateplayercamera.c`
- `Source/Engine/Instance/gobjinst.c`
- `Source/Ovlgame/player.c`
- `Source/pickup.c`

Menu and profile screens:

- `Source/frontend.c`: `g_profileStatisticsScreen` casts `(s32) menuTree` into `SmpOverlay_CreateOverlayNode` and `SmpOverlay_ShowSlotById`.
- `Source/frontend.c`: the `window` handle takes the same cast.
- `Source/menu.c`: the `handle` value takes the same cast.

Rules:

- Ports MUST pass a 32 bit guest handle or a typed pointer.
- Ports MUST NOT store a host pointer in `s32`, `u32`, or `int`.
- A check SHOULD flag any cast from a pointer type to a 32 bit integer type.
- The menu and profile casts carry no source comment yet. They SHOULD gain one.

## Pattern P3: list head assumptions

Files: `Source/Engine/lists.c`, `Source/Engine/Cache/cache.c`.

- `Lists_ClearHeader` zeroes `head`, `tail`, and `count`. Ports MUST treat a zeroed header as empty.
- Pool list headers reset the same way. Ports MUST NOT rely on a null pointer equal to guest address 0.
- `Source/Engine/Cache/cache.c` stores flags in `resource->nextOffset` and a reference count in `prevOffset`. These fields are offsets, not pointers.
- Ports MUST NOT widen those fields to pointers.

## Pattern P4: resource offset assumptions

- `Source/Engine/defs.c`: `Defs_ReadResourceWord(s32 byteOffset)` reads `*(s32 *)((u8 *)*resource + byteOffset)`.
- `Source/Engine/geometry.c` rebuilds resource offsets in place.
- `Source/fx.c` and `Source/Engine/Audio/channel.c` cast an unsigned offset to a pointer.

Rules:

- Ports MUST keep offsets as 32 bit values until a base is added.
- Ports MUST add the base in pointer width arithmetic.
- Ports MUST NOT cast an offset directly to a pointer.
- Reads at an offset MUST respect word alignment.

## Pattern P5: negative float to unsigned casts

Sites:

- `Source/Engine/Instance/gobjinst.c`: `packMtx`, inlined into `Gobjinst_BuildActorPose`
- `Source/Engine/lighting.c`: `Lighting_DecodeBoxTransform` casts `(u32)worldPosition.x`, `.y`, `.z`
- `Source/Camera/camera.c`: `Camera_AnimateViewColorsAndLight` casts `(u32)direction.x`, `.y`, `.z`, range minus 120 to 120

A negative `f32` cast to `u32` is undefined. MIPS `trunc.w.s` and x86_64 `cvttss2si` wrap. ARM64 `fcvtzu` saturates to 0. Bone poses flatten and light directions zero.

- Ports MUST convert through a signed integer, then reinterpret.
- Ports SHOULD use integer IEEE 754 bit math.
- Checks SHOULD flag any `(u32)` or `(u8)` cast of a float expression.

## Pattern P6: float to integer traps

Sites:

- `Source/Engine/Instance/gobjinst.c`: `Gobjinst_PackAffineMatrixWords`
- `Source/Engine/graphics_math.c`: `GraphU64_PackFixedMatrix`
- `Source/Engine/graphics_math.c`: `Graphu64_ConvertMatrixToFixed`

Out of range or NaN input raises `FE_INVALID` when the guest unmasks FPU traps.

- Ports MUST clamp or convert by bit math.
- Ports MUST disable loop and SLP vectorization on these units with `-fno-vectorize -fno-slp-vectorize` while traps are active.

## Pattern P7: struct alignment and padding

- `Source/Data/overlay_code_image.c`: `k_overlayCodeImageTailBytes[2344]` carries `aligned(4)`. A zero halfword follows the tail and no instruction reads it.
- `Source/fx.c`: `OverlayScissorRect` holds `unusedPointer1` and `unusedPointer2`. Their size is 4 bytes on MIPS and 8 bytes on LP64.

Rules:

- Ports MUST NOT use `sizeof` of a struct that holds pointers as a ROM layout size.
- Ports MUST use fixed width fields for ROM resident structs.
- A check SHOULD flag pointer members inside structs that map to ROM data.

## Pattern P8: overlay pointer tables

- `Source/Data/rsp.c` and `Source/Data/gfxdata.c` hold `(void *)&addrLow_SmpOverlay_*_de` and `_us` tables.
- `Source/Data/gfxdata.c` casts `(unsigned int)g_SmpOverlay_*PakDialogAddress`.
- `Source/ovlgame.c`: `g_overlayObjectLinkWords` holds link words for overlays.
- Overlay data lives in `Source/Data/Overlays/` under Credits, Portal, Playerstate, Patrol, Debug, Menu, and Playerai.

Rules:

- Ports MUST store overlay addresses as 32 bit guest addresses.
- Ports MUST NOT cast a function pointer to `unsigned int` on a 64 bit host.
- Ports MUST resolve overlay tables through a guest address map.

## Check reuse

A static check SHOULD name its finding with the pattern id P1 to P8. See [Subsystems](Subsystems) for file locations.
