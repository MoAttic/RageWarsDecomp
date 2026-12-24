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

### struct Matrix3x4

```c
struct Matrix3x4
```

The first three rows of a matrix.

Behavior:

- Exposes the rotation and translation rows of a matrix so the reset rotation routine can overwrite them.

## Functions

### ScaleDoubleExponent

```c
double ScaleDoubleExponent(double value, int shift);
```

Original bug: Overflow, and an infinite input with a shift of 0 or more, always return positive infinity, so a negative sign is lost.

Scales a double by two to the power of a shift, like ldexp, by editing its exponent field.

Behavior:

- A normal result only has its exponent replaced. A result past the largest exponent gives infinity, a result more than 53 steps below the smallest normal exponent gives a zero with the input's sign, and other underflows build a denormal through a recursive call. Zero and NaN are returned unchanged. Denormal inputs are first rescaled by 2 to the 53.

Parameters:

- `value`: number to scale.
- `shift`: power of two to apply; MAY be negative.

Returns: value times 2 to the shift, saturated or flushed as described above.

### Frexp

```c
static inline f64 Frexp(f64 value, s32 *exponent);
```

Splits a double into a mantissa of magnitude 0.5 up to 1 and a power of two, like frexp.

Behavior:

- Writes the power of two through exponent. No other side effects.

Parameters:

- `value`: finite number to split. Denormals, infinities and NaN are not handled.
- `exponent`: receives the power of two, or 0 when value is zero.

Returns: the mantissa with the sign of value, or 0.0 when value is zero.

### NaturalLogDouble

```c
f64 NaturalLogDouble(f64 value);
```

Computes the natural logarithm of a double from its frexp parts and a rational approximation.

Behavior:

- No side effects. The mantissa is re-centred around the square root of one half before the approximation, and the coefficients carry single precision.

Parameters:

- `value`: number whose logarithm is taken.

Returns: the natural logarithm, or negative infinity when value is zero or negative.

Note: A positive infinity input gives a finite result of about 709.8.

### exp_inline

```c
static inline f64 exp_inline(f64 x);
```

Computes e to the power x by reducing by a multiple of ln 2 and applying a rational approximation.

Behavior:

- No side effects. Calls ScaleDoubleExponent to apply the power of two.

Parameters:

- `x`: exponent. x divided by ln 2 MUST fit in a signed 32-bit integer.

Returns: e to the x, or 1.0 when the magnitude of x is below about 2.7e-20.

### XMath_PowerDouble

```c
f64 XMath_PowerDouble(f64 x, f64 y);
```

Original bug: The reciprocal test checks y minus k times y, not 1/y minus k (k is 1/y truncated). Odd roots of negative numbers such as y equal to 1/3 therefore return negative infinity, while a non-integer y between 0.5 and 1 returns the negated power.

Raises x to the power y through NaturalLogDouble and an inline exponential.

Behavior:

- No side effects. A negative x with a y that does not convert exactly to an integer takes a reciprocal-exponent test that decides between a negated power and negative infinity.

Parameters:

- `x`: base.
- `y`: exponent. For a negative x, y and 1/y MUST fit in a signed 32-bit integer.

Returns: 1.0 when y is zero; for a zero x, positive infinity when y is negative and 0.0 otherwise; for a positive x, x to the y; for a negative x and integer y, the power of its magnitude, negated when y is odd; for any other y, negated magnitude power or negative infinity.

### floor_inline

```c
static inline f64 floor_inline(f64 value);
```

Rounds a double toward negative infinity by adding and subtracting 2 to the 52.

Behavior:

- No side effects. Negative values are handled as the negated XMath_CeilDouble of the magnitude.

Parameters:

- `value`: number to round.

Returns: the largest whole number not above value; values of 2 to the 52 or more are returned unchanged.

### ceil_inline

```c
static inline f64 ceil_inline(f64 value);
```

Rounds a double toward positive infinity by adding and subtracting 2 to the 52.

Behavior:

- No side effects. Negative values are handled as the negated floor_inline of the magnitude.

Parameters:

- `value`: number to round.

Returns: the smallest whole number not below value; values of 2 to the 52 or more are returned unchanged.

### FloatModulo

```c
double FloatModulo(double x, double y);
```

Gives the remainder of x divided by y, with the sign of x, like fmod.

Behavior:

- No side effects. The quotient is truncated toward zero with floor or ceiling and that multiple of y is subtracted from x.

Parameters:

- `x`: dividend.
- `y`: divisor. SHOULD NOT be zero.

Returns: x minus the truncated quotient times y.

### XMath_ConvertZyxToYxzAngles

```c
void XMath_ConvertZyxToYxzAngles(f32 *angles);
```

Original bug: In the singular case the Z angle has the wrong sign when the X angle is minus a quarter turn.

Re-expresses the rotation Rz*Ry*Rx of three Euler angles as YXZ order (Ry*Rx*Rz), in place.

Behavior:

- Overwrites all three angles. The X angle comes from a clamped arc sine; when its cosine magnitude is 1e-4 or less, the Y angle is set to 0 and the Z angle takes the whole remaining turn.

Parameters:

- `angles`: the X, Y and Z angles in radians; replaced by the YXZ-order X, Y and Z angles.

### XMath_ConvertZyxToYzxAngles

```c
void XMath_ConvertZyxToYzxAngles(CVector3 *angles);
```

Original bug: In the singular case the X angle is wrong when the Z angle is minus a quarter turn: the result is half a turn minus the correct angle.

Re-expresses the rotation Rz*Ry*Rx of three Euler angles as YZX order (Ry*Rz*Rx), in place.

Behavior:

