<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Link) | [Up](Home) | [Next](Map)

# Lists

Source: `Include/Engine/lists.h`, `Source/Engine/lists.c`

## Data

### struct ListNodeNextView

```c
struct ListNodeNextView
```

No docblock yet.

### struct ListPreviousLinkView

```c
struct ListPreviousLinkView
```

No docblock yet.

## Functions

### Lists_ClearHeader

```c
void Lists_ClearHeader(ListHeader *list);
```

No docblock yet.

### Lists_PrependNode

```c
void Lists_PrependNode(void *listHeader, void *node);
```

Push a node onto the front of a doubly-linked list.

### Lists_Append

```c
s32 Lists_Append(ListLinkHeader *listHeader, ListLink *newNode);
```

Push a node onto the tail of a doubly-linked list; returns new count.

### Lists_Remove

```c
int Lists_Remove(ListLinkHeader *listHeader, ListLink *listLink);
```

No docblock yet.

### clear_list

```c
static inline void clear_list(ListHeader *list);
```

No docblock yet.

### append

```c
static inline s32 append(ListHeader *list, ListLink *node);
```

No docblock yet.

### Lists_InitFromPool

```c
void Lists_InitFromPool(ListHeader *lists, void *pool, s32 stride, s32 count);
```

No docblock yet.

### Lists_MoveHeadToInactiveList

```c
ListLink *Lists_MoveHeadToInactiveList(Lists18 *lists);
```

No docblock yet.

### Lists_MoveNodeToActiveList

```c
void Lists_MoveNodeToActiveList(Lists18 *lists, ListLink *node);
```

No docblock yet.

### Lists_ChooseWeightedEntry

```c
s16 Lists_ChooseWeightedEntry(s16 *weightedEntries);
```

No docblock yet.

### Lists_ClearWeightedTable

```c
void Lists_ClearWeightedTable(WeightedTable *object);
```

Clear the leading halfword of the supplied object.

### Lists_AppendWeightedEntry

```c
s32 Lists_AppendWeightedEntry(WeightedTable *table, s16 value, s16 weight);
```

No docblock yet.

### Lists_ChooseWeightedTableEntry

```c
s16 Lists_ChooseWeightedTableEntry(WeightedTable *weightedTable);
```

No docblock yet.

---

## Related

- Uses: [Listheader](Listheader), [RuntimeDeclarations](RuntimeDeclarations), [Self](Self), [SmallRecords](SmallRecords), [Types](Types)
- Used By: [Audqueue](Audqueue), [Cbarrel](Cbarrel), [Fx](Fx), [Gobjinst](Gobjinst), [Ovlgame](Ovlgame), [Spawnai](Spawnai), [Vhandler](Vhandler)
- Related Blobs: none
