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

No docblock yet.

### ESmem_AllocateFrameHeapLow

```c
s32 ESmem_AllocateFrameHeapLow(s32 byteCount);
```

No docblock yet.

### ESmem_RestoreFrameHeapMark

```c
void ESmem_RestoreFrameHeapMark(void);
```

No docblock yet.

### ESmem_AllocateFrameHeapHigh

```c
s32 ESmem_AllocateFrameHeapHigh(s32 byteCount);
```

No docblock yet.

### ESmem_InitializeFrameHeaps

```c
void ESmem_InitializeFrameHeaps(s32 heapBytes);
```

No docblock yet.

### ESmem_FreeFrameHeaps

```c
void ESmem_FreeFrameHeaps(void);
```

No docblock yet.

### ESmem_SwapFrameHeap

```c
void ESmem_SwapFrameHeap(void);
```

No docblock yet.

### ESmem_PushFrameHeapMark

```c
void ESmem_PushFrameHeapMark(void);
```

No docblock yet.

### ESmem_ResetFrameHeapUsageRanges

```c
void ESmem_ResetFrameHeapUsageRanges(void);
```

Propagate each array's boundary sample into its two wrap-around slots.

---

## Related

- Uses: [runtime_declarations](../../../Include/Common/runtime_declarations.md)
- Used By: none
- Related Blobs: none
