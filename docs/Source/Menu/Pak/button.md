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

Steps the packed button option value.

Behavior:

- Moves the value in steps of 16 between 0 and 128 without wrapping.

Parameters:

- `first`: menu entry, not used.
- `second`: row that carries the step request.

Returns: zero.

### Button_StepNumberField_button

```c
static inline char *Button_StepNumberField_button(u8 *text, s32 textLength);
```

No docblock yet.

### Pak_FormatPackedButtonOption

```c
s32 Pak_FormatPackedButtonOption(LayeredText *item);
```

Shows the packed button option value as text.

Behavior:

- Shows the zero label for step 0 and otherwise the step label with the number written into its last four characters.

Parameters:

- `item`: text row to fill.

Returns: zero.

---

## Related

- Uses: [runtime_declarations](../../../Include/Common/runtime_declarations.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [defs](../../Engine/defs.md)
- Used By: none
- Related Blobs: none
