<!-- cakeunbake:generated, do not edit by hand -->

[Prev](animationtriggerdefinition.md) | [Up](../../Home.md) | [Next](archive_chunk_images.md)

# approachlocation

Source: `Include/Common/approachlocation.h`

## Data

None.

## Functions

### approach

```c
static inline void approach(struct LevelActor *actor,struct LevelActor *target,struct LevelActor *referenceActor,CVector3 *posp,s32 *roomp);
```

Finds a position beside a target actor: offsets from the target along the direction away from the reference actor by both actor radii plus the approach margin, then copies the model position at that point.

Parameters:

- `actor`: Actor that approaches.
- `target`: Actor being approached.
- `referenceActor`: Actor that defines the approach direction, or null for a zero direction.
- `posp`: Receives the resulting position.
- `roomp`: Receives the room of the resulting position.

---

## Related

- Uses: [playerai_playerai](../Ai/Playerai/playerai_playerai.md), [level_actor](level_actor.md), [probe](probe.md), [rendersortrecord](rendersortrecord.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [sky_postscaledscreenmessage_data](../Fx/sky_postscaledscreenmessage_data.md), [types](../types.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [weapon_switch_actions](../Weapons/weapon_switch_actions.md), [playerai](../../Source/Ai/playerai.md), [breakable_motion_zeros](../../Source/Data/Engine/breakable_motion_zeros.md), [graphu64_getcachedsurfacenormal](../../Source/Data/Engine/graphu64_getcachedsurfacenormal.md), [instcol](../../Source/Engine/Unicol/instcol.md), [lighting](../../Source/Engine/lighting.md), [visdata_decoderegiongrid](../../Source/Engine/visdata_decoderegiongrid.md)
- Related Blobs: none
