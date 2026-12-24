<!-- cakeunbake:generated, do not edit by hand -->

[Prev](decmprsr.md) | [Up](../../../Home.md) | [Next](heap.md)

# hashtable

Source: `Source/Engine/Cache/hashtable.c`

## Data

### struct Shared_HashLink

```c
struct Shared_HashLink
```

No docblock yet.

## Functions

### HashTable_InitializeResourceTable

```c
void HashTable_InitializeResourceTable(s32 capacity);
```

Pointer hazard: The heap allocation is not checked.

Creates the address hash table.

Behavior:

- Rounds the capacity up to a power of two (at least 2), allocates twice that many 16-byte slots from g_runtimeHeap, writes the slot count, bucket count and both index mask globals, and zeroes every slot, numbering each with its index.

Parameters:

- `capacity`: Requested number of home buckets; positive.

### HashTable_SetResourceByKey

```c
void HashTable_SetResourceByKey(u32 key, struct ResourceLoadRequest *value);
```

Pointer hazard: The free slot search loops forever when every odd-indexed slot is occupied.

Stores a resource request under its key.

Behavior:

- The key hashes to an even home bucket, which takes the entry when empty. Otherwise the chain is walked and either a matching key gets the new value, or the next free odd-indexed slot, searched with wrap-around from the chain tail, is filled and appended.

Parameters:

- `key`: Resource key.
- `value`: Resource request stored under the key; MUST NOT be 0, which marks a free slot.

### HashTable_RemoveResourceByKey

```c
void HashTable_RemoveResourceByKey(s32 resourceKey);
```

Pointer hazard: A pointer to the successor slot is stale afterwards, because its contents move.

Removes a resource request from the address hash table.

Behavior:

- Finds the entry for the key along the chain of its home bucket. When a successor exists the successor's contents move into the entry and the successor slot is the one cleared, and the previous entry's link is set to the surviving entry. The cleared slot has its value, key and next link zeroed. A missing key changes nothing.

Parameters:

- `resourceKey`: Key to remove.

### HashTable_RoundCapacityToPowerOfTwo

```c
s32 HashTable_RoundCapacityToPowerOfTwo(s32 mask);
```

Rounds a value up to a power of two.

Behavior:

- Locates the highest set bit and returns that bit's value, or the next bit up unless exactly one bit is set.

Parameters:

- `mask`: Value to round.

Returns: The smallest power of two not below the value, for values 1 to 0x40000000; 2 for 0.

### HashTable_GetMaximumResourceChainLength

```c
void HashTable_GetMaximumResourceChainLength(void);
```

Measures the longest collision chain and clears the table initialized flag.

Behavior:

- Walks the chain of each home bucket and keeps the longest length, counting the home slot itself, but neither returns nor stores it. Then clears g_resourceHashInitialized when it was set. Counts the buckets once before that in an empty loop.

---

## Related

- Uses: [heap](heap.md)
- Used By: none
- Related Blobs: none
