<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ghot.md) | [Up](../../Home.md) | [Next](gregion.md)

# graphics_math

Source: `Include/Engine/graphics_math.h`, `Source/Engine/graphics_math.c`

## Data

### struct MatrixF

```c
struct MatrixF
```

Four by four float matrix.

Behavior:

- Holds the 16 floats as four rows of four.

## Functions

### Graphu64_TransformBoundingBox

```c
void Graphu64_TransformBoundingBox(f32 m[4][4], ModelBoundingBox *box, ModelBoundingBox *out);
```

Transforms an axis-aligned box by a matrix.

Behavior:

- Starts both new bounds at the matrix translation and, for each upper 3x3 entry, adds the smaller of its products with the old bounds to the minimum and the larger to the maximum.

Parameters:

- `m`: Transform matrix.
- `box`: Source box.
- `out`: Receives the bounds of the transformed box; MAY equal box.

### Graphu64_InvertAffineMatrix

```c
void Graphu64_InvertAffineMatrix(f32 *out, f32 *m);
```

Inverts a row-major affine 4x4 transform, copying a singular input unchanged.

Behavior:

- Inverts the upper 3x3 block through its determinant and adjugate, derives the inverse translation and writes 0, 0, 0, 1 to the last column. A determinant of exactly zero copies all 16 floats of the source.

Parameters:

- `out`: Receives the 16 floats of the inverse; MUST NOT overlap m.
- `m`: Affine matrix with last column 0, 0, 0, 1 and translation in the last row.

### Graphu64_ComputeViewMatrix

```c
void Graphu64_ComputeViewMatrix(MatrixF *mtx, CVector3 *eye, CVector3 *target, CVector3 *up);
```

Pointer hazard: The up axis is normalised without a zero check.

Builds a look-at view matrix.

Behavior:

- The forward axis points from the target back to the eye, right is up cross forward and true up is forward cross right, all normalised. They fill the columns, with negated eye projections in the translation row. A forward or right axis of length 0.001 or less becomes the x axis.

Parameters:

- `mtx`: Receives the view matrix.
- `eye`: Eye position.
- `target`: Point looked at.
- `up`: Up vector.

### Graphu64_MultiplyAffineMatrices

```c
void Graphu64_MultiplyAffineMatrices(f32 *out, f32 *left, f32 *right);
```

Pointer hazard: out MUST NOT overlap left or right.

Multiplies two affine 4x4 matrices.

Behavior:

- Writes the product of the upper 3x3 blocks, adds the left translation transformed by the right matrix to the right translation, and sets the last column to 0, 0, 0 and the homogeneous scale.

Parameters:

- `out`: Receives the product.
- `left`: Left matrix.
- `right`: Right matrix.

### Graphu64_MultiplyMatrices

```c
void Graphu64_MultiplyMatrices(f32 *out, f32 *left, f32 *right);
```

Pointer hazard: out MUST NOT overlap left or right.

Multiplies two full 4x4 matrices.

Behavior:

- Writes all 16 entries of the product, each the sum of a row of the left matrix times a column of the right matrix.

Parameters:

- `out`: Receives the product.
- `left`: Left matrix.
- `right`: Right matrix.

### GraphU64_PackFixedMatrix

```c
void GraphU64_PackFixedMatrix(f32 *src, FixedPointMatrix *dst);
```

Pointer hazard: Direct float to s32 conversions can trap on out-of-range or NaN inputs under unmasked FP exceptions on a native host. The conversion is kept as written to match the ROM.

Packs a float matrix into the split 16.16 fixed-point form.

Behavior:

- Converts the 16 elements two at a time and writes each pair's integer halves to an upper word and fraction halves to a lower word. Scaled values past the threshold constant wrap into the sign bit.

Parameters:

- `src`: Float matrix, 16 elements.
- `dst`: Receives the packed matrix.

### Graphu64_ConvertMatrixToFixed

```c
void Graphu64_ConvertMatrixToFixed(f32 *src, FixedPointMatrix *dst);
```

Pointer hazard: Direct float to s32 conversions can trap on out-of-range or NaN inputs under unmasked FP exceptions on a native host. The conversion is kept as written to match the ROM.

Converts an affine float matrix to the split 16.16 fixed-point form.

Behavior:

- Converts the 3x3 block and the translation row in pairs into the integer and fraction words. Source elements 3, 7, 11 and 15 are not read: the output column is written as 0, 0, 0, 1.

Parameters:

- `src`: Float matrix, 16 elements.
- `dst`: Receives the fixed-point matrix.

### Graphu64_UnpackFixedMatrix

```c
void Graphu64_UnpackFixedMatrix(f32 *dst, FixedPointMatrix *src);
```

Unpacks a split 16.16 fixed-point matrix into floats.

Behavior:

- Joins the integer and fraction halves of each element pair and scales every element by the unpack scale.

Parameters:

- `dst`: Receives the float matrix.
- `src`: Packed fixed-point matrix.

### Graphu64_ConvertMatrixToFloat

```c
void Graphu64_ConvertMatrixToFloat(f32 *dst, FixedPointMatrix *src);
```

Unpacks an affine fixed-point matrix into floats for the lighting code.

Behavior:

- Joins the integer and fraction halves, scales by g_quaternionInterpolationUnitScale, writes 0 to elements 3, 7 and 11 and the unit constant to element 15.

Parameters:

- `dst`: Receives 16 floats.
- `src`: Packed fixed-point matrix.

Note: Elements 2, 6 and 10 OR the unmasked upper word, so they rely on a zero integer half in the fourth column.

### Graphu64_InterpolateQuaternionArc

```c
void Graphu64_InterpolateQuaternionArc(CQuatern *out, f32 amount, CQuatern *a, CQuatern *b);
```

Interpolates between two quaternions along the arc.

Behavior:

- Uses the second quaternion or its negation, whichever has the larger dot product with the first, so the shorter arc is taken. It then blends the two by the sines of the angle between them. Quaternions with a zero sine give a copy of the first.

Parameters:

- `out`: Receives the interpolated quaternion.
- `amount`: Blend from 0 (first) to 1 (second).
- `a`: First quaternion.
- `b`: Second quaternion.

