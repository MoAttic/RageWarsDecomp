<!-- cakeunbake:generated, do not edit by hand -->

[Prev](graphics_math.md) | [Up](../../Home.md) | [Next](lighting.md)

# gregion

Source: `Include/Engine/gregion.h`, `Source/Engine/gregion.c`

## Data

### struct Node75

```c
struct Node75
```

Terrain triangle record.

Behavior:

- Holds the flag halfword, the previous, current and next vertex pointers and 16 bytes of data, 0x20 bytes in all.

## Functions

### edge

```c
static inline void edge(CVector3 *out, CVector3 *a, CVector3 *b);
```

Computes the edge between two points.

Parameters:

- `out`: Receives the edge.
- `a`: End point.
- `b`: Start point.

### normalize_copy

```c
static inline void normalize_copy(CVector3 *out, CVector3 *in);
```

Copies a vector and normalizes the copy.

Parameters:

- `out`: Receives the unit vector.
- `in`: Vector to copy.

### Region_GetPolygonUpQuat

```c
CQuatern *Region_GetPolygonUpQuat(CQuatern *out, Triangle *polygon);
```

Gives the rotation that tilts the up axis onto a polygon's unit normal.

Behavior:

- The normal is recomputed from the polygon edges and cached whenever the polygon differs from the last one, and points straight up for no polygon. The result is the half-angle quaternion about up cross normal, the identity when the normal is vertical, and the half-angle sine is recorded in the turret aim sine.

Parameters:

- `out`: Receives the quaternion.
- `polygon`: Polygon whose normal is used, or 0.

Returns: The out pointer.

### Region_GetCachedUpQuat

```c
CQuatern *Region_GetCachedUpQuat(CQuatern *out, Triangle *polygon);
```

Gives the rotation that tilts the up axis onto a polygon's cached surface normal.

Behavior:

- Takes the cached surface normal of the polygon and builds the half-angle quaternion about up cross normal. A vertical normal gives the identity. The half-angle sine is recorded in the turret aim sine.

Parameters:

- `out`: Receives the quaternion.
- `polygon`: Polygon whose normal is used.

Returns: The out pointer.

### Region_TestPolygonSlopeFlag

```c
s32 Region_TestPolygonSlopeFlag(Triangle *polygon);
```

Tells whether a polygon counts as a wall.

Behavior:

- A null polygon is not a wall. Without flag 0x2000 the answer is the polygon's flag 8. With it, the polygon's unit normal is taken, recomputed from its edges and cached whenever the polygon differs from the last one, and the answer is whether the normal's upward component is at most the wall slope threshold.

Parameters:

- `polygon`: Polygon to test.

Returns: Nonzero when the polygon is a wall, otherwise 0.

### Region_ComputePointBounds

```c
void Region_ComputePointBounds(f32 *pointBounds, s32 pointCount, CVector3 *pointCursor);
```

Finds the axis-aligned bounds of a list of points.

Behavior:

- Seeds the six bounds floats with the first point, then folds in the rest. Writes nothing for an empty list.

Parameters:

- `pointBounds`: Receives minimum x, y, z then maximum x, y, z.
- `pointCount`: Number of points.
- `pointCursor`: First point.

### cross_edges

```c
static inline CVector3 *cross_edges(CVector3 *out, Node75 *node);
```

Computes the cross product of a polygon's two edges and keeps it for the last polygon seen. Without a polygon it points up.

Parameters:

- `out`: Receives the product.
- `node`: Polygon node, or null.

Returns: The output address.

### Region_ScaleWordsToFloats

```c
void Region_ScaleWordsToFloats(void *wordStorage);
```

Converts four integer words to floats in place.

Behavior:

- Reads four s32 words and stores each, multiplied by the word to float scale, back over the same storage as an f32.

Parameters:

- `wordStorage`: Four words, converted in place.

### Region_DecodePackedRegion