- Overwrites all three angles. The Z angle comes from a clamped arc sine; when its cosine magnitude is 1e-4 or less, the Y angle is set to 0 and the X angle takes the whole remaining turn.

Parameters:

- `angles`: the X, Y and Z angles in radians; replaced by the YZX-order X, Y and Z angles.

### XMath_ConvertYzxToZyxAngles

```c
void XMath_ConvertYzxToZyxAngles(CVector3 *angles);
```

Original bug: In the singular case the X angle is returned with the opposite sign.

Re-expresses the rotation Ry*Rz*Rx of three Euler angles as ZYX order (Rz*Ry*Rx), in place.

Behavior:

- Overwrites all three angles. The Y angle comes from a clamped arc sine; when its cosine magnitude is 1e-4 or less, the Z angle is set to 0 and the X angle takes the whole remaining turn.

Parameters:

- `angles`: the X, Y and Z angles in radians in YZX order; replaced by the ZYX-order angles.

### XMath_ConvertYxzToZyxAngles

```c
void XMath_ConvertYxzToZyxAngles(f32 *angles);
```

Re-expresses the rotation Ry*Rx*Rz of three Euler angles as ZYX order (Rz*Ry*Rx), in place.

Behavior:

- Overwrites all three angles. The Y angle comes from a clamped arc sine; when its cosine magnitude is 1e-4 or less, the Z angle is set to 0 and the X angle takes the whole remaining turn.

Parameters:

- `angles`: the X, Y and Z angles in radians in YXZ order; replaced by the ZYX-order angles.

### XMath_EvaluateSine

```c
f32 XMath_EvaluateSine(f32 angle);
```

Pointer hazard: An infinite angle, or one with a magnitude above 2 to the 27, never terminates because subtracting a turn no longer changes the value.

Computes the sine of an angle by folding it into a half turn and evaluating a ninth-degree polynomial.

Behavior:

- No side effects. The angle is brought into range by repeated addition or subtraction of a full turn, so run time grows with its magnitude.

Parameters:

- `angle`: angle in radians. MUST be finite and SHOULD be small.

Returns: the sine of angle.

Note: For magnitudes above 8 pi, FloatModulo is called and its result is discarded; the loops still reduce the original angle.

### XMath_EvaluateSineCosine

```c
void XMath_EvaluateSineCosine(f32 angle, f32 *sinOut, f32 *cosOut);
```

Computes the sine and cosine of one angle by folding it into the first quadrant and evaluating two polynomials.

Behavior:

- Writes both results through the pointers. Magnitudes above 8 pi are first reduced with FloatModulo, then the angle is brought into one turn.

Parameters:

- `angle`: angle in radians.
- `sinOut`: receives the sine.
- `cosOut`: receives the cosine.

### exp_inline_tanh

```c
static inline f64 exp_inline_tanh(f64 x);
```

Computes e to the power x for the hyperbolic tangent; a second copy of exp_inline.

Behavior:

- No side effects. Calls ScaleDoubleExponent to apply the power of two.

Parameters:

- `x`: exponent. x divided by ln 2 MUST fit in a signed 32-bit integer.

Returns: e to the x, or 1.0 when the magnitude of x is below about 2.7e-20.

### XMath_EvaluateHyperbolicTangent

```c
f64 XMath_EvaluateHyperbolicTangent(f64 x);
```

Computes the hyperbolic tangent with an exponential form for large inputs and a rational series for small ones.

Behavior:

- No side effects. The magnitude is evaluated and the sign of x restored.

Parameters:

- `x`: input value.

Returns: tanh of x; exactly 1 or -1 when the magnitude is above 25.3, and x itself when the magnitude is below 2.3e-10.

### XMath_EvaluateArcTangentTwo

```c
f32 XMath_EvaluateArcTangentTwo(f32 y, f32 x);
```

Computes the direction angle of the point (x, y) in radians, like atan2(y, x).

Behavior:

- No side effects. Components with a magnitude below 1e-6 are treated as zero, axis points give exact multiples of a quarter turn, and other points use a polynomial plus the quadrant offset from k_xmathAtanQuadrantOffsets.

Parameters:

- `y`: vertical component.
- `x`: horizontal component.

Returns: the angle from -pi to pi; 0 when both components are zero and pi on the negative x axis.

### safeSqrt

```c
static inline f32 safeSqrt(f32 value);
```

Takes a square root that gives 0 for zero or negative input.

Behavior:

- No side effects.

Parameters:

- `value`: number to take the root of.

Returns: the square root of value, or 0.0 when value is not positive.

### vectorLength

```c
static inline f32 vectorLength(f32 *v);
```

Computes the length of a three-float vector.

Behavior:

- No side effects.

Parameters:

- `v`: vector of three floats.

Returns: the length.

### arcSin

```c
static inline f32 arcSin(f32 x);
```

Computes the arc sine with a polynomial in the magnitude and a square root.

Behavior:

- No side effects. The input is clamped to -1 and 1.

Parameters:

- `x`: sine value.

Returns: the angle in radians, from minus to plus a quarter turn.

### arcCos

```c
static inline f32 arcCos(f32 x);
```

Computes the arc cosine as a quarter turn minus arcSin.

Behavior:

- No side effects. The input is clamped to -1 and 1.

Parameters:

- `x`: cosine value.

Returns: the angle in radians, from 0 to pi.

### VectorAngle

```c
f32 VectorAngle(f32 *a, f32 *b);
```

Gives the unsigned angle between two three-float vectors.

Behavior:

- No side effects. The normalized dot product is clamped to -1 and 1 before the arc cosine.

Parameters:

- `a`: first vector.
- `b`: second vector.

Returns: the angle in radians from 0 to pi, or 0 when the product of the two lengths is zero.

