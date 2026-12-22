<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsOverlaysFive.md) | [Up](../Home.md) | [Next](PointerWidthHazardsOverlaysOne.md)
<!-- cakeunbake:nav:end -->

# Fixed offsets and padded overlay views, part 4 of 5

This page lists 27 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Frontend, Fx, Include, Menu, Ovlgame.

## `code/game/src/FRONTEND/FOCUS/FOCUS.c`

- Line 108. Symptom: Player Stats labels wrote into widget links. Pattern: Label text at byte 56. Cause: Widget links grew before the text pointer. Fix: Use `MenuWidget` text.
- Line 118. Symptom: Player Stats indexed an address as a profile. Pattern: overlaid padded struct. Cause: Wider handles moved the active slot and counter strings. Fix: Read the original slot object and its embedded buffers.

## `code/game/src/FRONTEND/MENU/MENU.c`

- Line 46. Symptom: Profile preview transform offset was stale. Pattern: model at byte eight. Cause: Two pointer header grew. Fix: Pass embedded record directly.

## `code/game/src/FRONTEND/NODE/FRONTEND_OPENRESOURCEARCHIVE.c`

- Line 222. Symptom: Focus id minus one on A. Pattern: 8 byte gap after links. Cause: Native callback and link id need 16 bytes. Fix: Replace links and `defaultFocus` directly.

## `code/game/src/FRONTEND/NODE/NODE_ACQUIREARCHIVEENTRY.c`

- Line 37. Symptom: Glyph eviction used obsolete strides. Pattern: parallel fixed size font table. Cause: Font record has 96 native pointers. Fix: Use font and glyph records used by loader.

## `code/game/src/FRONTEND/PROFILERESET/FRONTEND_CREATEPROFILERESETSCREENGERMAN.c`

- Line 160. Symptom: Title timeout after 2401 polls. Pattern: widget kind at byte 12. Cause: Three native links occupy 24 bytes. Fix: Read native menu id.

## `code/game/src/FX/FX_DRAWBOUNDEDPARTICLEQUADS.c`

- Line 124. Symptom: Particle draw removed an invalid list link. Pattern: `ParticleQuadPoolScene` pad to `0x94E0`. Cause: World pool links and timers grew. Fix: Use `RibbonWorld` for drawing spawning and recycling.

## `code/game/include/AUDIO/VOICE_AND_SPATIAL_SOURCE_VIEWS.H`

- Line 135. Symptom: Pitch update context drift. Pattern: fixed padding across tracked source. Cause: Pitch flags and owner ignored pointer growth. Fix: Include tracked pointer growth before angles.

## `code/game/include/COMMON/ACTOR_HEADER.H`

- Line 13. Symptom: Unaligned owner height write. Pattern: `u8` field passed as float storage. Cause: Easing wrote beyond the declared member. Fix: Declare float storage.

## `code/game/include/COMMON/AIPROFILE.H`

- Line 236. Symptom: Menu dispatch missed Back. Pattern: char `pad0[12]`. Cause: Dispatcher compared a link fragment with the screen id. Fix: Model the three pointer fields.

## `code/game/include/COMMON/ANIMATION.H`

- Line 36. Symptom: Menu dispatch called `0x3eaaaaab3eaaaaab`. Pattern: two floats at handler offset. Cause: Fade extension overlapped the callback at byte 96. Fix: Derive frame boundary from Element.`defaultFocus`.
- Line 150. Symptom: Flicker target and pending state overlap risk. Pattern: constant padding between flags and target. Cause: Flicker creation and update views disagreed on first sample and target. Fix: Derive target and companion offsets from `FlickerUpdateState`.

## `code/game/include/COMMON/CHANNEL.H`

- Line 173. Symptom: Cinema message recycling used stale list offset. Pattern: fixed offset `0xE40`. Cause: Native camera fields moved the intrusive list. Fix: Compute list location from `GameplayCamera`.

## `code/game/include/COMMON/GAMEPLAY_CAMERA.H`

- Line 167. Symptom: Camera message head contained 8. Pattern: fixed byte gap before intrusive list. Cause: Two widened lists overran the camera effect storage. Fix: Embed the complete pool and test nonoverlap.

## `code/game/include/COMMON/ITEMRECAT20V1.H`

- Line 117. Symptom: Transition cell lookup risk. Pattern: pointer at old byte 68. Cause: Fade frame link moved with header. Fix: Locate list at native extension boundary.
- Line 296. Symptom: Roaming state overwrote unrelated AI members. Pattern: opaque bytes around candidate arrays. Cause: State and goal offsets ignored embedded pointer growth. Fix: Model native pointer fields across navigation state.
- Line 1269. Symptom: Weapon grip mispositioned. Pattern: `WeaponHandOffsetView`. Cause: Private padding missed widened animation link. Fix: Read the hand vector in `WeaponInfo`.

## `code/game/include/COMMON/MENU_OPTIONS_AND_RESULTS.H`

- Line 27. Symptom: Play mode shortcut target write displaced. Pattern: byte padding after first pointer. Cause: Two more native pointers preceded the target. Fix: Model prompt title and state explicitly.

## `code/game/include/COMMON/OWNERRECAT8V1.H`

- Line 193. Symptom: List owner and entry writes misplaced. Pattern: byte array prefix before owner. Cause: List reader did not track widened links. Fix: Derive owner position from native Element.

## `code/game/include/COMMON/PICKUP_VIEWS.H`

- Line 74. Symptom: Special pickup message misrouted. Pattern: linked view padding to `0x5D8`. Cause: Options and camera offset diverged. Fix: Share the recipient offset.

## `code/game/include/COMMON/SELECTIONSCREENSTATE.H`

- Line 14. Symptom: Profile confirmation ignored. Pattern: 1224 byte player step. Cause: Wrapper and screen player arrays disagreed. Fix: Index the player array and use its selection state.

## `code/game/include/MENU/FRAME_SEQUENCE.H`

- Line 10. Symptom: Animation frame table misread risk. Pattern: fixed 68 byte prefix. Cause: Animation producer and frame sequence reader used different headers. Fix: Start frame fields after native handler.

## `code/game/include/MENU/SCROLL.H`

- Line 37. Symptom: Slider bar read from links. Pattern: old prefix before bar. Cause: Scroll reader and slider producer disagreed. Fix: Read bar after handler.

## `code/game/src/MENU/GFX/COMBINE/GFX_DRAWTEXTURERECTANGLECHUNKS.c`

- Line 17. Symptom: Image dimensions 183 by 288 instead of 284 by 183. Pattern: incompatible texture overlay. Cause: Width read height and height read stride. Fix: Bind loaded `OwnedImage` for draw and underlay.

## `code/game/src/MENU/GFX/IMAGE/IMAGE.c`

- Line 19. Symptom: Row swap could overwrite palette. Pattern: pixel pointer at byte 24. Cause: Palette now occupies byte 24. Fix: Use native pixels stride and row count.

## `code/game/src/MENU/ITEMS/POOLS/POOLS.c`

- Line 200. Symptom: World draw refused zero viewport. Pattern: `IntrusiveList` head. Cause: Pool conversion reversed available and active so the draw saw unused cameras. Fix: Claim from available and append initialized cameras to active.

## `code/game/src/OVLGAME/HUD/HUD.c`

- Line 71. Symptom: White blocks replaced every declarative glyph. Pattern: Tables embedded at bytes 200 and 456. Cause: Initializer and reader no longer shared storage and A selected tile zero. Fix: Populate the primary and alternate arrays used by `glyphStep`.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
