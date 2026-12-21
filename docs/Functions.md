# Functions

Executable code and behavioral contracts, grouped by module. Each hazard and original bug sits on its entry.

## Engine

Source: `Source/Engine/`.

### scene.c

- `Scene_GetIndexedModelResource` returns an indexed model resource.
- `Scene_FindActorTriggerRange` finds the trigger range of an actor.

Hazard, unsequenced comma arguments:

- Both pass uninitialized locals as arguments 1 and 2 of `Defs_FindSortedGroupRange`.
- The same call assigns those locals in argument 4 with a comma expression.
- SN64 and GCC evaluate right to left and mask the bug.
- Clang on AArch64 evaluates left to right and reads garbage. The result is SIGSEGV.
- Ports MUST hoist the assignments before the call and build with `-Werror=unsequenced -Wuninitialized`.

Hazard, pointer truncation: both cast pointers to `u32` or `s32`. See [Data](Data).

### trigger_links.c

- `Link_DispatchObjectLinks(s32 actorAddress, s32 event, void *actor)` dispatches the links of an object.
- `Link_DispatchActorLinks` dispatches the links of an actor.
- `Link_RequestOwnerTrack` and `Link_RequestGlobalTrack` request a track.

Hazard: the actor address travels as `s32`. Ports MUST pass a 32 bit guest handle or a typed pointer.

### defs.c

- `Defs_FindSortedGroupRange` searches a sorted group of definitions.
- `Defs_ReadResourceWord(s32 byteOffset)` reads a word at a resource offset. See [Blobs](Blobs).

### lists.c and Cache/cache.c

- `Lists_ClearHeader` zeroes `head`, `tail` and `count`.
- The cache keeps flags and a reference count in resource offsets. See [Blobs](Blobs).

### lighting.c

`Lighting_DecodeBoxTransform` applies vertex lighting.

Hazard, negative float to unsigned: it casts `(u32)worldPosition.x`, `.y` and `.z`.

- A negative `f32` cast to `u32` is undefined.
- MIPS `trunc.w.s` and x86_64 `cvttss2si` wrap. ARM64 `fcvtzu` saturates to 0.
- Ports MUST convert through a signed integer, then reinterpret.

### graphics_math.c

- `GraphU64_PackFixedMatrix` packs a fixed point matrix.
- `Graphu64_ConvertMatrixToFixed` converts a float matrix to fixed point.

Hazard, float to integer trap: out of range or NaN input raises `FE_INVALID` when the guest unmasks FPU traps.

- Ports MUST clamp or convert by bit math.
- Ports MUST build these units with `-fno-vectorize -fno-slp-vectorize` while traps are active.

### Instance/gobjinst.c

- `Gobjinst_BuildActorPose` builds the pose, with `packMtx` inlined.
- `Gobjinst_PackAffineMatrixWords` packs the matrix words.

Hazards:

- `packMtx` casts negative floats to `u32`. Bone poses flatten on ARM64. Ports MUST convert through a signed integer.
- `Gobjinst_PackAffineMatrixWords` has the float to integer trap of `graphics_math.c`.
- The file passes object pointers as `s32`.

## Camera

`Source/Camera/camera.c`: `Camera_AnimateViewColorsAndLight` animates view colors and light.

Hazard, negative float to unsigned: it casts `(u32)direction.x`, `.y` and `.z`, range minus 120 to 120. Light directions zero on ARM64. Ports MUST convert through a signed integer.

## Ai and Ovlgame

- `Source/Ai/player.c`, `Source/Ai/player_updateplayercamera.c` and `Source/Ovlgame/player.c` hold AI and player logic.
- `Source/ovlgame.c` holds the overlay object link words.
- `Source/pickup.c` handles pickups.

Hazard: these files pass object pointers as `s32`. Ports MUST NOT store a host pointer in `s32`, `u32` or `int`.

## Front end and menu

`Source/frontend.c` and `Source/menu.c` hold the front end and the menu screens.

Hazard, pointer to `s32`:

- `g_profileStatisticsScreen` casts `(s32) menuTree` into `SmpOverlay_CreateOverlayNode` and `SmpOverlay_ShowSlotById`.
- The `window` handle in `frontend.c` takes the same cast.
- The `handle` value in `menu.c` takes the same cast.
- Ports MUST pass a 32 bit guest handle or a typed pointer.

## Effects

`Source/fx.c` holds effects and scissor rectangles.

- It casts an unsigned offset to a pointer. See [Blobs](Blobs).
- `OverlayScissorRect` is on [Data](Data).