### XMath_ClipPolygonToPlane

```c
s32 XMath_ClipPolygonToPlane(CVector3 *out, s32 *outCount, CVector3 *in, s32 n, f32 a, f32 b, f32 c, f32 d);
```

Clips a polygon to the side of the plane a*x + b*y + c*z + d >= 0.

Behavior:

- Walks the edges, writing each inside vertex and each plane crossing to out in order, and stores the number written through outCount. An edge nearly parallel to the plane (dot with the normal within 0.001 of zero) is cut at its midpoint.

Parameters:

- `out`: receives the clipped polygon. MUST NOT overlap in and MUST have room for n plus half of n points.
- `outCount`: receives the number of points written; 0 when n is 0.
- `in`: polygon vertices in order.
- `n`: number of vertices. MUST NOT be negative.
- `a`: plane normal x.
- `b`: plane normal y.
- `c`: plane normal z.
- `d`: plane offset.

Returns: 1 when at least one edge crossed the plane, otherwise 0. A polygon wholly inside or wholly outside returns 0.

### MatrixFromAngles

```c
void MatrixFromAngles(MatrixF *matrix, f32 *angles);
```

Builds the rotation matrix Rz*Ry*Rx (X applied first) from three Euler angles.

Behavior:

- Overwrites the whole matrix, with zero translation. When at most one angle is nonzero it clears the matrix with XPlus_FillBytes and sets only the cells needed.

Parameters:

- `matrix`: receives the column-major 4 by 4 matrix.
- `angles`: the X, Y and Z angles in radians.

### XMath_BuildYxzRotationMatrix

```c
void XMath_BuildYxzRotationMatrix(RotationMatrixWords *outputMatrix, CVector3 *angles);
```

Builds the rotation matrix Ry*Rx*Rz (Z applied first) from three Euler angles.

Behavior:

- Overwrites all sixteen cells, with zero translation and a corner of 1.0.

Parameters:

- `outputMatrix`: receives the column-major matrix.
- `angles`: the X, Y and Z angles in radians.

### XMath_ExtractYxzAngles

```c
void XMath_ExtractYxzAngles(RotationMatrixWords *inputMatrix, CVector3 *outputAngles);
```

Original bug: The singular test accepts a cosine above or below the same +1e-4 tolerance instead of using a negative lower bound. The singular branch is therefore taken only when the cosine equals the tolerance, and near a quarter-turn X angle Y and Z come from near-zero cells.

Recovers the YXZ-order Euler angles of a rotation matrix.

Behavior:

- Writes the three angles. The X angle is the arc sine of the clamped, negated m21 cell; Y and Z come from two-argument arc tangents. The singular branch sets Y to 0.

Parameters:

- `inputMatrix`: column-major rotation matrix.
- `outputAngles`: receives the X, Y and Z angles in radians.

### XMath_ExtractZyxAngles

```c
void XMath_ExtractZyxAngles(RotationMatrixWords *inputMatrix, CVector3 *outputAngles);
```

Recovers the ZYX-order Euler angles of a rotation matrix.

Behavior:

- Writes the three angles. The Y angle is the arc sine of the clamped, negated m02 cell. When the computed cosine of Y is exactly 0, Z is set to 0 and X takes the whole remaining turn.

Parameters:

- `inputMatrix`: column-major rotation matrix.
- `outputAngles`: receives the X, Y and Z angles in radians.

### XMath_MultiplyMatrices

```c
void XMath_MultiplyMatrices(s32 matrix, s32 leftMatrix, s32 rightMatrix);
```

Pointer hazard: Only exact aliasing is detected; a partly overlapping operand gives a wrong product.

Multiplies two column-major 4 by 4 matrices as left times right.

Behavior:

- Writes the product to the output. An operand that is the output matrix is copied to the stack first.

Parameters:

- `matrix`: address of the output matrix.
- `leftMatrix`: address of the left operand.
- `rightMatrix`: address of the right operand.

### safe_sqrt_invert

```c
static inline f32 safe_sqrt_invert(f32 x);
```

Takes a square root that gives 0 for zero or negative input, for the normalize helpers.

Behavior:

- No side effects.

Parameters:

- `x`: number to take the root of.

Returns: the square root of x, or 0.0 when x is not positive.

### normalize_x

```c
static inline void normalize_x(CVector3 *v);
```

Scales a vector to unit length, using the unit constant of the first basis axis.

Behavior:

- Overwrites the vector. Reads k_xmathNormalizeXUnit.

Parameters:

- `v`: vector to normalize. MUST NOT be zero length, which divides by zero.

### normalize_y

```c
static inline void normalize_y(CVector3 *v);
```

Scales a vector to unit length, using the unit constant of the second basis axis.

Behavior:

- Overwrites the vector. Reads k_xmathNormalizeYUnit.

Parameters:

- `v`: vector to normalize. MUST NOT be zero length, which divides by zero.

### cross

```c
static inline CVector3 cross(CVector3 *a, CVector3 *b);
```

Computes the cross product a times b.

Behavior:

- No side effects.

Parameters:

- `a`: left vector.
- `b`: right vector.

Returns: the cross product by value.

### XMath_OrthogonalizeMatrixBasis

```c
void XMath_OrthogonalizeMatrixBasis(struct PlaneEquation *m);
```

Rebuilds the three basis vectors of a matrix so they are mutually perpendicular.

Behavior:

- Normalizes the first and second vectors, sets the third to first cross second, then the second to third cross first. Writes all three back; the fourth word of each is untouched.

Parameters:

- `m`: the first three matrix columns, each read as the normal of one plane record. The first two MUST NOT be zero length.

