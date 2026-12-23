<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu.md) | [Up](../../../Home.md) | [Next](Controller/math_controller_events.md)

# stream

Source: `Source/Ui/Smos/stream.c`

## Data

None.

## Functions

### Stream_SetFloatPairToNegativeOne

```c
void Stream_SetFloatPairToNegativeOne(float *first, float *second);
```

Stores -1.0 into both outputs.

Behavior:

- Marks both values as unset by writing minus one to each.

Parameters:

- `first`: receives -1.0.
- `second`: receives -1.0.

### StreamBufferAppend

```c
void StreamBufferAppend(StreamBuffer *streamBuffer, const void *sourceData, s32 byteCount);
```

Appends bytes to a stream buffer, allocating it at the first write.

Behavior:

- Adds bytes to the end of a stream buffer, creating its storage on the first write.

Parameters:

- `streamBuffer`: buffer to extend.
- `sourceData`: bytes to copy.
- `byteCount`: number of bytes to copy.

### StreamBufferRead

```c
void StreamBufferRead(StreamBuffer *readStream, void *destination, s32 byteCount);
```

Copies bytes from the stream buffer's read position and advances it.

Behavior:

- Takes the next bytes from a stream buffer in order and moves its read position past them.

Parameters:

- `readStream`: buffer to read.
- `destination`: receives the bytes.
- `byteCount`: number of bytes to copy.

### StreamBufferAllocate

```c
void StreamBufferAllocate(StreamBuffer *streamBuffer, s32 capacityBytes);
```

Allocates the stream buffer's storage when it has none.

Behavior:

- Gives a stream buffer storage of the requested size, unless it already has some.

Parameters:

- `streamBuffer`: buffer to prepare.
- `capacityBytes`: size of the storage in bytes.

### StreamBufferFree

```c
void StreamBufferFree(StreamBuffer *streamBuffer);
```

Frees the stream buffer's storage and clears its positions and capacity.

Behavior:

- Empties a stream buffer and releases its storage.

Parameters:

- `streamBuffer`: buffer to release.

### Stream_DrainResourceWork

```c
void Stream_DrainResourceWork(void);
```

Waits for the pending resource loads and compacts the resource cache.

Behavior:

- Blocks until all pending resource loads finish and the resource cache is tidy.

---

## Related

- Uses: [selectionscreenstate](../../../Include/Common/selectionscreenstate.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
