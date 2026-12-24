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

Formats a diagnostic line into the shared message buffer.

Behavior:

- Writes the label and number, then the formatted text, into the shared message buffer. A null format leaves the buffer untouched.

Parameters:

- `name`: label printed first, or null for the unnamed label.
- `number`: number printed after the label.
- `format`: printf style format for the rest of the line.

Returns: 1.

### Gfx_GetDiagnosticMessage

```c
char *Gfx_GetDiagnosticMessage(void);
```

Returns the shared diagnostic message buffer.

Behavior:

- Gives callers read access to the line built by the latest diagnostic format call.

Returns: the buffer that holds the last formatted diagnostic line.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [stdarg](../../../Include/stdarg.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
