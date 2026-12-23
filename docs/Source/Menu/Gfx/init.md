<!-- cakeunbake:generated, do not edit by hand -->

[Prev](image.md) | [Up](../../../Home.md) | [Next](printf.md)

# init

Source: `Source/Menu/Gfx/init.c`

## Data

None.

## Functions

### Gfx_InitializeFrontendServices

```c
void Gfx_InitializeFrontendServices(void);
```

Starts the stream and math services that the frontend draws with.

Behavior:

- Leaves both services ready for use. Pair it with the shutdown call.

### Gfx_ShutdownFrontendServices

```c
void Gfx_ShutdownFrontendServices(void);
```

Stops the math and stream services that the frontend draws with.

Behavior:

- Shuts the math service down first and the streams after it.

---

## Related

- Uses: [texture](../../../Include/Common/texture.md)
- Used By: none
- Related Blobs: none
