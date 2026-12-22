<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ghot.md) | [Up](../../Home.md) | [Next](gregion.md)

# graphics_math

Source: `Include/Engine/graphics_math.h`, `Source/Engine/graphics_math.c`

## Data

### struct MatrixF

```c
struct MatrixF
```

No docblock yet.

## Functions

### Graphu64_TransformBoundingBox

```c
void Graphu64_TransformBoundingBox(f32 m[4][4], ModelBoundingBox *box, ModelBoundingBox *out);
```

No docblock yet.

### Graphu64_InvertAffineMatrix

```c
void Graphu64_InvertAffineMatrix(f32 *out, f32 *m);
```

Invert a row-major affine 4x4 transform, copying singular inputs unchanged.

Parameters:

- `out`: Destination for the 16-float inverse; it must not overlap `m`.
- `m`: Source matrix stored as four contiguous rows. Its last column is (0, 0, 0, 1), its final row holds translation, and it transforms row vectors. Computes the determinant and adjugate of the upper-left 3x3 linear block, scales them by the reciprocal determinant, then derives the inverse translation as -translation * inverse_linear. If the determinant is exactly zero, all 16 source elements are copied to `out` instead. Game role: Callers invert model or camera transforms so positions can be moved from world space into object-local or view space for spatial and rendering calculations.

### Graphu64_ComputeViewMatrix

```c
void Graphu64_ComputeViewMatrix(MatrixF *mtx, CVector3 *eye, CVector3 *target, CVector3 *up);
```

No docblock yet.

### Graphu64_MultiplyAffineMatrices

```c
void Graphu64_MultiplyAffineMatrices(f32 *out, f32 *left, f32 *right);
```

Multiply two affine 4x4 matrices into the output matrix.

### Graphu64_MultiplyMatrices

```c
void Graphu64_MultiplyMatrices(f32 *out, f32 *left, f32 *right);
```

Multiply two column-addressed 4x4 matrices into the output matrix.

### GraphU64_PackFixedMatrix

```c
void GraphU64_PackFixedMatrix(f32 *src, FixedPointMatrix *dst);
```

No docblock yet.

### Graphu64_ConvertMatrixToFixed

```c
void Graphu64_ConvertMatrixToFixed(f32 *src, FixedPointMatrix *dst);
```

No docblock yet.

### Graphu64_UnpackFixedMatrix

```c
void Graphu64_UnpackFixedMatrix(f32 *dst, FixedPointMatrix *src);
```

No docblock yet.

### Graphu64_ConvertMatrixToFloat

```c
void Graphu64_ConvertMatrixToFloat(f32 *dst, FixedPointMatrix *src);
```

No docblock yet.

### Graphu64_InterpolateQuaternionArc

```c
void Graphu64_InterpolateQuaternionArc(CQuatern *out, f32 amount, CQuatern *a, CQuatern *b);
```

No docblock yet.

### Graphu64_InterpolateQuaternionWithLinearFallback

```c
void Graphu64_InterpolateQuaternionWithLinearFallback(CQuatern *out, f32 amount, CQuatern *a, CQuatern *b);
```

No docblock yet.

### Graphu64_BlendRandomDirection

```c
CVector3 Graphu64_BlendRandomDirection(CVector3 *in, f32 amount);
```

No docblock yet.

### Graphu64_BlendRandomXDirection

```c
CVector3 Graphu64_BlendRandomXDirection(CVector3 *in, f32 amount);
```

No docblock yet.

### Graphu64_BlendRandomYDirection

```c
CVector3 Graphu64_BlendRandomYDirection(CVector3 *in, f32 amount);
```

No docblock yet.

### Graphu64_BlendRandomZDirection

```c
CVector3 *Graphu64_BlendRandomZDirection(CVector3 *out, CVector3 *in, f32 amount);
```

No docblock yet.

### Graphu64_BuildDirectionQuaternion

```c
CQuatern Graphu64_BuildDirectionQuaternion(CVector3 *input);
```

No docblock yet.

### Graphu64_GetHorizontalAngle

```c
f32 Graphu64_GetHorizontalAngle(CVector3 *direction);
```

