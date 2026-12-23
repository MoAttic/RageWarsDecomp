<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak.md) | [Up](../../Home.md) | [Next](player.md)

# paktext

Source: `Source/Menu/paktext.c`

## Data

### struct PakModeByte

```c
struct PakModeByte
```

No docblock yet.

## Functions

### Menu_FormatRightAlignedName

```c
s32 Menu_FormatRightAlignedName(RightAlignedNameLabelView *labelWidget);
```

Writes the previewed note name into a label, right aligned.

Behavior:

- Pads the eight character name with spaces on the left so that it ends at the right edge of the label.

Parameters:

- `labelWidget`: label to fill.

Returns: zero.

### Menu_FormatNoteTypeLabel

```c
s32 Menu_FormatNoteTypeLabel(NoteTypeLabelView *labelWidget);
```

Writes the note type of the preview into a label.

Behavior:

- Shows the default type label when preview defaults are on and otherwise the label of the previewed note type.

Parameters:

- `labelWidget`: label to fill.

Returns: zero.

### Menu_FormatLocalizedPakStatus

```c
s32 Menu_FormatLocalizedPakStatus(struct Field *entry);
```

Writes the pak status of the preview into a field in the selected language.

Behavior:

- Shows the default heading when preview defaults are on and otherwise the status text of the previewed note.

Parameters:

- `entry`: text field to fill.

Returns: zero.

### Menu_SelectEuropeanPakActionLabel

```c
s32 Menu_SelectEuropeanPakActionLabel(struct PakActionLabelView *field);
```

Chooses the pak action label for the current load stage in the selected language.

Behavior:

- Sets the field to the label of the load stage, and to a fallback label for a stage outside the known ones.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Menu_FormatLocalizedPakSizeRange

```c
s32 Menu_FormatLocalizedPakSizeRange(PakRangeTextEu *entry);
```

Writes the size range of the loaded profile into a field in the selected language.

Behavior:

- Picks the range text from the rank score bands starting at 50, 150, 300, and so on.

Parameters:

- `entry`: text field to fill.

Returns: zero.

---

## Related

- Uses: [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [menu_event_handlers](../../Include/Menu/menu_event_handlers.md), [paktext_layouts](../../Include/Menu/paktext_layouts.md)
- Used By: none
- Related Blobs: none