Note: Only the first vector is guaranteed unit length. The second and third have the length of the sine of the angle between the two input vectors.

### XMath_InvertAffineMatrix

```c
s32 XMath_InvertAffineMatrix(f32 *out, f32 *input);
```

Pointer hazard: Only exact aliasing of out and input is handled.

Inverts a column-major affine matrix from its 3 by 3 part and translation.

Behavior:

- On success writes all sixteen cells with a bottom row of 0, 0, 0, 1. The input's bottom row is not used. An input equal to out is copied first.

Parameters:

- `out`: receives the inverse; untouched on failure.
- `input`: matrix to invert.

Returns: 0 on success, or 1 when the magnitude of the 3 by 3 determinant is below 1e-4.

### InvertMatrix

```c
s32 InvertMatrix(struct MatrixF *output, struct MatrixF *input);
```

Inverts a general 4 by 4 matrix by Gauss-Jordan elimination with partial pivoting.

Behavior:

- Works on a stack copy and writes output only after elimination succeeds, so output MAY be the input.

Parameters:

- `output`: receives the inverse; untouched on failure.
- `input`: matrix to invert.

Returns: 0 on success, or 1 when a pivot is exactly zero.

### round_down

```c
static inline f64 round_down(f64 value);
```

Rounds a double toward negative infinity; the inline floor used by XMath_CeilDouble.

Behavior:

- No side effects. Negative values are handled as the negated XMath_CeilDouble of the magnitude.

Parameters:

- `value`: number to round.

Returns: the largest whole number not above value; values of 2 to the 52 or more are returned unchanged.

### XMath_InitializeMath

```c
void XMath_InitializeMath(void);
```

Startup hook of the math module, which needs no setup.

Behavior:

- Does nothing.

### XMath_ShutdownMath

```c
void XMath_ShutdownMath(void);
```

Shutdown hook of the math module, which needs no teardown.

Behavior:

- Does nothing.

### XMath_SquareFloat

```c
f32 XMath_SquareFloat(f32 value);
```

Squares a float.

Behavior:

- No side effects.

Parameters:

- `value`: number to square.

Returns: value times value.

### XMath_EvaluatePositiveSquareRoot

```c
void XMath_EvaluatePositiveSquareRoot(f32 value);
```

Takes the square root of a positive value and discards it.

Behavior:

- Calls Gu_Sqrtf when value is not zero or negative. Writes nothing and returns nothing.

Parameters:

- `value`: number to take the root of.

Note: The C signature is void, so callers MUST NOT rely on a result.

### XMath_EvaluateReciprocalSquareRoot

```c
f32 XMath_EvaluateReciprocalSquareRoot(f32 value);
```

Computes one divided by the square root of a value.

Behavior:

- No side effects.

Parameters:

- `value`: number to take the root of. SHOULD be positive.

Returns: 1.0 over the square root; a value that is zero or negative divides by a zero root and gives positive infinity.

### XMath_OffsetFloatRemainder

```c
f32 XMath_OffsetFloatRemainder(f32 value, f32 divisor);
```

Original bug: The test compares with the divisor instead of zero. A positive divisor is always added, giving a result above 0 and below twice the divisor; a negative divisor is never added.

Takes the remainder of value by divisor and adds the divisor when the remainder is less than it.

Behavior:

- No side effects. Calls FloatModulo.

Parameters:

- `value`: dividend.
- `divisor`: divisor. SHOULD NOT be zero.

Returns: the remainder, plus divisor when the remainder is below divisor.

### XMath_FloorDouble

```c
f64 XMath_FloorDouble(f64 value);
```

Rounds a double toward negative infinity.

Behavior:

- No side effects. Negative values are handled as the negated XMath_CeilDouble of the magnitude.

Parameters:

- `value`: number to round.

Returns: the largest whole number not above value; values of 2 to the 52 or more are returned unchanged.

### XMath_CeilDouble

```c
f64 XMath_CeilDouble(f64 value);
```

Rounds a double toward positive infinity.

Behavior:

- No side effects. Negative values are handled as the negated floor of the magnitude.

Parameters:

- `value`: number to round.

Returns: the smallest whole number not below value; values of 2 to the 52 or more are returned unchanged.

### XMath_SplitDoubleFraction

```c
f64 XMath_SplitDoubleFraction(f64 value, f64 *whole);
```

Splits a double into its floor and the fraction above it.

Behavior:

- Stores the whole part through whole. Unlike C modf, the whole part rounds toward negative infinity.

Parameters:

- `value`: number to split.
- `whole`: receives the largest whole number not above value.

Returns: value minus the whole part, from 0 up to 1 (a tiny negative value can round to 1).

### XMath_AbsoluteFloat

```c
f32 XMath_AbsoluteFloat(f32 value);
```

Gives the absolute value of a float.

Behavior:

- No side effects.

Parameters:

- `value`: input number.

Returns: value when it is zero or more, otherwise its negation.

### XMath_AbsoluteInteger

```c
s32 XMath_AbsoluteInteger(s32 value);
```

Gives the absolute value of an integer.

Behavior:

- No side effects.

Parameters:

- `value`: input number.

Returns: the magnitude of value.

Note: The most negative 32-bit integer is returned unchanged.

### Log10Double

```c
f64 Log10Double(f64 value);
```

Computes the base 10 logarithm as the natural logarithm times one over ln 10.

Behavior:

- No side effects. Calls NaturalLogDouble.

Parameters:

- `value`: number whose logarithm is taken.

Returns: the logarithm, or negative infinity when value is zero or negative.

### XMath_EvaluateExponentialDouble

```c
f64 XMath_EvaluateExponentialDouble(f64 x);
```

