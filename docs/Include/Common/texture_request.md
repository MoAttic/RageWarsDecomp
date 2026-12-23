<!-- cakeunbake:generated, do not edit by hand -->

[Prev](texture.md) | [Up](../../Home.md) | [Next](timing_world.md)

# texture_request

Source: `Include/Common/texture_request.h`

## Data

None.

## Functions

### rw_request_texture

```c
static __inline__ void *rw_request_texture(s32 *resource, s32 variation, s32 wait);
```

Requests the texture resource of a bank and variation from the cache, optionally waiting for it. The us-rev1 build skips the palette offset when the variation bypass is on.

Parameters:

- `resource`: Bank resource pair of id and size.
- `variation`: Texture variation index.
- `wait`: Nonzero to wait for the load.

Returns: The requested resource pointer.

### rw_request_texture_sync

```c
static __inline__ void **rw_request_texture_sync(s32 *resource, s32 variation);
```

Requests a texture resource of a bank and variation and waits for the load.

Parameters:

- `resource`: Bank resource pair of id and size.
- `variation`: Texture variation index.

Returns: The loaded resource pointer.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [instcol](../../Source/Engine/Unicol/instcol.md), [tengine](../../Source/Engine/tengine.md), [textload](../../Source/Engine/textload.md), [volume](../../Source/Engine/volume.md), [track](../../Source/Menu/track.md)
- Related Blobs: none
