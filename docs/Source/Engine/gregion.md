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

Behavior:

- Writes a minus b to out.

Parameters:

- `out`: Receives the edge.
- `a`: End point.
- `b`: Start point.

### normalize_copy

```c
static inline void normalize_copy(CVector3 *out, CVector3 *in);
```

Copies a vector and normalizes the copy.

Behavior:

- Writes the copy to out and normalizes it in place; the input is not changed.

Parameters:

- `out`: Receives the unit vector.
- `in`: Vector to copy.

### Region_GetPolygonUpQuat

```c
CQuatern *Region_GetPolygonUpQuat(CQuatern *out, Triangle *polygon);
```

Pointer hazard: The cache is keyed on the polygon address, so moved vertices do not refresh it.

Gives the rotation that tilts the up axis onto a polygon's unit normal.

Behavior:

- Uses straight up for no polygon, else the normalized edge cross product, cached per polygon. Writes the half-angle quaternion about up cross normal, or the identity when the normal is parallel to up, straight down included. Updates the region normal caches and, when it rotates, g_turretAimSine.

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

- Takes the normal from Graphu64_GetCachedSurfaceNormal, which updates its own cache, and writes the half-angle quaternion about up cross normal, or the identity when they are parallel. When it rotates it records the half-angle sine in g_turretAimSine.

Parameters:

- `out`: Receives the quaternion.
- `polygon`: Polygon whose normal is used, or 0 for the default normal.

Returns: The out pointer.

### Region_TestPolygonSlopeFlag

```c
s32 Region_TestPolygonSlopeFlag(Triangle *polygon);
```

Tells whether a polygon counts as a wall.

Behavior:

- A null polygon is not a wall. Without flag 0x2000 the answer is polygon flag 8. With it, the unit normal is taken, cached per polygon in the region globals, and the polygon is a wall when its upward part is at most g_regionWallSlopeThreshold.

Parameters:

- `polygon`: Polygon to test, or 0.

Returns: Nonzero when the polygon is a wall (8 from the flag, 1 from the slope), otherwise 0.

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

Gives a polygon's edge cross product through the region cache.

Behavior:

- Recomputes g_regionCachedEdgeCross when the node differs from the cached polygon, sets it straight up for no node, records the node and copies the vector to out.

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

Note: The scale is 30/1024. Converting the same storage twice corrupts it.

### Region_DecodePackedRegion

```c
void Region_DecodePackedRegion(CGameRegion *dst, Packed *src, char *base, int vertexCount, char *extra);
```

Pointer hazard: Offsets are not range checked.

Decodes a packed region header into its runtime form.

Behavior:

- Copies the kind, flags and mask. For each of three slots it turns the first offset, in 16-byte units, into a pointer from base, and the second, in 32-byte units, into a pointer from extra, or null when it is 0xFFFF.

Parameters:

- `dst`: Runtime region to fill.
- `src`: Packed region header.
- `base`: Base of the first offsets (callers pass the vertex array).
- `vertexCount`: Number of vertices, not used.
- `extra`: Base of the second offsets (callers pass the triangle array).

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

Returns: 1 when the point is inside, on an edge or the triangle is null, otherwise 0.

Note: The test assumes one vertex winding; a triangle wound the other way contains nothing but its edges.

### Region_GetNodeEdgeCross

```c
CVector3 *Region_GetNodeEdgeCross(CVector3 *out, Node75 *node);
```

Pointer hazard: The cache is keyed on the node address, so moved vertices do not refresh it.

Gives the cross product of a path node's two edges.

Behavior:

- Returns (cur - prev) cross (next - cur), recomputed only when the node differs from the cached polygon; a null node gives straight up. Writes g_regionCachedEdgeCross and g_regionCachedEdgePolygon.

Parameters:

- `out`: Receives the cross product.
- `node`: Path node, or 0.

Returns: The out pointer.

### Region_GetNodeNormal

```c
CVector3 *Region_GetNodeNormal(CVector3 *out, Node75 *node);
```

Pointer hazard: The cache is keyed on the node address, so moved vertices do not refresh it.

Gives the unit normal of a path node.

Behavior:

- Returns the normalized edge cross product, cached per node in g_regionCachedUnitNormal; a null node gives straight up. A recompute also updates the edge cross cache.

Parameters:

- `out`: Receives the unit normal.
- `node`: Path node, or 0.

Returns: The out pointer.

### cross_node_edges

```c
static inline void cross_node_edges(Node75 *node);
```

Computes a polygon's edge cross product into the region's cached vector.

Behavior:

- Writes (cur - prev) cross (next - cur) to g_regionCachedEdgeCross; the caller records the node.

Parameters:

- `node`: Polygon node.

### Region_GetPolygonHeight

```c
f32 Region_GetPolygonHeight(Node75 *node, f32 x, f32 z);
```

Gives the height of a path node's triangle plane at a point.

Behavior:

- A null node gives the missing polygon height, -14336. Otherwise it solves the plane from the cached edge cross product for the height at (x, z), or returns the mean vertex height when the plane is vertical. Updates the edge cross cache.

Parameters:

- `node`: Path node, or 0.
- `x`: World x.
- `z`: World z.

Returns: Plane height at the point.

### Region_GetCachedCeilingNormal

```c
CVector3 *Region_GetCachedCeilingNormal(CVector3 *out, Node75 *node);
```

Pointer hazard: The cache is keyed on the node address, so moved ceilings do not refresh it.

Gives the downward facing cross product of a path node's ceiling edges.