### Graphu64_InterpolateQuaternionWithLinearFallback

```c
void Graphu64_InterpolateQuaternionWithLinearFallback(CQuatern *out, f32 amount, CQuatern *a, CQuatern *b);
```

Interpolates between two quaternions, falling back to a linear blend.

Behavior:

- Uses the second quaternion or its negation, whichever has the larger dot product with the first, so the shorter arc is taken. A dot product above the threshold blends linearly and renormalises. Otherwise it blends by the sines of the angle, and a zero sine gives a copy of the first.

Parameters:

- `out`: Receives the interpolated quaternion.
- `amount`: Blend from 0 (first) to 1 (second).
- `a`: First quaternion.
- `b`: Second quaternion.

### Graphu64_BlendRandomDirection

```c
CVector3 Graphu64_BlendRandomDirection(CVector3 *in, f32 amount);
```

Blends a direction with a random direction.

Behavior:

- Draws a random vector with each component between -10000 and 9999 and normalises it. It normalises the input in place, then returns the input moved toward the random vector by the amount.

Parameters:

- `in`: Direction to scatter.
- `amount`: Weight of the random vector.

Returns: The blended direction.

Note: in is normalised in place and the result is not renormalised. Advances the primary random seed.

### Graphu64_BlendRandomXDirection

```c
CVector3 Graphu64_BlendRandomXDirection(CVector3 *in, f32 amount);
```

Blends a direction with a random value on the x axis.

Behavior:

- Draws a random x between -10000 and 9999, scaled, and keeps the input y and z as the random vector. It normalises the random vector and the input and returns the input moved toward the random vector by the amount.

Parameters:

- `in`: Direction to scatter.
- `amount`: Weight of the random vector.

Returns: The blended direction.

Note: in is normalised in place and the result is not renormalised. Advances the primary random seed.

### Graphu64_BlendRandomYDirection

```c
CVector3 Graphu64_BlendRandomYDirection(CVector3 *in, f32 amount);
```

Blends a direction with a random value on the y axis.

Behavior:

- Draws a random y inside the y range and keeps the input x and z as the random vector. It normalises the random vector and the input and returns the input moved toward the random vector by the amount.

Parameters:

- `in`: Direction to scatter.
- `amount`: Weight of the random vector.

Returns: The blended direction.

Note: in is normalised in place and the result is not renormalised. Advances the primary random seed.

### Graphu64_BlendRandomZDirection

```c
CVector3 *Graphu64_BlendRandomZDirection(CVector3 *out, CVector3 *in, f32 amount);
```

Blends a direction with a random value on the z axis.

Behavior:

- Draws a random z inside the z range and keeps the input x and y as the random vector. It normalises the random vector and the input and writes the input moved toward the random vector by the amount.

Parameters:

- `out`: Receives the blended direction.
- `in`: Direction to scatter.
- `amount`: Weight of the random vector.

Returns: The out pointer.

Note: in is normalised in place and the result is not renormalised. Advances the primary random seed.

### Graphu64_BuildDirectionQuaternion

```c
CQuatern Graphu64_BuildDirectionQuaternion(CVector3 *input);
```

Original bug: A direction nearly opposite to +z also gets a zero angle, so it is not turned around.

Builds the quaternion that turns the +z axis onto a direction.

Behavior:

- A zero direction gives the identity. Otherwise it builds the half-angle quaternion about the axis perpendicular to +z and the direction, and stores the half-angle sine in g_turretAimSine. A direction near +z or -z uses a zero angle.

Parameters:

- `input`: Direction to face.

Returns: The rotation quaternion.

### Graphu64_GetHorizontalAngle

```c
f32 Graphu64_GetHorizontalAngle(CVector3 *direction);
```

Gives the heading of a direction in the horizontal plane.

Behavior:

- Takes the arc cosine of the x or z component with the smaller magnitude over the horizontal length, signed by the other component. Heading 0 faces -z and a quarter turn faces -x. A zero horizontal length gives 0.

Parameters:

- `direction`: Direction vector; y is ignored.

Returns: Heading in radians.

Note: The result is not wrapped and can fall below -pi.

### WrapAngle

```c
static inline f32 WrapAngle(f32 angle);
```

Wraps an angle into -pi through pi.

Behavior:

- Adds or subtracts whole turns until the angle is in range; no side effects.

Parameters:

- `angle`: Angle in radians.

Returns: The same angle within the range.

### Graphu64_GetAngleDistance

```c
f32 Graphu64_GetAngleDistance(f32 target, f32 current);
```

Measures the angle between two headings.

Behavior:

- Wraps the current heading and the difference into -pi through pi and returns the absolute value.

Parameters:

- `target`: Target heading.
- `current`: Current heading.

Returns: Absolute angle between the headings.

### Graphu64_MultiplyVectorComponents

```c
void Graphu64_MultiplyVectorComponents(CVector3 *result, CVector3 *left, CVector3 *right);
```

Multiplies two vectors component by component.

Behavior:

- Stores left.x times right.x, left.y times right.y and left.z times right.z in the result.

Parameters:

- `result`: Receives the product.
- `left`: Left vector.
- `right`: Right vector.

### Graphu64_AddVec3

```c
void Graphu64_AddVec3(CVector3 *result, CVector3 *left, CVector3 *right);
```

Adds two vectors.

Behavior:

- Stores the component-wise sum of the left and right vectors in the result.

Parameters:

- `result`: Receives the sum.
- `left`: Left vector.
- `right`: Right vector.

### Graphu64_SubtractVectors

```c
void Graphu64_SubtractVectors(CVector3 *difference, CVector3 *leftVector, CVector3 *rightVector);
```

Subtracts one vector from another.

Behavior:

- Stores the left vector minus the right vector in the difference, component by component.

Parameters:

- `difference`: Receives the difference.
- `leftVector`: Vector subtracted from.
- `rightVector`: Vector subtracted.

### Graphu64_ScaleVector

```c
void Graphu64_ScaleVector(void *output, void *input, f32 scaleFactor);
```

Scales a vector by a number.

Behavior:

- Stores each component of the input times the scale factor in the output. The output may be the input.

Parameters:

