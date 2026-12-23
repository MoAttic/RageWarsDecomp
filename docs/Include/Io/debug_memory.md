<!-- cakeunbake:generated, do not edit by hand -->

[Prev](controller_request.md) | [Up](../../Home.md) | [Next](../Math/doublebits.md)

# debug_memory

Source: `Include/Io/debug_memory.h`

## Data

### struct MemoryRange

```c
struct MemoryRange
```

Inclusive address ranges and transfer permissions, populated by the debug memory-map enumerator.

Behavior:

- The debugger reads and writes memory only inside the ranges and with the permissions of these records.

### struct MemoryBoundary

```c
struct MemoryBoundary
```

Last address and permission flags of each debug memory region; Libsn_InitializeHostMemoryAccess sets the RAM size limits of entries 1 and 3.

Behavior:

- The debugger starts from these default ranges and the RAM size limits are filled in at startup.

### struct TlbEntry

```c
struct TlbEntry
```

One TLB entry as Libgultra_TrwReadTlbEntry stores it (CP0 PageMask, EntryHi, EntryLo0, EntryLo1).

Behavior:

- One TLB entry is stored as its page mask, entry high and the two entry low words.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [vhandler](../../Source/Engine/Virtual/vhandler.md)
- Related Blobs: none
