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

Resets the search state and goal list, adds the goal node and searches a path from the start key.

Behavior:

- A fresh search runs from the start node to a single goal.

Parameters:

- `graph`: Navigation graph to search.
- `startKey`: Key of the start node.
- `goalKey`: Key of the goal node.

### Route_SearchPathByKey

```c
void Route_SearchPathByKey(void *graph, s32 key);
```

Finds the search node with the key in the graph's list and starts the portal path search from it.

Behavior:

- A path search starts from the node with the given key.

Parameters:

- `graph`: Navigation graph whose search node list is read.
- `key`: Key of the node to start from.

### Route_ReconstructSearchPath

```c
void Route_ReconstructSearchPath(char *owner, s32 *output, s32 count);
```

Rebuilds the found path into the output array by following the parent links back from the result node.

Behavior:

- The caller gets the found route as a list of nodes in walking order.

Parameters:

- `owner`: Navigation graph holding the search nodes and result key.
- `output`: Array that receives the path keys, filled with -1 first.
- `count`: Capacity of the output array.

### Route_GetRouteRelation

```c
s32 Route_GetRouteRelation(void *relationTable, s32 sourceNode, s32 destinationNode);
```

Reads the link table byte for the pair of nodes.

Behavior:

- The caller learns how two nodes relate in the link table.

Parameters:

- `relationTable`: Navigation graph with the link table.
- `sourceNode`: Index of the source node.
- `destinationNode`: Index of the destination node.

Returns: The relation byte.

### Route_ClearGoalList

```c
void Route_ClearGoalList(s32 cNavData);
```

Sets all 64 goal list entries of the navigation graph to -1.

Behavior:

- The graph has no goals, so the next search must add its own.

Parameters:

- `cNavData`: Address of the navigation graph.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