- `output`: Receives the scaled vector.
- `input`: Vector to scale.
- `scaleFactor`: Scale factor.

### Graphu64_InterpolateVector

```c
void Graphu64_InterpolateVector(CVector3 *result, f32 t, CVector3 *start, CVector3 *end);
```

Interpolates linearly between two vectors.

Behavior:

- Stores start plus t times (end minus start) in the result, component by component.

Parameters:

- `result`: Receives the interpolated vector.
- `t`: Blend from 0 (start) to 1 (end).
- `start`: Start vector.
- `end`: End vector.

### Graphu64_CrossVectors

```c
void Graphu64_CrossVectors(CVector3 *out, CVector3 *left, CVector3 *right);
```

Computes the cross product of two vectors.

Behavior:

- Writes left cross right straight into the output. The output must not be one of the inputs.

Parameters:

- `out`: Receives the cross product.
- `left`: Left vector.
- `right`: Right vector.

### Graphu64_NormalizeVec3

```c
void Graphu64_NormalizeVec3(f32 *vectorComponents);
```

Scales a vector to unit length in place.

Behavior:

- Divides the unit scale by the vector's length and multiplies each component by the result. A zero vector is left alone.

Parameters:

- `vectorComponents`: Three floats, normalised in place.

### Graphu64_InterpolateAtHeight

```c
void Graphu64_InterpolateAtHeight(CVector3 *out, CVector3 *start, CVector3 *end, f32 y);
```

Finds where a line crosses a horizontal plane.

Behavior:

- A line with no height change returns the start point. Otherwise it interpolates x and z at the fraction where the line reaches height y and stores that point.

Parameters:

- `out`: Receives the crossing point.
- `start`: Line start.
- `end`: Line end.
- `y`: Height of the plane.

### Graphu64_ReflectVector

```c
void *Graphu64_ReflectVector(CVector3 *result, CVector3 *remaining, CVector3 *planeNormal, f32 restitution);
```

Bounces a vector off a plane.

Behavior:

- Removes the part of the vector along the plane normal and removes the same part again scaled by the restitution, so a restitution of 1 mirrors the vector and 0 slides it along the plane.

Parameters:

- `result`: Receives the bounced vector.
- `remaining`: Incoming vector.
- `planeNormal`: Unit normal of the plane.
- `restitution`: Share of the normal part sent back.

Returns: The result pointer.

### Graphu64_ProjectVectorOntoPlane

```c
void *Graphu64_ProjectVectorOntoPlane(CVector3 *result, CVector3 *remaining, CVector3 *planeNormal);
```

Slides a vector along a plane.

Behavior:

- Removes the part of the vector along the plane normal, leaving the part that lies in the plane.

Parameters:

- `result`: Receives the projected vector.
- `remaining`: Incoming vector.
- `planeNormal`: Unit normal of the plane.

Returns: The result pointer.

### normalizeProjectionNormal

```c
static inline void normalizeProjectionNormal(CVector3 *normal);
```

Scales a normal to the projection unit length in place.

Behavior:

- Multiplies the normal by the unit constant over its length. A zero vector is left alone.

Parameters:

- `normal`: Normal, changed in place.

### projectionCross

```c
static inline void projectionCross(CVector3 *normal, CVector3 *a, CVector3 *b);
```

Computes the cross product of two vectors.

Behavior:

- Writes a cross b into the output.

Parameters:

- `normal`: Receives the product; MUST NOT be a or b.
- `a`: First vector.
- `b`: Second vector.

### projectionScale

```c
static inline void projectionScale(CVector3 *out, CVector3 *normal, f32 projection);
```

Scales a normal by a projection length.

Behavior:

- Writes the normal times the length to the output.

Parameters:

- `out`: Receives the scaled vector.
- `normal`: Normal to scale.
- `projection`: Length along the normal.

### Graphu64_ProjectOntoCrossNormal

```c
CVector3 *Graphu64_ProjectOntoCrossNormal(CVector3 *out, CVector3 *value, CVector3 *a, CVector3 *b);
```

Projects a vector onto the normal of two other vectors.

Behavior:

- Takes the normalised cross product of a and b as a normal and returns that normal scaled by the dot product of the value with it.

Parameters:

- `out`: Receives the projection.
- `value`: Vector to project.
- `a`: First edge vector.
- `b`: Second edge vector.

Returns: The out pointer.

### project

```c
static __inline__ CVector3 project(CVector3 *vector, CVector3 *planeNormal);
```

Removes from a vector its part along a plane normal.

Behavior:

- Returns vector minus the normal times their dot product; no side effects.

Parameters:

- `vector`: Vector to project.
- `planeNormal`: Unit normal of the plane.

Returns: The projected vector.

### Graphu64_ProjectVectorPreservingLength

```c
CVector3 Graphu64_ProjectVectorPreservingLength(CVector3 *remaining, CVector3 *planeNormal);
```

Slides a vector along a plane and keeps its length.

Behavior:

- Projects the vector onto the plane, then scales the result back to the length of the original. A projection of zero length stays zero.

Parameters:

- `remaining`: Incoming vector.
- `planeNormal`: Unit normal of the plane.

Returns: The projected vector.

### Graphu64_LimitVectorLength

```c
s32 Graphu64_LimitVectorLength(f32 *vectorComponents, f32 maximumLength);
```

Shortens a vector that is longer than a limit.

Behavior:

- When the vector is longer than the limit it is scaled down to the limit in place. A shorter or zero vector is left alone.

Parameters:

- `vectorComponents`: Three floats, changed in place.
- `maximumLength`: Longest allowed length.

Returns: 1 when the vector was shortened, otherwise 0.

### Graphu64_NoOperation

```c
void Graphu64_NoOperation(void);
```

Placeholder with no work to do.

Behavior:

- Returns at once and touches no state.

### Graphu64_GetVerticalAngle

```c
f32 Graphu64_GetVerticalAngle(f32 *delta);
```

Gives the pitch angle of a direction from the horizontal plane.

Behavior:

- Returns arc cosine of y over the length, minus a quarter turn, so the angle is negative above the plane. A zero y or length, or a ratio outside the unit range, gives 0.

Parameters:

- `delta`: Direction as x, y, z.

