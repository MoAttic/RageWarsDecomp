<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Instance/insthdr_layouts.md) | [Up](../../../Home.md) | [Next](Polycol/polycol_tracegeometry.md)

# instcol_layouts

Source: `Include/Engine/Unicol/instcol_layouts.h`

## Data

### struct HitSelf

```c
struct HitSelf
```

The contact ray of a projectile, as InstCol_ProcessEntityContacts receives it from the collision dispatch.

Behavior:

- Holds one BoxContactRay whose projectile is a particle. The ray supplies the response settings, the bounds of the move and the fraction of the nearest hit so far.

Invariants:

- Starts at the first byte of the BoxContactRay, so both pointers address the same record.

## Functions

None.

---

## Related

- Uses: [box_contact](../../Common/box_contact.md), [types](../../types.md)
- Used By: [instcol](../../../Source/Engine/Unicol/instcol.md)
- Related Blobs: none
