<!-- cakeunbake:generated, do not edit by hand -->

[Prev](map.md) | [Up](../../Home.md) | [Next](particle.md)

# mattable

Source: `Source/Engine/mattable.c`

## Data

### struct MattableRandomRangeConstants

```c
struct MattableRandomRangeConstants (typedef __attribute__)
```

No docblock yet.

## Functions

### Rumble_ExpandMeshMaterial

```c
void Rumble_ExpandMeshMaterial(MeshMaterial *dstData, CROMSection *section);
```

Expands a stored material record into a mesh material.

Behavior:

- Copies the flags, both colors, size and mode. The render mode is doubled, with bit 0 set when flag 0x40 is on. A texture id of -1 clears the texture, any other id is located through Textload_LocateTextureResource.

Parameters:

- `dstData`: Mesh material to fill.
- `section`: Stored material record.

### Rumble_SamplePackedFloatRange

```c
f32 Rumble_SamplePackedFloatRange(PackedFloatRange packedRange);
```

Samples a value from a packed float range.

Behavior:

- The low half is the high 16 bits of the base float and the high half is the high 16 bits of the spread float. A zero spread returns the base. Otherwise it advances the primary random seed and returns the base plus a random fraction of the spread.

Parameters:

- `packedRange`: Base and spread halves packed in one word.

Returns: The base, or the base plus a random share of the spread.

---

## Related

- Uses: [packedmeshmaterial](../../Include/Common/packedmeshmaterial.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
