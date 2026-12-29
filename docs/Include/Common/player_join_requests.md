<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_action_and_pose_views.md) | [Up](../../Home.md) | [Next](player_pool_and_inode_cache_views.md)

# player_join_requests

Source: `Include/Common/player_join_requests.h`

## Data

### struct PlayerJoinRequestEntry

```c
struct PlayerJoinRequestEntry
```

One pending request for a computer player, with the choices the request menu edits.

Behavior:

- Holds what is copied into a player slot when the match is seated. A negative id marks an empty request.

### struct RequestDrawPair

```c
struct RequestDrawPair
```

A pair of image values that the join request rows show for one rank.

Behavior:

- Gives the two images of a request row, looked up by the request's rank.

### struct CourseOptionsScreen

```c
struct CourseOptionsScreen
```

The course options screen, which also lists the join requests on its three rows.

Behavior:

- Holds the screen's course tree, row widgets and the selected row that the join request menus edit.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [Source/Achieve/results](../../Source/Achieve/results.md), [Source/Engine/scene](../../Source/Engine/scene.md), [equip](../../Source/Frontend/equip.md), [Source/Frontend/join](../../Source/Frontend/join.md), [Source/Frontend/match](../../Source/Frontend/match.md), [Source/Frontend/player](../../Source/Frontend/player.md), [random](../../Source/Frontend/random.md), [Source/Frontend/results](../../Source/Frontend/results.md), [course](../../Source/Menu/course.md), [Source/Menu/join](../../Source/Menu/join.md), [Source/Menu/player](../../Source/Menu/player.md), [sound](../../Source/Menu/sound.md), [Source/Ui/Smos/menu](../../Source/Ui/Smos/menu.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
