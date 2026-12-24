<!-- cakeunbake:generated, do not edit by hand -->

[Prev](packed.md) | [Up](../../Home.md) | [Next](pak_enter_player_options.md)

# packedmeshmaterial

Source: `Include/Common/packedmeshmaterial.h`

## Data

### struct CROMSection

```c
struct CROMSection
```

Section zero of a packed mesh material, named after the original CROMSection record.

Behavior:

- Rumble_ExpandMeshMaterial MUST expand it into a MeshMaterial.

### struct MeshMaterial

```c
struct MeshMaterial
```

Runtime material of a mesh, named after the original CGameSection record.

Behavior:

- Drawing reads its flags, render mode, texture and colors to set the graphics state.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [particle_spawninterpolatedtrail](../Render/particle_spawninterpolatedtrail.md), [geometry](../../Source/Engine/geometry.md), [mattable](../../Source/Engine/mattable.md)
- Related Blobs: none
