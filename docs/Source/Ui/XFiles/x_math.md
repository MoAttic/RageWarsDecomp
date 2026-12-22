<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Tsmos/Smp/smp_slider.md) | [Up](../../../Home.md) | [Next](x_plus.md)

# x_math

Source: `Include/Ui/XFiles/x_math.h`, `Source/Ui/XFiles/x_math.c`

## Data

### struct RotationMatrixWords

```c
struct RotationMatrixWords
```

No docblock yet.

### struct MatrixRecord

```c
struct MatrixRecord
```

No docblock yet.

### struct Matrix3x4View

```c
struct Matrix3x4View
```

No docblock yet.

## Functions

### ScaleDoubleExponent

```c
double ScaleDoubleExponent(double value, int shift);
```

No docblock yet.

### Frexp

```c
static inline f64 Frexp(f64 value, s32 *exponent);
```

No docblock yet.

### NaturalLogDouble

```c
f64 NaturalLogDouble(f64 value);
```

No docblock yet.

### exp_inline

```c
static inline f64 exp_inline(f64 x);
```

No docblock yet.

### XMath_PowerDouble

```c
f64 XMath_PowerDouble(f64 x, f64 y);
```

No docblock yet.

### floor_inline

```c
static inline f64 floor_inline(f64 value);
```

No docblock yet.

### ceil_inline

```c
static inline f64 ceil_inline(f64 value);
```

No docblock yet.

### FloatModulo

```c
double FloatModulo(double x, double y);
```

No docblock yet.

### XMath_ConvertZyxToYxzAngles

```c
void XMath_ConvertZyxToYxzAngles(f32 *angles);
```

No docblock yet.

### XMath_ConvertZyxToYzxAngles

```c
void XMath_ConvertZyxToYzxAngles(CVector3 *angles);
```

No docblock yet.

### XMath_ConvertYzxToZyxAngles

```c
void XMath_ConvertYzxToZyxAngles(CVector3 *angles);
```

No docblock yet.

### XMath_ConvertYxzToZyxAngles

```c
void XMath_ConvertYxzToZyxAngles(f32 *angles);
```

No docblock yet.

### XMath_EvaluateSine

```c
f32 XMath_EvaluateSine(f32 angle);
```

No docblock yet.

### XMath_EvaluateSineCosine

```c
void XMath_EvaluateSineCosine(f32 angle, f32 *sinOut, f32 *cosOut);
```

No docblock yet.

### exp_inline_tanh

```c
static inline f64 exp_inline_tanh(f64 x);
```

No docblock yet.

### XMath_EvaluateHyperbolicTangent

```c
f64 XMath_EvaluateHyperbolicTangent(f64 x);
```

No docblock yet.

### XMath_EvaluateArcTangentTwo

```c
f32 XMath_EvaluateArcTangentTwo(f32 y, f32 x);
```

No docblock yet.

### safeSqrt

```c
static inline f32 safeSqrt(f32 value);
```

Square root that returns 0 for zero or negative input.

### vectorLength

```c
static inline f32 vectorLength(f32 *v);
```

Length of a 3-vector.

### arcSin

```c
static inline f32 arcSin(f32 x);
```

Arc sine by polynomial: clamps to [-1, 1], pi/2 - sqrt(1 - |x|) * poly(|x|), sign restored.

### arcCos

```c
static inline f32 arcCos(f32 x);
```

Arc cosine as pi/2 - arcSin.

### VectorAngle

```c
f32 VectorAngle(f32 *a, f32 *b);
```

Angle between two 3-vectors, 0 when either has zero length.

### XMath_ClipPolygonToPlane

```c
s32 XMath_ClipPolygonToPlane(CVector3 *out, s32 *outCount, CVector3 *in, s32 n, f32 a, f32 b, f32 c, f32 d);
```

No docblock yet.

### MatrixFromAngles

```c
void MatrixFromAngles(MatrixF *matrix, f32 *angles);
```

No docblock yet.

### XMath_BuildYxzRotationMatrix

```c
void XMath_BuildYxzRotationMatrix(RotationMatrixWords *outputMatrix, CVector3 *angles);
```

No docblock yet.

### XMath_ExtractYxzAngles

