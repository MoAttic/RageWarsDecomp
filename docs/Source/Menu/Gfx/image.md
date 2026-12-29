<!-- cakeunbake:generated, do not edit by hand -->

[Prev](debug.md) | [Up](../../../Home.md) | [Next](init.md)

# image

Source: `Source/Menu/Gfx/image.c`

## Data

None.

## Functions

### Image_EmitMatrix

```c
void Image_EmitMatrix(void *source);
```

Converts a float matrix to the RSP fixed point layout and appends a G_MTX command for it to the display list.

Behavior:

- Takes a 64 byte frame heap block, converts into it and advances g_displayListCursor by one command (first word 0xDA380003, second the block address). The block is valid only until the frame heap is reset.

Parameters:

- `source`: Float matrix handed to guMtxF2L.

### Image_SwizzleImage

```c
void Image_SwizzleImage(Config *image);
```

Swaps the 32 bit halves of every 8 byte group on odd pixel rows, in place, for G_LOADBLOCK uploads.

Behavior:

- Does nothing while g_imageSwizzleEnabled is zero or width or height is zero. Otherwise rewrites the pixel data; even rows keep their order.

Parameters:

- `image`: Image record: width a, height b and pixel data g.

Note: A G_LOADBLOCK with a nonzero dxt swaps the halves on odd rows itself; here the swap is baked into the data.
Note: A row has width / 16, / 8 or / 4 groups for 4, 8 and 16 bit pixel types; other types give zero groups. The remainder of a width that is not a multiple of the group is dropped.

### Image_ResetImage

```c
void Image_ResetImage(void *image);
```

Zeroes an owned image record without freeing its buffers.

Behavior:

- Calls Frontend_ClearOwnedImage, which clears the 32 byte record.

Parameters:

- `image`: Address of the image record.

### Image_ReleaseImage

```c
void Image_ReleaseImage(struct OwnedImage *image);
```

Frees the pixel and palette buffers an image owns and clears its record.

Behavior:

- Calls Frontend_ReleaseOwnedImageBuffers.

Parameters:

- `image`: Owned image record.

---

## Related

- Uses: [layout](../../../Include/Frontend/layout.md), [text_render](../../../Include/Frontend/text_render.md), [image_and_display_command_views](../../../Include/Menu/image_and_display_command_views.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
