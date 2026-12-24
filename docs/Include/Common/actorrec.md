<!-- cakeunbake:generated, do not edit by hand -->

[Prev](actor_header.md) | [Up](../../Home.md) | [Next](actorresourceheader.md)

# actorrec

Source: `Include/Common/actorrec.h`

## Data

### struct ObjNavComputeScaledPointCentroid

```c
struct ObjNavComputeScaledPointCentroid
```

The brain as the detour centroid step sees it.

Behavior:

- The step MUST average the candidate directions into the aim point.

### struct SelectionNavAppendDirectionalRouteStage

```c
struct SelectionNavAppendDirectionalRouteStage
```

The brain as the detour scoring and splicing steps see it.

Behavior:

- Scoring MUST finish before a leg is spliced into the route.

### struct ActorRec

```c
struct ActorRec
```

The brain as the ballistic pitch solver sees it.

Behavior:

- The solver MUST keep its state here between calls.

### struct ObjNavFindSpecialLinkedCandidate

```c
struct ObjNavFindSpecialLinkedCandidate
```

The brain as the detour node search sees it.

Behavior:

- The search MUST test the four queued nodes in order.

### struct BallisticResourceKeys

```c
struct BallisticResourceKeys
```

No docblock yet.

Behavior:

- Ballistic resource section returned by SetN64_GetPackSection for selector 1. Holds a tag, a count and the array of resource keys.

### struct BallisticResourceRecords

```c
struct BallisticResourceRecords
```

No docblock yet.

Behavior:

- Ballistic resource section returned by SetN64_GetPackSection for selector 2. Holds a tag, a count and the array of particle descriptors.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [brain](brain.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [widget_records](../Menu/widget_records.md), [types](../types.md)
- Used By: [reselect](../../Source/Ai/Nav/reselect.md)
- Related Blobs: none
