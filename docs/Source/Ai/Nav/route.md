<!-- cakeunbake:generated, do not edit by hand -->

[Prev](reselect.md) | [Up](../../../Home.md) | [Next](targetfollow.md)

# route

Source: `Source/Ai/Nav/route.c`

## Data

None.

## Functions

### Route_SearchSingleGoalPath

```c
void Route_SearchSingleGoalPath(void *graph, s32 startKey, s32 goalKey);
```

Pointer hazard: result is not cleared first, so after a failed search it still holds the earlier value.

Runs a fresh path search between two nodes.

Behavior:

- Calls Portal_ResetSearchState, Route_ClearGoalList, Nav_AddGoalNode for goalKey and Route_SearchPathByKey from startKey. The graph's result field is written only if the goal is reached.

Parameters:

- `graph`: Navigation graph to search.
- `startKey`: Node to start from. MUST name a search node.
- `goalKey`: Node to reach. MUST name a search node.

### Route_SearchPathByKey

```c
void Route_SearchPathByKey(void *graph, s32 key);
```

Pointer hazard: A key with no search node passes null to Portal_SearchPath, which dereferences it.

Runs the path search toward the current goal list from a node given by key.

Behavior:

- Finds the search node with that key and calls Portal_SearchPath, which updates node costs and parents and writes the reached goal to the graph's result field.

Parameters:

- `graph`: Navigation graph with goals already added.
- `key`: Start node key. MUST name a search node.

### Route_ReconstructSearchPath

```c
void Route_ReconstructSearchPath(char *owner, s32 *output, s32 count);
```

Pointer hazard: A result that names no search node (such as -1 after a failed search) dereferences a null pointer.

Extracts the first steps of the found path from the parent links of the search nodes.

Behavior:

- Fills output with -1, then walks back from the graph's result node and leaves in output the nodes after the start node in walking order, keeping only the first count of them. A result with no parent is stored alone.

Parameters:

- `owner`: Navigation graph holding the search nodes and result.
- `output`: Array of at least count entries.
- `count`: Capacity of output, at least 1.

### Route_GetRouteRelation

```c
s32 Route_GetRouteRelation(void *relationTable, s32 sourceNode, s32 destinationNode);
```

Pointer hazard: Neither index is range checked.

Reads the precomputed relation between two navigation nodes.

Behavior:

- Returns the first byte of the links record at sourceNode * m_nNavNodes + destinationNode.

Parameters:

- `relationTable`: Navigation graph with the node by node link table.
- `sourceNode`: Source node index.
- `destinationNode`: Destination node index.

Returns: The relation byte; 0 means the pair is unrelated.

### Route_ClearGoalList

```c
void Route_ClearGoalList(s32 cNavData);
```

Empties the goal list of the path search.

Behavior:

- Sets all 64 entries of m_nGoalList to -1. The goal fields of the search nodes are not touched.

Parameters:

- `cNavData`: Address of the navigation graph.

---

## Related

- Uses: [navigation_node_and_route_views](../../../Include/Common/navigation_node_and_route_views.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