Returns: Pitch angle in radians.

### Graphu64_GetSquaredDistance

```c
f32 Graphu64_GetSquaredDistance(f32 *a, f32 *b);
```

Measures the squared distance between two points.

Behavior:

- Returns the sum of the squared x, y and z differences.

Parameters:

- `a`: First point.
- `b`: Second point.

Returns: Squared distance.

### Graphu64_GetPointDistance

```c
f32 Graphu64_GetPointDistance(f32 *a, f32 *b);
```

Measures the distance between two points.

Behavior:

- Returns the square root of the sum of the squared x, y and z differences.

Parameters:

- `a`: First point.
- `b`: Second point.

Returns: Distance.

### Graphu64_ClampMotionLength

```c
void Graphu64_ClampMotionLength(CVector3 *motion, f32 maximumLength);
```

Shortens a motion vector that is longer than a limit.

Behavior:

- When the motion is longer than the limit it is scaled down to the limit in place. A shorter motion is left alone.

Parameters:

- `motion`: Motion vector, changed in place.
- `maximumLength`: Longest allowed length.

### Graphu64_IdentityMatrix

```c
void Graphu64_IdentityMatrix(Matrix *matrixStorage);
```

Resets a matrix to the identity.

Behavior:

- Sets the diagonal to the identity constant and every other entry to 0.

Parameters:

- `matrixStorage`: Matrix to reset.

### Graphu64_ClampMatrixToFixedRange

```c
void Graphu64_ClampMatrixToFixedRange(f32 *matrixComponents);
```

Clamps every matrix entry to the range a fixed-point matrix can hold.

Behavior:

- Replaces each of the 16 entries above the upper limit with the upper limit and each below the lower limit with the lower limit.

Parameters:

- `matrixComponents`: Sixteen floats, changed in place.

### Graphu64_TransformPoint

```c
void Graphu64_TransformPoint(Matrix *matrix, void *inputPoint, void *transformedPoint);
```

Pointer hazard: transformedPoint MUST NOT overlap inputPoint.

Transforms a point by a matrix.

Behavior:

- Multiplies the point by the upper 3x3 block and adds the translation row.

Parameters:

- `matrix`: Transform matrix.
- `inputPoint`: Point to transform.
- `transformedPoint`: Receives the transformed point.

### Graphu64_TransformPoints

```c
void Graphu64_TransformPoints(f32 *m, f32 *in, f32 *out, u32 count);
```

Transforms a list of points by a matrix.

Behavior:

- For each point, multiplies it by the upper 3x3 block and adds the translation row.

Parameters:

- `m`: Transform matrix.
- `in`: First input point, three floats each.
- `out`: First output point.
- `count`: Number of points.

### Graphu64_ProjectPoint

```c
void Graphu64_ProjectPoint(Matrix *matrix, void *inputPoint, CVector3 *localDirection);
```

Pointer hazard: localDirection MUST NOT overlap inputPoint.

Transforms a point by a full 4x4 matrix with a perspective divide.

Behavior:

- Multiplies the point by the matrix with its translation row, computes the homogeneous w, and divides the result by w when w is not zero.

Parameters:

- `matrix`: Transform matrix.
- `inputPoint`: Point to transform.
- `localDirection`: Receives the projected point.

### Graphu64_TransformDirection

```c
void Graphu64_TransformDirection(Matrix *matrix, void *inputDirection, void *transformedDirection);
```

Pointer hazard: transformedDirection MUST NOT overlap inputDirection.

Transforms a direction by a matrix.

Behavior:

- Multiplies the direction by the upper 3x3 block and ignores the translation row.

Parameters:

- `matrix`: Transform matrix.
- `inputDirection`: Direction to transform.
- `transformedDirection`: Receives the transformed direction.

### Graphu64_TransformDirectionTranspose

```c
void Graphu64_TransformDirectionTranspose(Matrix *matrix, void *inputDirection, void *outputDirection);
```

Pointer hazard: outputDirection MUST NOT overlap inputDirection.

Transforms a direction by the transpose of a matrix's upper 3x3 block.

Behavior:

- Multiplies the direction by the transposed rotation part and ignores the translation row.

Parameters:

- `matrix`: Transform matrix.
- `inputDirection`: Direction to transform.
- `outputDirection`: Receives the transformed direction.

### Graphu64_BuildTranslationMatrix

```c
void Graphu64_BuildTranslationMatrix(Matrix *matrix, f32 translationX, f32 translationY, f32 translationZ);
```

Builds a translation matrix.

Behavior:

- Sets the matrix to the identity with the given offsets in the translation row.

Parameters:

- `matrix`: Receives the matrix.
- `translationX`: X offset.
- `translationY`: Y offset.
- `translationZ`: Z offset.

### Graphu64_BuildScaleMatrix

```c
void Graphu64_BuildScaleMatrix(Matrix *matrix, f32 scaleX, f32 scaleY, f32 scaleZ);
```

Builds a scale matrix.

Behavior:

- Sets the diagonal to the three scale factors and the homogeneous entry to 1, and every other entry to 0.

Parameters:

- `matrix`: Receives the matrix.
- `scaleX`: X scale.
- `scaleY`: Y scale.
- `scaleZ`: Z scale.

### Graphu64_BuildAxisAngleMatrix

```c
void Graphu64_BuildAxisAngleMatrix(f32 (*mfThis)[4], f32 Theta, f32 X, f32 Y, f32 Z);
```

Builds a rotation matrix about an axis.

Behavior:

- Fills the upper 3x3 block with the rotation of Theta radians about the axis (X, Y, Z), which must be a unit vector. The fourth column and the translation row are 0 and the homogeneous entry is 1.

Parameters:

- `mfThis`: Receives the 4x4 matrix.
- `Theta`: Rotation angle in radians.
- `X`: Axis x.
- `Y`: Axis y.
- `Z`: Axis z.

### Graphu64_MatrixFromEulerXYZ

```c
void Graphu64_MatrixFromEulerXYZ(f32 *m, f32 x, f32 y, f32 z);
```

Builds a rotation matrix from three Euler angles.

Behavior:

- Fills the upper 3x3 block from the sines and cosines of the x, y and z angles and clears the translation row.

