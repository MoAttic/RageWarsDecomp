<!-- cakeunbake:generated, do not edit by hand -->

[Prev](data_overlay_sn_records.md) | [Up](../Home.md) | [Next](pickup_layouts.md)

# frontend_symbols

Source: `Include/frontend_symbols.h`

## Data

### struct CollisionInfoSlot

```c
struct CollisionInfoSlot
```

One 32-byte collision slot: the 28-byte collision response followed by 4 bytes the setup table never reads.

Behavior:

- The setup table keeps each collision response in a 32 byte slot, and the last four bytes are never read.

## Functions

None.

---

## Related

- Uses: [ccollisioninfo2_t](Common/ccollisioninfo2_t.md), [types](types.md), [gobjinst](../Source/Engine/Instance/gobjinst.md), [lighting](../Source/Engine/lighting.md)
- Used By: [frontend_address_symbols](Frontend/frontend_address_symbols.md), [frontend_encoded_words](../Source/Data/frontend_encoded_words.md), [frontend_stale_tag_text](../Source/Data/frontend_stale_tag_text.md)
- Related Blobs: none