Heading of a direction in the XZ plane: acos of the dominant axis, clamped to [-1, 1].

### WrapAngle

```c
static inline f32 WrapAngle(f32 angle);
```

Wrap an angle into [-pi, pi].

### Graphu64_GetAngleDistance

```c
f32 Graphu64_GetAngleDistance(f32 target, f32 current);
```

Absolute angle between two headings, each wrapped into [-pi, pi].

### Graphu64_MultiplyVectorComponents

```c
void Graphu64_MultiplyVectorComponents(CVector3 *result, CVector3 *left, CVector3 *right);
```

Component-wise multiply two 3-vectors.

### Graphu64_AddVec3

```c
void Graphu64_AddVec3(CVector3 *result, CVector3 *left, CVector3 *right);
```

Add two three-component vectors.

### Graphu64_SubtractVectors

```c
void Graphu64_SubtractVectors(CVector3 *difference, CVector3 *leftVector, CVector3 *rightVector);
```

Subtract the right vector from the left vector.

### Graphu64_ScaleVector

```c
void Graphu64_ScaleVector(void *output, void *input, f32 scaleFactor);
```

Scale a 3-vector (inputVector) by a scalar (scaleFactor), store into scaledVector.

### Graphu64_InterpolateVector

```c
void Graphu64_InterpolateVector(CVector3 *result, f32 t, CVector3 *start, CVector3 *end);
```

Lerp a 3-component vector: out = a + t * (b - a).

### Graphu64_CrossVectors

```c
void Graphu64_CrossVectors(CVector3 *out, CVector3 *left, CVector3 *right);
```

Cross product of two vectors, written directly to the output (no aliasing guard).

### Graphu64_NormalizeVec3

```c
void Graphu64_NormalizeVec3(f32 *vectorComponents);
```

No docblock yet.

### Graphu64_InterpolateAtHeight

```c
void Graphu64_InterpolateAtHeight(CVector3 *out, CVector3 *start, CVector3 *end, f32 y);
```

Intersect a line segment with a horizontal plane and write the point.

### Graphu64_ReflectVector

```c
void *Graphu64_ReflectVector(CVector3 *result, CVector3 *remaining, CVector3 *planeNormal, f32 restitution);
```

No docblock yet.

### Graphu64_ProjectVectorOntoPlane

```c
void *Graphu64_ProjectVectorOntoPlane(CVector3 *result, CVector3 *remaining, CVector3 *planeNormal);
```

No docblock yet.

### normalizeProjectionNormal

```c
static inline void normalizeProjectionNormal(CVector3 *normal);
```

No docblock yet.

### projectionCross

```c
static inline void projectionCross(CVector3 *normal, CVector3 *a, CVector3 *b);
```

No docblock yet.

### projectionScale

```c
static inline void projectionScale(CVector3 *out, CVector3 *normal, f32 projection);
```

No docblock yet.

### Graphu64_ProjectOntoCrossNormal

```c
CVector3 *Graphu64_ProjectOntoCrossNormal(CVector3 *out, CVector3 *value, CVector3 *a, CVector3 *b);
```

No docblock yet.

### project

```c
static __inline__ CVector3 project(CVector3 *vector, CVector3 *planeNormal);
```

No docblock yet.

### Graphu64_ProjectVectorPreservingLength

```c
CVector3 Graphu64_ProjectVectorPreservingLength(CVector3 *remaining, CVector3 *planeNormal);
```

No docblock yet.

### Graphu64_LimitVectorLength

```c
s32 Graphu64_LimitVectorLength(f32 *vectorComponents, f32 maximumLength);
```

No docblock yet.

### Graphu64_NoOperation

```c
void Graphu64_NoOperation(void);
```

No docblock yet.

### Graphu64_GetVerticalAngle

```c
f32 Graphu64_GetVerticalAngle(f32 *delta);
```

No docblock yet.

### Graphu64_GetSquaredDistance

```c
f32 Graphu64_GetSquaredDistance(f32 *a, f32 *b);
```

No docblock yet.

### Graphu64_GetPointDistance

