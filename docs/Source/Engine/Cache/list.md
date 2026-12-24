<!-- cakeunbake:generated, do not edit by hand -->

[Prev](heap.md) | [Up](../../../Home.md) | [Next](loader.md)

# list

Source: `Source/Engine/Cache/list.c`

## Data

None.

## Functions

### List_InitializeIntrusive

```c
void List_InitializeIntrusive(IntrusiveList *list, s32 prevOffset, s32 nextOffset);
```

Prepares an empty intrusive list.

Behavior:

- Stores the byte offsets of the prev and next links inside a node, and clears the tail, head and count.

Parameters:

- `list`: Intrusive list record.
- `prevOffset`: Byte offset of the prev link inside a node.
- `nextOffset`: Byte offset of the next link inside a node.

### List_PrependIntrusive

```c
void List_PrependIntrusive(void *list, void *node);
```

Pushes a node onto the front of an intrusive list.

Behavior:

- Links the node before the current head, or as the only node of an empty list, and raises the count by one.

Parameters:

- `list`: Intrusive list.
- `node`: Node to push; it MUST NOT already be linked into the list.

### List_AppendIntrusive

```c
s32 List_AppendIntrusive(IntrusiveList *list, void *node);
```

Appends a node to an intrusive list.

Behavior:

- Links the node after the current tail, or as the only node of an empty list, and raises the count by one.

Parameters:

- `list`: Intrusive list.
- `node`: Node to append; it MUST NOT already be linked into the list.

Returns: The new count.

### List_InsertBeforeIntrusive

```c
void List_InsertBeforeIntrusive(void *list, s32 anchorNode, s32 insertedNode);
```

Inserts a node directly before an anchor node.

Behavior:

- Links the inserted node before the anchor, or at the head when the anchor has no predecessor. The count rises by one.

Parameters:

- `list`: Intrusive list.
- `anchorNode`: Address of the anchor; it MUST be a non-null node of the list.
- `insertedNode`: Address of the node to insert; it MUST NOT already be linked into the list.

### List_InsertAfterIntrusive

```c
void List_InsertAfterIntrusive(void *list, s32 anchorNode, s32 insertedNode);
```

Inserts a node directly after an anchor node.

Behavior:

- Links the inserted node after the anchor, or at the tail when the anchor has no successor. The count rises by one.

Parameters:

- `list`: Intrusive list.
- `anchorNode`: Address of the anchor; it MUST be a non-null node of the list.
- `insertedNode`: Address of the node to insert; it MUST NOT already be linked into the list.

### List_RemoveIntrusive

```c
void List_RemoveIntrusive(void *list, void *node);
```

Unlinks a node from an intrusive list.

Behavior:

- Joins the node's neighbours to each other, moves the head or tail off the node when it was one of them, and lowers the count by one.

Parameters:

- `list`: Intrusive list.
- `node`: Node to remove; it MUST be linked into the list, which is not checked. Its own links are left as they were.

### List_DropIntrusiveHead

```c
void List_DropIntrusiveHead(IntrusiveList *list);
```

Pointer hazard: The new head's prev link still points at the dropped node, and dropping the only node leaves the tail pointing at it.

Drops the head node of an intrusive list.

Behavior:

- The head's successor becomes the head and the count falls by one. No link inside any node is changed.

Parameters:

- `list`: Intrusive list; it MUST NOT be empty.

### List_DropIntrusiveTail

```c
void List_DropIntrusiveTail(IntrusiveList *list);
```

Pointer hazard: The new tail's next link still points at the dropped node, and dropping the only node leaves the head pointing at it.

Drops the tail node of an intrusive list.

Behavior:

- The tail's predecessor becomes the tail and the count falls by one. No link inside any node is changed.

Parameters:

- `list`: Intrusive list; it MUST NOT be empty.

### List_UnlinkIntrusiveNode

```c
static inline void List_UnlinkIntrusiveNode(IntrusiveList *owner, void *node);
```

Detaches a node from its neighbours and from the ends of its list, and counts it out.

Behavior:

- Joins the node's neighbours, moves the head or tail off the node when it was one of them, and lowers the count by one. The node's own links are left as they were.

Parameters:

- `owner`: List that holds the node.
- `node`: Node to detach; it MUST be linked into the list.

### List_MoveIntrusiveToHead

```c
void List_MoveIntrusiveToHead(void *list, s32 nodeToMove);
```

Moves a node of an intrusive list to the head.

Behavior:

- Unlinks the node and links it again before the old head. The count is unchanged.

Parameters:

- `list`: Intrusive list.
- `nodeToMove`: Address of a node already in the list.

### List_MoveIntrusiveToTail

```c
void List_MoveIntrusiveToTail(void *list, s32 nodeToMove);
```

Moves a node of an intrusive list to the tail.

Behavior:

- Unlinks the node and links it again after the old tail. The count is unchanged.

Parameters:

- `list`: Intrusive list.
- `nodeToMove`: Address of a node already in the list.

### List_CountIntrusiveNodes

```c
void *List_CountIntrusiveNodes(void *intrusiveList);
```

Picks a node of an intrusive list at random.

Behavior:

- Draws a random number modulo the node count and walks that many next links from the head. The name is historical: it does not count anything.

Parameters:

- `intrusiveList`: Intrusive list.

Returns: The chosen node, or 0 when the list is empty.

### List_TraverseIntrusiveNodes

```c
void List_TraverseIntrusiveNodes(IntrusiveList *list);
```

Walks an intrusive list from head to tail.

Behavior:

- Follows the next link of every node and acts on none, so it changes no state.

Parameters:

- `list`: Intrusive list.

### List_ContainsIntrusiveNode

```c
int List_ContainsIntrusiveNode(IntrusiveList *list, int wantedNode);
```

Tells whether a node is linked into an intrusive list.

Behavior:

- Walks the list from the head through the next links and compares each node address with the wanted one.

Parameters:

- `list`: Intrusive list.
- `wantedNode`: Address of the node to find.

Returns: 1 when the node is in the list, otherwise 0.

---

## Related

- Uses: [pakinterfacescreen](../../Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: none
- Related Blobs: none