```c
void Region_DecodePackedRegion(CGameRegion *dst, Packed *src, char *base, int vertexCount, char *extra);
```

Decodes a packed region header into its runtime form.

Behavior:

- Copies the kind, flags and mask. For each of three channels it resolves a 16-byte-scaled offset against base and a 32-byte-scaled offset against extra, leaving the latter null when it is 0xFFFF.

Parameters:

- `dst`: Runtime region to fill.
- `src`: Packed region header.
- `base`: Base address of the first channel offsets.
- `vertexCount`: Number of vertices, not used.
- `extra`: Base address of the second channel offsets.

### Region_IsPointInTriangleXZ

```c
s32 Region_IsPointInTriangleXZ(Node75 *triangle, f32 x, f32 z);
```

Tests whether a point lies inside a triangle when seen from above.

Behavior:

- A null triangle contains every point. Otherwise it checks the point against each of the three edges in the x and z plane and fails when it lies on the negative side of any edge.

Parameters:

- `triangle`: Triangle to test.
- `x`: World x of the point.
- `z`: World z of the point.

Returns: 1 when the point is inside or the triangle is null, otherwise 0.

### Region_GetNodeEdgeCross

```c
CVector3 *Region_GetNodeEdgeCross(CVector3 *out, Node75 *node);
```

Gives the cross product of a path node's two edges.

Behavior:

- Returns the cross product of the node's two edge vectors, cached for the last node seen. A null node gives a vector straight up.

Parameters:

- `out`: Receives the cross product.
- `node`: Path node, or 0.

Returns: The out pointer.

### Region_GetNodeNormal

```c
CVector3 *Region_GetNodeNormal(CVector3 *out, Node75 *node);
```

Gives the unit normal of a path node.

Behavior:

- Returns the normalised cross product of the node's two edges, cached for the last node seen. A null node gives a vector straight up.

Parameters:

- `out`: Receives the unit normal.
- `node`: Path node, or 0.

Returns: The out pointer.

### cross_node_edges

```c
static inline void cross_node_edges(Node75 *node);
```

Computes the cross product of a polygon's two edges into the region's cached vector.

Parameters:

- `node`: Polygon node.

### Region_GetPolygonHeight

```c
f32 Region_GetPolygonHeight(Node75 *node, f32 x, f32 z);
```

Gives the height of a path node's triangle plane at a point.

Behavior:

- A null node gives the missing polygon height. Otherwise it uses the cached edge cross product of the node and solves the plane for the height at (x, z), or returns the mean vertex height when the plane is vertical.

Parameters:

- `node`: Path node, or 0.
- `x`: World x.
- `z`: World z.

Returns: Plane height at the point.

### Region_GetCachedCeilingNormal

```c
CVector3 *Region_GetCachedCeilingNormal(CVector3 *out, Node75 *node);
```

Gives the cross product of a path node's ceiling edges.

Behavior:

- Builds the two edges of the node from the vertex ceiling heights and returns their cross product, cached for the last node seen. A null node gives a vector straight up.

Parameters:

- `out`: Receives the cross product.
- `node`: Path node, or 0.

Returns: The out pointer.

### Region_GetModelBlendByte58

```c
s32 Region_GetModelBlendByte58(s32 modelId);
```

Reads blend byte 58 of a model record.

Behavior:

- Looks the model up by index and returns its byte at offset 58.

Parameters:

- `modelId`: Model index.

Returns: The byte, or 0 when the model record is missing.

### Region_GetModelBlendByte59

```c
s32 Region_GetModelBlendByte59(s32 modelId);
```

Reads blend byte 59 of a model record.

Behavior:

- Looks the model up by index and returns its byte at offset 59.

Parameters:

- `modelId`: Model index.

Returns: The byte, or 0 when the model record is missing.

### Region_GetTriangleEdgeAngle

```c
f32 Region_GetTriangleEdgeAngle(Triangle *triangle, s32 edgeIndex);
```