```c
f32 Graphu64_GetPointDistance(f32 *a, f32 *b);
```

No docblock yet.

### Graphu64_ClampMotionLength

```c
void Graphu64_ClampMotionLength(CVector3 *motion, f32 maximumLength);
```

No docblock yet.

### Graphu64_IdentityMatrix

```c
void Graphu64_IdentityMatrix(Matrix *matrixStorage);
```

Reset the matrix to identity-diagonal * g_identityAndFixedMatrixConstants, zeroing the rest.

### Graphu64_ClampMatrixToFixedRange

```c
void Graphu64_ClampMatrixToFixedRange(f32 *matrixComponents);
```

No docblock yet.

### Graphu64_TransformPoint

```c
void Graphu64_TransformPoint(Matrix *matrix, void *inputPoint, void *transformedPoint);
```

No docblock yet.

### Graphu64_TransformPoints

```c
void Graphu64_TransformPoints(f32 *m, f32 *in, f32 *out, u32 count);
```

No docblock yet.

### Graphu64_ProjectPoint

```c
void Graphu64_ProjectPoint(Matrix *matrix, void *inputPoint, CVector3 *localDirection);
```

No docblock yet.

### Graphu64_TransformDirection

```c
void Graphu64_TransformDirection(Matrix *matrix, void *inputDirection, void *transformedDirection);
```

No docblock yet.

### Graphu64_TransformDirectionTranspose

```c
void Graphu64_TransformDirectionTranspose(Matrix *matrix, void *inputDirection, void *outputDirection);
```

No docblock yet.

### Graphu64_BuildTranslationMatrix

```c
void Graphu64_BuildTranslationMatrix(Matrix *matrix, f32 translationX, f32 translationY, f32 translationZ);
```

No docblock yet.

### Graphu64_BuildScaleMatrix

```c
void Graphu64_BuildScaleMatrix(Matrix *matrix, f32 scaleX, f32 scaleY, f32 scaleZ);
```

No docblock yet.

### Graphu64_BuildAxisAngleMatrix

```c
void Graphu64_BuildAxisAngleMatrix(f32 (*mfThis)[4], f32 Theta, f32 X, f32 Y, f32 Z);
```

No docblock yet.

### Graphu64_MatrixFromEulerXYZ

```c
void Graphu64_MatrixFromEulerXYZ(f32 *m, f32 x, f32 y, f32 z);
```

No docblock yet.

### Graphu64_RunCountdown

```c
void Graphu64_RunCountdown(void);
```

Trivial busy-wait delay loop (no side effects).

### CopyMatrix

```c
void CopyMatrix(float *destinationMatrix, float *sourceMatrix);
```

No docblock yet.

### Graphu64_TransposeMatrixBasis

```c
void Graphu64_TransposeMatrixBasis(f32 *destination, f32 *source);
```

No docblock yet.

### Graphu64_BuildPlaneProjectionMatrix

```c
void Graphu64_BuildPlaneProjectionMatrix(void *projection, CVector3 *projectionDirection, f32 plane);
```

No docblock yet.

### BuildDirectionMatrix

```c
void BuildDirectionMatrix(CMatrix4 *matrix, CVector3 *direction);
```

No docblock yet.

### Graphu64_GetMatrixTranslation

```c
void Graphu64_GetMatrixTranslation(char *object, float *output);
```

Copy the three floating components.

### Graphu64_GetMatrixScale

```c
void Graphu64_GetMatrixScale(Matrix *matrix, f32 *scaleOutput);
```

No docblock yet.

### TranslateMatrixLocal

```c
void TranslateMatrixLocal(Matrix *matrix, f32 tiltX, f32 lift, f32 translationZ);
```

No docblock yet.

### TranslateMatrix

```c
void TranslateMatrix(char *object, float x, float y, float z);
```

Add three floating arguments to the vector.

### ScaleMatrixLocal

```c
void ScaleMatrixLocal(Matrix *matrix, f32 sx, f32 sy, f32 sz);
```

Scale the first three rows of a matrix's basis columns by sx, sy, sz.

### Graphu64_CopyScaledMatrix