Computes e to the power x by reducing by a multiple of ln 2 and applying a rational approximation.

Behavior:

- No side effects. Reads the k_xmathExponential constants and calls ScaleDoubleExponent.

Parameters:

- `x`: exponent. x divided by ln 2 MUST fit in a signed 32-bit integer.

Returns: e to the x, or 1.0 when the magnitude of x is below about 2.7e-20.

### XMath_SplitDoubleExponent

```c
f64 XMath_SplitDoubleExponent(f64 value, s32 *exponent);
```

Splits a double into a mantissa of magnitude 0.5 up to 1 and a power of two, like frexp.

Behavior:

- Writes the power of two through exponent.

Parameters:

- `value`: finite number to split. Denormals, infinities and NaN are not handled.
- `exponent`: receives the power of two, or 0 when value equals k_xmathExponentSpecialValue (zero).

Returns: the mantissa with the sign of value, or zero for a zero input.

### XMath_EvaluateCosine

```c
void XMath_EvaluateCosine(f32 angle);
```

Computes the cosine as the sine of the angle plus a quarter turn.

Behavior:

- Calls XMath_EvaluateSine and has no other side effects.

Parameters:

- `angle`: angle in radians.

Note: Declared void, but the cosine is left in the float return register and the Euler conversion functions read it through a function pointer cast.

### XMath_EvaluateTangent

```c
f32 XMath_EvaluateTangent(f32 angle);
```

Computes the tangent as the sine of the angle over the sine of the angle plus a quarter turn.

Behavior:

- No side effects. Calls XMath_EvaluateSine twice.

Parameters:

- `angle`: angle in radians. SHOULD NOT be at an odd multiple of a quarter turn, where the divisor approaches zero.

Returns: the tangent.

### XMath_EvaluateArcTangent

```c
f32 XMath_EvaluateArcTangent(f32 value);
```

Computes the arc tangent with a polynomial in (m - 1)/(m + 1), where m is the magnitude.

Behavior:

- No side effects. The sign of the input is restored on the result.

Parameters:

- `value`: tangent value.

Returns: the angle in radians, between minus and plus a quarter turn.

### XMath_EvaluateArcSine

```c
f32 XMath_EvaluateArcSine(f32 x);
```

Computes the arc sine with a polynomial in the magnitude and a square root.

Behavior:

- No side effects. The input is clamped to -1 and 1.

Parameters:

- `x`: sine value.

Returns: the angle in radians, from minus to plus a quarter turn.

### XMath_EvaluateArcCosine

```c
f32 XMath_EvaluateArcCosine(f32 x);
```

Computes the arc cosine as a quarter turn minus the polynomial arc sine.

Behavior:

- No side effects. The input is clamped to -1 and 1.

Parameters:

- `x`: cosine value.

Returns: the angle in radians, from 0 to pi.

### wrap_centered

```c
inline static f32 wrap_centered(f32 angle);
```

Original bug: An angle below -8 pi returns the FloatModulo result unadjusted, from -2 pi to 0.

Wraps an angle into one positive turn; the first stage of XMath_WrapAngleCentered.

Behavior:

- No side effects. Magnitudes above 8 pi go through FloatModulo; others are stepped by a full turn until in range.

Parameters:

- `angle`: angle in radians.

Returns: the angle from 0 to 2 pi, except as noted below.

### XMath_WrapAnglePositive

```c
f32 XMath_WrapAnglePositive(f32 angle);
```

Original bug: An angle below -8 pi returns the FloatModulo result unadjusted, from -2 pi to 0.

Wraps an angle into one positive turn.

Behavior:

- No side effects. Magnitudes above 8 pi go through FloatModulo; others are stepped by a full turn until in range.

Parameters:

- `angle`: angle in radians.

Returns: the angle from 0 to 2 pi, except as noted below.

### XMath_WrapAngleCentered

```c
f32 XMath_WrapAngleCentered(f32 x);
```

Original bug: When x plus pi is below -8 pi the result lies from -3 pi to -pi.

Wraps an angle to within half a turn of zero by adding pi, wrapping and subtracting pi.

Behavior:

- No side effects.

Parameters:

- `x`: angle in radians.

Returns: the angle from -pi to pi, except as noted below.

### wrap

```c
inline static f32 wrap(f32 angle);
```

Original bug: An angle below -8 pi returns the FloatModulo result unadjusted, from -2 pi to 0.

Wraps an angle into one positive turn; the first stage of centered.

Behavior:

- No side effects. Magnitudes above 8 pi go through FloatModulo; others are stepped by a full turn until in range.

Parameters:

- `angle`: angle in radians.

Returns: the angle from 0 to 2 pi, except as noted below.

### centered

```c
static inline f32 centered(f32 x);
```

Original bug: When x plus pi is below -8 pi the result lies from -3 pi to -pi.

Wraps an angle to within half a turn of zero; the body of XMath_SubtractAnglesCentered.

Behavior:

- No side effects. Adds pi, calls wrap and subtracts pi.

Parameters:

- `x`: angle in radians.

Returns: the angle from -pi to pi, except as noted below.

### safe_sqrt

```c
static inline f32 safe_sqrt(f32 x);
```

Takes a square root that gives 0 for zero or negative input, for Vector3Normalize.

Behavior:

- No side effects.

Parameters:

- `x`: number to take the root of.

Returns: the square root of x, or 0.0 when x is not positive.

### XMath_SubtractAnglesCentered

```c
f32 XMath_SubtractAnglesCentered(f32 a, f32 b);
```

Original bug: When a minus b plus pi is below -8 pi the result lies from -3 pi to -pi.

Gives the shortest signed turn from angle b to angle a.

Behavior:

- No side effects.

Parameters:

