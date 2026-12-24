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

Sets two floats to -1.0.

Behavior:

- Writes only the two outputs.

Parameters:

- `first`: receives -1.0.
- `second`: receives -1.0.

### StreamBufferAppend

```c
void StreamBufferAppend(StreamBuffer *streamBuffer, const void *sourceData, s32 byteCount);
```

Pointer hazard: Neither the capacity nor the allocation is checked, and the storage never grows; a first call that sizes the buffer too small makes the next append write past it.

Appends bytes at the write position of a stream buffer, creating its storage on first use.

Behavior:

- A buffer without storage gets exactly byteCount bytes from the resource heap, with write position 0. Copies the bytes and advances the write position.

Parameters:

- `streamBuffer`: buffer to extend.
- `sourceData`: bytes to copy.
- `byteCount`: number of bytes. The total appended MUST NOT exceed the capacity.

### StreamBufferRead

```c
void StreamBufferRead(StreamBuffer *readStream, void *destination, s32 byteCount);
```

Pointer hazard: The read position is not checked against the written length or the capacity.

Copies the next bytes of a stream buffer and advances its read position.

Behavior:

- Reads from data + readPosition.

Parameters:

- `readStream`: buffer to read; it MUST have storage.
- `destination`: receives byteCount bytes.
- `byteCount`: number of bytes to copy.

### StreamBufferAllocate

```c
void StreamBufferAllocate(StreamBuffer *streamBuffer, s32 capacityBytes);
```

Gives a stream buffer storage of a fixed size when it has none.

Behavior:

- Allocates from the resource heap, sets the capacity and clears the write position. A buffer that already has storage is left as it is. The read position is not written.

Parameters:

- `streamBuffer`: buffer to prepare.
- `capacityBytes`: storage size in bytes.

### StreamBufferFree

```c
void StreamBufferFree(StreamBuffer *streamBuffer);
```

Releases a stream buffer's storage and resets it.

Behavior:

- Frees the storage if there is any, then clears the data pointer, both positions and the capacity.

Parameters:

- `streamBuffer`: buffer to release.

### Stream_DrainResourceWork

```c
void Stream_DrainResourceWork(void);
```

Waits for pending resource loads and compacts the resource heap.

Behavior:

- Blocks on g_resourceCacheWorker until its queue is drained, then calls Cache_DrainAndCompactResources.

---

## Related

- Uses: [selectionscreenstate](../../../Include/Common/selectionscreenstate.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