```c
void XMath_ExtractYxzAngles(RotationMatrixWords *inputMatrix, CVector3 *outputAngles);
```

No docblock yet.

### XMath_ExtractZyxAngles

```c
void XMath_ExtractZyxAngles(RotationMatrixWords *inputMatrix, CVector3 *outputAngles);
```

No docblock yet.

### XMath_MultiplyMatrices

```c
void XMath_MultiplyMatrices(s32 matrix, s32 leftMatrix, s32 rightMatrix);
```

No docblock yet.

### safe_sqrt_invert

```c
static inline f32 safe_sqrt_invert(f32 x);
```

No docblock yet.

### normalize_x

```c
static inline void normalize_x(CVector3 *v);
```

No docblock yet.

### normalize_y

```c
static inline void normalize_y(CVector3 *v);
```

No docblock yet.

### cross

```c
static inline CVector3 cross(CVector3 *a, CVector3 *b);
```

No docblock yet.

### XMath_OrthogonalizeMatrixBasis

```c
void XMath_OrthogonalizeMatrixBasis(struct PlaneEquation *m);
```

No docblock yet.

### XMath_InvertAffineMatrix

```c
s32 XMath_InvertAffineMatrix(f32 *out, f32 *input);
```

No docblock yet.

### InvertMatrix

```c
s32 InvertMatrix(struct MatrixF *output, struct MatrixF *input);
```

No docblock yet.

### round_down

```c
static inline f64 round_down(f64 value);
```

No docblock yet.

### XMath_InitializeMath

```c
void XMath_InitializeMath(void);
```

Perform the pair of adjacent no-op hooks.

### XMath_ShutdownMath

```c
void XMath_ShutdownMath(void);
```

No docblock yet.

### XMath_SquareFloat

```c
f32 XMath_SquareFloat(f32 value);
```

No docblock yet.

### XMath_EvaluatePositiveSquareRoot

```c
void XMath_EvaluatePositiveSquareRoot(f32 value);
```

No docblock yet.

### XMath_EvaluateReciprocalSquareRoot

```c
f32 XMath_EvaluateReciprocalSquareRoot(f32 value);
```

No docblock yet.

### XMath_OffsetFloatRemainder

```c
f32 XMath_OffsetFloatRemainder(f32 value, f32 divisor);
```

No docblock yet.

### XMath_FloorDouble

```c
f64 XMath_FloorDouble(f64 value);
```

No docblock yet.

### XMath_CeilDouble

```c
f64 XMath_CeilDouble(f64 value);
```

No docblock yet.

### XMath_SplitDoubleFraction

```c
f64 XMath_SplitDoubleFraction(f64 value, f64 *whole);
```

No docblock yet.

### XMath_AbsoluteFloat

```c
f32 XMath_AbsoluteFloat(f32 value);
```

No docblock yet.

### XMath_AbsoluteInteger

```c
s32 XMath_AbsoluteInteger(s32 value);
```

No docblock yet.

### Log10Double

```c
f64 Log10Double(f64 value);
```

No docblock yet.

### XMath_EvaluateExponentialDouble

```c
f64 XMath_EvaluateExponentialDouble(f64 x);
```

No docblock yet.

### XMath_SplitDoubleExponent

```c
f64 XMath_SplitDoubleExponent(f64 value, s32 *exponent);
```

No docblock yet.

### XMath_EvaluateCosine

```c
void XMath_EvaluateCosine(f32 angle);
```

No docblock yet.

### XMath_EvaluateTangent

```c
f32 XMath_EvaluateTangent(f32 angle);
```

No docblock yet.

### XMath_EvaluateArcTangent

```c
f32 XMath_EvaluateArcTangent(f32 value);
```

No docblock yet.

### XMath_EvaluateArcSine

```c
f32 XMath_EvaluateArcSine(f32 x);
```

No docblock yet.

### XMath_EvaluateArcCosine

```c
f32 XMath_EvaluateArcCosine(f32 x);
```

No docblock yet.

### wrap_centered

```c
inline static f32 wrap_centered(f32 angle);
```

No docblock yet.

### XMath_WrapAnglePositive

```c
f32 XMath_WrapAnglePositive(f32 angle);
```

No docblock yet.

### XMath_WrapAngleCentered

```c
f32 XMath_WrapAngleCentered(f32 x);
```