- `a`: first angle in radians.
- `b`: angle in radians subtracted from a.

Returns: a minus b wrapped from -pi to pi, except as noted below.

### Vector3Zero

```c
void Vector3Zero(float *vector);
```

Clears a three-float vector.

Behavior:

- Writes 0 to all three components.

Parameters:

- `vector`: vector to clear.

### Vector3Set

```c
void Vector3Set(void *destination, float xValue, float yValue, float zValue);
```

Stores three components in a vector.

Behavior:

- Overwrites the three components.

Parameters:

- `destination`: three-float vector that receives the values.
- `xValue`: x component.
- `yValue`: y component.
- `zValue`: z component.

### Vector3Unpack

```c
void Vector3Unpack(float *source, float *xOut, float *yOut, float *zOut);
```

Copies the three components of a vector into separate floats.

Behavior:

- Writes x, then y, then z through the pointers.

Parameters:

- `source`: vector to read.
- `xOut`: receives x.
- `yOut`: receives y.
- `zOut`: receives z.

### Vector3Copy

```c
void Vector3Copy(Triple *destination, Triple *source);
```

Copies a vector.

Behavior:

- Overwrites the destination with the source.

Parameters:

- `destination`: vector that receives the copy.
- `source`: vector to copy.

### Vector3Add

```c
void Vector3Add(void *destination, void *leftVector, void *rightVector);
```

Adds two vectors component by component.

Behavior:

- Writes the sum to destination, which MAY be either input.

Parameters:

- `destination`: vector that receives the sum.
- `leftVector`: left vector.
- `rightVector`: right vector.

### Vector3Subtract

```c
void Vector3Subtract(void *destination, void *leftVector, void *rightVector);
```

Subtracts the right vector from the left one.

Behavior:

- Writes the difference to destination, which MAY be either input.

Parameters:

- `destination`: vector that receives the difference.
- `leftVector`: vector subtracted from.
- `rightVector`: vector subtracted.

### Vector3Scale

```c
void Vector3Scale(void *destination, void *source, f32 scaleFactor);
```

Multiplies a vector by a scalar.

Behavior:

- Writes the product to destination, which MAY be the source.

Parameters:

- `destination`: vector that receives the result.
- `source`: vector to scale.
- `scaleFactor`: multiplier.

### Vector3Negate

```c
void Vector3Negate(void *destination, void *source);
```

Negates a vector.

Behavior:

- Writes the opposite vector to destination, which MAY be the source.

Parameters:

- `destination`: vector that receives the result.
- `source`: vector to negate.

### Vector3Distance

```c
void Vector3Distance(f32 *a, f32 *b);
```

Computes the distance between two points and discards it.

Behavior:

- Calls Gu_Sqrtf when the squared distance is above zero. Writes nothing and returns nothing.

Parameters:

- `a`: first point as three floats.
- `b`: second point as three floats.

Note: The C signature is void, so callers MUST NOT rely on a result.

### Vector3Dot

```c
f32 Vector3Dot(f32 *a, f32 *b);
```

Computes the dot product of two three-float vectors.

Behavior:

- No side effects.

Parameters:

- `a`: first vector.
- `b`: second vector.

Returns: the dot product.

### Vector3Cross

```c
void Vector3Cross(CVector3 *out, CVector3 *lhs, CVector3 *rhs);
```

Computes the cross product lhs times rhs.

Behavior:

- Builds the result on the stack and then writes it to out, which MAY be either input.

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

- Calls Gu_Sqrtf when the squared length is above zero. Writes nothing and returns nothing.

Parameters:

- `vector`: vector to measure.

Note: The C signature is void, so callers MUST NOT rely on a result.

### Vector3Normalize

```c
void Vector3Normalize(f32 *vector);
```

Scales a vector to unit length in place.

Behavior:

- Overwrites all three components. Reads k_xmathVectorNormalizeUnit.

Parameters:

- `vector`: vector of three floats. MUST NOT be zero length, which divides by zero and yields NaN components.

### Vector3RotatePitch

```c
void Vector3RotatePitch(CVector3 *destination, CVector3 *source, f32 angle);
```

Rotates a vector about the x axis.

Behavior:

- Writes the rotated vector to destination, which MAY be the source.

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

- Writes the rotated vector to destination, which MAY be the source.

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

- Writes the rotated vector to destination, which MAY be the source.

Parameters:

- `destination`: receives the rotated vector.
- `source`: vector to rotate.
- `angle`: angle in radians.

### Vector3Angles

```c
void Vector3Angles(f32 *vector, f32 *pitchOut, f32 *yawOut);
```

Gives the pitch and yaw of a direction vector, with upward directions giving negative pitch.

Behavior:

- Writes the yaw, atan2(x, z), and then the pitch, minus atan2(y, horizontal length).

Parameters:

- `vector`: direction as three floats.
- `pitchOut`: receives the pitch in radians.
- `yawOut`: receives the yaw in radians. MUST NOT alias the y component of vector.

### Vector3AnglesInverse

```c
void Vector3AnglesInverse(f32 *vector, f32 *pitchOut, f32 *yawOut);
```

Gives the pitch and yaw of a direction vector with both signs opposite to Vector3Angles.

Behavior:

- Writes the yaw as minus atan2(x, z) and the pitch as atan2(y, horizontal length).

Parameters:

- `vector`: direction as three floats.
- `pitchOut`: receives the pitch in radians.
- `yawOut`: receives the negated yaw in radians. MUST NOT alias the y component of vector.

### Vector3ProjectArray

```c
void Vector3ProjectArray(CVector3 *out, CVector3 *in, s32 n, f32 ox, f32 sx, f32 oy, f32 sy);
```

