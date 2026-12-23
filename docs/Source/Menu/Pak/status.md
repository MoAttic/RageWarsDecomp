<!-- cakeunbake:generated, do not edit by hand -->

[Prev](snapshot.md) | [Up](../../../Home.md) | [Next](timer.md)

# status

Source: `Source/Menu/Pak/status.c`

## Data

### struct PakModeByte

```c
struct PakModeByte
```

No docblock yet.

## Functions

### Status_FormatRightAlignedPreviewName

```c
s32 Status_FormatRightAlignedPreviewName(struct Field *item);
```

Writes the previewed note name into a status field, right aligned.

Behavior:

- Shows the default preview name when preview defaults are on, and otherwise the eight character name padded with spaces on the left.

Parameters:

- `item`: status field.

Returns: zero.

### Status_UpdateStatusText

```c
s32 Status_UpdateStatusText(struct Field *item);
```

Refreshes the note type text of the status screen.

Behavior:

- Shows the default type label when preview defaults are on, and otherwise the label of the previewed note type.

Parameters:

- `item`: status field.

Returns: zero.

---

## Related

- Uses: [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [pak_action_prompt](../../../Include/Menu/pak_action_prompt.md), [teammenu](../../../Include/Menu/teammenu.md)
- Used By: none
- Related Blobs: none
