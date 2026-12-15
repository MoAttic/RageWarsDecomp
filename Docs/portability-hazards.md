# Original-Game UB and 64-Bit Portability Hazards

`RageWarsDecomp` maintains 100% ROM byte matching across all five cartridge versions (`us`, `us-rev1`, `eu`, `eu-x`, `de`). Several original routines contain C undefined behaviour or 32-bit pointer assumptions that the original MIPS o32 toolchain (`gcc-2.8.1-sn64`) compiled predictably, but that fault or diverge on 64-bit, ARM64, and Clang native ports.

Do not rewrite executable code in these matched functions if doing so alters matched ROM bytes. Each site carries a plain source comment beside the matching code, and native ports apply the corresponding sequenced, typed, or bit-level guard.

## 1. Unsequenced function-argument evaluation via comma expressions

- `Source/Engine/scene.c`: `Scene_FindAlternateTriggerRange`
- `Source/Engine/scene.c`: `Scene_FindActorTriggerRange`

Both routines pass uninitialized locals (`alternateRecordIndex`/`alternateRecordCount` and `recordIndex`/`recordCount`) as arguments 1 and 2 to `Defs_FindSortedGroupRange`, while assigning those locals inside argument 4 through a comma expression `(idx = ..., count = ..., &groupFirst)`.

C leaves function-argument evaluation order unspecified. GCC on x86_64 and SN64 on MIPS evaluate arguments right-to-left (initializing the locals before arguments 1 and 2 are read, masking the bug), whereas Clang on AArch64 evaluates arguments left-to-right (passing uninitialized stack garbage into `Defs_FindSortedGroupRange` and triggering `SIGSEGV`). Native ports hoist the assignments before the call and enforce `-Werror=unsequenced -Wuninitialized` under Clang.

## 2. 64-bit pointer truncation into `s32`/`u32` parameters and locals

- `Source/Engine/trigger_links.c`: `Link_DispatchObjectLinks` (and `Link_DispatchActorLinks`, `Link_RequestOwnerTrack`, `Link_RequestGlobalTrack`)
- `Source/Engine/scene.c`: `Scene_FindAlternateTriggerRange`, `Scene_FindActorTriggerRange`
- Callers passing object/model pointers into `Link_DispatchObjectLinks`: `Source/Ai/player.c`, `Source/Ai/player_updateplayercamera.c`, `Source/Engine/Instance/gobjinst.c`, `Source/Ovlgame/player.c`, `Source/pickup.c`

Because MIPS o32 pointers are 32 bits wide, these signatures pass object/model pointers through `s32` parameters (`actorAddress`) and return/store trigger pointers in `s32` locals (`triggers`) or perform `(u32)` address arithmetic on `LevelActor *` and `world->actors`. On LP64/LLP64 hosts, narrowing a 64-bit pointer to `s32`/`u32` drops the upper 32 bits. Native 64-bit ports bridge these through guest-address handles or typed pointer signatures.

## 3. Negative float to unsigned integer casts and FPU conversion traps

- `Source/Engine/Instance/gobjinst.c`: `packMtx` (inlined into `Gobjinst_BuildActorPose`)
- `Source/Engine/Instance/gobjinst.c`: `Gobjinst_PackAffineMatrixWords`
- `Source/Engine/graphics_math.c`: `GraphU64_PackFixedMatrix`, `Graphu64_ConvertMatrixToFixed`
- `Source/Engine/lighting.c`: `Lighting_AccumulateVertexLighting` (`mode == 2`)
- `Source/Camera/camera.c`: `Camera_AnimateViewColorsAndLight`

Casting a negative `f32` directly to `u32` (`(u32)m[r][c]`, `(u32)worldPosition.x`, `(u32)direction.x`) is undefined behaviour in C. MIPS `trunc.w.s` and x86_64 `cvttss2si` wrap negative values in two's complement, whereas ARM64 `fcvtzu` saturates every negative float to `0`, flattening bone poses, zeroing negative light directions, and corrupting vertex shading. In addition, direct float-to-integer conversions in `Gobjinst_PackAffineMatrixWords`, `GraphU64_PackFixedMatrix`, and `Graphu64_ConvertMatrixToFixed` can raise `FE_INVALID` on out-of-range or NaN inputs when guest FPU traps are unmasked. Native ports convert via pure integer IEEE-754 bit math and disable Clang loop/SLP vectorization (`-fno-vectorize -fno-slp-vectorize`) on guest units when FPU traps are active.
