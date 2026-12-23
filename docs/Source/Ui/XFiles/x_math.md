<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Tsmos/Smp/smp_slider.md) | [Up](../../../Home.md) | [Next](x_plus.md)

# x_math

Source: `Include/Ui/XFiles/x_math.h`, `Source/Ui/XFiles/x_math.c`

## Data

### struct RotationMatrixWords

```c
struct RotationMatrixWords
```

A rotation matrix addressed as individual floats.

Behavior:

- Holds the sixteen cells of a rotation matrix that the YXZ and ZYX angle builders and extractors read and write.

### struct MatrixRecord

```c
struct MatrixRecord
```

Matrix constructor record: four header words precede the 4x4 matrix.

Behavior:

- Wraps a matrix with its header words so the element setter can fill the matrix cells directly.

### struct Matrix3x4View

```c
struct Matrix3x4View
```

The first three rows of a matrix.

Behavior:

- Exposes the rotation and translation rows of a matrix so the reset rotation routine can overwrite them.

## Functions

### ScaleDoubleExponent

```c
double ScaleDoubleExponent(double value, int shift);
```

Scales a double by 2 to the shift, like ldexp, by adding the shift to its exponent, saturating on overflow and flushing to zero or building a denormal on underflow.

Behavior:

- Multiplies a double by a power of two. Huge results become infinity and tiny ones fade to zero.

Parameters:

- `value`: value to scale.
- `shift`: power of two to scale by.

Returns: the scaled value.

### Frexp

```c
static inline f64 Frexp(f64 value, s32 *exponent);
```

Splits a double into a mantissa in 0.5 to 1 and a power of two, like frexp.

Parameters:

- `value`: value to split.
- `exponent`: receives the power of two, or 0 for a zero value.

Returns: the mantissa.

### NaturalLogDouble

```c
f64 NaturalLogDouble(f64 value);
```

Computes the natural logarithm of a double with a rational approximation after splitting it with frexp.

Behavior:

- Gives the natural logarithm of a double.

Parameters:

- `value`: value whose logarithm is taken.

Returns: the logarithm, or negative infinity for zero or negative values.

### exp_inline

```c
static inline f64 exp_inline(f64 x);
```

Computes e to the power x by range reduction and a rational approximation, returning 1 for tiny values.

Parameters:

- `x`: exponent.

Returns: e to the x.

### XMath_PowerDouble

```c
f64 XMath_PowerDouble(f64 x, f64 y);
```

Raises x to the power y through the logarithm and exponential, handling zero bases and negative bases with integer or reciprocal-integer exponents.

Behavior:

- Gives the first number raised to the power of the second, handling zero and negative bases.

Parameters:

- `x`: base.
- `y`: exponent.

Returns: x to the y.

### floor_inline

```c
static inline f64 floor_inline(f64 value);
```

Rounds toward negative infinity with the add and subtract of 2 to the 52 trick.

Parameters:

- `value`: value to round.

Returns: the rounded value.

### ceil_inline

```c
static inline f64 ceil_inline(f64 value);
```

Rounds toward positive infinity with the add and subtract of 2 to the 52 trick.

Parameters:

- `value`: value to round.

Returns: the rounded value.

### FloatModulo

```c
double FloatModulo(double x, double y);
```

Gives the remainder of x divided by y with the sign of x.

Behavior:

- Gives what is left of x after removing whole multiples of y, with the sign of x.

Parameters:

- `x`: dividend.
- `y`: divisor.

Returns: the remainder.

### XMath_ConvertZyxToYxzAngles

```c
void XMath_ConvertZyxToYxzAngles(f32 *angles);
```

Converts three Euler angles from ZYX order to YXZ order in place, handling the singular case.

Behavior:

- Rewrites a set of three rotation angles from ZYX order to the equivalent angles in YXZ order.

Parameters:

- `angles`: three angles that are replaced.

### XMath_ConvertZyxToYzxAngles

```c
void XMath_ConvertZyxToYzxAngles(CVector3 *angles);
```

Converts three Euler angles from ZYX order to YZX order in place, handling the singular case.

Behavior:

- Rewrites a set of three rotation angles from ZYX order to the equivalent angles in YZX order.

Parameters:

- `angles`: three angles that are replaced.

### XMath_ConvertYzxToZyxAngles

```c
void XMath_ConvertYzxToZyxAngles(CVector3 *angles);
```

Converts three Euler angles from YZX order to ZYX order in place, handling the singular case.

Behavior:

- Rewrites a set of three rotation angles from YZX order to the equivalent angles in ZYX order.

Parameters:

- `angles`: three angles that are replaced.

### XMath_ConvertYxzToZyxAngles

```c
void XMath_ConvertYxzToZyxAngles(f32 *angles);
```

Converts three Euler angles from YXZ order to ZYX order in place, handling the singular case.

Behavior:

- Rewrites a set of three rotation angles from YXZ order to the equivalent angles in ZYX order.

