<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_load.md) | [Up](../../Home.md) | [Next](pak_profile_prompt_views.md)

# pak_preview_views

Source: `Include/Menu/pak_preview_views.h`

## Data

### struct PakPreview

```c
struct PakPreview
```

The start of a saved snapshot as the pak menu previews it: time, player and world values.

Behavior:

- The pak menu MUST read preview text from the loaded snapshot without changing it.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [snapshot_payload](Pak/snapshot_payload.md), [volume](../../Source/Engine/volume.md)
- Related Blobs: none
