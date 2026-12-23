<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Instance/Statinst/statinst.md) | [Up](../../../Home.md) | [Next](Polycol/polycol_tracegeometry.md)

# instcol_layouts

Source: `Include/Engine/Unicol/instcol_layouts.h`

## Data

### struct HitOwner

```c
struct HitOwner
```

View of the owner of an instance hit test.

Behavior:

- Exposes the kind byte, the position, the rule table and the target actor at their offsets.

### struct HitSelf

```c
struct HitSelf
```

View of the instance whose hit is tested.

Behavior:

- Exposes the owner, the hit state, the bounding box and the range at their offsets.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [instcol](../../../Source/Engine/Unicol/instcol.md)
- Related Blobs: none
