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

Resets a list header to the empty list.

Behavior:

- Writes 0 to head, tail and count. The nodes that were linked are not touched.

Parameters:

- `list`: List header to reset.

### Lists_PrependNode

```c
void Lists_PrependNode(void *listHeader, void *node);
```

Links a node at the head end of a doubly linked list.

Behavior:

- An empty list takes the node as both head and tail with both links cleared. Otherwise the node's prev link points at the old head, its next link is cleared, the old head's next link points at the node and the node becomes the head. The count rises by one.

Parameters:

- `listHeader`: ListHeader to extend.
- `node`: Node with ListLink links. MUST NOT already be linked into a list.

### Lists_Append

```c
s32 Lists_Append(ListLinkHeader *listHeader, ListLink *newNode);
```

Links a node at the tail end of a doubly linked list.

Behavior:

- An empty list takes the node as both head and tail with both links cleared. Otherwise the node's next link points at the old tail, its prev link is cleared, the old tail's prev link points at the node and the node becomes the tail. The count rises by one.

Parameters:

- `listHeader`: List header to extend.
- `newNode`: Node to link. MUST NOT already be linked into a list.

Returns: The new node count.

### Lists_Remove

```c
int Lists_Remove(ListLinkHeader *listHeader, ListLink *listLink);
```

Pointer hazard: Membership is not checked; unlinking a node that is not on the list corrupts the count and neighbour links.

Unlinks a node from a doubly linked list.

Behavior:

- Joins the node's prev and next neighbours, moves the head to the node's prev link when the node was the head and the tail to its next link when it was the tail, and lowers the count by one. The node's own links are left unchanged.

Parameters:

- `listHeader`: List that holds the node.
- `listLink`: Node to unlink. MUST be a member of listHeader.

Returns: The new node count.

### clear_list

```c
static inline void clear_list(ListHeader *list);
```

Resets a pool list header to the empty list.

Behavior:

- Writes 0 to head, tail and count.

Parameters:

- `list`: List header to reset.

### append

```c
static inline s32 append(ListHeader *list, ListLink *node);
```

Links a pool node at the tail end of a list.

Behavior:

- An empty list takes the node as head and tail with both links cleared. Otherwise the node is linked behind the old tail and becomes the tail. The count rises by one.

Parameters:

- `list`: List to extend.
- `node`: Node to link. MUST NOT already be linked into a list.

Returns: The new node count.

### Lists_InitFromPool

```c
void Lists_InitFromPool(ListHeader *lists, void *pool, s32 stride, s32 count);
```

Pointer hazard: A negative count never reaches the -1 loop bound in practice and writes far past the pool.

Turns a block of fixed-size nodes into the free list of a pair of lists.

Behavior:

- Empties both list headers, then appends count nodes of the pool, stride bytes apart, to the first header. The links at the start of every pool node are overwritten.

Parameters:

- `lists`: Array of two list headers. The first receives the nodes, the second is left empty.
- `pool`: First node of the pool. MUST hold at least count * stride bytes.
- `stride`: Size of one node in bytes; MUST be large enough to hold a ListLink.
- `count`: Number of nodes; MUST NOT be negative.

### Lists_MoveHeadToInactiveList

```c
ListLink *Lists_MoveHeadToInactiveList(Lists18 *lists);
```

Transfers the head node of the first list of a pair to the second list.

Behavior:

- Unlinks the head of lists->active and appends it at the tail of lists->inactive, updating both counts. Changes nothing when the active list is empty. Callers pass pools built by Lists_InitFromPool, where the first list holds the free nodes, so there this takes a node out of the free list.

Parameters:

- `lists`: Pair of lists.

Returns: The node moved, or 0 when the first list is empty.

### Lists_MoveNodeToActiveList

```c
void Lists_MoveNodeToActiveList(Lists18 *lists, ListLink *node);
```

Transfers a node from the second list of a pair back to the first list.

Behavior:

- Unlinks the node from lists->inactive and appends it at the tail of lists->active, updating both counts.

Parameters:

- `lists`: Pair of lists.
- `node`: Node to move. MUST be on lists->inactive; this is not checked.

### Lists_ChooseWeightedEntry

```c
s16 Lists_ChooseWeightedEntry(s16 *weightedEntries);
```

Original bug: The test is running total >= draw with a draw of 0 to total - 1, so the first entry wins one draw more than its weight and the last one draw fewer. A first entry of weight 0 can still be chosen.

Pointer hazard: An empty table or a zero weight sum divides by zero.

Draws one value of a weighted table at random.

Behavior:

- Sums the weights of (value, weight) s16 pairs up to the value -1, draws Graphu64_NextRandom (advancing the primary random seed) modulo that sum, and returns the value of the first pair whose running weight is at least the draw.

Parameters:

- `weightedEntries`: Pairs of s16 value and weight, ended by a value of -1. The weights MUST sum to a non-zero total.

Returns: The chosen value.

### Lists_ClearWeightedTable

```c
void Lists_ClearWeightedTable(WeightedTable *object);
```

Discards all entries of a weighted table.

Behavior:

- Writes 0 to the entry count; the stored pairs are left in place.

Parameters:

- `object`: Weighted table to reset. MUST be cleared this way before the first append.

### Lists_AppendWeightedEntry

```c
s32 Lists_AppendWeightedEntry(WeightedTable *table, s16 value, s16 weight);
```

Records one more value and weight in a weighted table.

Behavior:

- Stores the pair after the last entry and raises the count. A table that already holds 24 entries is left unchanged.

Parameters:

- `table`: Weighted table whose count was initialized.
- `value`: Value returned when this entry is drawn; -1 is the table terminator and MUST NOT be used.
- `weight`: Relative weight of the value.

Returns: 1 when the entry was stored, 0 when the table is full.

### Lists_ChooseWeightedTableEntry

```c
s16 Lists_ChooseWeightedTableEntry(WeightedTable *weightedTable);
```

Original bug: Same bias as Lists_ChooseWeightedEntry: the first entry wins one draw more than its weight and the last one draw fewer.

Pointer hazard: Entries whose weights sum to zero divide by zero.

Draws one value of a counted weighted table at random.

Behavior:

- Returns -1 for an empty table without drawing. Otherwise it writes a -1 terminator after the last entry and draws as Lists_ChooseWeightedEntry does, advancing the primary random seed.

Parameters:

- `weightedTable`: Weighted table. Its weights MUST sum to a non-zero total when it holds entries.

Returns: The chosen value, or -1 for an empty table.

---

## Related

- Uses: [self](../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
