#include "Ai/shared_pickupgoalnode.h"
#include "types.h"
#include "Common/navigation_node_and_route_views.h"
#include "Ai/Nav/Route/route.h"
#include "Ai/ai_functions.h"
#include "Ai/Nav/portal.h"
#include "Ai/nav.h"

struct CNavData_t;

/**
 * Runs a fresh path search between two nodes.
 * @behavior Calls Portal_ResetSearchState, Route_ClearGoalList, Nav_AddGoalNode for goalKey and
 * Route_SearchPathByKey from startKey. The graph's result field is written only if the goal is reached.
 * @param graph Navigation graph to search.
 * @param startKey Node to start from. MUST name a search node.
 * @param goalKey Node to reach. MUST name a search node.
 * @hazard result is not cleared first, so after a failed search it still holds the earlier value.
 */
void Route_SearchSingleGoalPath(void *graph, s32 startKey, s32 goalKey) {
    Portal_ResetSearchState(graph);
    Route_ClearGoalList((s32) graph);
    Nav_AddGoalNode(graph, goalKey);
    Route_SearchPathByKey(graph, startKey);
}

/**
 * Runs the path search toward the current goal list from a node given by key.
 * @behavior Finds the search node with that key and calls Portal_SearchPath, which updates node costs and parents
 * and writes the reached goal to the graph's result field.
 * @param graph Navigation graph with goals already added.
 * @param key Start node key. MUST name a search node.
 * @hazard A key with no search node passes null to Portal_SearchPath, which dereferences it.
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
 * Extracts the first steps of the found path from the parent links of the search nodes.
 * @behavior Fills output with -1, then walks back from the graph's result node and leaves in output the nodes after
 * the start node in walking order, keeping only the first count of them. A result with no parent is stored alone.
 * @param owner Navigation graph holding the search nodes and result.
 * @param output Array of at least count entries.
 * @param count Capacity of output, at least 1.
 * @hazard A result that names no search node (such as -1 after a failed search) dereferences a null pointer.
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
 * Reads the precomputed relation between two navigation nodes.
 * @behavior Returns the first byte of the links record at sourceNode * m_nNavNodes + destinationNode.
 * @param relationTable Navigation graph with the node by node link table.
 * @param sourceNode Source node index.
 * @param destinationNode Destination node index.
 * @return The relation byte; 0 means the pair is unrelated.
 * @hazard Neither index is range checked.
 */
s32 Route_GetRouteRelation(void *relationTable, s32 sourceNode, s32 destinationNode) {
    CNavData *table = relationTable;
    NavigationBuffer *bytes = table->links;
    s32 index = (sourceNode * table->m_nNavNodes + destinationNode) * bytes->stride;
    return *(index + bytes->data);
}

/**
 * Empties the goal list of the path search.
 * @behavior Sets all 64 entries of m_nGoalList to -1. The goal fields of the search nodes are not touched.
 * @param cNavData Address of the navigation graph.
 */
void Route_ClearGoalList(s32 cNavData) {
    CNavData *graph = (CNavData *)cNavData;
    s32 i;
    s32 value = -1;
    for (i = 63; i >= 0; i--) {
        graph->m_nGoalList[i] = value;
    }
}
