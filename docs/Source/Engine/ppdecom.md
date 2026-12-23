<!-- cakeunbake:generated, do not edit by hand -->

[Prev](particle.md) | [Up](../../Home.md) | [Next](resource_sort.md)

# ppdecom

Source: `Source/Engine/ppdecom.c`

## Data

None.

## Functions

### CResource_UnpackRequest

```c
void CResource_UnpackRequest(s32 argument, s32 request);
```

Dispatch callback of a resource request.

Behavior:

- Unpacks the loaded request, which is the second argument, without retaining the uncompressed source.

Parameters:

- `argument`: Callback argument, unused.
- `request`: Handle of the loaded request.

### Ppdecom_UnpackResource

```c
s32 Ppdecom_UnpackResource(void **handle, s32 retainUncompressed);
```

Unpacks or copies a loaded resource into an allocated block and installs it.

Behavior:

- A payload that starts with the RNC magic is decoded with method 1 or 2 into a block sized by its decoded byte count. Other payloads are copied byte for byte unless retainUncompressed is set, which leaves them in place. The new block then replaces the old one.

Parameters:

- `handle`: Resource handle, pointing at the loaded payload.
- `retainUncompressed`: Nonzero pins the decoded block and keeps an uncompressed payload as is.

Returns: 1 on success, 0 when no block could be allocated.

---

## Related

- Uses: [particle_spawninterpolatedtrail](../../Include/Render/particle_spawninterpolatedtrail.md)
- Used By: none
- Related Blobs: none
