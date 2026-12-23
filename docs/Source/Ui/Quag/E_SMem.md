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

Points the frame heap at the current buffer, with the low cursor at its start and the high cursor at its end, and resets the mark depth and usage statistics.

Behavior:

- Leaves the frame heap empty, so every later allocation starts at the ends of the current buffer.

### ESmem_AllocateFrameHeapLow

```c
s32 ESmem_AllocateFrameHeapLow(s32 byteCount);
```

Takes a block from the low end of the frame heap, rounded up to 8 bytes, and updates the clamped usage and free byte statistics.

Behavior:

- Hands out the next block from the low end of the frame heap, which stays valid until the heap is reset or restored to an earlier mark.

Parameters:

- `byteCount`: number of bytes wanted.

Returns: the address of the block.

### ESmem_RestoreFrameHeapMark

```c
void ESmem_RestoreFrameHeapMark(void);
```

Pops the last low end mark, moving the low cursor back to it and returning the released bytes to the usage and free byte statistics.

Behavior:

- Releases every low end block taken since the latest mark, then drops that mark.

### ESmem_AllocateFrameHeapHigh

```c
s32 ESmem_AllocateFrameHeapHigh(s32 byteCount);
```

Takes a block from the high end of the frame heap, rounded up to 8 bytes, and updates the clamped usage and free byte statistics.

Behavior:

- Hands out the next block from the high end of the frame heap, which stays valid until the heap is reset.

Parameters:

- `byteCount`: number of bytes wanted.

Returns: the address of the block.

### ESmem_InitializeFrameHeaps

```c
void ESmem_InitializeFrameHeaps(s32 heapBytes);
```

Allocates the two frame heap buffers of the given size rounded up to 8 bytes and resets the heap on the first one.

Behavior:

- Creates the pair of frame heap buffers at the requested size and leaves the first one ready for allocation.

Parameters:

- `heapBytes`: size of each buffer in bytes.

### ESmem_FreeFrameHeaps

```c
void ESmem_FreeFrameHeaps(void);
```

Frees the two frame heap buffers when they are allocated.

Behavior:

- Gives both frame heap buffers back to the allocator. Calling it with no buffers allocated does nothing.

### ESmem_SwapFrameHeap

```c
void ESmem_SwapFrameHeap(void);
```

Switches to the other frame heap buffer and resets it.

Behavior:

- Alternates between the two frame heap buffers and clears the one now in use, so each frame allocates from fresh space.

### ESmem_PushFrameHeapMark

```c
void ESmem_PushFrameHeapMark(void);
```

Pushes the current low cursor as a new mark.

Behavior:

- Records the present low end position so a later restore can release everything allocated after it.

### ESmem_ResetFrameHeapUsageRanges

```c
void ESmem_ResetFrameHeapUsageRanges(void);
```

Propagates each statistics array's boundary sample into its two wrap-around slots.

Behavior:

- Makes the free byte, low usage and high usage statistics read the same value across their wrap-around slots.

---

## Related

- Uses: [runtime_declarations](../../../Include/Common/runtime_declarations.md)
- Used By: none
- Related Blobs: none