Parameters:

- `m`: Receives the 4x4 matrix.
- `x`: Rotation about x in radians.
- `y`: Rotation about y in radians.
- `z`: Rotation about z in radians.

### Graphu64_RunCountdown

```c
void Graphu64_RunCountdown(void);
```

Waits through a short delay loop.

Behavior:

- Counts down from 3 and has no other effect.

### CopyMatrix

```c
void CopyMatrix(float *destinationMatrix, float *sourceMatrix);
```

Copies a 4x4 matrix.

Behavior:

- Copies all 16 floats from the source to the destination.

Parameters:

- `destinationMatrix`: Receives the copy.
- `sourceMatrix`: Matrix to copy.

### Graphu64_TransposeMatrixBasis

```c
void Graphu64_TransposeMatrixBasis(f32 *destination, f32 *source);
```

Pointer hazard: destination MUST NOT overlap source.

Copies a matrix with its upper 3x3 block transposed.

Behavior:

- Copies the 16 floats, then writes the rotation block back with its rows and columns exchanged.

Parameters:

- `destination`: Receives the matrix.
- `source`: Matrix to copy.

### Graphu64_BuildPlaneProjectionMatrix

```c
void Graphu64_BuildPlaneProjectionMatrix(void *projection, CVector3 *projectionDirection, f32 plane);
```

Builds the matrix that projects points along a direction onto a horizontal plane.

Behavior:

- Starts from the identity, drops the y row and adds the x and z slopes of the direction per unit of height, so each point slides along the direction until it reaches the plane height.

Parameters:

- `projection`: Receives the matrix.
- `projectionDirection`: Direction of the projection, with a nonzero y.
- `plane`: Height of the plane.

### BuildDirectionMatrix

```c
void BuildDirectionMatrix(CMatrix4 *matrix, CVector3 *direction);
```

Builds a rotation matrix whose forward axis is a direction.

Behavior:

- Right is up cross direction, or a fallback x axis when the direction is nearly vertical; the up row is right cross direction. All three rows are normalised, with no translation.

Parameters:

- `matrix`: Receives the matrix.
- `direction`: Direction to face.

Note: The up row is right cross forward, which points away from the up vector.

### Graphu64_GetMatrixTranslation

```c
void Graphu64_GetMatrixTranslation(char *object, float *output);
```

Reads the translation of a matrix.

Behavior:

- Copies the three translation row floats of the matrix to the output.

Parameters:

- `object`: Matrix.
- `output`: Receives x, y and z.

### Graphu64_GetMatrixScale

```c
void Graphu64_GetMatrixScale(Matrix *matrix, f32 *scaleOutput);
```

Reads the scale of a matrix.

Behavior:

- Writes the length of each of the three axis rows as the x, y and z scale.

Parameters:

- `matrix`: Matrix.
- `scaleOutput`: Receives the three scales.

### TranslateMatrixLocal

```c
void TranslateMatrixLocal(Matrix *matrix, f32 tiltX, f32 lift, f32 translationZ);
```

Moves a matrix along its own axes.

Behavior:

- Adds the offset, expressed in the matrix's own right, up and forward axes, to the translation row.

Parameters:

- `matrix`: Matrix to move.
- `tiltX`: Offset along the right axis.
- `lift`: Offset along the up axis.
- `translationZ`: Offset along the forward axis.

### TranslateMatrix

```c
void TranslateMatrix(char *object, float x, float y, float z);
```

Moves a matrix in world space.

Behavior:

- Adds the offsets to the translation row.

Parameters:

- `object`: Matrix to move.
- `x`: X offset.
- `y`: Y offset.
- `z`: Z offset.

### ScaleMatrixLocal

```c
void ScaleMatrixLocal(Matrix *matrix, f32 sx, f32 sy, f32 sz);
```

Scales the axes of a matrix.

Behavior:

- Multiplies the right, up and forward axis rows by sx, sy and sz and leaves the translation alone.

Parameters:

- `matrix`: Matrix to scale.
- `sx`: Scale of the right axis.
- `sy`: Scale of the up axis.
- `sz`: Scale of the forward axis.

### Graphu64_CopyScaledMatrix

```c
void Graphu64_CopyScaledMatrix(f32 *destination, f32 *source, f32 sx, f32 sy, f32 sz);
```

Copies a matrix and scales its axes.

Behavior:

- Copies the source with the right, up and forward axis rows multiplied by sx, sy and sz.

Parameters:

- `destination`: Receives the scaled matrix.
- `source`: Matrix to copy.
- `sx`: Scale of the right axis.
- `sy`: Scale of the up axis.
- `sz`: Scale of the forward axis.

### Graphu64_ScaleMatrixWorld

```c
void Graphu64_ScaleMatrixWorld(Matrix *matrix, f32 sx, f32 sy, f32 sz);
```

Scales a matrix in world space.

Behavior:

- Multiplies the x, y and z columns of the whole matrix, translation row included, by sx, sy and sz.

Parameters:

- `matrix`: Matrix to scale.
- `sx`: Scale of x.
- `sy`: Scale of y.
- `sz`: Scale of z.

### BuildPitchMatrix

```c
void BuildPitchMatrix(struct CMatrix4 *rest, f32 pitchAngle);
```

Builds a rotation matrix about the x axis.

Behavior:

- Sets the upper 3x3 block to a rotation of pitchAngle radians about x and clears everything else, with the homogeneous entry at 1.

Parameters:

- `rest`: Receives the matrix.
- `pitchAngle`: Rotation angle in radians.

### BuildYawMatrix

```c
void BuildYawMatrix(CMatrix4 *matrixStorage, f32 yawAngle);
```

Builds a rotation matrix about the y axis.

Behavior:

- Sets the upper 3x3 block to a rotation of yawAngle radians about y and clears everything else, with the homogeneous entry at 1.

Parameters:

- `matrixStorage`: Receives the matrix.
- `yawAngle`: Rotation angle in radians.

### BuildRollMatrix

```c
void BuildRollMatrix(struct CMatrix4 *matrix, f32 rollAngle);
```

Builds a rotation matrix about the z axis.

Behavior:

