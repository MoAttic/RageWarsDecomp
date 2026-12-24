<!-- cakeunbake:generated, do not edit by hand -->

[Prev](navigation_actor_search_views.md) | [Up](../../Home.md) | [Next](navigation_node_and_route_views.md)

# navigation_graph

Source: `Include/Common/navigation_graph.h`

## Data

### struct NavigationBuffer

```c
struct NavigationBuffer
```

No docblock yet.

Behavior:

- Holds a navigation record table with a runtime stride, a record count and the record bytes.

### struct NavigationPoint

```c
struct NavigationPoint
```

No docblock yet.

Behavior:

- Holds a navigation node position and its ROM attribute word, which has flags in the high half and the object id in the low half. A little-endian host finds the object id at the first halfword address.

### struct NavigationPortal

```c
struct NavigationPortal
```

No docblock yet.

Behavior:

- Holds a portal link between two navigation nodes with a kind byte.

### struct NavigationSearchNode

```c
struct NavigationSearchNode
```

No docblock yet.

Behavior:

- Holds one open list entry of the route search with its cost, estimate and total, parent link, owning object and platform.

### struct CNavData_t

```c
struct CNavData_t (typedef CNavData)
```

No docblock yet.

Behavior:

- Holds the loaded navigation data: node and link buffers, the search node list and a goal list of 64 entries.

## Functions

### navigationRecord

```c
static __inline__ void *navigationRecord(struct NavigationBuffer *table, s32 index);
```

Returns a record of a navigation buffer: the data base plus the index times the runtime stride.

Parameters:

- `table`: Navigation buffer that holds the records.
- `index`: Record index.

Returns: Pointer to the record.

### navigation_attributes

```c
static __inline__ u32 navigation_attributes(const struct NavigationPoint *point);
```

Reads the flags and object id of a point as one 32 bit attribute word.

Parameters:

- `point`: Navigation point to read.

Returns: The packed attribute word.

### navigation_point_flags

```c
static __inline__ u16 navigation_point_flags(const struct NavigationPoint *point);
```

Reads the flags of a navigation point.

Parameters:

- `point`: Navigation point to read.

Returns: The flag bits of the point.

### navigation_point_object_id

```c
static __inline__ u16 navigation_point_object_id(const struct NavigationPoint *point);
```

Reads the object id of a navigation point.

Parameters:

- `point`: Navigation point to read.

Returns: The object id of the point.

### navigation_point_clear_flags

```c
static __inline__ void navigation_point_clear_flags(struct NavigationPoint *point, u16 flags);
```

Clears the given flag bits of a navigation point.

Parameters:

- `point`: Navigation point to change.
- `flags`: Flag bits to clear.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [shared_pickupgoalnode](../Ai/shared_pickupgoalnode.md), [integerstate2c](integerstate2c.md), [navigation_node_and_route_views](navigation_node_and_route_views.md), [world](world.md), [event](../../Source/Menu/Level/event.md), [identifier](../../Source/Menu/identifier.md), [dynlight](../../Source/Ovlgame/dynlight.md), [x_plus](../../Source/Ui/XFiles/x_plus.md), [multi](../../Source/multi.md)
- Related Blobs: none
