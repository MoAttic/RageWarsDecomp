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

Sets up a double buffered pool of identity matrices for the two lighting buffers.

Behavior:

- Stores entries and count / 2 in batch, writes an identity matrix to every entry, and calls Map_ResetFramePool, which sets the remaining count and next block for g_lightingBufferIndex.

Parameters:

- `batch`: Allocator record of four words (base, blocks per buffer, remaining, next). MUST be that large, although only base and half are declared in EntryBlock.
- `entries`: Array of 64 byte matrices. MUST hold count matrices.
- `count`: Number of matrices; half of it is given to each lighting buffer.

### Batch_InitSlotPool

```c
void Batch_InitSlotPool(struct EffectSystem *pool, s32 owner);
```

Initializes the particle pool of an effect system and the shared geometry that particles are drawn with.

Behavior:

- Resets all 128 particles and puts them on pool->free, empties pool->groups and the three pool->lists, and zeroes pool->last. Also prepares g_particleActorDefinition's animation state, fills the four white quad vertices of g_particleSpriteVertices and builds a pi/2 pitch matrix in g_particlePitchMatrixScratch.

Parameters:

- `pool`: Effect system to initialize. MUST be valid.
- `owner`: Word stored in pool->resource.

---

## Related

- Uses: [runtime_declarations](../../../Include/Common/runtime_declarations.md)
- Used By: none
- Related Blobs: none
