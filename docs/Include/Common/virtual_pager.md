<!-- cakeunbake:generated, do not edit by hand -->

[Prev](vector4f.md) | [Up](../../Home.md) | [Next](weapon_marker_and_profile_views.md)

# virtual_pager

Source: `Include/Common/virtual_pager.h`

## Data

### struct PagerSlotLookupStorage

```c
struct PagerSlotLookupStorage
```

No docblock yet.

Behavior:

- Pager slot lookup storage viewed as 4096 raw mark bytes or as two 96 byte slot index tables at offsets 0x3CF and 0x3D0.

### struct ResourcePageMapping

```c
struct ResourcePageMapping
```

No docblock yet.

Behavior:

- Resource page mapping node linked to next and previous nodes, with a resource id, an index and slot pair and an age.

### struct Region

```c
struct Region
```

No docblock yet.

Behavior:

- Pager region node with a next link, a start page, a page count, a 4096 byte page source pointer and a page map pointer.

### struct Channels

```c
struct Channels
```

No docblock yet.

Behavior:

- Opaque 0x1C byte channel block with no fields accessed by name.

### struct SlotVirtualInitializePagerEuroExtended

```c
struct SlotVirtualInitializePagerEuroExtended
```

No docblock yet.

Behavior:

- Pager slot entry viewed either as raw words with an index byte or as a resource page mapping chain node.

### struct PagerCounters

```c
struct PagerCounters
```

No docblock yet.

Behavior:

- First 0x20 bytes of the resource pager state holding request, miss and last address statistics, copied out whole by Vhandler_GetPagerCounters.

### struct NodeVirtualFindRegionForPage

```c
struct NodeVirtualFindRegionForPage
```

No docblock yet.

Behavior:

- Free region list node with a next link, a first page number and a page count.

### struct NodeVirtualAcquireRecycledPage

```c
struct NodeVirtualAcquireRecycledPage
```

No docblock yet.

Behavior:

- Recycled page list node with a next link, a start page, a size and a data pointer.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [sky_postscreenmessage](../Sched/sky_postscreenmessage.md), [vhandler](../../Source/Engine/Virtual/vhandler.md)
- Related Blobs: none
