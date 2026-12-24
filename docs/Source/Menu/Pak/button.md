<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Misc/playerstate.md) | [Up](../../../Home.md) | [Next](note.md)

# button

Source: `Source/Menu/Pak/button.c`

## Data

None.

## Functions

### Pak_AdjustPackedButtonOption

```c
s32 Pak_AdjustPackedButtonOption(void *first, void *second);
```

Input handler that steps the lighting gamma setting up or down from the controller.

Behavior:

- Updates g_gameSettings.lightingGamma (offset 0x10) in steps of 16, clamped to 0 through 128: left lowers it, right or A raises it.

Parameters:

- `first`: Menu entry; not used.
- `second`: Menu whose input is read by Menu_AdjustValue; MUST be valid.

Returns: Always 0.

### Button_StepNumberField_button

```c
static inline char *Button_StepNumberField_button(u8 *text, s32 textLength);
```

Locates the four-character number field at the end of a step label.

Behavior:

- No side effects.

Parameters:

- `text`: Start of the label text.
- `textLength`: Length of the label in characters; SHOULD be at least 4.

Returns: text + textLength - 4.

### Pak_FormatPackedButtonOption

```c
s32 Pak_FormatPackedButtonOption(LayeredText *item);
```

Text callback that shows the lighting gamma setting as a step number, or an off label at step zero.

Behavior:

- Derives the step as lightingGamma / 16 and adds 2 to the resource activity state. Step 0 selects the zero label. Otherwise it selects the step label and formats the number over the last four characters of that shared text.

Parameters:

- `item`: Text entry to point at the label; the step label MUST end in a four-character number field.

Returns: Always 0.

---

## Related

- Uses: [runtime_declarations](../../../Include/Common/runtime_declarations.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md)
- Used By: none
- Related Blobs: none