Gives the direction angle of one triangle edge in the ground plane.

Behavior:

- Takes the edge from vertex edgeIndex to the next vertex and returns the arc cosine of its x share of its horizontal length, negated unless its z change is negative. A zero length edge gives 0.

Parameters:

- `triangle`: Triangle.
- `edgeIndex`: Edge number, 0 to 2.

Returns: Edge angle in radians.

### Region_SetNodeGroupFlag

```c
void Region_SetNodeGroupFlag(struct ModelTreeNode *modelTreeNode);
```

Sets the group flag of a model tree node.

Behavior:

- A node flagged 2 sets flag 4 on itself and the nodes that share its model id. Other nodes are left alone.

Parameters:

- `modelTreeNode`: Model tree node, or 0.

### Region_ClearNodeGroupFlag

```c
void Region_ClearNodeGroupFlag(struct ModelTreeNode *modelTreeNode);
```

Clears the group flag of a model tree node.

Behavior:

- A node flagged 2 clears flag 4 on itself and the nodes that share its model id. Other nodes are left alone.

Parameters:

- `modelTreeNode`: Model tree node, or 0.

### Region_SetNodeGroupHeight

```c
f32 Region_SetNodeGroupHeight(u16 *modelTreeNode, f32 height);
```

Sets the height of a node group's vertices.

Behavior:

- A null node changes nothing. Otherwise it sets the vertex heights of the nodes that share the node's model id.

Parameters:

- `modelTreeNode`: Model tree node, or 0.
- `height`: Height to store.

Returns: The height, or the result of the vertex update.

### Region_MarkMatchingNodes

```c
void Region_MarkMatchingNodes(struct ModelTreeNode *modelTreeNode, u16 matchingModelId);
```

Sets flag 4 on a model tree node and its matching branches.

Behavior:

- When the node's model id matches and flag 4 is clear, it sets the flag and recurses into each of the three branches. Other nodes are left alone.

Parameters:

- `modelTreeNode`: Model tree node.
- `matchingModelId`: Model id to match.

### Region_UnmarkMatchingNodes

```c
void Region_UnmarkMatchingNodes(struct ModelTreeNode *modelTreeNode, u16 matchingModelId);
```

Clears flag 4 on a model tree node and its matching branches.

Behavior:

- When the node's model id matches and flag 4 is set, it clears the flag and recurses into each of the three branches. Other nodes are left alone.

Parameters:

- `modelTreeNode`: Model tree node.
- `matchingModelId`: Model id to match.

### Region_SetMatchingVertexHeights

```c
f32 Region_SetMatchingVertexHeights(u16 *modelTreeNode, f32 height, u16 modelId);
```

Sets the height of every vertex of the matching nodes of a model tree.

Behavior:

- A node whose model id matches and whose three vertices are not all at the height sets all three vertex heights and then recurses into each of its three branches. Nodes with another model id are left alone.

Parameters:

- `modelTreeNode`: Model tree node, whose first word is its model id.
- `height`: Height to store.
- `modelId`: Model id to match.

Returns: No meaningful value. The function ends without a return statement.

### Region_ExpandPointBounds

```c
void Region_ExpandPointBounds(f32 *bounds, s32 pointCount, CVector3 *points);
```

Widens three-dimensional bounds to hold more points.

Behavior:

- Folds each point into the six bounds floats: minimum x, y, z then maximum x, y, z.

Parameters:

- `bounds`: Six floats, widened in place.
- `pointCount`: Number of points.
- `points`: First point.

### Region_ComputeHorizontalBounds

```c
void Region_ComputeHorizontalBounds(void *boundsStorage, s32 pointCount, void *pointStorage);
```

Finds the horizontal bounds of a list of points.

Behavior:

- Seeds the four bounds floats with the first point's x and z, then folds in the rest through Gregion_ExpandHorizontalBounds. Writes nothing for an empty list.

Parameters:

- `boundsStorage`: Receives minimum x, minimum z, maximum x, maximum z.
- `pointCount`: Number of points.
- `pointStorage`: First point.

### Gregion_ExpandHorizontalBounds

```c
void Gregion_ExpandHorizontalBounds(f32 *bounds, s32 pointCount, CVector3 *points);
```

Widens horizontal bounds to hold more points.

Behavior:

- Folds each point's x and z into the four bounds floats: minimum x, minimum z, maximum x, maximum z.

Parameters:

- `bounds`: Four floats, widened in place.
- `pointCount`: Number of points.
- `points`: First point.

### Gregion_NoOperation

```c
void Gregion_NoOperation(void);
```

Empty entry point that sits directly after Gregion_ExpandHorizontalBounds.

Behavior:

- Returns at once and touches no state.

### Gregion_ShiftColorHue

```c
void Gregion_ShiftColorHue(s8 hue, u8 redArg, u8 greenArg, u8 blueArg, u8 *redOut, u8 *green_out, u8 *blue_out);
```

Rotates the hue of a color.

Behavior:

- A hue of 0 copies the channels unchanged. Otherwise it weights the three channels by their distance on a hue circle of 255 steps around the three primaries, mixes the channels by those weights, and rescales the mix so its largest channel keeps the brightest channel of the input.

Parameters:

- `hue`: Signed hue shift.
- `redArg`: Red channel.
- `greenArg`: Green channel.
- `blueArg`: Blue channel.
- `redOut`: Receives the red channel.
- `green_out`: Receives the green channel.
- `blue_out`: Receives the blue channel.

### Gregion_DesaturateColor

```c
void Gregion_DesaturateColor(u8 amount, u8 r, u8 g, u8 b, u8 *outR, u8 *outG, u8 *outB);
```

Blends a color toward the grey of its brightest channel.

Behavior:

- An amount of 0 copies the channels unchanged. Otherwise each output is (channel times (100 minus amount) plus the largest channel times amount) over 100.

Parameters:

- `amount`: Blend in percent, 0 to 100.
- `r`: Red channel.
- `g`: Green channel.
- `b`: Blue channel.
- `outR`: Receives the red channel.
- `outG`: Receives the green channel.
- `outB`: Receives the blue channel.

### Gregion_DarkenColor

```c
void Gregion_DarkenColor(unsigned char percent, unsigned char r, unsigned char g, unsigned char b, unsigned char *outR, unsigned char *outG, unsigned char *outB);
```

Darkens a color by a percentage.

Behavior:

- A nonzero percentage scales each channel by (100 minus the percentage) over 100. A percentage of 0 copies the channels unchanged.

Parameters:

- `percent`: Darkening in percent, 0 to 100.
- `r`: Red channel.
- `g`: Green channel.
- `b`: Blue channel.
- `outR`: Receives the red channel.
- `outG`: Receives the green channel.
- `outB`: Receives the blue channel.

---

## Related

- Uses: [model_tree_region_operations](../../Include/Common/model_tree_region_operations.md), [obj](../../Include/Common/obj.md), [packed](../../Include/Common/packed.md), [vector](../../Include/Common/vector.md), [vector4f](../../Include/Common/vector4f.md)
- Used By: [scene_updateanddrawworld](../../Include/Scene/scene_updateanddrawworld.md), [Source/Ai/Devices/movingai](../Ai/Devices/movingai.md), [spawnai](../Ai/Devices/spawnai.md), [actor](../Ai/Nav/actor.md), [Source/Ai/player](../Ai/player.md), [player_updateplayercamera](../Ai/player_updateplayercamera.md), [camera](../Camera/camera.md), [gsky](../Camera/gsky.md), [sky](../Camera/sky.md), [gobjinst](Instance/gobjinst.md), [insthdr](Instance/insthdr.md), [unicol](Unicol/unicol.md), [graphics_math](graphics_math.md), [lighting](lighting.md), [particle](particle.md)
- Related Blobs: none
