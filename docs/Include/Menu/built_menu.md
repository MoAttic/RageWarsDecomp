<!-- cakeunbake:generated, do not edit by hand -->

[Prev](bound.md) | [Up](../../Home.md) | [Next](handle_unlocked_level_selection_body.md)

# built_menu

Source: `Include/Menu/built_menu.h`

## Data

### struct MenuModelDefinition

```c
struct MenuModelDefinition
```

The 3D model a menu entry draws.

Behavior:

- A menu model MUST be drawn from its kind, model, variant, offset, scale, size and rotation speed.

### struct MenuBuildItem

```c
struct MenuBuildItem
```

One row of a menu definition's item table (0x24 bytes).

Behavior:

- Describes one item to build, its type, position, colour, resource and its update and activate callbacks.

### struct MenuBuildDefinition

```c
struct MenuBuildDefinition
```

The definition a menu is built from: its item table and count, an optional setup callback and its screen position.

Behavior:

- Tells the menu builder which items to create, where the menu sits and which callbacks run at setup, draw and hold.

### struct MenuBuildEntry

```c
struct MenuBuildEntry
```

A live menu entry built from one item (0x28 bytes); `extra` points at its private block.

Behavior:

- Holds the current state of one menu entry, which the menu updates on input and draws each frame.

### struct MenuBlockHead

```c
struct MenuBlockHead
```

The first 0x14 bytes shared by a live menu block and the parameter views of it.

Behavior:

- Callbacks that receive a menu block MUST reach its cursor, placement and entries through these fields.

### struct MenuBuildState

```c
struct MenuBuildState
```

The menu block: this header, then `count` entries, then the private blocks of the entries that need one.

Behavior:

- Holds the whole state of a live menu, its entries, selection, fade, input and draw vertices, which the menu code steps each frame.

## Functions

None.

---

## Related

- Uses: [vector](../Common/vector.md), [types](../types.md)
- Used By: [pak_enter_player_options](../Common/pak_enter_player_options.md), [pak_profile_load](../Common/pak_profile_load.md), [pak_save_text](../Common/pak_save_text.md), [player_item_inventory](../Common/player_item_inventory.md), [runtime_declarations](../Common/runtime_declarations.md), [shared_menuselection](../Common/shared_menuselection.md), [textlayermetrics](../Common/textlayermetrics.md), [cmenuprofile_opentimedplayerdialog](Misc/cmenuprofile_opentimedplayerdialog.md), [bound](bound.md), [levelselect_types](levelselect_types.md), [option_and_text_layer_views](option_and_text_layer_views.md), [pak_load](pak_load.md), [pak_profile_prompt_views](pak_profile_prompt_views.md), [player_settings_text](player_settings_text.md), [playersettings](playersettings.md), [initial_layouts](../Multi/initial_layouts.md), [volume](../../Source/Engine/volume.md), [Source/Menu/Items/character](../../Source/Menu/Items/character.md), [Source/Menu/Items/game](../../Source/Menu/Items/game.md), [language](../../Source/Menu/Items/language.md), [snapshot](../../Source/Menu/Pak/snapshot.md), [timer](../../Source/Menu/Pak/timer.md), [Source/Menu/option](../../Source/Menu/option.md), [paktext](../../Source/Menu/paktext.md), [initial](../../Source/Multi/initial.md), [confirming](../../Source/Ovlgame/confirming.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
