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

Returns the high half of a float.

Behavior:

- Keeps the sign, exponent and top mantissa bits and drops the low half.

Parameters:

- `value`: float to read.

Returns: the top 16 bits of the float.

### Menu_ExpandFloatHighWord

```c
f32 Menu_ExpandFloatHighWord(s32 value);
```

Rebuilds a float from its high half.

Behavior:

- Reverses Menu_GetFloatHighWord up to the lost low bits.

Parameters:

- `value`: the top 16 bits of a float.

Returns: the float with a zero low half.

### Menu_ExpandFloatHighWord

```c
float Menu_ExpandFloatHighWord(int floatHighBits);
```

Rebuilds a float from its high half.

Behavior:

- Reverses Menu_GetFloatHighWord up to the lost low bits.

Parameters:

- `floatHighBits`: the top 16 bits of a float.

Returns: the float with a zero low half.

---

## Related

- Uses: [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