```c
void Graphu64_CopyScaledMatrix(f32 *destination, f32 *source, f32 sx, f32 sy, f32 sz);
```

No docblock yet.

### Graphu64_ScaleMatrixWorld

```c
void Graphu64_ScaleMatrixWorld(Matrix *matrix, f32 sx, f32 sy, f32 sz);
```

Scale the xyz columns of a 4-row matrix by sx, sy, sz.

### BuildPitchMatrix

```c
void BuildPitchMatrix(struct CMatrix4 *rest, f32 pitchAngle);
```

No docblock yet.

### BuildYawMatrix

```c
void BuildYawMatrix(CMatrix4 *matrixStorage, f32 yawAngle);
```

No docblock yet.

### BuildRollMatrix

```c
void BuildRollMatrix(struct CMatrix4 *matrix, f32 rollAngle);
```

No docblock yet.

### PitchMatrixLocal

```c
void PitchMatrixLocal(CMatrix4 *matrixStorage, f32 pitchAngle);
```

No docblock yet.

### PitchMatrix

```c
void PitchMatrix(CMatrix4 *matrixStorage, f32 pitchAngle);
```

No docblock yet.

### YawMatrixLocal

```c
void YawMatrixLocal(CMatrix4 *matrix, f32 yawAngle);
```

No docblock yet.

### YawMatrix

```c
void YawMatrix(CMatrix4 *matrix, f32 yawAngle);
```

No docblock yet.

### RollMatrixLocal

```c
void RollMatrixLocal(CMatrix4 *matrix, f32 rollAngle);
```

No docblock yet.

### RollMatrix

```c
void RollMatrix(CMatrix4 *matrixStorage, f32 rollAngle);
```

No docblock yet.

### SwapMatrixUpForward

```c
void SwapMatrixUpForward(struct CMatrix4 *object);
```

Swap the two float-groups and 0x20 (three floats each).

### Graphu64_CopySwappedMatrixBasis

```c
void Graphu64_CopySwappedMatrixBasis(f32 *dst, f32 *src);
```

No docblock yet.

### Graphu64_SwapMatrixCoordinates

```c
void Graphu64_SwapMatrixCoordinates(struct CMatrix4 *object);
```

Swap the two floats within each of the object's four 0x10-byte records.

### Graphu64_CopySwappedMatrixCoordinates

```c
void Graphu64_CopySwappedMatrixCoordinates(f32 *dst, f32 *src);
```

No docblock yet.

### Graphu64_InterpolateWrappedValue

```c
f32 Graphu64_InterpolateWrappedValue(f32 fraction, f32 first, f32 second);
```

No docblock yet.

### Graphu64_GetWrappedDifference

```c
f32 Graphu64_GetWrappedDifference(f32 firstValue, f32 secondValue);
```

No docblock yet.

### Graphu64_WrapPeriodicValue

```c
void Graphu64_WrapPeriodicValue(f32 *value);
```

No docblock yet.

### MultiplyQuaternions

```c
void MultiplyQuaternions(void *productQuaternion, void *leftQuaternion, void *rightQuaternion);
```

No docblock yet.

### Graphu64_NormalizeQuaternion

```c
void Graphu64_NormalizeQuaternion(f32 *rotation);
```

No docblock yet.

### MatrixFromQuaternion

```c
void MatrixFromQuaternion(f32 *q, f32 *m);
```

No docblock yet.

### Graphu64_InterpolateQuaternionComponents

```c
void Graphu64_InterpolateQuaternionComponents(CQuatern *cQuatern, f32 t, void *savedComponent, void *b);
```

Lerp a 4-component vector: out = a + t * (b - a).

### Graphu64_ApproachQuaternion

```c
void Graphu64_ApproachQuaternion(CQuatern *rotation, CQuatern *target);
```

No docblock yet.

### cross_edges

```c
static inline CVector3 *cross_edges(CVector3 *out, Node75 *node);
```

No docblock yet.

### Graphu64_ReturnWithoutWork

```c
void Graphu64_ReturnWithoutWork(void);
```

Perform the no-op callback.

### Graphu64_ResetRandomSeeds

