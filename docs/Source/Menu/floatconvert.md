<!-- cakeunbake:generated, do not edit by hand -->

[Prev](extraoptions.md) | [Up](../../Home.md) | [Next](gfx.md)

# floatconvert

Source: `Source/Menu/floatconvert.c`

## Data

### struct FloatBits

```c
struct FloatBits
```

No docblock yet.

## Functions

### Menu_GetFloatHighWord

```c
unsigned short Menu_GetFloatHighWord(float value);
```

Packs a float into 16 bits by keeping the upper half of its bit pattern.

Behavior:

- Reads only; the low 16 mantissa bits are dropped.

Parameters:

- `value`: Float to pack.

Returns: Sign, exponent and top 7 mantissa bits of value.

### Menu_ExpandFloatHighWord

```c
f32 Menu_ExpandFloatHighWord(s32 value);
```

Unpacks a float stored as the upper half of its bit pattern.

Behavior:

- Has no side effects.

Parameters:

- `value`: Packed value; only the low 16 bits matter.

Returns: The float whose upper half is value and whose lower half is zero.

### Menu_ExpandFloatHighWord

```c
float Menu_ExpandFloatHighWord(int floatHighBits);
```

Unpacks a float stored as the upper half of its bit pattern.

Behavior:

- Has no side effects.

Parameters:

- `floatHighBits`: Packed value; only the low 16 bits matter.

Returns: The float whose upper half is floatHighBits and whose lower half is zero.

---

## Related

- Uses: [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