Parameters:

- `angles`: three angles that are replaced.

### XMath_EvaluateSine

```c
f32 XMath_EvaluateSine(f32 angle);
```

Computes the sine of an angle in radians by reducing it to a quadrant and evaluating a polynomial.

Behavior:

- Gives the sine of an angle in radians.

Parameters:

- `angle`: angle in radians.

Returns: the sine.

### XMath_EvaluateSineCosine

```c
void XMath_EvaluateSineCosine(f32 angle, f32 *sinOut, f32 *cosOut);
```

Computes the sine and cosine of an angle in radians by reducing it to a quadrant and evaluating two polynomials.

Behavior:

- Gives the sine and cosine of one angle in radians in a single call.

Parameters:

- `angle`: angle in radians.
- `sinOut`: receives the sine.
- `cosOut`: receives the cosine.

### exp_inline_tanh

```c
static inline f64 exp_inline_tanh(f64 x);
```

Computes e to the power x for the hyperbolic tangent, returning 1 for tiny values.

Parameters:

- `x`: exponent.

Returns: e to the x.

### XMath_EvaluateHyperbolicTangent

```c
f64 XMath_EvaluateHyperbolicTangent(f64 x);
```

Computes the hyperbolic tangent, saturating at 1 for large values and using a rational approximation for small ones.

Behavior:

- Gives the hyperbolic tangent of a number, which levels off at 1 and minus 1.

Parameters:

- `x`: input value.

Returns: the hyperbolic tangent.

### XMath_EvaluateArcTangentTwo

```c
f32 XMath_EvaluateArcTangentTwo(f32 y, f32 x);
```

Computes the angle of the point x and y in radians by quadrant, with a polynomial for the ratio and exact values on the axes.

Behavior:

- Gives the direction angle of the point x and y in radians, correct in all four quadrants.

Parameters:

- `y`: vertical component.
- `x`: horizontal component.

Returns: the angle, or 0 when both are zero.

### safeSqrt

```c
static inline f32 safeSqrt(f32 value);
```

Square root that returns 0 for zero or negative input.

Parameters:

- `value`: value to take the root of.

Returns: the square root.

### vectorLength

```c
static inline f32 vectorLength(f32 *v);
```

Length of a 3-vector.

Parameters:

- `v`: three floats.

Returns: the length.

### arcSin

```c
static inline f32 arcSin(f32 x);
```

Arc sine by polynomial: clamps to -1 and 1, computes pi over 2 minus the root times the polynomial of the magnitude and restores the sign.

Parameters:

- `x`: input value.

Returns: the angle in radians.

### arcCos

```c
static inline f32 arcCos(f32 x);
```

Arc cosine as pi over 2 minus the arc sine.

Parameters:

- `x`: input value.

Returns: the angle in radians.

### VectorAngle

```c
f32 VectorAngle(f32 *a, f32 *b);
```

Gives the angle between two 3-vectors, 0 when either has zero length.

Behavior:

- Gives the angle in radians between two direction vectors, and zero when either has no length.

Parameters:

- `a`: first vector.
- `b`: second vector.

Returns: the angle in radians.

### XMath_ClipPolygonToPlane

```c
s32 XMath_ClipPolygonToPlane(CVector3 *out, s32 *outCount, CVector3 *in, s32 n, f32 a, f32 b, f32 c, f32 d);
```

Clips a polygon against the plane a x + b y + c z + d = 0 and keeps the points on its positive side, adding the edge crossings.

Behavior:

- Trims a polygon to the half space in front of a plane and returns the corner points that remain.

Parameters:

- `out`: receives the clipped points.
- `outCount`: receives the number of points written.
- `in`: polygon points.
- `n`: number of input points.
- `a`: plane normal x.
- `b`: plane normal y.
- `c`: plane normal z.
- `d`: plane offset.

Returns: 1 when any edge crossed the plane, otherwise 0.

### MatrixFromAngles

```c
void MatrixFromAngles(MatrixF *matrix, f32 *angles);
```

Builds a rotation matrix from three Euler angles, with shortcuts when only one angle is nonzero.

Behavior:

- Fills a matrix with the rotation described by three angles.

Parameters:

- `matrix`: receives the 4 by 4 matrix.
- `angles`: three angles in radians.

### XMath_BuildYxzRotationMatrix

```c
void XMath_BuildYxzRotationMatrix(RotationMatrixWords *outputMatrix, CVector3 *angles);
```

Builds a rotation matrix from three Euler angles in YXZ order.

Behavior:

- Fills a matrix with the rotation of three angles applied in YXZ order.

Parameters:

- `outputMatrix`: receives the matrix.
- `angles`: three angles in radians.

### XMath_ExtractYxzAngles

```c
void XMath_ExtractYxzAngles(RotationMatrixWords *inputMatrix, CVector3 *outputAngles);
```

Extracts three Euler angles in YXZ order from a rotation matrix, handling the singular case.

Behavior:

- Recovers the three YXZ order angles that a rotation matrix represents.

Parameters:

- `inputMatrix`: rotation matrix.
- `outputAngles`: receives the three angles.

### XMath_ExtractZyxAngles

```c
void XMath_ExtractZyxAngles(RotationMatrixWords *inputMatrix, CVector3 *outputAngles);
```

Extracts three Euler angles in ZYX order from a rotation matrix, handling the singular case.

Behavior:

- Recovers the three ZYX order angles that a rotation matrix represents.

Parameters:

- `inputMatrix`: rotation matrix.
- `outputAngles`: receives the three angles.

### XMath_MultiplyMatrices

```c
void XMath_MultiplyMatrices(s32 matrix, s32 leftMatrix, s32 rightMatrix);
```

Multiplies two 4 by 4 matrices, copying an operand first when it aliases the output.

Behavior:

- Stores the product of two 4 by 4 matrices in the output, which may be one of the inputs.

Parameters:

- `matrix`: output matrix address.
- `leftMatrix`: left operand address.
- `rightMatrix`: right operand address.

### safe_sqrt_invert

```c
static inline f32 safe_sqrt_invert(f32 x);
```

Square root that returns 0 for zero or negative input.

Parameters:

- `x`: value to take the root of.

Returns: the square root.

### normalize_x

```c
static inline void normalize_x(CVector3 *v);
```

Scales a vector by the x unit constant divided by its length.

Parameters:

- `v`: vector that is scaled in place.

### normalize_y

```c
static inline void normalize_y(CVector3 *v);
```

Scales a vector by the y unit constant divided by its length.

Parameters:

- `v`: vector that is scaled in place.

### cross

```c
static inline CVector3 cross(CVector3 *a, CVector3 *b);
```

Cross product of two vectors.

Parameters:

- `a`: left vector.
- `b`: right vector.

Returns: the product.

### XMath_OrthogonalizeMatrixBasis

```c
void XMath_OrthogonalizeMatrixBasis(struct PlaneEquation *m);
```

Normalizes the first two basis vectors of a matrix and rebuilds the third and second as cross products.

Behavior:

- Cleans up the rotation part of a matrix so its axes are unit length and perpendicular again.

Parameters:

- `m`: basis vectors that are replaced.

### XMath_InvertAffineMatrix

```c
s32 XMath_InvertAffineMatrix(f32 *out, f32 *input);
```

Inverts the affine part of a 4 by 4 matrix, using a copy when the output aliases the input.

Behavior:

- Stores the inverse of a rotation, scale and translation matrix in the output, which may be the input.

Parameters:

- `out`: receives the inverse.
- `input`: matrix to invert.

Returns: 0 on success, or 1 when the determinant is below the tolerance.

### InvertMatrix

```c
s32 InvertMatrix(struct MatrixF *output, struct MatrixF *input);
```

Inverts a 4 by 4 matrix with partial pivoting, leaving the destination untouched until elimination succeeds.

Behavior:

- Stores the inverse of any 4 by 4 matrix in the output. A matrix that cannot be inverted leaves the output as it was.

Parameters:

- `output`: receives the inverse.
- `input`: matrix to invert.

Returns: 0 on success, or 1 for a singular matrix.

### round_down

```c
static inline f64 round_down(f64 value);
```

Rounds toward negative infinity by the 2 to the 52 trick, using the ceiling for negative values.

Parameters:

- `value`: value to round.

Returns: the rounded value.

### XMath_InitializeMath

```c
void XMath_InitializeMath(void);
```

Performs the pair of adjacent no-op hooks.

Behavior:

- Does nothing. The math startup hook exists so callers can invoke it without effect.

### XMath_ShutdownMath

```c
void XMath_ShutdownMath(void);
```

Math shutdown hook that does nothing.

Behavior:

- Does nothing. The math shutdown hook exists so callers can invoke it without effect.

### XMath_SquareFloat

```c
f32 XMath_SquareFloat(f32 value);
```

Squares a float.

Behavior:

- Gives a number multiplied by itself.

Parameters:

- `value`: value to square.

Returns: the square.

### XMath_EvaluatePositiveSquareRoot

```c
void XMath_EvaluatePositiveSquareRoot(f32 value);
```

Takes the square root of a positive value and discards it.

Behavior:

- Computes a square root and throws the result away, so it has no visible effect.

Parameters:

- `value`: value to take the root of.

### XMath_EvaluateReciprocalSquareRoot

```c
f32 XMath_EvaluateReciprocalSquareRoot(f32 value);
```

Divides a unit constant by the square root of a value, using a zero root for non positive values.

Behavior:

- Gives one divided by the square root of a number, and zero for a number that is not positive.

Parameters:

- `value`: value to take the root of.

Returns: the quotient.

### XMath_OffsetFloatRemainder

```c
f32 XMath_OffsetFloatRemainder(f32 value, f32 divisor);
```

