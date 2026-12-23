#include "Ai/portal_isnodemovementblocked.h"
#include "Ai/Nav/Route/route.h"

extern void Portal_ResetSearchState(struct CNavData_t *graph);


struct CNavData_t;

extern void Route_SearchPathByKey(void *graph, s32 startKey);

struct CNavData_t; struct NavigationSearchNode; extern void Portal_SearchPath(struct CNavData_t *graph, struct NavigationSearchNode *start);

/**
 * Resets the search state and goal list, adds the goal node and searches a path from the start key.
 * @param graph Navigation graph to search.
 * @param startKey Key of the start node.
 * @param goalKey Key of the goal node.
 * @behavior A fresh search runs from the start node to a single goal.
 */
void Route_SearchSingleGoalPath(void *graph, s32 startKey, s32 goalKey) {
    Portal_ResetSearchState(graph);
    Route_ClearGoalList((s32) graph);
    Nav_AddGoalNode(graph, goalKey);
    Route_SearchPathByKey(graph, startKey);
}

/**
 * Finds the search node with the key in the graph's list and starts the portal path search from it.
 * @param graph Navigation graph whose search node list is read.
 * @param key Key of the node to start from.
 * @behavior A path search starts from the node with the given key.
 */
void Route_SearchPathByKey(void *graph, s32 key) {
    NavigationSearchNode *node = ((CNavData *)graph)->searchNodes.head;

    if (node == 0) {
        goto not_found;
    }
loop:
    if (node->key == key) {
        goto found;
    }
    node = node->next;
    if (node != 0) {
        goto loop;
    }
not_found:
    node = 0;
found:
    Portal_SearchPath(graph, node);
}

/**
 * Rebuilds the found path into the output array by following the parent links back from the result node.
 * @param owner Navigation graph holding the search nodes and result key.
 * @param output Array that receives the path keys, filled with -1 first.
 * @param count Capacity of the output array.
 * @behavior The caller gets the found route as a list of nodes in walking order.
 */
void Route_ReconstructSearchPath(char *owner, s32 *output, s32 count) {
    s32 i;
    s32 done;
    s32 value;
    NavigationSearchNode *node;

    for (i = 0; i < count; i++) {
        output[i] = -1;
    }

    node = ((CNavData *)owner)->searchNodes.head;
    value = ((CNavData *)owner)->result;
    done = 0;
    if (node == 0) {
        goto not_found;
    }
    do {
        if (node->key == value) {
            owner = (char *)node;
            goto found;
        }
        node = node->next;
    } while (node != 0);
not_found:
    owner = 0;
found:
    if (((NavigationSearchNode *)owner)->parent == 0) {
        output[0] = ((NavigationSearchNode *)owner)->key;
        return;
    }

    while (done == 0) {
        for (i = count - 1; i > 0; i--) {
            output[i] = output[i - 1];
        }
        output[0] = ((NavigationSearchNode *)owner)->key;
        owner = (char *)((NavigationSearchNode *)owner)->parent;
        if (((NavigationSearchNode *)owner)->parent == 0) {
            done = 1;
        }
    }
}

/**
 * Reads the link table byte for the pair of nodes.
 * @param relationTable Navigation graph with the link table.
 * @param sourceNode Index of the source node.
 * @param destinationNode Index of the destination node.
 * @return The relation byte.
 * @behavior The caller learns how two nodes relate in the link table.
 */
s32 Route_GetRouteRelation(void *relationTable, s32 sourceNode, s32 destinationNode) {
    CNavData *table = relationTable;
    NavigationBuffer *bytes = table->links;
    s32 index = (sourceNode * table->m_nNavNodes + destinationNode) * bytes->stride;
    return *(index + bytes->data);
}

/**
 * Sets all 64 goal list entries of the navigation graph to -1.
 * @param cNavData Address of the navigation graph.
 * @behavior The graph has no goals, so the next search must add its own.
 */
void Route_ClearGoalList(s32 cNavData) {
    CNavData *graph = (CNavData *)cNavData;
    s32 i;
    s32 value = -1;
    for (i = 63; i >= 0; i--) {
        graph->m_nGoalList[i] = value;
    }
}