- Sets the upper 3x3 block to a rotation of rollAngle radians about z and clears everything else, with the homogeneous entry at 1.

Parameters:

- `matrix`: Receives the matrix.
- `rollAngle`: Rotation angle in radians.

### PitchMatrixLocal

```c
void PitchMatrixLocal(CMatrix4 *matrixStorage, f32 pitchAngle);
```

Pitches a matrix about its own right axis.

Behavior:

- Rotates the up and forward axes of the matrix against each other by pitchAngle radians and leaves the right axis and the translation alone.

Parameters:

- `matrixStorage`: Matrix, changed in place.
- `pitchAngle`: Rotation angle in radians.

### PitchMatrix

```c
void PitchMatrix(CMatrix4 *matrixStorage, f32 pitchAngle);
```

Pitches a matrix about the world x axis.

Behavior:

- Rotates the y and z components of every axis row and of the translation by pitchAngle radians.

Parameters:

- `matrixStorage`: Matrix, changed in place.
- `pitchAngle`: Rotation angle in radians.

### YawMatrixLocal

```c
void YawMatrixLocal(CMatrix4 *matrix, f32 yawAngle);
```

Yaws a matrix about its own up axis.

Behavior:

- Rotates the right and forward axes of the matrix against each other by yawAngle radians and leaves the up axis and the translation alone.

Parameters:

- `matrix`: Matrix, changed in place.
- `yawAngle`: Rotation angle in radians.

### YawMatrix

```c
void YawMatrix(CMatrix4 *matrix, f32 yawAngle);
```

Yaws a matrix about the world y axis.

Behavior:

- Rotates the x and z components of every axis row and of the translation by yawAngle radians.

Parameters:

- `matrix`: Matrix, changed in place.
- `yawAngle`: Rotation angle in radians.

### RollMatrixLocal

```c
void RollMatrixLocal(CMatrix4 *matrix, f32 rollAngle);
```

Rolls a matrix about its own forward axis.

Behavior:

- Rotates the right and up axes of the matrix against each other by rollAngle radians and leaves the forward axis and the translation alone.

Parameters:

- `matrix`: Matrix, changed in place.
- `rollAngle`: Rotation angle in radians.

### RollMatrix

```c
void RollMatrix(CMatrix4 *matrixStorage, f32 rollAngle);
```

Rolls a matrix about the world z axis.

Behavior:

- Rotates the x and y components of every axis row and of the translation by rollAngle radians.

Parameters:

- `matrixStorage`: Matrix, changed in place.
- `rollAngle`: Rotation angle in radians.

### SwapMatrixUpForward

```c
void SwapMatrixUpForward(struct CMatrix4 *object);
```

Exchanges the up and forward axes of a matrix.

Behavior:

- Swaps the x, y and z of the up axis with those of the forward axis.

Parameters:

- `object`: Matrix, changed in place.

### Graphu64_CopySwappedMatrixBasis

```c
void Graphu64_CopySwappedMatrixBasis(f32 *dst, f32 *src);
```

Copies a matrix with its up and forward axes exchanged.

Behavior:

- Copies the right axis and the translation as they are, writes the source forward axis as the up axis and the source up axis as the forward axis, and sets the fourth column to 0 and the homogeneous entry to 1.

Parameters:

- `dst`: Receives the matrix.
- `src`: Matrix to copy.

### Graphu64_SwapMatrixCoordinates

```c
void Graphu64_SwapMatrixCoordinates(struct CMatrix4 *object);
```

Exchanges the y and z coordinates of a matrix.

Behavior:

- Swaps the y and z of each of the three axes and of the translation.

Parameters:

- `object`: Matrix, changed in place.

### Graphu64_CopySwappedMatrixCoordinates

```c
void Graphu64_CopySwappedMatrixCoordinates(f32 *dst, f32 *src);
```

Copies a matrix with its y and z coordinates exchanged.

Behavior:

- Writes the y and z of each axis and of the translation in swapped order, and sets the fourth column to 0 and the homogeneous entry to 1.

Parameters:

- `dst`: Receives the matrix.
- `src`: Matrix to copy.

### Graphu64_InterpolateWrappedValue

```c
f32 Graphu64_InterpolateWrappedValue(f32 fraction, f32 first, f32 second);
```

Interpolates between two values of a periodic quantity along the shorter way round.

Behavior:

- Wraps both values into one period, moves the second by one period when that makes the gap shorter, interpolates by the fraction and wraps the result.

Parameters:

- `fraction`: Blend from 0 (first) to 1 (second).
- `first`: First value.
- `second`: Second value.

Returns: The interpolated value inside one period.

### Graphu64_GetWrappedDifference

```c
f32 Graphu64_GetWrappedDifference(f32 firstValue, f32 secondValue);
```

Measures the signed gap between two values of a periodic quantity.

Behavior:

- Wraps both values into one period, moves the second by one period when that makes the gap shorter, and returns the first minus the second.

Parameters:

- `firstValue`: First value.
- `secondValue`: Second value.

Returns: The signed difference by the shorter way round.

### Graphu64_WrapPeriodicValue

```c
void Graphu64_WrapPeriodicValue(f32 *value);
```

Wraps a periodic value into one period.

Behavior:

- Adds the period step while the value is below the lower limit, then subtracts the wrap step while it is at or above the upper limit.

Parameters:

- `value`: Value, wrapped in place.

### MultiplyQuaternions

```c
void MultiplyQuaternions(void *productQuaternion, void *leftQuaternion, void *rightQuaternion);
```

Pointer hazard: The output MUST NOT overlap either input.

Multiplies two quaternions.

Behavior:

- Writes the Hamilton product right times left, stored as x, y, z, w.

Parameters:

- `productQuaternion`: Receives the product.
- `leftQuaternion`: Quaternion applied as the right-hand factor.
- `rightQuaternion`: Quaternion applied as the left-hand factor.

### Graphu64_NormalizeQuaternion

```c
void Graphu64_NormalizeQuaternion(f32 *rotation);
```

Scales a quaternion to unit length in place.

Behavior:

- Divides each of the four components by the quaternion's length. A zero quaternion is left alone.

Parameters:

- `rotation`: Quaternion as x, y, z, w.