Gives the remainder of a value by a divisor, adding the divisor when the remainder is below it.

Behavior:

- Gives the remainder of a division, shifted up by the divisor when it would come out negative.

Parameters:

- `value`: dividend.
- `divisor`: divisor.

Returns: the adjusted remainder.

### XMath_FloorDouble

```c
f64 XMath_FloorDouble(f64 value);
```

Rounds a double toward negative infinity.

Behavior:

- Rounds a number down to the nearest whole number.

Parameters:

- `value`: value to round.

Returns: the rounded value.

### XMath_CeilDouble

```c
f64 XMath_CeilDouble(f64 value);
```

Rounds a double toward positive infinity.

Behavior:

- Rounds a number up to the nearest whole number.

Parameters:

- `value`: value to round.

Returns: the rounded value.

### XMath_SplitDoubleFraction

```c
f64 XMath_SplitDoubleFraction(f64 value, f64 *whole);
```

Splits a double into its integer part, rounded toward negative infinity, and fractional part, like modf.

Behavior:

- Returns the fractional part of a number and stores the whole part through the pointer.

Parameters:

- `value`: value to split.
- `whole`: receives the integer part.

Returns: the fractional part.

### XMath_AbsoluteFloat

```c
f32 XMath_AbsoluteFloat(f32 value);
```

Gives the absolute value of a float.

Behavior:

- Gives the size of a number without its sign.

Parameters:

- `value`: input value.

Returns: the magnitude.

### XMath_AbsoluteInteger

```c
s32 XMath_AbsoluteInteger(s32 value);
```

Gives the absolute value of an integer.

Behavior:

- Gives the size of a whole number without its sign.

Parameters:

- `value`: input value.

Returns: the magnitude.

### Log10Double

```c
f64 Log10Double(f64 value);
```

Returns the base 10 logarithm of a double, the natural logarithm times one over ln 10.

Behavior:

- Gives the base 10 logarithm of a number.

Parameters:

- `value`: value whose logarithm is taken.

Returns: the logarithm.

### XMath_EvaluateExponentialDouble

```c
f64 XMath_EvaluateExponentialDouble(f64 x);
```

Computes e to the power x by range reduction and a rational approximation.

Behavior:

- Gives e raised to the power of a number.

Parameters:

- `x`: exponent.

Returns: e to the x.

### XMath_SplitDoubleExponent

```c
f64 XMath_SplitDoubleExponent(f64 value, s32 *exponent);
```

Splits a double into a mantissa in 0.5 to 1 and a power of two, giving exponent 0 for the special zero value.

Behavior:

- Splits a number into a fraction between one half and one and a power of two, which is returned through the pointer.

Parameters:

- `value`: value to split.
- `exponent`: receives the power of two.

Returns: the mantissa.

### XMath_EvaluateCosine

```c
void XMath_EvaluateCosine(f32 angle);
```

Evaluates the cosine by taking the sine of the angle shifted by a quarter turn.

Behavior:

- Works out the cosine of an angle in radians.

Parameters:

- `angle`: angle in radians.

### XMath_EvaluateTangent

```c
f32 XMath_EvaluateTangent(f32 angle);
```

Computes the tangent as the sine over the shifted sine.

Behavior:

- Gives the tangent of an angle in radians.

Parameters:

- `angle`: angle in radians.

Returns: the tangent.

### XMath_EvaluateArcTangent

```c
f32 XMath_EvaluateArcTangent(f32 value);
```

Computes the arc tangent by reducing the magnitude and evaluating a polynomial, restoring the sign.

Behavior:

- Gives the angle in radians whose tangent is the given number.

Parameters:

- `value`: input value.

Returns: the angle in radians.

### XMath_EvaluateArcSine

```c
f32 XMath_EvaluateArcSine(f32 x);
```

Computes the arc sine by clamping to -1 and 1 and evaluating a polynomial of the magnitude with its square root, restoring the sign.

Behavior:

- Gives the angle in radians whose sine is the given number, which is clamped to minus 1 and 1 first.

Parameters:

- `x`: input value.

Returns: the angle in radians.

### XMath_EvaluateArcCosine

```c
f32 XMath_EvaluateArcCosine(f32 x);
```

Computes the arc cosine as pi over 2 minus the polynomial arc sine of the clamped value.

Behavior:

- Gives the angle in radians whose cosine is the given number, which is clamped to minus 1 and 1 first.

Parameters:

- `x`: input value.

Returns: the angle in radians.

### wrap_centered

```c
inline static f32 wrap_centered(f32 angle);
```

Wraps an angle into the positive range of one turn, using the modulo for large values.

Parameters:

- `angle`: angle in radians.

Returns: the wrapped angle.

### XMath_WrapAnglePositive

```c
f32 XMath_WrapAnglePositive(f32 angle);
```

Wraps an angle into the positive range of one turn, using the modulo for large values.

Behavior:

- Brings an angle into the range from zero up to one full turn.

Parameters:

- `angle`: angle in radians.

