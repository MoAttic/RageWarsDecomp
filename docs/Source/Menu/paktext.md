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
s32 Menu_FormatRightAlignedName(struct MenuBuildEntry *labelWidget);
```

Points a label at the previewed note name, writing it right aligned into the preview name buffer.

Behavior:

- With g_pakUseDefaultPreviewLabels set it points the label at g_pakDefaultPreviewNameLabel. Otherwise it points it at g_pakPreviewNameLabelBuffer, trims trailing spaces from the 8 byte g_pakDisplayNameBytes, blanks 8 characters at offset 0xC of the buffered string and copies the name so it ends at the last of them.

Parameters:

- `labelWidget`: Label whose table field receives the string pointer; MUST NOT be null.

Returns: 0.

Note: For an all-space name the trimming loop reads one byte before the name buffer.

### Menu_FormatNoteTypeLabel

```c
s32 Menu_FormatNoteTypeLabel(struct MenuBuildEntry *labelWidget);
```

Points a label at the note type text of the previewed Controller Pak note.

Behavior:

- With g_pakUseDefaultPreviewLabels set it points the label at g_pakDefaultPreviewTypeLabel. Otherwise it points it at g_pakPreviewTypeLabelBuffer and overwrites 14 characters from offset 6 of the string with the label for g_pakPreviewNoteType: 5 Adon, 3 Fireborn, 2 Campaigner, 14 Telset, anything else the default.

Parameters:

- `labelWidget`: Label whose table field receives the string pointer; MUST NOT be null.

Returns: 0.

### Menu_FormatLocalizedPakStatus

```c
s32 Menu_FormatLocalizedPakStatus(struct Field *entry);
```

Pointer hazard: The line MUST hold at least 11 characters, or the copy starts before it.

Writes the previewed note type status into the status line of the current language.

Behavior:

- With g_pakUseDefaultPreviewLabels set it points the field at g_localizedPakStatusHeading. Otherwise it points it at g_localizedPakStatusLines and overwrites the last 11 characters of the current language line with the text for g_pakPreviewNoteType (5, 3, 2, 14, or the default).

Parameters:

- `entry`: Text field whose string table is set; MUST NOT be null.

Returns: 0.

### Menu_SelectEuropeanPakActionLabel

```c
s32 Menu_SelectEuropeanPakActionLabel(struct MenuBuildEntry *field);
```

Sets a field's pak action label from the frontend resource load stage.

Behavior:

- For g_frontendResourceLoadStage 1 or 2 it stores s_nodeAlternateFieldText, for every other value s_nodeDefaultFieldText.

Parameters:

- `field`: Entry whose text field is set; MUST NOT be null.

Returns: 0.

### Menu_FormatLocalizedPakSizeRange

```c
s32 Menu_FormatLocalizedPakSizeRange(struct MenuBuildEntry *entry);
```

Pointer hazard: The line MUST hold at least 11 characters, or the copy starts before it.

Writes the text for the band of the loaded profile's rank score into a line of the current language.

Behavior:

- Picks one of 12 texts for g_pakProfileRankScore, with bands ending below 50, 150, 300, 500, 800, 1300, 2000, 3000, 4500, 6500, 9999 and from 9999, and overwrites the last 11 characters of the current language line. A score of 0x80000000 or more copies nothing.

Parameters:

- `entry`: Text entry whose table field holds the per-language lines; MUST NOT be null.

Returns: 0.

---

## Related

- Uses: [built_menu](../../Include/Menu/built_menu.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
