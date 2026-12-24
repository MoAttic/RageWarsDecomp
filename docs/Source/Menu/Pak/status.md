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

Text callback that shows the previewed profile name right aligned in an eight-character field.

Behavior:

- Points item->text at the default name when g_pakUseDefaultPreviewLabels is set. Otherwise it points it at the preview text, blanks the last 8 characters of the line and writes g_controllerPakPreviewName there without its trailing spaces.

Parameters:

- `item`: Status field; its line MUST hold at least 8 characters.

Returns: Always 0.

Note: An all blank name makes the trimming loop read one byte before the name.

### Status_UpdateStatusText

```c
s32 Status_UpdateStatusText(struct Field *item);
```

Text callback that shows the label of the previewed character type on the status screen.

Behavior:

- Uses the default label when g_pakUseDefaultPreviewLabels is set. Otherwise it selects the template and overwrites its last 11 characters according to g_pakPreviewNoteType: 2 Campaigner, 3 Fireborn, 5 Adon, 14 Telset, and the default text for any other value.

Parameters:

- `item`: Status field; the template line MUST hold at least 11 characters.

Returns: Always 0.

---

## Related

- Uses: [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [pak_records](../../../Include/Menu/pak_records.md), [teammenu](../../../Include/Menu/teammenu.md)
- Used By: none
- Related Blobs: none