Returns: the wrapped angle.

### XMath_WrapAngleCentered

```c
f32 XMath_WrapAngleCentered(f32 x);
```

Wraps an angle to the centered range around zero by shifting, wrapping and shifting back.

Behavior:

- Brings an angle into the range of half a turn either side of zero.

Parameters:

- `x`: angle in radians.

Returns: the wrapped angle.

### wrap

```c
inline static f32 wrap(f32 angle);
```

Wraps an angle into the positive range of one turn, using the modulo for large values.

Parameters:

- `angle`: angle in radians.

Returns: the wrapped angle.

### centered

```c
static inline f32 centered(f32 x);
```

Wraps an angle to the centered range around zero by shifting, wrapping and shifting back.

Parameters:

- `x`: angle in radians.

Returns: the wrapped angle.

### safe_sqrt

```c
static inline f32 safe_sqrt(f32 x);
```

Square root that returns 0 for zero or negative input.

Parameters:

- `x`: value to take the root of.

Returns: the square root.

### XMath_SubtractAnglesCentered

```c
f32 XMath_SubtractAnglesCentered(f32 a, f32 b);
```

Gives the difference of two angles wrapped to the centered range.

Behavior:

- Gives the shortest signed turn from the second angle to the first.

Parameters:

- `a`: first angle in radians.
- `b`: second angle in radians.

Returns: the wrapped difference.

### Vector3Zero

```c
void Vector3Zero(float *vector);
```

Clears a three-component floating-point vector.

Behavior:

- Sets all three components of a vector to zero.

Parameters:

- `vector`: vector to clear.

### Vector3Set

```c
void Vector3Set(void *destination, float xValue, float yValue, float zValue);
```

Stores three floats in a vector.

Behavior:

- Gives a vector the three component values passed in.

Parameters:

- `destination`: vector that receives the values.
- `xValue`: x component.
- `yValue`: y component.
- `zValue`: z component.

### Vector3Unpack

```c
void Vector3Unpack(float *source, float *xOut, float *yOut, float *zOut);
```

Splits a three-float vector into three destinations.

Behavior:

- Copies the three components of a vector into three separate variables.

Parameters:

- `source`: vector to split.
- `xOut`: receives x.
- `yOut`: receives y.
- `zOut`: receives z.

### Vector3Copy

```c
void Vector3Copy(Triple *destination, Triple *source);
```

Copies a vector.

Behavior:

- Makes one vector equal to another.

Parameters:

- `destination`: vector that receives the copy.
- `source`: vector to copy.

### Vector3Add

```c
void Vector3Add(void *destination, void *leftVector, void *rightVector);
```

Stores the component-wise sum of the left and right vectors in the destination.

Behavior:

- Stores the sum of two vectors in the destination.

Parameters:

- `destination`: vector that receives the sum.
- `leftVector`: left vector.
- `rightVector`: right vector.

### Vector3Subtract

```c
void Vector3Subtract(void *destination, void *leftVector, void *rightVector);
```

Stores the component-wise difference of the left and right vectors in the destination.

Behavior:

- Stores the first vector minus the second in the destination.

Parameters:

- `destination`: vector that receives the difference.
- `leftVector`: left vector.
- `rightVector`: right vector.

### Vector3Scale

```c
void Vector3Scale(void *destination, void *source, f32 scaleFactor);
```

Scales a vector by a scalar and stores it in the destination.

Behavior:

- Stores a vector multiplied by a number in the destination.

Parameters:

- `destination`: vector that receives the result.
- `source`: vector to scale.
- `scaleFactor`: scalar factor.

### Vector3Negate

```c
void Vector3Negate(void *destination, void *source);
```

Stores the negated source vector in the destination.

Behavior:

- Stores a vector pointing the opposite way in the destination.

Parameters:

- `destination`: vector that receives the result.
- `source`: vector to negate.

### Vector3Distance

```c
void Vector3Distance(f32 *a, f32 *b);
```

Computes the length of the difference of two vectors and discards it.

Behavior:

- Computes the distance between two points and throws the result away, so it has no visible effect.

Parameters:

- `a`: first vector.
- `b`: second vector.

### Vector3Dot

```c
f32 Vector3Dot(f32 *a, f32 *b);
```

Gives the dot product of two vectors.

Behavior:

- Gives the dot product of two vectors.

Parameters:

- `a`: first vector.
- `b`: second vector.

Returns: the dot product.

### Vector3Cross

```c
void Vector3Cross(CVector3 *out, CVector3 *lhs, CVector3 *rhs);
```

Cross product of two vectors, written through a local temp to allow aliasing with out.

Behavior:

- Stores the cross product of two vectors in the output, which may be one of the inputs.

Parameters:

- `out`: receives the product.
- `lhs`: left vector.
- `rhs`: right vector.

### XMath_EvaluateVectorLength

```c
void XMath_EvaluateVectorLength(CVector3 *vector);
```