No docblock yet.

### wrap

```c
inline static f32 wrap(f32 angle);
```

No docblock yet.

### centered

```c
static inline f32 centered(f32 x);
```

No docblock yet.

### safe_sqrt

```c
static inline f32 safe_sqrt(f32 x);
```

No docblock yet.

### XMath_SubtractAnglesCentered

```c
f32 XMath_SubtractAnglesCentered(f32 a, f32 b);
```

No docblock yet.

### Vector3Zero

```c
void Vector3Zero(float *vector);
```

Clear a three-component floating-point vector.

### Vector3Set

```c
void Vector3Set(void *destination, float xValue, float yValue, float zValue);
```

No docblock yet.

### Vector3Unpack

```c
void Vector3Unpack(float *source, float *xOut, float *yOut, float *zOut);
```

Split a three-float vector into three destinations.

### Vector3Copy

```c
void Vector3Copy(Triple *destination, Triple *source);
```

No docblock yet.

### Vector3Add

```c
void Vector3Add(void *destination, void *leftVector, void *rightVector);
```

Store the component-wise sum of the left and right vectors in the destination.

### Vector3Subtract

```c
void Vector3Subtract(void *destination, void *leftVector, void *rightVector);
```

Store the component-wise difference of the left and right vectors in the destination.

### Vector3Scale

```c
void Vector3Scale(void *destination, void *source, f32 scaleFactor);
```

Scale a 3-vector (source) by a scalar (scaleFactor), store into destination.

### Vector3Negate

```c
void Vector3Negate(void *destination, void *source);
```

Store the negated source vector in the destination.

### Vector3Distance

```c
void Vector3Distance(f32 *a, f32 *b);
```

No docblock yet.

### Vector3Dot

```c
f32 Vector3Dot(f32 *a, f32 *b);
```

No docblock yet.

### Vector3Cross

```c
void Vector3Cross(CVector3 *out, CVector3 *lhs, CVector3 *rhs);
```

Cross product of two vectors, written through a local temp to allow aliasing with out.

### XMath_EvaluateVectorLength

```c
void XMath_EvaluateVectorLength(CVector3 *vector);
```

No docblock yet.

### Vector3Normalize

```c
void Vector3Normalize(f32 *vector);
```

No docblock yet.

### Vector3RotatePitch

```c
void Vector3RotatePitch(CVector3 *destination, CVector3 *source, f32 angle);
```

No docblock yet.

### Vector3RotateYaw

```c
void Vector3RotateYaw(CVector3 *destination, CVector3 *source, f32 angle);
```

No docblock yet.

### Vector3RotateRoll

```c
void Vector3RotateRoll(CVector3 *destination, CVector3 *source, f32 angle);
```

No docblock yet.

### Vector3Angles

```c
void Vector3Angles(f32 *vector, f32 *pitchOut, f32 *yawOut);
```

No docblock yet.

### Vector3AnglesInverse

```c
void Vector3AnglesInverse(f32 *vector, f32 *pitchOut, f32 *yawOut);
```

No docblock yet.

### Vector3ProjectArray

```c
void Vector3ProjectArray(CVector3 *out, CVector3 *in, s32 n, f32 ox, f32 sx, f32 oy, f32 sy);
```

No docblock yet.

### Vector3IntersectPlane

```c
void Vector3IntersectPlane(CVector3 *intersectionOut, CVector3 *lineStart, CVector3 *lineEnd, f32 normalX, f32 normalY, f32 normalZ, f32 planeOffset);
```

No docblock yet.

### XMath_CopyMatrix

```c
void XMath_CopyMatrix(void *destination, void *source);
```

No docblock yet.

### XMath_SetMatrixElements

```c
void XMath_SetMatrixElements(MatrixRecord *matrix, float element00, float element01, float element02, float element03, float element10, float element11, float element12, float element13, float element20, float element21, float element22, float element23, float element30, float element31, float element32, float element33);
```

No docblock yet.

### XMath_ClearMatrix

```c
void XMath_ClearMatrix(s32 destination);
```

No docblock yet.

### XMath_SetIdentityMatrix

```c
void XMath_SetIdentityMatrix(s32 matrixAddress);
```

No docblock yet.

### XMath_TransposeMatrix