Behavior:

- Builds the two edges from the vertex ceiling heights and returns second cross first, so the vector faces down; a null node gives straight down. The result is cached per node in the ceiling cache globals.

Parameters:

- `out`: Receives the cross product; not normalized.
- `node`: Path node, or 0.

Returns: The out pointer.

### Region_GetModelBlendByte58

```c
s32 Region_GetModelBlendByte58(s32 modelId);
```

Reads blend byte 58 of a model record, used by particle code as a surface kind.

Behavior:

- Looks the model up by index and returns its byte at offset 58.

Parameters:

- `modelId`: Model index.

Returns: The byte, or 0 when the model record is missing.

### Region_GetModelBlendByte59

```c
s32 Region_GetModelBlendByte59(s32 modelId);
```

Reads blend byte 59 of a model record, used by particle code as a surface kind.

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

- For a node with flag 2, sets flag 4 on it and on the nodes of the same model id reached through its branches. Other nodes are left alone.

Parameters:

- `modelTreeNode`: Model tree node, or 0.

### Region_ClearNodeGroupFlag

```c
void Region_ClearNodeGroupFlag(struct ModelTreeNode *modelTreeNode);
```

Clears the group flag of a model tree node.

Behavior:

- For a node with flag 2, clears flag 4 on it and on the nodes of the same model id reached through its branches. Other nodes are left alone.

Parameters:

- `modelTreeNode`: Model tree node, or 0.

### Region_SetNodeGroupHeight

```c
f32 Region_SetNodeGroupHeight(u16 *modelTreeNode, f32 height);
```

Pointer hazard: Callers MUST NOT use the result for a node: Region_SetMatchingVertexHeights returns nothing.

Sets the height of a node group's vertices.

Behavior:

- A null node changes nothing. Otherwise it sets the vertex heights of the connected nodes that share the node's model id.

Parameters:

- `modelTreeNode`: Model tree node, or 0.
- `height`: Height to store.

Returns: The height for a null node; otherwise undefined.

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

- A node with the model id whose three vertex heights are not all at the height sets all three and recurses into its three branches. Other nodes end the walk.

Parameters:

- `modelTreeNode`: Model tree node, whose first halfword is its model id.
- `height`: Height to store.
- `modelId`: Model id to match.

Returns: Nothing meaningful; the function ends without a return statement.

Note: A node whose vertices already sit at the height, for example through shared vertices, is not walked past.

### Region_ExpandPointBounds

```c
void Region_ExpandPointBounds(f32 *bounds, s32 pointCount, CVector3 *points);
```

Widens three-dimensional bounds to hold more points.

Behavior:

- Folds each point into minimum x, y, z and maximum x, y, z. A count of 0 or less writes nothing.

Parameters:

- `bounds`: Six floats holding valid bounds, widened in place.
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

Note: A count of 0 or less writes nothing; the bounds MUST already be valid.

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

- A hue of 0 copies the channels. Otherwise it weights the color and its two channel rotations by the hue's closeness to 0, -85 and 85 (85 is a third turn), mixes them and rescales the mix to the input's brightest channel value. A black mix copies the input. Positive hue moves green into the red output.

Parameters:

- `hue`: Signed hue shift.
- `redArg`: Red channel.
- `greenArg`: Green channel.
- `blueArg`: Blue channel.
- `redOut`: Receives the red channel.
- `green_out`: Receives the green channel.
- `blue_out`: Receives the blue channel.

Note: Above 85 or below -85 only one weight is nonzero, so those shifts all equal the full third turn.

### Gregion_DesaturateColor

```c
void Gregion_DesaturateColor(u8 amount, u8 r, u8 g, u8 b, u8 *outR, u8 *outG, u8 *outB);
```

Blends a color toward the grey of its brightest channel.

Behavior:

- An amount of 0 copies the channels. Otherwise each output is (channel times (100 minus amount) plus the largest channel times amount) times 0.01, truncated.

Parameters:

- `amount`: Blend in percent; MUST be 0 to 100.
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

- A nonzero percentage scales each channel by (100 minus the percentage) times 0.01, truncated. A percentage of 0 copies the channels.

Parameters:

- `percent`: Darkening in percent; MUST be 0 to 100.
- `r`: Red channel.
- `g`: Green channel.
- `b`: Blue channel.
- `outR`: Receives the red channel.
- `outG`: Receives the green channel.
- `outB`: Receives the blue channel.

---

## Related

- Uses: [Include/Ai/player_layouts](../../Include/Ai/player_layouts.md), [model_tree_region_operations](../../Include/Common/model_tree_region_operations.md), [obj](../../Include/Common/obj.md), [packed](../../Include/Common/packed.md), [vector](../../Include/Common/vector.md), [vector4f](../../Include/Common/vector4f.md)
- Used By: [scene_updateanddrawworld](../../Include/Scene/scene_updateanddrawworld.md), [Source/Ai/Devices/movingai](../Ai/Devices/movingai.md), [spawnai](../Ai/Devices/spawnai.md), [actor](../Ai/Nav/actor.md), [Source/Ai/player](../Ai/player.md), [player_updateplayercamera](../Ai/player_updateplayercamera.md), [camera](../Camera/camera.md), [gsky](../Camera/gsky.md), [sky](../Camera/sky.md), [gobjinst](Instance/gobjinst.md), [insthdr](Instance/insthdr.md), [unicol](Unicol/unicol.md), [graphics_math](graphics_math.md), [lighting](lighting.md), [particle](particle.md)
- Related Blobs: none
