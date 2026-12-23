<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio_chooseweightedsoundvariant.md) | [Up](../../Home.md) | [Next](list_and_channel_views.md)

# externs

Source: `Include/Audio/externs.h`

## Data

None.

## Functions

### release

```c
static __inline__ void release(struct SlotCC *slot);
```

Releases a sound slot: marks it active and clears its flag, then when its key differs from the owner's key stops the owner's sound for that slot's sample and marks the slot state -1.

Parameters:

- `slot`: Sound slot to release.

---

## Related

- Uses: [audio_voice_slots](../Common/audio_voice_slots.md), [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md)
- Used By: [channel](../../Source/Engine/Audio/channel.md)
- Related Blobs: none
