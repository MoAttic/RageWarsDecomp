#include "Common/self.h"
#include "Engine/lists.h"

/* LISTS.CPP */

/**
 * Resets a list header to the empty list.
 *
 * @behavior Writes 0 to head, tail and count. The nodes that were linked are not touched.
 * @param list List header to reset.
 */
void Lists_ClearHeader(ListHeader *list) {
    list->head = 0;
    list->tail = 0;
    list->count = 0;
}

/**
 * Links a node at the head end of a doubly linked list.
 *
 * @behavior An empty list takes the node as both head and tail with both links cleared. Otherwise the node's prev
 *    link points at the old head, its next link is cleared, the old head's next link points at the node and the node
 *    becomes the head. The count rises by one.
 * @param listHeader ListHeader to extend.
 * @param node Node with ListLink links. MUST NOT already be linked into a list.
 */
void Lists_PrependNode(void *listHeader, void *node) {
    ListHeader *list = listHeader;
    ListLink *link = node;
    if (list->count == 0) {
        list->head = node;
        list->tail = node;
        link->next = 0;
        link->prev = 0;
    } else {
        link->prev = list->head;
        link->next = 0;
        ((ListLink *)list->head)->next = node;
        list->head = node;
    }
    list->count = list->count + 1;
}

/**
 * Links a node at the tail end of a doubly linked list.
 *
 * @behavior An empty list takes the node as both head and tail with both links cleared. Otherwise the node's next
 *    link points at the old tail, its prev link is cleared, the old tail's prev link points at the node and the node
 *    becomes the tail. The count rises by one.
 * @param listHeader List header to extend.
 * @param newNode Node to link. MUST NOT already be linked into a list.
 * @return The new node count.
 */
s32 Lists_Append(ListLinkHeader *listHeader, ListLink *newNode) {
    ListLinkHeader *list = listHeader;
    s32 count;
    if ((((struct ListHeader *) ((s8 *) listHeader))->count) == 0) {
        (((struct ListHeader *) ((s8 *) listHeader))->head) = newNode;
        (((struct ListHeader *) ((s8 *) listHeader))->tail) = newNode;
        (((struct ListLink *) ((s8 *) newNode))->next) = 0;
        (((struct ListLink *) ((s8 *) newNode))->prev) = 0;
    } else {
        (((struct ListLink *) ((s8 *) newNode))->next) = (((struct ListHeader *) ((s8 *) listHeader))->tail);
        (((struct ListLink *) ((s8 *) newNode))->prev) = 0;
        (((struct ListLink *) ((s8 *) ((struct ListHeader *) ((s8 *) listHeader))->tail))->prev) = newNode;
        (((struct ListHeader *) ((s8 *) listHeader))->tail) = newNode;
    }
    list->count = list->count + 1;
    return list->count;
}

/**
 * Unlinks a node from a doubly linked list.
 *
 * @behavior Joins the node's prev and next neighbours, moves the head to the node's prev link when the node was
 *    the head and the tail to its next link when it was the tail, and lowers the count by one. The node's own links
 *    are left unchanged.
 * @param listHeader List that holds the node.
 * @param listLink Node to unlink. MUST be a member of listHeader.
 * @return The new node count.
 * @hazard Membership is not checked; unlinking a node that is not on the list corrupts the count and neighbour
 *    links.
 */
int Lists_Remove(ListLinkHeader *listHeader, ListLink *listLink) {
    if (listLink->prev != 0) {
        listLink->prev->next = listLink->next;
    }
    if (listLink->next != 0) {
        listLink->next->prev = listLink->prev;
    }
    if (listHeader->head == listLink) {
        listHeader->head = listLink->prev;
    }
    if (listHeader->tail == listLink) {
        listHeader->tail = listLink->next;
    }
    listHeader->count -= 1;
    return listHeader->count;
}
/**
 * Resets a pool list header to the empty list.
 *
 * @behavior Writes 0 to head, tail and count.
 * @param list List header to reset.
 */