Projects points by dividing x and y by depth and applying a scale and offset.

Behavior:

- Writes n points. A point with z above 0.01 keeps its z; any other point becomes all zeros. out MAY equal in.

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

Intersects the line through two points with the plane normal dot p plus offset equals 0.

Behavior:

- Writes the point start plus t times (end minus start). t is not clamped to the segment; it is 0.5 when the normal dot the line direction is within 0.001 of zero.

Parameters:

- `intersectionOut`: receives the intersection point.
- `lineStart`: first point of the line.
- `lineEnd`: second point of the line.
- `normalX`: plane normal x.
- `normalY`: plane normal y.
- `normalZ`: plane normal z.
- `planeOffset`: plane offset.

### XMath_CopyMatrix

```c
void XMath_CopyMatrix(void *destination, void *source);
```

Copies a 4 by 4 matrix.

Behavior:

- Overwrites the destination matrix with the source.

Parameters:

- `destination`: matrix that receives the copy.
- `source`: matrix to copy.

### XMath_SetMatrixElements

```c
void XMath_SetMatrixElements(MatrixRecord *matrix, float element00, float element01, float element02, float element03, float element10, float element11, float element12, float element13, float element20, float element21, float element22, float element23, float element30, float element31, float element32, float element33);
```

Fills the matrix of a matrix record from sixteen values given row by row.

Behavior:

- Writes all sixteen cells in column-major storage. The record header is untouched. In the parameter names the first digit is the row and the second the column.

Parameters:

- `matrix`: record whose matrix receives the values.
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

Zeroes a 4 by 4 matrix.

Behavior:

- Fills 64 bytes with zero through XPlus_FillBytes.

Parameters:

- `destination`: matrix address.

### XMath_SetIdentityMatrix

```c
void XMath_SetIdentityMatrix(s32 matrixAddress);
```

Sets a matrix to the identity.

Behavior:

- Clears 64 bytes through XPlus_FillBytes and writes 1.0 to the diagonal.

Parameters:

- `matrixAddress`: matrix address.

### XMath_TransposeMatrix

```c
void XMath_TransposeMatrix(f32 *matrix);
```

Transposes a 4 by 4 matrix in place.

Behavior:

- Swaps each pair of cells across the diagonal.

Parameters:

- `matrix`: sixteen floats to transpose.

### XMath_SetMatrixScaleDiagonal

```c
void XMath_SetMatrixScaleDiagonal(Matrix *matrix, CVector3 *scale);
```

Writes three scale factors onto the diagonal of a matrix.

Behavior:

- Overwrites the first three diagonal cells only; other cells are kept.

Parameters:

- `matrix`: matrix to change.
- `scale`: x, y and z factors.

### XMath_ScaleMatrixRows

```c
void XMath_ScaleMatrixRows(void *matrix, void *scale);
```

Scales the x, y and z rows of a column-major matrix, translation included, by separate factors.

Behavior:

- Multiplies twelve cells in place, which applies the scale after the matrix's transform. The bottom row is kept.

Parameters:

- `matrix`: matrix to scale.
- `scale`: three-float vector of x, y and z factors.

### XMath_SetUniformMatrixScaleDiagonal

```c
void XMath_SetUniformMatrixScaleDiagonal(Matrix *matrix, float value);
```

Writes one scale factor onto the three diagonal cells of a matrix.

Behavior:

- Overwrites the first three diagonal cells only; other cells are kept.

Parameters:

- `matrix`: matrix to change.
- `value`: scale factor.

### XMath_ScaleMatrixUniformly

```c
void XMath_ScaleMatrixUniformly(void *matrix, f32 scale);
```

Scales the x, y and z rows of a matrix, translation included, by one factor.

Behavior:

- Multiplies twelve cells in place. The bottom row is kept.

Parameters:

- `matrix`: matrix to scale.
- `scale`: scale factor.

### XMath_ResetMatrixRotation

```c
void XMath_ResetMatrixRotation(Matrix3x4 *matrix);
```

Sets the 3 by 3 part of a matrix to the identity, dropping rotation and scale.

Behavior:

- Overwrites nine cells; the translation and the fourth word of each column are kept.

Parameters:

- `matrix`: matrix viewed as its first three four-float columns.

### XMath_PremultiplyEulerRotation

```c
void XMath_PremultiplyEulerRotation(s32 matrix, f32 *angles);
```

Premultiplies a matrix by the rotation of three Euler angles.

Behavior:

- Builds Rz*Ry*Rx with MatrixFromAngles and replaces the matrix with rotation times matrix, so the rotation applies after the existing transform, translation included.

Parameters:

- `matrix`: address of the matrix to update.
- `angles`: the X, Y and Z angles in radians.

### XMath_PremultiplyPitchRotation

```c
void XMath_PremultiplyPitchRotation(s32 destinationMatrix, f32 angle);
```

Premultiplies a matrix by a rotation about the x axis.

Behavior:

- Replaces the matrix with rotation times matrix, so the rotation applies after the existing transform. A zero angle changes nothing.

Parameters:

- `destinationMatrix`: address of the matrix to update.
- `angle`: angle in radians.

### XMath_PremultiplyYawRotation

```c
void XMath_PremultiplyYawRotation(s32 matrixAddress, f32 radians);
```

Premultiplies a matrix by a rotation about the y axis.

Behavior:

- Replaces the matrix with rotation times matrix, so the rotation applies after the existing transform. A zero angle changes nothing.

Parameters:

- `matrixAddress`: address of the matrix to update.
- `radians`: angle in radians.

### XMath_PremultiplyRollRotation

```c
void XMath_PremultiplyRollRotation(s32 matrixAddress, f32 radians);
```