```c
void Graphu64_ResetRandomSeeds(void);
```

Store a fill pattern into two paired global words.

### Graphu64_NextRandom

```c
s32 Graphu64_NextRandom(void);
```

No docblock yet.

### Graphu64_NextRandomValue

```c
s32 Graphu64_NextRandomValue(void);
```

No docblock yet.

### Graphu64_RandomFloat

```c
f32 Graphu64_RandomFloat(f32 range);
```

LCG PRNG step scaled into [0, range * g_randomFloatRangeScale) as a float.

### Graphu64_ArcCos

```c
f32 Graphu64_ArcCos(f32 cosineValue);
```

No docblock yet.

### Graphu64_IntegrateBoundedValue

```c
f32 Graphu64_IntegrateBoundedValue(f32 value, f32 velocity, f32 limit);
```

No docblock yet.

### Graphu64_DecayToZero

```c
f32 Graphu64_DecayToZero(f32 value, f32 rate);
```

No docblock yet.

### Graphu64_ApproachValue

```c
f32 Graphu64_ApproachValue(f32 current, f32 target, f32 rate);
```

No docblock yet.

### Graphu64_EaseValueToward

```c
void Graphu64_EaseValueToward(f32 *value, f32 target, f32 rate);
```

No docblock yet.

### Graphu64_IntegrateBoundedInteger

```c
s32 Graphu64_IntegrateBoundedInteger(s32 value, s32 velocity, s32 limit);
```

No docblock yet.

### Graphu64_NegateWrappedValue

```c
f32 Graphu64_NegateWrappedValue(f32 value);
```

No docblock yet.

### Graphu64_GetNegatedWrappedDifference

```c
f32 Graphu64_GetNegatedWrappedDifference(f32 angleA, f32 angleB);
```

No docblock yet.

### Graphu64_RandomBetween

```c
f32 Graphu64_RandomBetween(f32 shakeMin, f32 shakeMax);
```

No docblock yet.

### Graphu64_UpdateCountdown

```c
s32 Graphu64_UpdateCountdown(f32 *countdown);
```

No docblock yet.

### Graphu64_InitializeEdge

```c
void Graphu64_InitializeEdge(GeometryEdge *geometryEdge, void *startPoint, void *endPoint);
```

Copy two 3-vectors, then derive an edge vector, its z-component twice, and a negated x.

### Graphu64_NormalizeEdgeHorizontal

```c
void Graphu64_NormalizeEdgeHorizontal(GeometryEdgeDirectionView *geometryEdge);
```

No docblock yet.

### Graphu64_NormalizeEdgeDirection

```c
void Graphu64_NormalizeEdgeDirection(GeometryEdgeDirectionView *geometryEdge);
```

No docblock yet.

### Graphu64_GetHorizontalIntersectionParameter

```c
s32 Graphu64_GetHorizontalIntersectionParameter(f32 *edgePlane, f32 *intersectingEdge, f32 *parameterOutput);
```

No docblock yet.

### Graphu64_IsPointOnPositiveEdgeSide

```c
s32 Graphu64_IsPointOnPositiveEdgeSide(GeometryEdge *geometryEdge, void *pointPosition);
```

Half-plane test: is pointPosition on the positive side of geometryEdge's normal?

### Graphu64_BuildLookAtMatrix

```c
void Graphu64_BuildLookAtMatrix(float mf[4][4], float xEye, float yEye, float zEye, float xAt, float yAt, float zAt, float xUp, float yUp, float zUp);
```

No docblock yet.

### Graphu64_GetCachedSurfaceNormal

```c
CVector3 *Graphu64_GetCachedSurfaceNormal(CVector3 *out, Node75 *node);
```

No docblock yet.

### Graphu64_GetTrianglePlaneHeight

```c
f32 Graphu64_GetTrianglePlaneHeight(Node75 *node, f32 x, f32 z);
```

No docblock yet.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [material_tree](../../Include/Common/material_tree.md), [vector](../../Include/Common/vector.md), [types](../../Include/types.md), [gregion](gregion.md)
- Used By: none
- Related Blobs: none
