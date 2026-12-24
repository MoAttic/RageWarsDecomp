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

Builds a runtime mesh material from its stored ROM record.

Behavior:

- Copies the flags, both RGBA colors, width, height and mode. The render mode is doubled, with bit 0 set when flag 0x40 is on. A texture id of -1 clears the texture pointer; any other id is resolved through Textload_LocateTextureResource, which writes it.

Parameters:

- `dstData`: Mesh material to fill.
- `section`: Stored material record.

### Rumble_SamplePackedFloatRange

```c
f32 Rumble_SamplePackedFloatRange(PackedFloatRange packedRange);
```

Draws a random value from a range packed as two truncated floats.

Behavior:

- Base and spread are the high 16 bits of two floats. A zero spread returns the base without touching the seed. Otherwise it advances the primary random seed and returns the base plus the spread times a random fraction of 0 to 1 (a 15-bit draw times the scale constant).

Parameters:

- `packedRange`: Base and spread halves packed in one word.

Returns: The base, or the base plus a random share of the spread.

---

## Related

- Uses: [packedmeshmaterial](../../Include/Common/packedmeshmaterial.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
