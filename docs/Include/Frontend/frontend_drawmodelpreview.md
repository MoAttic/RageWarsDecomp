<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontend_dispatchplayercountevent.md) | [Up](../../Home.md) | [Next](game_options_labels.md)

# frontend_drawmodelpreview

Source: `Include/Frontend/frontend_drawmodelpreview.h`

## Data

### struct PreviewActorDefinition

```c
struct PreviewActorDefinition
```

The 0x188 byte actor definition a model preview copies in to describe the actor it shows.

Behavior:

- Gives the preview its actor kind, flags, bounds and scale, which the preview's embedded actor is built from.

### struct ModelPreviewActor

```c
struct ModelPreviewActor
```

The 0x2E8 byte level actor a model preview embeds, laid out as LevelActor so the object functions can drive it.

Behavior:

- Stands in for a level actor on the menu screens so a character model can animate and draw there without a level.

### struct ModelPreview

```c
struct ModelPreview
```

A model preview with its actor kind, actor definition copy, embedded actor, position, facing, angle and pitch.

Behavior:

- Shows a spinning character or object model on a menu screen, which callers create, select a model for, move and draw.

## Functions

None.

---

## Related

- Uses: [label](../Common/label.md), [route_cursor](../Common/route_cursor.md)
- Used By: [equip](../../Source/Frontend/equip.md), [Source/Frontend/player](../../Source/Frontend/player.md), [preview](../../Source/Frontend/preview.md), [Source/Frontend/results](../../Source/Frontend/results.md), [Source/Menu/character](../../Source/Menu/character.md), [character_unlocks](../../Source/Menu/character_unlocks.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
