#include "Ui/Tsmos/Screens/pakinterfacescreen.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Engine/Cache/list.h"

/* LIST.CPP */

/* The link slot a list node keeps at the given byte offset; the offset is chosen per list at run time. */
#define LinkAt(node, offset) (*(void **)((char *)(node) + (offset)))

/**
 * Prepares an empty intrusive list.
 *
 * @behavior Stores the byte offsets of the prev and next links inside a node, and clears the tail, head and count.
 * @param list Intrusive list record.
 * @param prevOffset Byte offset of the prev link inside a node.
 * @param nextOffset Byte offset of the next link inside a node.
 */
void List_InitializeIntrusive(IntrusiveList *list, s32 prevOffset, s32 nextOffset) {
    list->prevOffset = prevOffset;
    list->nextOffset = nextOffset;
    list->tail = 0;
    list->head = 0;
    list->count = 0;
}

/**
 * Pushes a node onto the front of an intrusive list.
 *
 * @behavior Links the node before the current head, or as the only node of an empty list, and raises the count by one.
 * @param list Intrusive list.
 * @param node Node to push; it MUST NOT already be linked into the list.
 */
void List_PrependIntrusive(void *list, void *node) {
    IntrusiveList *owner = list;
    char *head;
    head = owner->head;
    if (head != 0) {
        LinkAt(node, owner->nextOffset) = head;
        LinkAt(owner->head, owner->prevOffset) = node;
    } else {
        LinkAt(node, owner->nextOffset) = 0;
        owner->tail = node;
    }
    LinkAt(node, owner->prevOffset) = 0;
    owner->head = node;
    owner->count = owner->count + 1;
}

/**
 * Appends a node to an intrusive list.
 *
 * @behavior Links the node after the current tail, or as the only node of an empty list, and raises the count by one.
 * @param list Intrusive list.
 * @param node Node to append; it MUST NOT already be linked into the list.
 * @return The new count.
 */
s32 List_AppendIntrusive(IntrusiveList *list, void *node) {
    void *tail = list->tail;

    if (tail != 0) {
        LinkAt(node, list->prevOffset) = tail;
        LinkAt(list->tail, list->nextOffset) = node;
    } else {
        LinkAt(node, list->prevOffset) = 0;
        list->head = node;
    }
    LinkAt(node, list->nextOffset) = 0;
    list->tail = node;
    list->count = list->count + 1;
    return list->count;
}

/**
 * Inserts a node directly before an anchor node.
 *
 * @behavior Links the inserted node before the anchor, or at the head when the anchor has no predecessor. The count rises by one.
 * @param list Intrusive list.
 * @param anchorNode Address of the anchor; it MUST be a non-null node of the list.
 * @param insertedNode Address of the node to insert; it MUST NOT already be linked into the list.
 */
void List_InsertBeforeIntrusive(void *list, s32 anchorNode, s32 insertedNode) {
    IntrusiveList *owner = (IntrusiveList *)list;
    void *anchor = (void *)anchorNode;
    void *inserted = (void *)insertedNode;
    void *previous = LinkAt(anchor, owner->prevOffset);
    s32 count;

    if (previous != 0) {
        s32 prevOffset;
        LinkAt(previous, owner->nextOffset) = inserted;
        prevOffset = owner->prevOffset;
        LinkAt(inserted, prevOffset) = LinkAt(anchor, prevOffset);
        LinkAt(anchor, owner->prevOffset) = inserted;
        LinkAt(inserted, owner->nextOffset) = anchor;
        count = owner->count + 1;
    } else {
        void *oldHead = owner->head;
        if (oldHead != 0) {
            LinkAt(inserted, owner->nextOffset) = oldHead;
            LinkAt(owner->head, owner->prevOffset) = inserted;
        } else {
            LinkAt(inserted, owner->nextOffset) = 0;
            owner->tail = inserted;
        }
        LinkAt(inserted, owner->prevOffset) = 0;
        owner->head = inserted;
        count = owner->count + 1;
    }
    owner->count = count;
}

/**
 * Inserts a node directly after an anchor node.
 *
 * @behavior Links the inserted node after the anchor, or at the tail when the anchor has no successor. The count rises by one.
 * @param list Intrusive list.
 * @param anchorNode Address of the anchor; it MUST be a non-null node of the list.
 * @param insertedNode Address of the node to insert; it MUST NOT already be linked into the list.
 */
