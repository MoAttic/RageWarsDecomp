<!-- cakeunbake:generated, do not edit by hand -->

[Prev](g_unlockgatedlistscreen.md) | [Up](../../Home.md) | [Next](rest_source_records.md)

# initialized_runtime_buffers

Source: `Include/Data/initialized_runtime_buffers.h`

## Data

### struct GraphicsTaskYieldBufferImage

```c
struct GraphicsTaskYieldBufferImage
```

These ROM images occupy memory reused for runtime buffers. The word view retains the linker's original address relocations; the other view describes the byte names or 64-bit-aligned OS/RSP storage used after initialization.

Behavior:

- The yield buffer is read as initialized words at startup and as 64 bit RSP storage afterwards.

### struct AudioWorkerStackImage

```c
struct AudioWorkerStackImage
```

ROM image of the audio worker stack.

Behavior:

- The audio worker stack is read as initialized words at startup and as 64 bit stack storage afterwards.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [Source/Data/Frontend/J/constants](../../Source/Data/Frontend/J/constants.md)
- Related Blobs: none
