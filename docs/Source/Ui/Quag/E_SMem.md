<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../smp.md) | [Up](../../../Home.md) | [Next](N64_Eng.md)

# E_SMem

Source: `Source/Ui/Quag/E_SMem.c`

## Data

None.

## Functions

### ESmem_ResetFrameHeap

```c
void ESmem_ResetFrameHeap(void);
```

Empties the current frame heap buffer.

Behavior:

- Puts the low cursor at the buffer start and the high cursor at its end, records the start as mark 0, zeroes the mark depth and sets the statistics to the buffer size free and nothing used, widening their recorded minimum and maximum.

### ESmem_AllocateFrameHeapLow

```c
s32 ESmem_AllocateFrameHeapLow(s32 byteCount);
```

Pointer hazard: No check against the high cursor; an oversized request overlaps other allocations or leaves the buffer.

Allocates from the low end of the frame heap.

Behavior:

- Rounds the size up to 8 bytes, advances g_frameHeapLowCursor and updates the low usage and free byte statistics, clamped to plus or minus 1e8, with their minimum and maximum.

Parameters:

- `byteCount`: bytes wanted; MUST NOT be negative.

Returns: the block address, valid until a reset, buffer swap or restore of an earlier mark.

### ESmem_RestoreFrameHeapMark

```c
void ESmem_RestoreFrameHeapMark(void);
```

Original bug: The statistics move the wrong way: the released bytes are added to low usage and subtracted from free bytes. The cursor itself is restored correctly.

Pointer hazard: A call at depth 0 leaves the depth at -1, so the next restore reads before the mark array.

Releases the low-end allocations made since the latest mark and pops it.

Behavior:

- Sets the low cursor to the current mark, decrements the mark depth and updates the low usage and free byte statistics. At depth 0 it rewinds to the buffer start.

Invariants:

- Each call SHOULD pair with an earlier ESmem_PushFrameHeapMark.

### ESmem_AllocateFrameHeapHigh

```c
s32 ESmem_AllocateFrameHeapHigh(s32 byteCount);
```

Pointer hazard: No check against the low cursor; an oversized request overlaps other allocations or leaves the buffer.

Allocates from the high end of the frame heap.

Behavior:

- Rounds the size up to 8 bytes, lowers g_frameHeapHighCursor and updates the high usage and free byte statistics, clamped to plus or minus 1e8, with their minimum and maximum.

Parameters:

- `byteCount`: bytes wanted; MUST NOT be negative.

Returns: the block address, valid until a reset or buffer swap.

### ESmem_InitializeFrameHeaps

```c
void ESmem_InitializeFrameHeaps(s32 heapBytes);
```

Allocates the two frame heap buffers and readies the first.

Behavior:

- Rounds the size up to 8 bytes, allocates two buffers of that size, selects buffer 0, resets it and sets g_frameHeapsAllocated.

Parameters:

- `heapBytes`: size of each buffer in bytes.

Note: A second call without ESmem_FreeFrameHeaps leaks the earlier buffers.

### ESmem_FreeFrameHeaps

```c
void ESmem_FreeFrameHeaps(void);
```

Pointer hazard: The allocation cursors keep pointing into the freed memory.

Frees both frame heap buffers.

Behavior:

- When allocated, frees the buffers, zeroes their pointers and clears g_frameHeapsAllocated; otherwise does nothing.

### ESmem_SwapFrameHeap

```c
void ESmem_SwapFrameHeap(void);
```

Switches to the other frame heap buffer and empties it.

Behavior:

- Toggles g_frameHeapBufferIndex and calls ESmem_ResetFrameHeap. Blocks in the previous buffer stay intact until the next swap.

### ESmem_PushFrameHeapMark

```c
void ESmem_PushFrameHeapMark(void);
```

Pointer hazard: The array holds 16 entries including mark 0 and the depth is not checked; more than 15 nested marks overrun it.

Records the low cursor so later low-end allocations can be released together.

Behavior:

- Increments the mark depth and stores the cursor in g_frameHeapLowMarks.

### ESmem_ResetFrameHeapUsageRanges

```c
void ESmem_ResetFrameHeapUsageRanges(void);
```

Restarts the minimum and maximum tracking of the frame heap statistics.

Behavior:

- For the free byte, low usage and high usage statistics, copies the current value into both the minimum and maximum slots.

---

## Related

- Uses: [record](../../../Include/Common/record.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md)
- Used By: none
- Related Blobs: none