void List_InsertAfterIntrusive(void *list, s32 anchorNode, s32 insertedNode) {
    IntrusiveList *owner = (IntrusiveList *)list;
    void *anchor = (void *)anchorNode;
    void *inserted = (void *)insertedNode;
    void *following = LinkAt(anchor, owner->nextOffset);
    s32 count;

    if (following != 0) {
        s32 nextOffset;
        LinkAt(following, owner->prevOffset) = inserted;
        nextOffset = owner->nextOffset;
        LinkAt(inserted, nextOffset) = LinkAt(anchor, nextOffset);
        LinkAt(anchor, owner->nextOffset) = inserted;
        LinkAt(inserted, owner->prevOffset) = anchor;
        count = owner->count + 1;
    } else {
        void *oldTail = owner->tail;
        if (oldTail != 0) {
            LinkAt(inserted, owner->prevOffset) = oldTail;
            LinkAt(owner->tail, owner->nextOffset) = inserted;
        } else {
            LinkAt(inserted, owner->prevOffset) = 0;
            owner->head = inserted;
        }
        LinkAt(inserted, owner->nextOffset) = 0;
        owner->tail = inserted;
        count = owner->count + 1;
    }
    owner->count = count;
}

/**
 * Unlinks a node from an intrusive list.
 *
 * @behavior Joins the node's neighbours to each other, moves the head or tail off the node when it was one of them, and lowers the count by one.
 * @param list Intrusive list.
 * @param node Node to remove; it MUST be linked into the list, which is not checked. Its own links are left as they were.
 */
void List_RemoveIntrusive(void *list, void *node) {
    IntrusiveList *owner = list;
    char *next;
    char *prev;
    next = (char *)LinkAt(node, owner->prevOffset);
    if (next != 0) {
        s32 off = owner->nextOffset;
        LinkAt(next, off) = LinkAt(node, off);
    }
    prev = (char *)LinkAt(node, owner->nextOffset);
    if (prev != 0) {
        s32 off = owner->prevOffset;
        LinkAt(prev, off) = LinkAt(node, off);
    }
    if (owner->head == node) {
        owner->head = LinkAt(node, owner->nextOffset);
    }
    if (owner->tail == node) {
        owner->tail = LinkAt(node, owner->prevOffset);
    }
    owner->count = owner->count - 1;
}

/**
 * Drops the head node of an intrusive list.
 *
 * @behavior The head's successor becomes the head and the count falls by one. No link inside any node is changed.
 * @param list Intrusive list; it MUST NOT be empty.
 * @hazard The new head's prev link still points at the dropped node, and dropping the only node leaves the tail pointing at it.
 */
void List_DropIntrusiveHead(IntrusiveList *list) {
    list->head = LinkAt(list->head, list->nextOffset);
    list->count = list->count - 1;
}

/**
 * Drops the tail node of an intrusive list.
 *
 * @behavior The tail's predecessor becomes the tail and the count falls by one. No link inside any node is changed.
 * @param list Intrusive list; it MUST NOT be empty.
 * @hazard The new tail's next link still points at the dropped node, and dropping the only node leaves the head pointing at it.
 */
void List_DropIntrusiveTail(IntrusiveList *list) {
    list->tail = LinkAt(list->tail, list->prevOffset);
    list->count = list->count - 1;
}

/**
 * Detaches a node from its neighbours and from the ends of its list, and counts it out.
 *
 * @behavior Joins the node's neighbours, moves the head or tail off the node when it was one of them, and lowers the count by one. The node's own links are left as they were.
 * @param owner List that holds the node.
 * @param node Node to detach; it MUST be linked into the list.
 */
static inline void List_UnlinkIntrusiveNode(IntrusiveList *owner, void *node) {
    void *previous = LinkAt(node, owner->prevOffset);
    void *following;

    if (previous != 0) {
        s32 nextOffset = owner->nextOffset;
        LinkAt(previous, nextOffset) = LinkAt(node, nextOffset);
    }
    following = LinkAt(node, owner->nextOffset);
    if (following != 0) {
        s32 prevOffset = owner->prevOffset;
        LinkAt(following, prevOffset) = LinkAt(node, prevOffset);
    }
    if (owner->head == node) {
        owner->head = LinkAt(node, owner->nextOffset);
    }
    if (owner->tail == node) {
        owner->tail = LinkAt(node, owner->prevOffset);
    }
    owner->count = owner->count - 1;
}

