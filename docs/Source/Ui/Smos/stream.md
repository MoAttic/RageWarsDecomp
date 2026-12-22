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

Copy the same global float to two destinations.

### StreamBufferAppend

```c
void StreamBufferAppend(StreamBuffer *streamBuffer, const void *sourceData, s32 byteCount);
```

No docblock yet.

### StreamBufferRead

```c
void StreamBufferRead(StreamBuffer *readStream, void *destination, s32 byteCount);
```

No docblock yet.

### StreamBufferAllocate

```c
void StreamBufferAllocate(StreamBuffer *streamBuffer, s32 capacityBytes);
```

No docblock yet.

### StreamBufferFree

```c
void StreamBufferFree(StreamBuffer *streamBuffer);
```

No docblock yet.

### Stream_DrainResourceWork

```c
void Stream_DrainResourceWork(void);
```

No docblock yet.

---

## Related

- Uses: [selectionscreenstate](../../../Include/Common/selectionscreenstate.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
