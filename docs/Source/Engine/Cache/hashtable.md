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

Creates the address hash table.

Behavior:

- Rounds the requested capacity up to a power of two, allocates twice that many 16-byte slots from the runtime heap, keeps the half size, slot count and both index masks in globals, and clears every slot, numbering each with its index.

Parameters:

- `capacity`: Requested number of home buckets.

### HashTable_SetResourceByKey

```c
void HashTable_SetResourceByKey(u32 key, struct ResourceLoadRequest *value);
```

Stores a resource request under its key.

Behavior:

- The key hashes to a home bucket. An empty home bucket takes the entry. Otherwise the chain from that bucket is walked and either replaces the value of a matching key or appends a node taken from the next free odd-indexed bucket.

Parameters:

- `key`: Resource key.
- `value`: Resource request stored under the key.

### HashTable_RemoveResourceByKey

```c
void HashTable_RemoveResourceByKey(s32 resourceKey);
```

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

Returns: The power of two.

### HashTable_GetMaximumResourceChainLength

```c
void HashTable_GetMaximumResourceChainLength(void);
```

Measures the longest collision chain of the resource hash table.

Behavior:

- Walks the chain of each home bucket and keeps the longest length, which the function does not return. It then clears the table initialized flag when it was set.

---

## Related

- Uses: [heap](heap.md)
- Used By: none
- Related Blobs: none