Premultiplies a matrix by a rotation about the z axis.

Behavior:

- Replaces the matrix with rotation times matrix, so the rotation applies after the existing transform. A zero angle changes nothing.

Parameters:

- `matrixAddress`: address of the matrix to update.
- `radians`: angle in radians.

### XMath_ClearMatrixTranslation

```c
void XMath_ClearMatrixTranslation(Matrix *matrix);
```

Zeroes the translation of a matrix.

Behavior:

- Writes 0 to cells 12 to 14.

Parameters:

- `matrix`: matrix to change.

### XMath_SetMatrixTranslation

```c
void XMath_SetMatrixTranslation(Matrix *matrix, float *translation);
```

Sets the translation of a matrix.

Behavior:

- Overwrites cells 12 to 14.

Parameters:

- `matrix`: matrix to change.
- `translation`: three floats to store.

### XMath_GetMatrixTranslation

```c
void XMath_GetMatrixTranslation(char *object, float *output);
```

Reads the translation of a matrix.

Behavior:

- Copies cells 12 to 14 into output.

Parameters:

- `object`: matrix address.
- `output`: receives three floats.

### XMath_AddMatrixTranslation

```c
void XMath_AddMatrixTranslation(Matrix *matrix, void *translation);
```

Adds a vector to the translation of a matrix.

Behavior:

- Updates cells 12 to 14 in place.

Parameters:

- `matrix`: matrix to change.
- `translation`: three-float vector to add.

### XMath_SetMatrixRows

```c
void XMath_SetMatrixRows(float *matrix, float *rowX, float *rowY, float *rowZ);
```

Sets the rows of the 3 by 3 part of a column-major matrix.

Behavior:

- Overwrites nine cells; translation and bottom row are kept.

Parameters:

- `matrix`: sixteen floats to change.
- `rowX`: first row.
- `rowY`: second row.
- `rowZ`: third row.

### XMath_GetMatrixRows

```c
void XMath_GetMatrixRows(float *inputMatrix, float *rowX, float *rowY, float *rowZ);
```

Reads the rows of the 3 by 3 part of a column-major matrix.

Behavior:

- Writes three floats to each output.

Parameters:

- `inputMatrix`: matrix to read.
- `rowX`: receives the first row.
- `rowY`: receives the second row.
- `rowZ`: receives the third row.

### XMath_SetMatrixColumns

```c
void XMath_SetMatrixColumns(float *matrix, float *columnX, float *columnY, float *columnZ);
```

Sets the columns of the 3 by 3 part of a column-major matrix.

Behavior:

- Overwrites nine cells; translation and bottom row are kept.

Parameters:

- `matrix`: sixteen floats to change.
- `columnX`: first column.
- `columnY`: second column.
- `columnZ`: third column.

### XMath_GetMatrixColumns

```c
void XMath_GetMatrixColumns(float *inputMatrix, float *columnX, float *columnY, float *columnZ);
```

Reads the columns of the 3 by 3 part of a column-major matrix.

Behavior:

- Writes three floats to each output.

Parameters:

- `inputMatrix`: matrix to read.
- `columnX`: receives the first column.
- `columnY`: receives the second column.
- `columnZ`: receives the third column.

### XMath_PremultiplyMatrix

```c
void XMath_PremultiplyMatrix(int destinationMatrix, int leftMatrix);
```

Replaces a matrix with leftMatrix times itself.

Behavior:

- Writes the product to the destination through XMath_MultiplyMatrices.

Parameters:

- `destinationMatrix`: address of the matrix to update.
- `leftMatrix`: address of the left operand.

### XMath_PostmultiplyMatrix

```c
void XMath_PostmultiplyMatrix(s32 destinationMatrix, s32 rightMatrix);
```

Replaces a matrix with itself times rightMatrix.

Behavior:

- Writes the product to the destination through XMath_MultiplyMatrices.

Parameters:

- `destinationMatrix`: address of the matrix to update.
- `rightMatrix`: address of the right operand.

### XMath_TransformPointArray

```c
void XMath_TransformPointArray(void *matrix, void *outputPoints, void *inputPoints, s32 pointCount);
```

Transforms an array of points by the 3 by 3 part of a matrix and adds its translation.

Behavior:

- Writes pointCount points; nothing when the count is zero or negative. The output MAY be the input array.

Parameters:

- `matrix`: column-major transform matrix.
- `outputPoints`: receives the transformed points.
- `inputPoints`: points to transform.
- `pointCount`: number of points.

### XMath_BuildAxisAngleMatrix

```c
void XMath_BuildAxisAngleMatrix(struct MatrixF *matrixF, CVector3 *axis, f32 radians);
```

Builds the right-handed rotation matrix about an axis.

Behavior:

- Overwrites all sixteen cells, with zero translation.

Parameters:

- `matrixF`: receives the column-major matrix.
- `axis`: rotation axis. MUST be unit length; it is not normalized here.
- `radians`: angle in radians.

### XMath_BuildScaleRotationTranslationMatrix

```c
void XMath_BuildScaleRotationTranslationMatrix(void *matrix, CVector3 *scale, void *angles, CVector3 *translation);
```

Builds a matrix that scales, then rotates, then translates a point.

Behavior:

- Builds the rotation with MatrixFromAngles, scales its first three columns by x, y and z, and adds the translation.

Parameters:

- `matrix`: receives the column-major matrix.
- `scale`: x, y and z scale factors.
- `angles`: the X, Y and Z angles in radians.
- `translation`: position to add.

---

## Related

- Uses: [doublebits](../../../Include/Math/doublebits.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md), [visdata](../../Engine/visdata.md)
- Used By: none
- Related Blobs: none