Computes the length of a vector and discards it.

Behavior:

- Computes the length of a vector and throws the result away, so it has no visible effect.

Parameters:

- `vector`: vector to measure.

### Vector3Normalize

```c
void Vector3Normalize(f32 *vector);
```

Scales a vector to the normalize unit constant in place using its length.

Behavior:

- Rescales a vector in place so it has the standard unit length and the same direction.

Parameters:

- `vector`: vector to normalize.

### Vector3RotatePitch

```c
void Vector3RotatePitch(CVector3 *destination, CVector3 *source, f32 angle);
```

Rotates a vector about the x axis.

Behavior:

- Stores a vector turned about the horizontal side axis by an angle in the destination.

Parameters:

- `destination`: receives the rotated vector.
- `source`: vector to rotate.
- `angle`: angle in radians.

### Vector3RotateYaw

```c
void Vector3RotateYaw(CVector3 *destination, CVector3 *source, f32 angle);
```

Rotates a vector about the y axis.

Behavior:

- Stores a vector turned about the vertical axis by an angle in the destination.

Parameters:

- `destination`: receives the rotated vector.
- `source`: vector to rotate.
- `angle`: angle in radians.

### Vector3RotateRoll

```c
void Vector3RotateRoll(CVector3 *destination, CVector3 *source, f32 angle);
```

Rotates a vector about the z axis.

Behavior:

- Stores a vector turned about the forward axis by an angle in the destination.

Parameters:

- `destination`: receives the rotated vector.
- `source`: vector to rotate.
- `angle`: angle in radians.

### Vector3Angles

```c
void Vector3Angles(f32 *vector, f32 *pitchOut, f32 *yawOut);
```

Gives the yaw and pitch of a direction vector.

Behavior:

- Reports the pitch and yaw that point along a direction vector.

Parameters:

- `vector`: direction vector.
- `pitchOut`: receives the pitch, negated.
- `yawOut`: receives the yaw.

### Vector3AnglesInverse

```c
void Vector3AnglesInverse(f32 *vector, f32 *pitchOut, f32 *yawOut);
```

Gives the pitch and negated yaw of a direction vector.

Behavior:

- Reports the pitch and the opposite yaw for a direction vector, for use when looking back along it.

Parameters:

- `vector`: direction vector.
- `pitchOut`: receives the pitch.
- `yawOut`: receives the negated yaw.

### Vector3ProjectArray

```c
void Vector3ProjectArray(CVector3 *out, CVector3 *in, s32 n, f32 ox, f32 sx, f32 oy, f32 sy);
```

Projects points by dividing x and y by depth, with an offset and scale, giving zeros for points not in front.

Behavior:

- Maps 3D points to 2D screen positions with perspective, and gives zeros for points behind the viewer.

Parameters:

- `out`: receives the projected points.
- `in`: points to project.
- `n`: number of points.
- `ox`: x offset.
- `sx`: x scale.
- `oy`: y offset.
- `sy`: y scale.

### Vector3IntersectPlane

```c
void Vector3IntersectPlane(CVector3 *intersectionOut, CVector3 *lineStart, CVector3 *lineEnd, f32 normalX, f32 normalY, f32 normalZ, f32 planeOffset);
```

Finds where a line segment meets a plane, using a fixed fraction when the line is parallel.

Behavior:

- Finds the point where a line segment crosses a plane and stores it in the output.

Parameters:

- `intersectionOut`: receives the intersection point.
- `lineStart`: start of the segment.
- `lineEnd`: end of the segment.
- `normalX`: plane normal x.
- `normalY`: plane normal y.
- `normalZ`: plane normal z.
- `planeOffset`: plane offset.

### XMath_CopyMatrix

```c
void XMath_CopyMatrix(void *destination, void *source);
```

Copies a whole 4 by 4 matrix from source to destination.

Behavior:

- Makes one 4 by 4 matrix equal to another.

Parameters:

- `destination`: matrix that receives the copy.
- `source`: matrix to copy.

### XMath_SetMatrixElements

```c
void XMath_SetMatrixElements(MatrixRecord *matrix, float element00, float element01, float element02, float element03, float element10, float element11, float element12, float element13, float element20, float element21, float element22, float element23, float element30, float element31, float element32, float element33);
```

Stores 16 values into a 4 by 4 matrix, by row and column.

Behavior:

- Fills every cell of a 4 by 4 matrix from sixteen values given row by row.

Parameters:

- `matrix`: matrix record that receives the values.
- `element00`: row 0 column 0.
- `element01`: row 0 column 1.
- `element02`: row 0 column 2.
- `element03`: row 0 column 3.
- `element10`: row 1 column 0.
- `element11`: row 1 column 1.
- `element12`: row 1 column 2.
- `element13`: row 1 column 3.
- `element20`: row 2 column 0.
- `element21`: row 2 column 1.
- `element22`: row 2 column 2.
- `element23`: row 2 column 3.
- `element30`: row 3 column 0.
- `element31`: row 3 column 1.
- `element32`: row 3 column 2.
- `element33`: row 3 column 3.

