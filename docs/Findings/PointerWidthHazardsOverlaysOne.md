<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsOverlaysFour.md) | [Up](../Home.md) | [Next](PointerWidthHazardsOverlaysThree.md)
<!-- cakeunbake:nav:end -->

# Fixed offsets and padded overlay views, part 1 of 5

This page lists 25 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Achieve, Ai.

## `code/game/src/ACHIEVE/MATCH_QUALIFIES/achieve_match_setup.c`

- Line 16. Symptom: Weapon overrides dereferenced null. Pattern: fixed `0x5D8` offset. Cause: Loadout view missed the actual options pointer. Fix: Use the shared controls and action array.

## `code/game/src/AI/CTEAMSELECT/CTEAMSELECT.c`

- Line 165. Symptom: Draft panel lost the controller. Pattern: weapon animation overlay. Cause: Input and wheel disagreed on profile and controller fields. Fix: Read both from the active actor and update mock.

## `code/game/src/AI/NAV/ACTOR/ACTOR_UPDATEACTORSTATEANIMATION.c`

- Line 38. Symptom: Missed animation selection. Pattern: address above `UINT32_MAX` treated as code. Cause: Data pointers could be called or low functions skipped. Fix: Classify load segments before invocation.

## `code/game/src/AI/NAV/ATTACKTARGET/ATTACKTARGET.c`

- Line 31. Symptom: Target collection read stale team links. Pattern: Racer profile overlay. Cause: Profile moved after native weapon. Fix: Compare shared profile teams and score native AI candidates.

## `code/game/src/AI/NAV/BALLISTIC/BALLISTIC.c`

- Line 66. Symptom: Bot used the wrong trajectory mode. Pattern: `BallisticInstance` padded to `0x62E`. Cause: Embedded actor width moved weapon choice. Fix: Read selected action on the shared player.
- Line 79. Symptom: Arithmetic exception in bot aiming. Pattern: `ActorRec` fixed pad to `0x248`. Cause: Controller candidate pointers displaced destination into invalid float words. Fix: Use `AiController` speed `targetPosition` distance and trajectory fields.

## `code/game/src/AI/NAV/FARTHEST/FARTHEST.c`

- Line 44. Symptom: Farthest neighbor selection used an invalid target. Pattern: `TrackerAimActorView` lookup. Cause: Both player and brain links moved. Fix: Follow the actor controller and player owner.

## `code/game/src/AI/NAV/OBJECTCHASE/NAV_UPDATEOBJECTARRIVALCHASE.c`

- Line 94. Symptom: Roaming state entered chase through a null player. Pattern: `ActorPlayerControllerView` then `NavigationActorBrainView`. Cause: Behavior callbacks receive the player directly. Fix: Follow native owner and use `AiController` fields.

## `code/game/src/AI/NAV/PICKUP.c`

- Line 77. Symptom: Pickup route loop used the wrong link count. Pattern: `PickupGoalNodeList` count. Cause: Graph link table was widened. Fix: Use the graph link count directly.

## `code/game/src/AI/NAV/PLAYER/PLAYER.c`

- Line 116. Symptom: Computer status read an unrelated profile. Pattern: `SharedPlayer` record overlay. Cause: Weapon growth moved profile health and bot state. Fix: Use `Shared_ActorView` status fields.
- Line 463. Symptom: Bot steering overwrote earlier input slots. Pattern: Player padded fields. Cause: Controller and weapon storage moved steering inputs. Fix: Use shared forward and lateral inputs and actor motion state.
- Line 691. Symptom: Bot turned through a stale input offset. Pattern: `PlayerAimActorView` steer at `0x69C`. Cause: Actor and input pointers changed steering and weapon gear offsets. Fix: Use shared turn input and the embedded weapon gear.

## `code/game/src/AI/NAV/PLAYER/SCALED_UPDATETARGETPITCH.c`

- Line 87. Symptom: First bot tick jumped through a null behaviour. Pattern: `PitchBrain` with fixed pointer gaps. Cause: Two float stores at `0x250` and `0x254` zeroed the selected native behaviour. Fix: Use the controller pitch history in its tracking array.
- Line 428. Symptom: Engagement and aim jitter used the wrong difficulty. Pattern: Player profile overlay. Cause: Inventory and weapon widths shifted the profile pointer. Fix: Read difficulty from shared controls and engagement from `LevelActor` definition.

## `code/game/src/AI/NAV/PLAYERSTATE/PLAYERSTATE.c`

- Line 42. Symptom: Navigation selected wrong supplies. Pattern: Player private profile. Cause: Equipped action health and ammo moved with the weapon. Fix: Read shared actor and session counters.

## `code/game/src/AI/NAV/PORTAL/PORTAL.c`

- Line 297. Symptom: Portal update read null current node. Pattern: actor controller overlay. Cause: AI owner moved with actor links. Fix: Read actor owner for all navigation state.

## `code/game/src/AI/NAV/PORTAL/PORTAL_ISNODEMOVEMENTBLOCKED.c`

- Line 65. Symptom: Incident links and portal retrieval read the point count. Pattern: `NavigationLinkListView` pad of two words. Cause: Graph header grew with its point pointer. Fix: Share native portal lookup for enumeration and route traversal.
- Line 171. Symptom: Roaming bot faulted at address `0x29`. Pattern: Graph links at byte eight. Cause: The native graph has node count 41 at that offset. Fix: Use CNavData link table and link count with the resource stride.
- Line 268. Symptom: Portal reset lost the search list. Pattern: `NavigationSearchGraphView`. Cause: Previous and parent links widened. Fix: Traverse native graph and search nodes.

## `code/game/src/AI/NAV/PORTAL/PORTAL_UPDATEALTERNATINGACTIONBURSTS.c`

- Line 187. Symptom: Bot bursts could dereference stale targets. Pattern: `TrackerAimActorView` player. Cause: Fixed padding omitted native links before controller. Fix: Follow `LevelActor` controller in burst selection and tracking.

## `code/game/src/AI/NAV/ROAM/ROAM.c`

- Line 124. Symptom: First roaming callback dereferenced null. Pattern: `actorStorage->entity` indirection. Cause: Behavior callback receives the player itself. Fix: Read the initialized owner on the player.

## `code/game/src/AI/NAV/SEARCHNODE/SEARCHNODE.c`

- Line 12. Symptom: Route insertion dereferenced a float as a pointer. Pattern: `ObjNavAddGoalNode` padding. Cause: Graph list and goal offsets changed. Fix: Use native graph and search node types.

## `code/game/src/AI/NAV/TARGET/TARGET.c`

- Line 35. Symptom: Attack could dereference an unrelated player. Pattern: `AiTarget` pad to `0x1D8`. Cause: Native behavior table pointers moved the player link and flags. Fix: Use `LevelActor` controller and shared health team and impulse fields.

## `code/game/src/AI/NAV/TARGETFOLLOW/TARGETFOLLOW.c`

- Line 14. Symptom: Following state could read an invalid brain. Pattern: `NavigationPlayerStateView`. Cause: Follow callback already receives the player. Fix: Use native AI owner and reset its handler index.

## `code/game/src/AI/PLAYER/PLAYERAI_DRAWAMMOCOUNTERS.c`

- Line 31. Symptom: Ammunition widgets read displaced counts. Pattern: `PowerHudPlayer` overlay. Cause: Embedded actors and mover scripts changed field offsets. Fix: Read native ammunition and the first three mover records.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
