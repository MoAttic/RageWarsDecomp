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

No docblock yet.

### HashTable_SetResourceByKey

```c
void HashTable_SetResourceByKey(u32 key, struct ResourceLoadRequest *value);
```

No docblock yet.

### HashTable_RemoveResourceByKey

```c
void HashTable_RemoveResourceByKey(s32 resourceKey);
```

No docblock yet.

### HashTable_RoundCapacityToPowerOfTwo

```c
s32 HashTable_RoundCapacityToPowerOfTwo(s32 mask);
```

No docblock yet.

### HashTable_GetMaximumResourceChainLength

```c
void HashTable_GetMaximumResourceChainLength(void);
```

No docblock yet.

---

## Related

- Uses: [heap](heap.md)
- Used By: none
- Related Blobs: none
