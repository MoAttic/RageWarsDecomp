<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontend_drawmodelpreview.md) | [Up](../../Home.md) | [Next](join_player_names.md)

# game_options_labels

Source: `Include/Frontend/game_options_labels.h`

## Data

None.

## Functions

### gameOptionsLabel

```c
static inline char *gameOptionsLabel(s32 index);
```

Returns the label text of an options row: the clear, colour and resolution choice labels by index.

Parameters:

- `index`: Options row index, 0 to 5.

Returns: The label text, or null for an index without a label.

---

## Related

- Uses: [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md)
- Used By: [Source/Frontend/game](../../Source/Frontend/game.md), [Source/menu](../../Source/menu.md), [options](../../Source/options.md)
- Related Blobs: none
