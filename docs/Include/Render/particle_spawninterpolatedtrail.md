<!-- cakeunbake:generated, do not edit by hand -->

[Prev](movingai.md) | [Up](../../Home.md) | [Next](player_controller_reset_views.md)

# particle_spawninterpolatedtrail

Source: `Include/Render/particle_spawninterpolatedtrail.h`

## Data

### struct ResourcePayloadSize

```c
struct ResourcePayloadSize
```

Resource payload and its size.

Behavior:

- Particle code reads the payload pointer and its byte count through this layout.

### struct RncHeader

```c
struct RncHeader
```

Header of a Rob Northen compressed resource.

Behavior:

- The loader reads the method, the decoded size and the packed size of a compressed resource through this layout, and the packed stream starts at the payload byte.

## Functions

None.

---

## Related

- Uses: [packedmeshmaterial](../Common/packedmeshmaterial.md), [sharedplayer](../Common/sharedplayer.md)
- Used By: [portal](../../Source/Ai/Nav/portal.md), [ppdecom](../../Source/Engine/ppdecom.md)
- Related Blobs: none