```c
void XMath_TransposeMatrix(f32 *matrix);
```

No docblock yet.

### XMath_SetMatrixScaleDiagonal

```c
void XMath_SetMatrixScaleDiagonal(Matrix *matrix, CVector3 *scale);
```

Scatter three floats from scale into matrix's fields.

### XMath_ScaleMatrixRows

```c
void XMath_ScaleMatrixRows(void *matrix, void *scale);
```

No docblock yet.

### XMath_SetUniformMatrixScaleDiagonal

```c
void XMath_SetUniformMatrixScaleDiagonal(Matrix *matrix, float value);
```

Broadcast a float value into three fields of the object.

### XMath_ScaleMatrixUniformly

```c
void XMath_ScaleMatrixUniformly(void *matrix, f32 scale);
```

No docblock yet.

### XMath_ResetMatrixRotation

```c
void XMath_ResetMatrixRotation(Matrix3x4View *matrix);
```

No docblock yet.

### XMath_PremultiplyEulerRotation

```c
void XMath_PremultiplyEulerRotation(s32 matrix, f32 *angles);
```

No docblock yet.

### XMath_PremultiplyPitchRotation

```c
void XMath_PremultiplyPitchRotation(s32 destinationMatrix, f32 angle);
```

No docblock yet.

### XMath_PremultiplyYawRotation

```c
void XMath_PremultiplyYawRotation(s32 matrixAddress, f32 radians);
```

No docblock yet.

### XMath_PremultiplyRollRotation

```c
void XMath_PremultiplyRollRotation(s32 matrixAddress, f32 radians);
```

No docblock yet.

### XMath_ClearMatrixTranslation

```c
void XMath_ClearMatrixTranslation(Matrix *matrix);
```

Clear the translation row of the matrix.

### XMath_SetMatrixTranslation

```c
void XMath_SetMatrixTranslation(Matrix *matrix, float *translation);
```

Copy a three-float vector into the translation row of the matrix.

### XMath_GetMatrixTranslation

```c
void XMath_GetMatrixTranslation(char *object, float *output);
```

Copy the translation row of the matrix into the output vector.

### XMath_AddMatrixTranslation

```c
void XMath_AddMatrixTranslation(Matrix *matrix, void *translation);
```

No docblock yet.

### XMath_SetMatrixRows

```c
void XMath_SetMatrixRows(float *matrix, float *rowX, float *rowY, float *rowZ);
```

Combine three column vectors into the first three matrix columns.

### XMath_GetMatrixRows

```c
void XMath_GetMatrixRows(float *inputMatrix, float *rowX, float *rowY, float *rowZ);
```

Split the first three matrix columns into three vectors.

### XMath_SetMatrixColumns

```c
void XMath_SetMatrixColumns(float *matrix, float *columnX, float *columnY, float *columnZ);
```

Write three row vectors into the first three matrix rows.

### XMath_GetMatrixColumns

```c
void XMath_GetMatrixColumns(float *inputMatrix, float *columnX, float *columnY, float *columnZ);
```

Split the first three matrix rows into three row vectors.

### XMath_PremultiplyMatrix

```c
void XMath_PremultiplyMatrix(int destinationMatrix, int leftMatrix);
```

Thin wrapper forwarding destinationMatrix twice (as first and third args) to XMath_MultiplyMatrices.

### XMath_PostmultiplyMatrix

```c
void XMath_PostmultiplyMatrix(s32 destinationMatrix, s32 rightMatrix);
```

No docblock yet.

### XMath_TransformPointArray

```c
void XMath_TransformPointArray(void *matrix, void *outputPoints, void *inputPoints, s32 pointCount);
```

No docblock yet.

### XMath_BuildAxisAngleMatrix

```c
void XMath_BuildAxisAngleMatrix(struct MatrixF *matrixF, CVector3 *axis, f32 radians);
```

No docblock yet.

### XMath_BuildScaleRotationTranslationMatrix

```c
void XMath_BuildScaleRotationTranslationMatrix(void *matrix, CVector3 *scale, void *angles, CVector3 *translation);
```

No docblock yet.

---

## Related

- Uses: [doublebits](../../../Include/Math/doublebits.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md), [visdata](../../Engine/visdata.md)
- Used By: none
- Related Blobs: none
