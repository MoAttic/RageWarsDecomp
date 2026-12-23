<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weapon_unlock_presets.md) | [Up](../../Home.md) | [Next](widget_tree.md)

# widget_texture_retention

Source: `Include/Common/widget_texture_retention.h`

## Data

### struct ManagerFrontendReleaseAllChunkImages

```c
struct ManagerFrontendReleaseAllChunkImages
```

No docblock yet.

Behavior:

- Partial view of the frontend image manager exposing its chunk image count and its mode word at offset 0x34.

### struct WidgetTextureRetentionView

```c
struct WidgetTextureRetentionView
```

No docblock yet.

Behavior:

- Partial view of a widget with next and child links, a type and normal, highlighted and pressed state widgets.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [Source/Frontend/game](../../Source/Frontend/game.md), [node](../../Source/Frontend/node.md), [Source/Frontend/widget](../../Source/Frontend/widget.md), [SM_SMngr](../../Source/Ui/Smos/SM_SMngr.md), [Source/Ui/Smos/menu](../../Source/Ui/Smos/menu.md), [initfrontendmenus](../../Source/Ui/Tsmos/initfrontendmenus.md)
- Related Blobs: none
