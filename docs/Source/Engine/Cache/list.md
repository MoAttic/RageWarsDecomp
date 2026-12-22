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

Initialize a five-word record.

### List_PrependIntrusive

```c
void List_PrependIntrusive(void *list, void *node);
```

No docblock yet.

### List_AppendIntrusive

```c
s32 List_AppendIntrusive(IntrusiveList *list, void *node);
```

No docblock yet.

### List_InsertBeforeIntrusive

```c
void List_InsertBeforeIntrusive(void *list, s32 anchorNode, s32 insertedNode);
```

No docblock yet.

### List_InsertAfterIntrusive

```c
void List_InsertAfterIntrusive(void *list, s32 anchorNode, s32 insertedNode);
```

No docblock yet.

### List_RemoveIntrusive

```c
void List_RemoveIntrusive(void *list, void *node);
```

No docblock yet.

### List_DropIntrusiveHead

```c
void List_DropIntrusiveHead(IntrusiveList *list);
```

Drops the head node: its successor becomes the head and the count falls by one.

### List_DropIntrusiveTail

```c
void List_DropIntrusiveTail(IntrusiveList *list);
```

Drops the tail node: its predecessor becomes the tail and the count falls by one.

### List_UnlinkIntrusiveNode

```c
static inline void List_UnlinkIntrusiveNode(IntrusiveList *owner, void *node);
```

No docblock yet.

### List_MoveIntrusiveToHead

```c
void List_MoveIntrusiveToHead(void *list, s32 nodeToMove);
```

No docblock yet.

### List_MoveIntrusiveToTail

```c
void List_MoveIntrusiveToTail(void *list, s32 nodeToMove);
```

No docblock yet.

### List_CountIntrusiveNodes

```c
void *List_CountIntrusiveNodes(void *intrusiveList);
```

No docblock yet.

### List_TraverseIntrusiveNodes

```c
void List_TraverseIntrusiveNodes(IntrusiveList *list);
```

No docblock yet.

### List_ContainsIntrusiveNode

```c
int List_ContainsIntrusiveNode(IntrusiveList *list, int wantedNode);
```

No docblock yet.

---

## Related

- Uses: [pakinterfacescreen](../../Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: none
- Related Blobs: none
