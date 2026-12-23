<!-- cakeunbake:generated, do not edit by hand -->

[Prev](playersettings.md) | [Up](../../Home.md) | [Next](scroll.md)

# scene_resource_preview_and_collision_views

Source: `Include/Menu/scene_resource_preview_and_collision_views.h`

## Data

### struct LevelBlock

```c
struct LevelBlock
```

The resource header is followed by count input records or runtime actors.

Behavior:

- Holds the actors of a level resource with their count and total size, which scene loading walks to place objects.

### struct Node_Items_FindPlacedObjectsByKey

```c
struct Node_Items_FindPlacedObjectsByKey
```

A search record of the placed object lookup with an index and two links.

Behavior:

- Carries the position of the lookup and the two links it follows when it searches placed objects by key.

### struct CollisionBuildHeader

```c
struct CollisionBuildHeader
```

The header of a collision build resource with a count and five section offsets.

Behavior:

- Tells the collision build where each list of the resource starts.

### struct CollisionBuildList

```c
struct CollisionBuildList
```

A list of collision faces with its kind and count.

Behavior:

- Gives the collision build the faces of one section of the resource.

### struct CollisionBuildMeshHandle

```c
struct CollisionBuildMeshHandle
```

A mesh handle seen either as a cache resource node or as a data pointer with size, reference count and flags.

Behavior:

- Lets the collision build hold a collision mesh in the resource cache and track how many users it has.

### struct CollisionBuildVertexList

```c
struct CollisionBuildVertexList
```

A list of collision vertices with its kind and count.

Behavior:

- Gives the collision build the vertices that its triangles index.

### struct CollisionBuildTriangleList

```c
struct CollisionBuildTriangleList
```

A list of collision triangles with its kind and count.

Behavior:

- Gives the collision build the triangles it assembles into collision geometry.

## Functions

None.

---

## Related

- Uses: [gameplay_camera](../Common/gameplay_camera.md), [level_actor](../Common/level_actor.md), [objb](../Common/objb.md), [packed](../Common/packed.md), [sharedplayer](../Common/sharedplayer.md), [types](../types.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [pool](../../Source/Menu/Items/pool.md)
- Related Blobs: none
