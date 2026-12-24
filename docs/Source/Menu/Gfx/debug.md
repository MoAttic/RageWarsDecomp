<!-- cakeunbake:generated, do not edit by hand -->

[Prev](combine.md) | [Up](../../../Home.md) | [Next](image.md)

# debug

Source: `Source/Menu/Gfx/debug.c`

## Data

None.

## Functions

### Gfx_FormatDiagnosticMessage

```c
s32 Gfx_FormatDiagnosticMessage(char *name, s32 number, char *format, ...);
```

Pointer hazard: Output length is not bounded; the whole line MUST fit the buffer.

Formats a labelled, numbered diagnostic line into the shared message buffer.

Behavior:

- When format is not null, writes the label and number into g_uiFormattedMessage and appends the formatted arguments with Gfx_FormatArgumentList.

Parameters:

- `name`: Label text, or null for the unnamed label.
- `number`: Number shown after the label.
- `format`: printf style format for the rest of the line; when null nothing is written.

Returns: Always 1.

### Gfx_GetDiagnosticMessage

```c
char *Gfx_GetDiagnosticMessage(void);
```

Returns the shared diagnostic message buffer.

Behavior:

- Reads and writes no state.

Returns: g_uiFormattedMessage.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [stdarg](../../../Include/stdarg.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
