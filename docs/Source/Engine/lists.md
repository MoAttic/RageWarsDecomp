<!-- cakeunbake:generated, do not edit by hand -->

[Prev](link.md) | [Up](../../Home.md) | [Next](map.md)

# lists

Source: `Source/Engine/lists.c`

## Data

None.

## Functions

### Lists_ClearHeader

```c
void Lists_ClearHeader(ListHeader *list);
```

Empties a list header.

Behavior:

- Clears the head link, the tail link and the count.

Parameters:

- `list`: List header to clear.

### Lists_PrependNode

```c
void Lists_PrependNode(void *listHeader, void *node);
```

Pushes a node onto the front of a doubly linked list.

Behavior:

- An empty list takes the node as head and tail with both links cleared. Otherwise the node's prev link points at the old head, its next link is cleared, the old head's next link points at the node, and the node becomes the head. The count rises by one.

Parameters:

- `listHeader`: List header.
- `node`: Node to push.

### Lists_Append

```c
s32 Lists_Append(ListLinkHeader *listHeader, ListLink *newNode);
```

Pushes a node onto the tail of a doubly linked list.

Behavior:

- An empty list takes the node as head and tail with both links cleared. Otherwise the node's next link points at the old tail, its prev link is cleared, the old tail's prev link points at the node, and the node becomes the tail. The count rises by one.

Parameters:

- `listHeader`: List header.
- `newNode`: Node to append.

Returns: The new count.

### Lists_Remove

```c
int Lists_Remove(ListLinkHeader *listHeader, ListLink *listLink);
```

Unlinks a node from a doubly linked list.

Behavior:

- Joins the node's prev and next neighbours to each other. The header head moves to the node's prev link when the node was the head, and the tail moves to its next link when it was the tail. The count drops by one.

Parameters:

- `listHeader`: List header.
- `listLink`: Node to unlink.

Returns: The new count.

### clear_list

```c
static inline void clear_list(ListHeader *list);
```

Resets a pool list header to an empty list.

Parameters:

- `list`: List to reset.

### append

```c
static inline s32 append(ListHeader *list, ListLink *node);
```

Links a free node in at the tail of a pool list.

Parameters:

- `list`: List to extend.
- `node`: Node to link.

Returns: The new length of the list.

### Lists_InitFromPool

```c
void Lists_InitFromPool(ListHeader *lists, void *pool, s32 stride, s32 count);
```

Builds a free list from a pool of fixed-size nodes.

Behavior:

- Empties both list headers, then appends every node of the pool, stride bytes apart, to the first one.

Parameters:

- `lists`: Pair of list headers, the free list followed by the active list.
- `pool`: First node of the pool.
- `stride`: Size of one node in bytes.
- `count`: Number of nodes.

### Lists_MoveHeadToInactiveList

```c
ListLink *Lists_MoveHeadToInactiveList(Lists18 *lists);
```

Moves the head of the active list to the inactive list.

Behavior:

- Unlinks the active head and appends it to the inactive list. An empty active list changes nothing.

Parameters:

- `lists`: Active and inactive list pair.

Returns: The node moved, or 0 when the active list is empty.

### Lists_MoveNodeToActiveList

```c
void Lists_MoveNodeToActiveList(Lists18 *lists, ListLink *node);
```

Moves a node from the inactive list to the active list.

Behavior:

- Unlinks the node from the inactive list and appends it to the active list.

Parameters:

- `lists`: Active and inactive list pair.
- `node`: Node on the inactive list.

### Lists_ChooseWeightedEntry

```c
s16 Lists_ChooseWeightedEntry(s16 *weightedEntries);
```

Picks one entry of a weighted table at random.

Behavior:

- Reads (value, weight) pairs up to a value of -1, draws a random number modulo the total weight, and returns the value of the first entry whose running weight reaches the draw.

Parameters:

- `weightedEntries`: Pairs of s16 value and weight, ended by a value of -1.

Returns: The chosen value.

### Lists_ClearWeightedTable

```c
void Lists_ClearWeightedTable(WeightedTable *object);
```

Empties a weighted table.

Behavior:

- Sets the entry count to 0.

Parameters:

- `object`: Weighted table to clear.

### Lists_AppendWeightedEntry

```c
s32 Lists_AppendWeightedEntry(WeightedTable *table, s16 value, s16 weight);
```

Adds a value and weight to a weighted table.

Behavior:

- Fails when the table already holds 24 entries. Otherwise it stores the pair after the last entry and raises the count.

Parameters:

- `table`: Weighted table.
- `value`: Value to store.
- `weight`: Weight of the value.

Returns: 1 when the entry was added, 0 when the table is full.

### Lists_ChooseWeightedTableEntry

```c
s16 Lists_ChooseWeightedTableEntry(WeightedTable *weightedTable);
```

Picks one entry of a weighted table structure at random.

Behavior:

- Returns -1 for an empty table. Otherwise it ends the entries with a -1 value and picks as Lists_ChooseWeightedEntry does.

Parameters:

- `weightedTable`: Weighted table.

Returns: The chosen value, or -1 for an empty table.

---

## Related

- Uses: [self](../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
