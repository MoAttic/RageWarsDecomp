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

No docblock yet.

### Route_SearchPathByKey

```c
void Route_SearchPathByKey(void *graph, s32 key);
```

Find a keyed node in the object's list and pass it to Portal_SearchPath.

### Route_ReconstructSearchPath

```c
void Route_ReconstructSearchPath(char *owner, s32 *output, s32 count);
```

No docblock yet.

### Route_GetRouteRelation

```c
s32 Route_GetRouteRelation(void *relationTable, s32 sourceNode, s32 destinationNode);
```

No docblock yet.

### Route_ClearGoalList

```c
void Route_ClearGoalList(s32 cNavData);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