### XMath_ClearMatrix

```c
void XMath_ClearMatrix(s32 destination);
```

Zeroes the 64 bytes of a matrix.

Behavior:

- Sets every cell of a 4 by 4 matrix to zero.

Parameters:

- `destination`: matrix address.

### XMath_SetIdentityMatrix

```c
void XMath_SetIdentityMatrix(s32 matrixAddress);
```

Sets a matrix to the identity.

Behavior:

- Turns a matrix into the identity, which leaves points unchanged when applied.

Parameters:

- `matrixAddress`: matrix address.

### XMath_TransposeMatrix

```c
void XMath_TransposeMatrix(f32 *matrix);
```

Transposes a 4 by 4 matrix in place.

Behavior:

- Swaps the rows and columns of a 4 by 4 matrix in place.

Parameters:

- `matrix`: matrix to transpose.

### XMath_SetMatrixScaleDiagonal

```c
void XMath_SetMatrixScaleDiagonal(Matrix *matrix, CVector3 *scale);
```

Stores three floats on the diagonal of a matrix.

Behavior:

- Puts a separate scale for each axis on the diagonal of a matrix.

Parameters:

- `matrix`: matrix to change.
- `scale`: scale vector.

### XMath_ScaleMatrixRows

```c
void XMath_ScaleMatrixRows(void *matrix, void *scale);
```

Scales the x, y and z rows of a matrix and its translation by the components of a vector.

Behavior:

- Stretches a matrix by a separate factor for each axis, including its translation.

Parameters:

- `matrix`: matrix to scale.
- `scale`: scale vector.

### XMath_SetUniformMatrixScaleDiagonal

```c
void XMath_SetUniformMatrixScaleDiagonal(Matrix *matrix, float value);
```

Stores one value on the three diagonal entries of a matrix.

Behavior:

- Puts the same scale on all three axes of a matrix diagonal.

Parameters:

- `matrix`: matrix to change.
- `value`: value to store.

### XMath_ScaleMatrixUniformly

```c
void XMath_ScaleMatrixUniformly(void *matrix, f32 scale);
```

Scales the rotation rows and the translation of a matrix by one factor.

Behavior:

- Stretches a matrix by one factor on every axis, including its translation.

Parameters:

- `matrix`: matrix to scale.
- `scale`: scale factor.

### XMath_ResetMatrixRotation

```c
void XMath_ResetMatrixRotation(Matrix3x4View *matrix);
```

Sets the 3 by 3 rotation part of a matrix to the identity.

Behavior:

- Removes any rotation from a matrix while keeping its translation.

Parameters:

- `matrix`: matrix to change.

### XMath_PremultiplyEulerRotation

```c
void XMath_PremultiplyEulerRotation(s32 matrix, f32 *angles);
```

Multiplies a matrix by the rotation of three Euler angles.

Behavior:

- Applies the rotation of three angles to a matrix so it takes effect before the matrix's earlier transforms.

Parameters:

- `matrix`: matrix address that is updated.
- `angles`: three angles in radians.

### XMath_PremultiplyPitchRotation

```c
void XMath_PremultiplyPitchRotation(s32 destinationMatrix, f32 angle);
```

Multiplies a matrix by a rotation about the x axis, doing nothing for a zero angle.

Behavior:

- Adds a rotation about the side axis to a matrix. A zero angle changes nothing.

Parameters:

- `destinationMatrix`: matrix address that is updated.
- `angle`: angle in radians.

### XMath_PremultiplyYawRotation

```c
void XMath_PremultiplyYawRotation(s32 matrixAddress, f32 radians);
```

Multiplies a matrix by a rotation about the y axis, doing nothing for a zero angle.

Behavior:

- Adds a rotation about the vertical axis to a matrix. A zero angle changes nothing.

Parameters:

- `matrixAddress`: matrix address that is updated.
- `radians`: angle in radians.

### XMath_PremultiplyRollRotation

```c
void XMath_PremultiplyRollRotation(s32 matrixAddress, f32 radians);
```

Multiplies a matrix by a rotation about the z axis, doing nothing for a zero angle.

Behavior:

- Adds a rotation about the forward axis to a matrix. A zero angle changes nothing.

Parameters:

- `matrixAddress`: matrix address that is updated.
- `radians`: angle in radians.

### XMath_ClearMatrixTranslation

```c
void XMath_ClearMatrixTranslation(Matrix *matrix);
```

Clears the translation row of the matrix.

Behavior:

- Moves a matrix back to the origin without touching its rotation or scale.

Parameters:

- `matrix`: matrix to change.

### XMath_SetMatrixTranslation

```c
void XMath_SetMatrixTranslation(Matrix *matrix, float *translation);
```

Copies a three-float vector into the translation row of the matrix.

Behavior:

- Puts a matrix at the given position without touching its rotation or scale.