/**
 * Moves a node of an intrusive list to the head.
 *
 * @behavior Unlinks the node and links it again before the old head. The count is unchanged.
 * @param list Intrusive list.
 * @param nodeToMove Address of a node already in the list.
 */
void List_MoveIntrusiveToHead(void *list, s32 nodeToMove) {
    IntrusiveList *owner = (IntrusiveList *)list;
    void *node = (void *)nodeToMove;
    void *oldHead;

    List_UnlinkIntrusiveNode(owner, node);
    oldHead = owner->head;
    if (oldHead != 0) {
        LinkAt(node, owner->nextOffset) = oldHead;
        LinkAt(owner->head, owner->prevOffset) = node;
    } else {
        LinkAt(node, owner->nextOffset) = 0;
        owner->tail = node;
    }
    LinkAt(node, owner->prevOffset) = 0;
    owner->head = node;
    owner->count = owner->count + 1;
}

/**
 * Moves a node of an intrusive list to the tail.
 *
 * @behavior Unlinks the node and links it again after the old tail. The count is unchanged.
 * @param list Intrusive list.
 * @param nodeToMove Address of a node already in the list.
 */
void List_MoveIntrusiveToTail(void *list, s32 nodeToMove) {
    IntrusiveList *owner = (IntrusiveList *)list;
    void *node = (void *)nodeToMove;
    void *oldTail;

    List_UnlinkIntrusiveNode(owner, node);
    oldTail = owner->tail;
    if (oldTail != 0) {
        LinkAt(node, owner->prevOffset) = oldTail;
        LinkAt(owner->tail, owner->nextOffset) = node;
    } else {
        LinkAt(node, owner->prevOffset) = 0;
        owner->head = node;
    }
    LinkAt(node, owner->nextOffset) = 0;
    owner->tail = node;
    owner->count = owner->count + 1;
}

/**
 * Picks a node of an intrusive list at random.
 *
 * @behavior Draws a random number modulo the node count and walks that many next links from the head. The name is historical: it does not count anything.
 * @param intrusiveList Intrusive list.
 * @return The chosen node, or 0 when the list is empty.
 */
void *List_CountIntrusiveNodes(void *intrusiveList) {
    s32 index;
    s32 offset;
    void *node;

    node = ((IntrusiveList *)intrusiveList)->head;
    if (node == 0) {
        return 0;
    }
    index = Graphu64_NextRandom() % (u32)((IntrusiveList *)intrusiveList)->count;
    index--;
    if (index != -1) {
        offset = ((IntrusiveList *)intrusiveList)->nextOffset;
        do {
            { u8 *cursor = (u8 *)node; cursor += offset; node = *(void **)cursor; }
            index--;
        } while (index != -1);
    }
    return node;
}

/**
 * Walks an intrusive list from head to tail.
 *
 * @behavior Follows the next link of every node and acts on none, so it changes no state.
 * @param list Intrusive list.
 */
void List_TraverseIntrusiveNodes(IntrusiveList *list) {
    void *node = list->head;

    if (node != 0) {
        s32 nextOffset = list->nextOffset;

        node = LinkAt(node, nextOffset);
        while (node != 0) {
            node = LinkAt(node, nextOffset);
        }
    }
}

/**
 * Tells whether a node is linked into an intrusive list.
 *
 * @behavior Walks the list from the head through the next links and compares each node address with the wanted one.
 * @param list Intrusive list.
 * @param wantedNode Address of the node to find.
 * @return 1 when the node is in the list, otherwise 0.
 */
int List_ContainsIntrusiveNode(IntrusiveList *list, int wantedNode) {
    int node = list->head;
    if (node != 0) {
        do {
            if (node == wantedNode) {
                return 1;
            }
            node = *(int *)(node + list->nextOffset);
        } while (node != 0);
    }
    return 0;
}
