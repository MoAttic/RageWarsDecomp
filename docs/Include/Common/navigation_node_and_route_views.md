<!-- cakeunbake:generated, do not edit by hand -->

[Prev](navigation_graph.md) | [Up](../../Home.md) | [Next](note_state.md)

# navigation_node_and_route_views

Source: `Include/Common/navigation_node_and_route_views.h`

## Data

### struct NavigationPackedFlags

```c
struct NavigationPackedFlags
```

No docblock yet.

Behavior:

- Overlays the packed navigation attribute word as a full 32 bit value or as its high half.

### struct NavigationNodeFlagsView

```c
struct NavigationNodeFlagsView
```

No docblock yet.

Behavior:

- Views a navigation node and exposes its packed flags at offset 0xC.

### struct NavigationPlatform

```c
struct NavigationPlatform
```

No docblock yet.

Behavior:

- Views a moving platform that navigation routes use, with its position, motion resource, object id and motion state.

### struct PlatformRoute

```c
struct PlatformRoute
```

No docblock yet.

Behavior:

- Holds the header of a platform route with a reserved halfword and the route entry count.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [navigation_graph](navigation_graph.md), [rec](rec.md), [types](../types.md)
- Used By: [farthest](../Ai/Nav/farthest.md), [searchnode](../Ai/Nav/searchnode.md), [navigation_actor_search_views](navigation_actor_search_views.md), [self](self.md), [actionai](../../Source/Ai/Devices/actionai.md), [engine_link_unit_scale_floats](../../Source/Data/Engine/engine_link_unit_scale_floats.md), [g_miniguntext_words](../../Source/Data/Engine/g_miniguntext_words.md), [trigger_links](../../Source/Engine/trigger_links.md)
- Related Blobs: none
