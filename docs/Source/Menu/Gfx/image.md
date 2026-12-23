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

Converts a floating point matrix to the RSP fixed point layout in a 64 byte frame heap block and appends a G_MTX command that points at it to the display list.

Behavior:

- Queues the matrix for the RSP, so the following draws use it. The block comes from the frame heap and lives for the frame.

Parameters:

- `source`: the floating point matrix handed to guMtxF2L

Note: The block holds sixteen 16.16 fixed point values with the 16 integer halves first and the 16 fraction halves after them. The command words are stored as 0xDA380003 and the block address in big endian order, the order the VR4300 and the RSP both read.

### Image_SwizzleImage

```c
void Image_SwizzleImage(SwizzledImageView *image);
```

Rewrites the pixel rows of an image in place so a G_LOADBLOCK upload fills texture memory in the order the texture unit samples it. It does nothing while g_imageSwizzleEnabled is zero or when the image has no width or height.

Behavior:

- Reorders the pixel rows of the image so a texture block load fills texture memory correctly. The image data changes in place.

Parameters:

- `image`: the image whose pixel rows are rewritten

Note: G_LOADBLOCK copies the image as one linear run of 64 bit words and relies on its dxt value to swap the two 32 bit halves of every word on odd rows. G_LOADTILE loads a rectangle row by row and needs no such swap. Here the swap is baked into the data instead: even rows keep their order and odd rows swap the two big endian 32 bit words of each 8 byte group.
Note: The row length in 8 byte groups is width / 16 for 4 bit pixels, width / 8 for 8 bit pixels and width / 4 for 16 bit pixels, as reported by Frontend_GetImagePixelType. Any other depth gives zero groups and leaves the image unchanged. A width that is not a multiple of the group size loses the remainder to the integer division.

### Image_ResetImage

```c
void Image_ResetImage(void *image);
```

Clears an owned image through Frontend_ClearOwnedImage.

Behavior:

- Returns an owned image to its cleared state.

Parameters:

- `image`: the address of the owned image, passed as a plain pointer by the archive loader

Note: The pointer is cast to an int because the archive loader forwards a raw address.

### Image_ReleaseImage

```c
void Image_ReleaseImage(struct OwnedImage *image);
```

Releases the pixel and palette buffers of an owned image through Frontend_ReleaseOwnedImageBuffers.

Behavior:

- Frees the pixel and palette memory that the image owns.

Parameters:

- `image`: the owned image whose buffers are released

---

## Related

- Uses: [text_render](../../../Include/Frontend/text_render.md), [image_and_display_command_views](../../../Include/Menu/image_and_display_command_views.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