Parameters:

- `matrix`: matrix to change.
- `translation`: vector to copy.

### XMath_GetMatrixTranslation

```c
void XMath_GetMatrixTranslation(char *object, float *output);
```

Copies the translation row of the matrix into the output vector.

Behavior:

- Reports the position a matrix places things at.

Parameters:

- `object`: matrix address.
- `output`: receives the translation.

### XMath_AddMatrixTranslation

```c
void XMath_AddMatrixTranslation(Matrix *matrix, void *translation);
```

Adds a vector to the translation row of a matrix.

Behavior:

- Shifts the position a matrix places things at by a vector.

Parameters:

- `matrix`: matrix to change.
- `translation`: vector to add.

### XMath_SetMatrixRows

```c
void XMath_SetMatrixRows(float *matrix, float *rowX, float *rowY, float *rowZ);
```

Combines three vectors into the first three matrix columns, one vector per matrix row of the 3 by 3 part.

Behavior:

- Sets the rotation part of a matrix from three vectors, one for each axis.

Parameters:

- `matrix`: matrix to change.
- `rowX`: first vector.
- `rowY`: second vector.
- `rowZ`: third vector.

### XMath_GetMatrixRows

```c
void XMath_GetMatrixRows(float *inputMatrix, float *rowX, float *rowY, float *rowZ);
```

Splits the 3 by 3 part of a matrix into three vectors by column.

Behavior:

- Reads the rotation part of a matrix back as three vectors, one for each axis.

Parameters:

- `inputMatrix`: matrix to read.
- `rowX`: receives the first vector.
- `rowY`: receives the second vector.
- `rowZ`: receives the third vector.

### XMath_SetMatrixColumns

```c
void XMath_SetMatrixColumns(float *matrix, float *columnX, float *columnY, float *columnZ);
```

Writes three vectors into the first three matrix rows.

Behavior:

- Sets the first three rows of a matrix from three vectors.

Parameters:

- `matrix`: matrix to change.
- `columnX`: first vector.
- `columnY`: second vector.
- `columnZ`: third vector.

### XMath_GetMatrixColumns

```c
void XMath_GetMatrixColumns(float *inputMatrix, float *columnX, float *columnY, float *columnZ);
```

Splits the first three matrix rows into three vectors.

Behavior:

- Reads the first three rows of a matrix back as three vectors.

Parameters:

- `inputMatrix`: matrix to read.
- `columnX`: receives the first vector.
- `columnY`: receives the second vector.
- `columnZ`: receives the third vector.

### XMath_PremultiplyMatrix

```c
void XMath_PremultiplyMatrix(int destinationMatrix, int leftMatrix);
```

Multiplies the destination matrix by a left matrix and stores the result in the destination.

Behavior:

- Replaces the destination matrix with the product of a left matrix and the destination.

Parameters:

- `destinationMatrix`: matrix that is updated.
- `leftMatrix`: left operand.

### XMath_PostmultiplyMatrix

```c
void XMath_PostmultiplyMatrix(s32 destinationMatrix, s32 rightMatrix);
```

Multiplies the destination matrix by a right matrix and stores the result in the destination.

Behavior:

- Replaces the destination matrix with the product of the destination and a right matrix.

Parameters:

- `destinationMatrix`: matrix that is updated.
- `rightMatrix`: right operand.

### XMath_TransformPointArray

```c
void XMath_TransformPointArray(void *matrix, void *outputPoints, void *inputPoints, s32 pointCount);
```

Transforms an array of points by a matrix, rotating and adding the translation.

Behavior:

- Moves a list of points through a matrix, rotating them and then applying its translation.

Parameters:

- `matrix`: transform matrix.
- `outputPoints`: receives the transformed points.
- `inputPoints`: points to transform.
- `pointCount`: number of points.

### XMath_BuildAxisAngleMatrix

```c
void XMath_BuildAxisAngleMatrix(struct MatrixF *matrixF, CVector3 *axis, f32 radians);
```

Builds a rotation matrix about an axis by an angle.

Behavior:

- Fills a matrix with the rotation by an angle around an arbitrary axis.

Parameters:

- `matrixF`: receives the matrix.
- `axis`: rotation axis.
- `radians`: angle in radians.

### XMath_BuildScaleRotationTranslationMatrix

```c
void XMath_BuildScaleRotationTranslationMatrix(void *matrix, CVector3 *scale, void *angles, CVector3 *translation);
```

Builds a matrix from Euler angles, then scales its rotation rows and adds a translation.

Behavior:

- Fills a matrix that scales, then rotates, then moves a point, from a scale vector, three angles and a position.

Parameters:

- `matrix`: receives the matrix.
- `scale`: scale vector.
- `angles`: three angles in radians.
- `translation`: translation vector.

---

## Related

- Uses: [doublebits](../../../Include/Math/doublebits.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md), [visdata](../../Engine/visdata.md)
- Used By: none
- Related Blobs: none
