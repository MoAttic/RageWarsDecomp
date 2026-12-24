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

Dispatch callback that unpacks a loaded resource request on the load worker.

Behavior:

- Passes the request handle to Ppdecom_UnpackResource without retaining an uncompressed source, which may allocate a new block and release the loaded one. The result is discarded.

Parameters:

- `argument`: Dispatch argument, unused.
- `request`: Resource handle of the loaded request, carried as an integer.

### Ppdecom_UnpackResource

```c
s32 Ppdecom_UnpackResource(void **handle, s32 retainUncompressed);
```

Pointer hazard: When the allocation fails the handle is still replaced, with a null block, so the loaded payload is released and the handle MUST NOT be dereferenced.

Unpacks or copies a loaded resource into a new block and installs it in its handle.

Behavior:

- A payload that starts with the RNC magic is decoded with method 1 or 2 into a new block of its decoded byte count. Another payload is copied byte for byte into a new block, or left untouched when retainUncompressed is nonzero. Except in that last case the handle is replaced through Cache_ReplaceResourceBlock, which releases the old node.

Parameters:

- `handle`: Resource handle, pointing at the loaded payload.
- `retainUncompressed`: Nonzero allocates the decoded block pinned and keeps an uncompressed payload as is.

Returns: 1 on success, 0 when no block could be allocated.

Note: An RNC method other than 1 or 2 decodes nothing, yet the new block is installed and 1 is returned.

---

## Related

- Uses: [particle_spawninterpolatedtrail](../../Include/Render/particle_spawninterpolatedtrail.md)
- Used By: none
- Related Blobs: none
