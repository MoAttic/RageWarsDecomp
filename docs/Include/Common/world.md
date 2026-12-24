<!-- cakeunbake:generated, do not edit by hand -->

[Prev](widget_tree.md) | [Up](../../Home.md) | [Next](worldsortentry.md)

# world

Source: `Include/Common/world.h`

## Data

### struct BitReader

```c
struct BitReader
```

No docblock yet.

Behavior:

- Bit stream reader holding a data pointer and the current bit position.

### struct ResourceBitGrid

```c
struct ResourceBitGrid
```

No docblock yet.

Behavior:

- Region grid state of 0x25C bytes filled by Visdata_DecodeRegionGrid. It holds a bit reader, the grid origin, the last cell lookup and one signed code per cell of a 17x17 grid.

### struct WorldTrigger

```c
struct WorldTrigger
```

No docblock yet.

Behavior:

- World trigger record with coordinates, lifetime, flags, kind, state, mode and the visibility group bit index.

### struct SceneResourceSixWordRecord

```c
struct SceneResourceSixWordRecord
```

No docblock yet.

Behavior:

- Scene grid configuration record with an x and z origin, an x and z cell size and column and row counts.

### struct WorldSectorExtent

```c
struct WorldSectorExtent
```

No docblock yet.

Behavior:

- World sector extent holding minimum and maximum x and z bounds and a flag that the streamed cell exists.

### struct WorldSector

```c
struct WorldSector
```

No docblock yet.

Behavior:

- World sector entry with a cache resource node, a pointer to its extent and streamed cell grid coordinates.

### struct SimpleModelHeader

```c
struct SimpleModelHeader
```

No docblock yet.

Behavior:

- Seven words copied from a simple model pack header by Scene_CopySimpleModelHeader.

### struct CActiveLink

```c
struct CActiveLink
```

No docblock yet.

Behavior:

- One trigger timer slot holding the trigger and its remaining lifetime. Scene_QueueTriggerTimer moves it from the world free list to the active list.

### struct Shared_World

```c
struct Shared_World
```

No docblock yet.

Behavior:

- Global world state holding scene resources, actor lists, trigger timers, sectors, particles and lighting. It also tracks level selection, preview and visibility data.

## Functions

None.

---

## Related

- Uses: [effect_slot_pool](effect_slot_pool.md), [navigation_graph](navigation_graph.md), [Include/Common/results](results.md), [scene_switch](scene_switch.md), [shared_particleinstance](shared_particleinstance.md), [sharedplayer](sharedplayer.md), [ovlgame_initializedynamiclightpool](../Ovlgame/ovlgame_initializedynamiclightpool.md), [types](../types.md), [map](../../Source/Engine/map.md)
- Used By: [animation_pool](animation_pool.md), [colorentry](colorentry.md), [game_session](game_session.md), [Include/Common/level](level.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [scene_dispatchandrecyclequeuedtriggers](../Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [scene_updateanddrawworld](../Scene/scene_updateanddrawworld.md), [actionai](../../Source/Ai/Devices/actionai.md), [actionhit](../../Source/Ai/Devices/actionhit.md), [damageai](../../Source/Ai/Devices/damageai.md), [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [playermatrix](../../Source/Ai/Devices/playermatrix.md), [spawnai](../../Source/Ai/Devices/spawnai.md), [turretai](../../Source/Ai/Enemies/turretai.md), [instcol](../../Source/Engine/Unicol/instcol.md), [link](../../Source/Engine/link.md), [Source/Engine/scene](../../Source/Engine/scene.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md)
- Related Blobs: none
