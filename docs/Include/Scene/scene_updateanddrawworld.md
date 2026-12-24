<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Resmgr/resmgr_string_memory.md) | [Up](../../Home.md) | [Next](sceneprimaryactors.md)

# scene_updateanddrawworld

Source: `Include/Scene/scene_updateanddrawworld.h`

## Data

### struct FloorGrid

```c
struct FloorGrid
```

Grid of floor cells.

Behavior:

- The world update reads the stride, cell count and floor cells through this layout.

### struct FloorPolygonTable

```c
struct FloorPolygonTable
```

Counted polygon records in model resource section 2.

Behavior:

- Floor lookups read the polygon records of the model through this table.

### struct Entity

```c
struct Entity
```

A 20 byte load time trigger record, laid out like Trigger with its last byte in use.

Behavior:

- Scene_DispatchEnabledEntityTrigger reads its level bit index and global flag number.

### struct GridAxisSection

```c
struct GridAxisSection
```

One axis of the floor grid.

Behavior:

- Separate pack sections keep their own element types, so the world update reads each axis through this layout.

### struct WorldSectorExtentTable

```c
struct WorldSectorExtentTable
```

Table of world sector extents.

Behavior:

- The world update reads the stride, count and sector extents through this table.

### struct ScenePropSection

```c
struct ScenePropSection
```

Section of scene props.

Behavior:

- The world update reads the stride, count and props through this section.

## Functions

None.

---

## Related

- Uses: [scene_switch](../Common/scene_switch.md), [world](../Common/world.md), [worldsortentry](../Common/worldsortentry.md), [gregion](../../Source/Engine/gregion.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Used By: none
- Related Blobs: none
