#include "Common/self.h"
#include "Engine/lists.h"

/* LISTS.CPP */

/**
 * Empties a list header.
 *
 * @behavior Clears the head link, the tail link and the count.
 * @param list List header to clear.
 */
void Lists_ClearHeader(ListHeader *list) {
    list->head = 0;
    list->tail = 0;
    list->count = 0;
}

/**
 * Pushes a node onto the front of a doubly linked list.
 *
 * @behavior An empty list takes the node as head and tail with both links cleared. Otherwise the node's prev link points at the old head, its next link is cleared, the old head's next link points at the node, and the node becomes the head. The count rises by one.
 * @param listHeader List header.
 * @param node Node to push.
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
 * Pushes a node onto the tail of a doubly linked list.
 *
 * @behavior An empty list takes the node as head and tail with both links cleared. Otherwise the node's next link points at the old tail, its prev link is cleared, the old tail's prev link points at the node, and the node becomes the tail. The count rises by one.
 * @param listHeader List header.
 * @param newNode Node to append.
 * @return The new count.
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
 * @behavior Joins the node's prev and next neighbours to each other. The header head moves to the node's prev link when the node was the head, and the tail moves to its next link when it was the tail. The count drops by one.
 * @param listHeader List header.
 * @param listLink Node to unlink.
 * @return The new count.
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
 * Resets a pool list header to an empty list.
 * @param list List to reset.
 */
static inline void clear_list(ListHeader *list) {
    list->head = 0;
    list->tail = 0;
    list->count = 0;
}
/**
 * Links a free node in at the tail of a pool list.
 * @param list List to extend.
 * @param node Node to link.
 * @return The new length of the list.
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
 * Builds a free list from a pool of fixed-size nodes.
 *
 * @behavior Empties both list headers, then appends every node of the pool, stride bytes apart, to the first one.
 * @param lists Pair of list headers, the free list followed by the active list.
 * @param pool First node of the pool.
 * @param stride Size of one node in bytes.
 * @param count Number of nodes.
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
 * Moves the head of the active list to the inactive list.
 *
 * @behavior Unlinks the active head and appends it to the inactive list. An empty active list changes nothing.
 * @param lists Active and inactive list pair.
 * @return The node moved, or 0 when the active list is empty.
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
 * Moves a node from the inactive list to the active list.
 *
 * @behavior Unlinks the node from the inactive list and appends it to the active list.
 * @param lists Active and inactive list pair.
 * @param node Node on the inactive list.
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
 * Picks one entry of a weighted table at random.
 *
 * @behavior Reads (value, weight) pairs up to a value of -1, draws a random number modulo the total weight, and returns the value of the first entry whose running weight reaches the draw.
 * @param weightedEntries Pairs of s16 value and weight, ended by a value of -1.
 * @return The chosen value.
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
 * Empties a weighted table.
 *
 * @behavior Sets the entry count to 0.
 * @param object Weighted table to clear.
 */
void Lists_ClearWeightedTable(WeightedTable *object) {
    object->count = 0;
}

/**
 * Adds a value and weight to a weighted table.
 *
 * @behavior Fails when the table already holds 24 entries. Otherwise it stores the pair after the last entry and raises the count.
 * @param table Weighted table.
 * @param value Value to store.
 * @param weight Weight of the value.
 * @return 1 when the entry was added, 0 when the table is full.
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
 * Picks one entry of a weighted table structure at random.
 *
 * @behavior Returns -1 for an empty table. Otherwise it ends the entries with a -1 value and picks as Lists_ChooseWeightedEntry does.
 * @param weightedTable Weighted table.
 * @return The chosen value, or -1 for an empty table.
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
