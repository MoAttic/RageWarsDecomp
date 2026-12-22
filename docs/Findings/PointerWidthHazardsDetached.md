<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazards.md) | [Up](../Home.md) | [Next](PointerWidthHazardsNarrowingOne.md)
<!-- cakeunbake:nav:end -->

# Detached globals and aliases

This page lists 22 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Ai, Camera, Engine, Frontend, Fx, Menu, Ovlgame, Tests, Ui.

## `code/game/src/AI/NAV/TARGET/TARGET.c`

- Line 87. Symptom: Missing flagged target could underflow the candidate array. Pattern: `candidates[nearest]`. Cause: Acceptance and live actor flags can disagree. Fix: Clear the selection if no flagged candidate exists.

## `code/game/src/AI/PLAYER/PLAYER_DEATH.c`

- Line 180. Symptom: Round respawn used detached storage. Pattern: `Shared_GlobalPlayers` overlay. Cause: Free and active lists had 20 byte spacing. Fix: Use the real player pool and its intrusive list members.

## `code/game/src/CAMERA/CAMERA/CAMERA.c`

- Line 1360. Symptom: Held weapon view missed owner. Pattern: global render context as pool. Cause: Detached storage had no active players. Fix: Dispatch using the session player pool.

## `code/game/src/CAMERA/GSKY/SKY_POSTTARGETEDSCREENMESSAGE.c`

- Line 140. Symptom: Cinema cleanup traversed unrelated memory. Pattern: owner plus 64 and unrelated camera global. Cause: Owner layout changed and camera list belongs to the session. Fix: Use embedded rendering camera and active list.

## `code/game/src/ENGINE/AUDIO/T2SOUNDELEMENT/SOUND_CONTEXT_CONTROL.c`

- Line 48. Symptom: Menu music stayed idle. Pattern: Detached playback selection. Cause: Menu wrote a separate integer that no player polled. Fix: Use the active audio panel request.

## `code/game/src/ENGINE/CACHE/CACHE/CACHE_INITIALIZERESOURCECACHE.c`

- Line 238. Symptom: Native task blocked on resource completion. Pattern: queue alias detached from manager. Cause: Sender and receiver referred to uninitialized storage. Fix: Use the initialized manager queue on both sides.

## `code/game/src/ENGINE/INSTANCE/INSTHDR/INSTHDR_GETACTORSHADOWRADIUS.c`

- Line 136. Symptom: Reach followed address `0x3f99999a`. Pattern: `MeasureOwner` redirect at `0x80C`. Cause: Read a 1.2 float as a pointer. Fix: Use aligned mount on `Shared_ActorView`.

## `code/game/src/ENGINE/SCENE/SCENE_LOADLEVELRESOURCES.c`

- Line 801. Symptom: Scene navigation initialized unrelated storage. Pattern: detached player list and key at byte four. Cause: Pointers widened and live list belonged to session. Fix: Traverse the pool and write the AI current node.

## `code/game/src/ENGINE/TEXTLOAD/TEXTLOAD.c`

- Line 46. Symptom: Texture reset dereferenced null. Pattern: independent directory pointer. Cause: Scene only populated world storage. Fix: Read the directory from the loaded scene.

## `code/game/src/ENGINE/TEXTLOAD/TEXTLOAD_LOADTEXTUREFRAME.c`

- Line 118. Symptom: Palette lookup reported 65520 bytes. Pattern: uninitialized closing offsets. Cause: The renderer inferred an open range from allocator leftovers. Fix: Write total and both selected section lengths.

## `code/game/src/FRONTEND/NODE/NODE_GETIMAGETEXTURE.c`

- Line 171. Symptom: Archive close risks invalid frees. Pattern: negative indexing off detached pool. Cause: Native resource ownership cannot rely on adjacent globals. Fix: Release each named allocation and clear `sizeof` record.
- Line 256. Symptom: Title palette null write. Pattern: detached global for an archive member. Cause: Only the archive field was allocated. Fix: Write through the archive for both palette depths.

## `code/game/src/FRONTEND/WIDGET/WIDGET_DRAWTEXTWIDGET.c`

- Line 472. Symptom: Glyphs clipped to origin. Pattern: Detached clip aliases. Cause: Batch read zeroes instead of saved bounds. Fix: Reuse all four saved fields.
- Line 881. Symptom: Options stone pillarboxed. Pattern: Unmarked native rock submission. Cause: The host page bypassed aspect cover. Fix: Carry the stone row span into placement.

## `code/game/src/FX/FX_DRAWBOUNDEDPARTICLEQUADS.c`

- Line 135. Symptom: Particle visibility used unrelated values. Pattern: negative indexing from synthetic global. Cause: Separate global allocations do not alias the world bounds. Fix: Read named box minima and maxima.

## `code/game/src/MENU/TRACK/TRACK_DRAWTRACKOVERLAY.c`

- Line 129. Symptom: Hopeless stopped at pack table lookup. Pattern: detached pointer global. Cause: Directory loader wrote world field but track requests read unrelated storage. Fix: Read directory and key from the world throughout track loading.

## `code/game/src/OVLGAME/SCENE/SCENE_BUILDPLACEDACTORS.c`

- Line 262. Symptom: Round model initialization skipped players. Pattern: detached pointer and count. Cause: The decoder never saw the allocated roster. Fix: Read session pool count, players and indexed settings.

## `tests/quickmatch_screen25/test_nav_graph_null_reset.c`

- Line 67. Symptom: Roaming reset test crashed on actor lookup. Pattern: Nested `actorStorage` entity. Cause: Test passed an extra wrapper to a direct player callback. Fix: Pass the shared player with its brain.

## `tests/test_frontend_palette.c`

- Line 143. Symptom: Palette fixture hid null production table. Pattern: assembler aliases at byte four. Cause: Fixture supplied a separate table missing from the real loader. Fix: Seed native `t_resource` fields.

## `tests/weapon_wheel/test_weapon_wheel.c`

- Line 33. Symptom: Mouse wheel dead zone fixture failed. Pattern: `SharedPlayer` fixture. Cause: The test drove an obsolete wheel at another offset. Fix: Use the production record for wheel and input.

## `code/game/src/UI/SMOS/MENU/MENU.c`

- Line 809. Symptom: Transition never advances. Pattern: key += 5 independent of entry++. Cause: Handler record doubled in size. Fix: Read id on the indexed record.

## `code/ui/ui_options_host.c`

- Line 115. Symptom: Host pages opened on black. Pattern: Zero filled root. Cause: Invisible zero scale parent suppressed the stone widget. Fix: Initialize root opacity and both scales.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