### MatrixFromQuaternion

```c
void MatrixFromQuaternion(f32 *q, f32 *m);
```

Builds a rotation matrix from a quaternion.

Behavior:

- Fills the upper 3x3 block of the 4x4 matrix with the rotation the quaternion describes, sets the fourth column and the translation row to 0 and the homogeneous entry to 1.

Parameters:

- `q`: Quaternion as x, y, z, w.
- `m`: Receives the 4x4 matrix.

Note: The quaternion SHOULD be unit length.

### Graphu64_InterpolateQuaternionComponents

```c
void Graphu64_InterpolateQuaternionComponents(CQuatern *cQuatern, f32 t, void *savedComponent, void *b);
```

Blends two quaternions component by component.

Behavior:

- Stores left plus t times (right minus left) for each component. The result is not renormalised.

Parameters:

- `cQuatern`: Receives the blend.
- `t`: Blend from 0 (left) to 1 (right).
- `savedComponent`: Left quaternion.
- `b`: Right quaternion.

### Graphu64_ApproachQuaternion

```c
void Graphu64_ApproachQuaternion(CQuatern *rotation, CQuatern *target);
```

Turns a rotation toward a target rotation over time.

Behavior:

- Measures the angle between the two quaternions. A nonzero angle moves the rotation toward the target by a step that scales with the angle and the frame time, clamped to 0 through 1, using the linear fallback interpolation.

Parameters:

- `rotation`: Rotation quaternion, changed in place.
- `target`: Target quaternion.

### cross_edges

```c
static inline CVector3 *cross_edges(CVector3 *out, Node75 *node);
```

Pointer hazard: The cache is keyed by node address and goes stale if that node's vertices change.

Computes the cross product of a node's ceiling edges, cached for the last node seen.

Behavior:

- Recomputes g_cachedCeilingCrossProduct for a new node, or sets (0, g_defaultCeilingNormalY, 0) without a node, records the node and copies the product out.

Parameters:

- `out`: Receives the product.
- `node`: Collision node, or null.

Returns: The out pointer.

### Graphu64_ReturnWithoutWork

```c
void Graphu64_ReturnWithoutWork(void);
```

Placeholder with no work to do.

Behavior:

- Returns at once and touches no state.

### Graphu64_ResetRandomSeeds

```c
void Graphu64_ResetRandomSeeds(void);
```

Resets both random number seeds.

Behavior:

- Sets the primary and secondary seeds to 0xE3F635E3.

### Graphu64_NextRandom

```c
s32 Graphu64_NextRandom(void);
```

Draws a random number from the primary seed.

Behavior:

- Steps the primary seed with a linear congruential generator and returns its halves swapped, masked to the random value range.

Returns: The random number.

### Graphu64_NextRandomValue

```c
s32 Graphu64_NextRandomValue(void);
```

Draws a random number from the secondary seed.

Behavior:

- Steps the secondary seed with the same generator as the primary seed and returns its halves swapped, masked to the random value range.

Returns: The random number.

### Graphu64_RandomFloat

```c
f32 Graphu64_RandomFloat(f32 range);
```

Draws a random float scaled by a range.

Behavior:

- Steps the primary seed, takes 15 bits of it and returns that scaled to the range times a fixed factor.

Parameters:

- `range`: Scale of the result.

Returns: A random float from 0 up to about the range.

### Graphu64_ArcCos

```c
f32 Graphu64_ArcCos(f32 cosineValue);
```

Computes an arc cosine from a lookup table.

Behavior:

- Scales the cosine into a table position and interpolates between the two nearest table samples. Negative inputs use the mirrored table and subtract the angle from the negative base angle.

Parameters:

- `cosineValue`: Cosine from -1 to 1.

Returns: Angle in radians.

### Graphu64_IntegrateBoundedValue

```c
f32 Graphu64_IntegrateBoundedValue(f32 value, f32 velocity, f32 limit);
```

Moves a value by a velocity and keeps it inside a limit.

Behavior:

- Returns the value unchanged when it is at or past the limit the velocity pushes toward. A velocity opposing the value's sign is first scaled by a constant; the value then gains velocity times frame time and is clamped on the side of the velocity.

Parameters:

- `value`: Current value.
- `velocity`: Change per tick.
- `limit`: Largest absolute value.

Returns: The new value.

### Graphu64_DecayToZero

```c
f32 Graphu64_DecayToZero(f32 value, f32 rate);
```

Moves a value toward zero over time.

Behavior:

- Reduces the magnitude of the value by the rate times the frame time and stops at 0 instead of passing it.

Parameters:

- `value`: Current value.
- `rate`: Change per tick.

Returns: The new value.

### Graphu64_ApproachValue

```c
f32 Graphu64_ApproachValue(f32 current, f32 target, f32 rate);
```

Moves a value toward a target over time.

Behavior:

- Changes the value by the rate times the frame time toward the target and stops at the target instead of passing it.

Parameters:

- `current`: Current value.
- `target`: Target value.
- `rate`: Change per tick.

Returns: The new value.

### Graphu64_EaseValueToward

```c
void Graphu64_EaseValueToward(f32 *value, f32 target, f32 rate);
```

Eases a value toward a target over time.

Behavior:

- A rate equal to the snap constant sets the value to the target at once. Otherwise it adds the remaining distance times the rate and the frame time and stops at the target instead of passing it.

Parameters:

- `value`: Value, changed in place.
- `target`: Target value.
- `rate`: Easing rate.

### Graphu64_IntegrateBoundedInteger

```c
s32 Graphu64_IntegrateBoundedInteger(s32 value, s32 velocity, s32 limit);
```

Moves an integer by a velocity and keeps it inside a limit.

Behavior:

- Adds the velocity times the frame time, truncated, to the value. A negative velocity clamps to the negated limit and any other velocity clamps to the limit.

Parameters:

- `value`: Current value.
- `velocity`: Change per tick.
- `limit`: Largest allowed absolute value.

Returns: The new value.

### Graphu64_NegateWrappedValue

```c
f32 Graphu64_NegateWrappedValue(f32 value);
```

Wraps a periodic value into one period and negates it.

Behavior:

