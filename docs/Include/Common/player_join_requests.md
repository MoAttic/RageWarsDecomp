<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_item_inventory.md) | [Up](../../Home.md) | [Next](player_message_menu.md)

# player_join_requests

Source: `Include/Common/player_join_requests.h`

## Data

### struct PlayerJoinRequestEntry

```c
struct PlayerJoinRequestEntry
```

No docblock yet.

Behavior:

- Holds one pending join request with its id, variant words and a short name string.

### struct RequestDrawScreen

```c
struct RequestDrawScreen
```

No docblock yet.

Behavior:

- Holds the join request draw screen with its three root nodes, the selected row, a timer and a row count.

### struct RequestDrawPair

```c
struct RequestDrawPair
```

No docblock yet.

Behavior:

- Pairs two model indices that the join request draw code looks up together.

### struct CourseOptionsScreen

```c
struct CourseOptionsScreen
```

No docblock yet.

Behavior:

- Holds the course options screen with its course tree handle, mode, three option rows, selected row, timer and step.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [Source/Achieve/results](../../Source/Achieve/results.md), [Source/Engine/scene](../../Source/Engine/scene.md), [equip](../../Source/Frontend/equip.md), [Source/Frontend/join](../../Source/Frontend/join.md), [Source/Frontend/match](../../Source/Frontend/match.md), [Source/Frontend/player](../../Source/Frontend/player.md), [random](../../Source/Frontend/random.md), [Source/Frontend/results](../../Source/Frontend/results.md), [course](../../Source/Menu/course.md), [Source/Menu/join](../../Source/Menu/join.md), [Source/Menu/player](../../Source/Menu/player.md), [sound](../../Source/Menu/sound.md), [Source/Ui/Smos/menu](../../Source/Ui/Smos/menu.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