static inline void clear_list(ListHeader *list) {
    list->head = 0;
    list->tail = 0;
    list->count = 0;
}
/**
 * Links a pool node at the tail end of a list.
 *
 * @behavior An empty list takes the node as head and tail with both links cleared. Otherwise the node is linked
 *    behind the old tail and becomes the tail. The count rises by one.
 * @param list List to extend.
 * @param node Node to link. MUST NOT already be linked into a list.
 * @return The new node count.
 */
static inline s32 append(ListHeader *list, ListLink *node) {
    s32 count;
    if (list->count == 0) {
        list->head = node;
        list->tail = node;
        node->next = 0;
        node->prev = 0;
    } else {
        node->next = list->tail;
        node->prev = 0;
        ((ListLink *)list->tail)->prev = node;
        list->tail = node;
    }
    count = list->count + 1;
    list->count = count;
    return count;
}
/**
 * Turns a block of fixed-size nodes into the free list of a pair of lists.
 *
 * @behavior Empties both list headers, then appends count nodes of the pool, stride bytes apart, to the first
 *    header. The links at the start of every pool node are overwritten.
 * @param lists Array of two list headers. The first receives the nodes, the second is left empty.
 * @param pool First node of the pool. MUST hold at least count * stride bytes.
 * @param stride Size of one node in bytes; MUST be large enough to hold a ListLink.
 * @param count Number of nodes; MUST NOT be negative.
 * @hazard A negative count never reaches the -1 loop bound in practice and writes far past the pool.
 */
void Lists_InitFromPool(ListHeader *lists, void *pool, s32 stride, s32 count) {
    s32 remaining;
    clear_list(lists);
    clear_list(lists + 1);
    for (remaining = count - 1; remaining != -1; remaining--) {
        append(lists, (ListLink *)pool);
        pool = (char *)pool + stride;
    }
}
/**
 * Transfers the head node of the first list of a pair to the second list.
 *
 * @behavior Unlinks the head of lists->active and appends it at the tail of lists->inactive, updating both counts.
 *    Changes nothing when the active list is empty. Callers pass pools built by Lists_InitFromPool, where the first
 *    list holds the free nodes, so there this takes a node out of the free list.
 * @param lists Pair of lists.
 * @return The node moved, or 0 when the first list is empty.
 */
ListLink *Lists_MoveHeadToInactiveList(Lists18 *lists) {
    ListLink *node;
    ListLink *tail;
    ListLinkHeader *inactive;
    node = lists->active.head;
    if (node != 0) {
        if (node->prev != 0) {
            node->prev->next = node->next;
        }
        if (node->next != 0) {
            node->next->prev = node->prev;
        }
        if (lists->active.head == node) {
            lists->active.head = node->prev;
        }
        if (lists->active.tail == node) {
            lists->active.tail = node->next;
        }
        lists->active.count -= 1;
        inactive = &lists->inactive;
        if (inactive->count == 0) {
            inactive->head = node;
            inactive->tail = node;
            node->next = 0;
            node->prev = 0;
        } else {
            tail = inactive->tail;
            node->prev = 0;
            node->next = tail;
            inactive->tail->prev = node;
            inactive->tail = node;
        }
        inactive->count += 1;
    }
    return node;
}
/**
 * Transfers a node from the second list of a pair back to the first list.
 *
 * @behavior Unlinks the node from lists->inactive and appends it at the tail of lists->active, updating both
 *    counts.
 * @param lists Pair of lists.
 * @param node Node to move. MUST be on lists->inactive; this is not checked.
 */