- Adds the lower period step while the value is below the lower limit, subtracts the upper period step while it is above the upper limit, and returns the negation.

Parameters:

- `value`: Value to wrap.

Returns: The wrapped value with its sign flipped.

### Graphu64_GetNegatedWrappedDifference

```c
f32 Graphu64_GetNegatedWrappedDifference(f32 angleA, f32 angleB);
```

Measures the wrapped difference between two angles with its sign flipped.

Behavior:

- Wraps the second angle into one period, subtracts it from the first, wraps that difference into one period and returns the negation.

Parameters:

- `angleA`: First angle.
- `angleB`: Second angle.

Returns: The negated wrapped difference.

### Graphu64_RandomBetween

```c
f32 Graphu64_RandomBetween(f32 shakeMin, f32 shakeMax);
```

Draws a random value between two numbers.

Behavior:

- Steps the primary seed, reduces the draw to 10000 steps and mixes the two numbers by that share.

Parameters:

- `shakeMin`: Number mixed in by the draw.
- `shakeMax`: Number mixed in by the rest of the draw.

Returns: A value between the two numbers.

### Graphu64_UpdateCountdown

```c
s32 Graphu64_UpdateCountdown(f32 *countdown);
```

Counts a timer down by the frame time.

Behavior:

- Subtracts the frame time from the countdown. A countdown that reaches 0 or below is set to 0 and reported as expired.

Parameters:

- `countdown`: Timer in ticks, changed in place.

Returns: 1 when the countdown expired, otherwise 0.

### Graphu64_InitializeEdge

```c
void Graphu64_InitializeEdge(GeometryEdge *geometryEdge, void *startPoint, void *endPoint);
```

Builds a ground plane edge from two points.

Behavior:

- Stores both end points and the direction between them, and a horizontal normal perpendicular to the direction in the x and z plane.

Parameters:

- `geometryEdge`: Receives the edge.
- `startPoint`: Edge start.
- `endPoint`: Edge end.

Note: The normal is not unit length and unitDirection is not set.

### Graphu64_NormalizeEdgeHorizontal

```c
void Graphu64_NormalizeEdgeHorizontal(GeometryEdge *geometryEdge);
```

Stores an edge direction scaled to unit horizontal length.

Behavior:

- Divides all three direction components by the length in the x and z plane. A vertical edge gets a zero unit direction.

Parameters:

- `geometryEdge`: Edge whose unitDirection is written.

### Graphu64_NormalizeEdgeDirection

```c
void Graphu64_NormalizeEdgeDirection(GeometryEdge *geometryEdge);
```

Stores the unit direction of an edge.

Behavior:

- Divides the edge direction by its full length. A zero length edge gets a zero unit direction.

Parameters:

- `geometryEdge`: Edge, whose unit direction is written.

### Graphu64_GetHorizontalIntersectionParameter

```c
s32 Graphu64_GetHorizontalIntersectionParameter(f32 *edgePlane, f32 *intersectingEdge, f32 *parameterOutput);
```

Finds where one edge crosses the line of another in the ground plane.

Behavior:

- Writes the distance along the crossing edge's unit direction at which it meets the line. It fails when that direction is perpendicular to the line's normal, that is, parallel to the line.

Parameters:

- `edgePlane`: GeometryEdge giving the line by its start and normal.
- `intersectingEdge`: GeometryEdge whose start and unitDirection MUST be set.
- `parameterOutput`: Receives the distance; unchanged on failure.

Returns: 1 when a crossing exists, otherwise 0.

### Graphu64_IsPointOnPositiveEdgeSide

```c
s32 Graphu64_IsPointOnPositiveEdgeSide(GeometryEdge *geometryEdge, void *pointPosition);
```

Tells which side of an edge a point lies on in the ground plane.

Behavior:

- Dots the vector from the edge start to the point with the edge's horizontal normal.

Parameters:

- `geometryEdge`: Edge.
- `pointPosition`: Point to test.

Returns: 1 when the point is on the positive side, otherwise 0.

### Graphu64_BuildLookAtMatrix

```c
void Graphu64_BuildLookAtMatrix(float mf[4][4], float xEye, float yEye, float zEye, float xAt, float yAt, float zAt, float xUp, float yUp, float zUp);
```

Pointer hazard: An eye equal to the target divides by zero.

Builds a look-at matrix from an eye, a target and an up vector.

Behavior:

- Starts from the identity, takes the normalised look direction, builds the right axis from up cross look with a fallback when they are parallel, and builds the true up axis from look cross right. The axes and the negated eye projections fill the matrix.

Parameters:

- `mf`: Receives the 4x4 matrix.
- `xEye`: Eye x.
- `yEye`: Eye y.
- `zEye`: Eye z.
- `xAt`: Target x.
- `yAt`: Target y.
- `zAt`: Target z.
- `xUp`: Up x.
- `yUp`: Up y.
- `zUp`: Up z.

### Graphu64_GetCachedSurfaceNormal

```c
CVector3 *Graphu64_GetCachedSurfaceNormal(CVector3 *out, Node75 *node);
```

Gives the unit surface normal of a path node.

Behavior:

- Returns the normalised cross product of the node's ceiling edges, cached in g_cachedSurfaceNormal for the last node seen. A null node gives (0, g_cachedSurfaceDefaultNormalY, 0).

Parameters:

- `out`: Receives the normal.
- `node`: Path node, or null.

Returns: The out pointer.

### Graphu64_GetTrianglePlaneHeight

```c
f32 Graphu64_GetTrianglePlaneHeight(Node75 *node, f32 x, f32 z);
```

Gives the height of a path node's ceiling plane at a point.

Behavior:

- Recomputes the cached edge cross product for a new node and solves the plane at (x, z). A plane with zero y normal gives the average ceiling of the three vertices.

Parameters:

- `node`: Path node, or null.
- `x`: World x.
- `z`: World z.

Returns: The plane height, or 0 for a null node.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [material_tree](../../Include/Common/material_tree.md), [vector](../../Include/Common/vector.md), [types](../../Include/types.md), [gregion](gregion.md)
- Used By: [collision_ray](../../Include/Anim/collision_ray.md), [particle](particle.md)
- Related Blobs: none
