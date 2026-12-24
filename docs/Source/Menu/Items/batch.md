<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Gfx/printf.md) | [Up](../../../Home.md) | [Next](character.md)

# batch

Source: `Source/Menu/Items/batch.c`

## Data

### struct EntryBlock

```c
struct EntryBlock
```

No docblock yet.

## Functions

### Batch_InitEntryBatch

```c
void Batch_InitEntryBatch(EntryBlock *batch, s32 *entries, s32 count);
```

Sets up a batch of identity matrices.

Behavior:

- Fills every entry with an identity matrix, records the block with half its count, and resets the frame pool for the batch.

Parameters:

- `batch`: batch record that remembers the block.
- `entries`: first of the 64 byte matrix entries.
- `count`: number of entries.

### Batch_InitSlotPool

```c
void Batch_InitSlotPool(struct EffectSystem *pool, s32 owner);
```

Prepares the particle pool of an effect system.

Behavior:

- Leaves all 128 particle slots free, with the live and group lists empty, and builds the shared white unit quad and quarter turn matrix that every particle draws with.

Parameters:

- `pool`: effect system that owns the particles.
- `owner`: owner word to record.

---

## Related

- Uses: [runtime_declarations](../../../Include/Common/runtime_declarations.md)
- Used By: none
- Related Blobs: none