void Lists_MoveNodeToActiveList(Lists18 *lists, ListLink *node) {
    ListLinkHeader *inactive;
    ListLink *tail;
    inactive = &lists->inactive;
    if (node->prev != 0) {
        node->prev->next = node->next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (inactive->head == node) {
        inactive->head = node->prev;
    }
    if (inactive->tail == node) {
        inactive->tail = node->next;
    }
    inactive->count -= 1;
    if (lists->active.count == 0) {
        lists->active.head = node;
        lists->active.tail = node;
        node->next = 0;
        node->prev = 0;
    } else {
        tail = lists->active.tail;
        node->prev = 0;
        node->next = tail;
        lists->active.tail->prev = node;
        lists->active.tail = node;
    }
    lists->active.count += 1;
}
/**
 * Draws one value of a weighted table at random.
 *
 * @behavior Sums the weights of (value, weight) s16 pairs up to the value -1, draws Graphu64_NextRandom (advancing
 *    the primary random seed) modulo that sum, and returns the value of the first pair whose running weight is at
 *    least the draw.
 * @param weightedEntries Pairs of s16 value and weight, ended by a value of -1. The weights MUST sum to a non-zero
 *    total.
 * @return The chosen value.
 * @bug The test is running total >= draw with a draw of 0 to total - 1, so the first entry wins one draw more than
 *    its weight and the last one draw fewer. A first entry of weight 0 can still be chosen.
 * @hazard An empty table or a zero weight sum divides by zero.
 */
s16 Lists_ChooseWeightedEntry(s16 *weightedEntries) {
    s16 *entry;
    s16 *start;
    s32 random;
    s32 total;
    s32 value;
    entry = weightedEntries;
    total = 0;
    start = entry;
    if (*entry != -1) {
        do {
            total += entry[1];
            entry += 2;
        } while (*entry != -1);
    }
    random = Graphu64_NextRandom();
    entry = start;
    value = random % total;
    total = 0;
    while (*entry != -1) {
        total += entry[1];
        if (total >= value) {
            break;
        }
        entry += 2;
    }
    return *entry;
}
/**
 * Discards all entries of a weighted table.
 *
 * @behavior Writes 0 to the entry count; the stored pairs are left in place.
 * @param object Weighted table to reset. MUST be cleared this way before the first append.
 */
void Lists_ClearWeightedTable(WeightedTable *object) {
    object->count = 0;
}

/**
 * Records one more value and weight in a weighted table.
 *
 * @behavior Stores the pair after the last entry and raises the count. A table that already holds 24 entries is
 *    left unchanged.
 * @param table Weighted table whose count was initialized.
 * @param value Value returned when this entry is drawn; -1 is the table terminator and MUST NOT be used.
 * @param weight Relative weight of the value.
 * @return 1 when the entry was stored, 0 when the table is full.
 */
s32 Lists_AppendWeightedEntry(WeightedTable *table, s16 value, s16 weight)
{
  s16 entryIndex;
  entryIndex = table->count;
  if (entryIndex == 24)
  {
    return 0;
  }
  table->entries[entryIndex][0] = value;
  table->entries[table->count][1] = weight;
  table->count = ((u16) table->count) + 1;
  return 1;
}
/**
 * Draws one value of a counted weighted table at random.
 *
 * @behavior Returns -1 for an empty table without drawing. Otherwise it writes a -1 terminator after the last
 *    entry and draws as Lists_ChooseWeightedEntry does, advancing the primary random seed.
 * @param weightedTable Weighted table. Its weights MUST sum to a non-zero total when it holds entries.
 * @return The chosen value, or -1 for an empty table.
 * @bug Same bias as Lists_ChooseWeightedEntry: the first entry wins one draw more than its weight and the last one
 *    draw fewer.
 * @hazard Entries whose weights sum to zero divide by zero.
 */
s16 Lists_ChooseWeightedTableEntry(WeightedTable *weightedTable) {
    s16 *entry;
    s16 *start;
    s32 random;
    s32 total;
    s32 value;
    if (weightedTable->count == 0) {
        return -1;
    }
    weightedTable->entries[weightedTable->count][0] = -1;
    entry = &weightedTable->entries[0][0];
    total = 0;
    start = entry;
    if (*entry != -1) {
        do {
            total += entry[1];
            entry += 2;
        } while (*entry != -1);
    }
    random = Graphu64_NextRandom();
    entry = start;
    value = random % total;
    total = 0;
    while (*entry != -1) {
        total += entry[1];
        if (total >= value) {
            break;
        }
        entry += 2;
    }
    return *entry;
}
