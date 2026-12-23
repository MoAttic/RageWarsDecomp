<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontend.md) | [Up](../../Home.md) | [Next](frontend_dispatchplayercountevent.md)

# frontend_address_symbols

Source: `Include/Frontend/frontend_address_symbols.h`

## Data

### struct RewardBudgetRow

```c
struct RewardBudgetRow
```

Score thresholds for one rank, indexed by the number of active entries minus one.

Behavior:

- Gives the results screen the five score thresholds of a rank, so it can tell which reward a player's score reaches.

### struct EncodedCheatText

```c
struct EncodedCheatText
```

An encoded cheat text block of three header words and 168 bytes of encoded text.

Behavior:

- Holds the encoded cheat code text that the options screen decodes and shows, one block per region build.

### struct TextEntry

```c
struct TextEntry
```

A text table entry pairing an id with its string list.

Behavior:

- Maps a text id to the strings shown for it, which menu screens look up by id.

## Functions

None.

---

## Related

- Uses: [archive_chunk_images](../Common/archive_chunk_images.md), [characterselectionroot](../Common/characterselectionroot.md), [format](../Common/format.md), [frontend_video_mode](../Common/frontend_video_mode.md), [legacy_collision_actor](../Common/legacy_collision_actor.md), [match_settings](../Common/match_settings.md), [menu_model_preview](../Common/menu_model_preview.md), [menu_options_and_results](../Common/menu_options_and_results.md), [menu_screen_setup](../Common/menu_screen_setup.md), [osviscale](../Common/osviscale.md), [resident_event_handler](../Common/resident_event_handler.md), [runtime_declarations](../Common/runtime_declarations.md), [vector](../Common/vector.md), [widget_tree](../Common/widget_tree.md), [character_preview](../Data/CharacterPreview/character_preview.md), [Include/Frontend/frontend](frontend.md), [join_player_names](join_player_names.md), [player_menu_records](player_menu_records.md), [screen](screen.md), [frontend_symbols](../frontend_symbols.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [lighting](../../Source/Engine/lighting.md)
- Used By: [runtime_declarations](../Common/runtime_declarations.md), [frontend_dispatchplayercountevent](frontend_dispatchplayercountevent.md), [Source/Engine/scene](../../Source/Engine/scene.md), [Source/Engine/session](../../Source/Engine/session.md), [node_resource_and_collision_link_data](../../Source/Frontend/Node/node_resource_and_collision_link_data.md), [stats](../../Source/Frontend/stats.md)
- Related Blobs: none
