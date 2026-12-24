#include "Engine/visdata.h"
#include "Math/xmath_evaluateexponentialdouble.h"
#include "Math/doublebits.h"
#include "Ui/XFiles/x_math.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Common/ballisticparams.h"
#include "Rsp/random_direction_and_affine_math.h"

/**
 * Scales a double by two to the power of a shift, like ldexp, by editing its exponent field.
 * @behavior A normal result only has its exponent replaced. A result past the largest exponent gives infinity, a result more than 53 steps below the smallest normal exponent gives a zero with the input's sign, and other underflows build a denormal through a recursive call. Zero and NaN are returned unchanged. Denormal inputs are first rescaled by 2 to the 53.
 * @param value number to scale.
 * @param shift power of two to apply; MAY be negative.
 * @return value times 2 to the shift, saturated or flushed as described above.
 * @bug Overflow, and an infinite input with a shift of 0 or more, always return positive infinity, so a negative sign is lost.
 */
double ScaleDoubleExponent(double value, int shift) {
    DoubleBits *bits = (DoubleBits *)&value;
    u32 high = bits->w.hi;
    s32 exponent;
    u32 current;
    u32 sign;
    exponent = high >> 20;
    exponent &= 0x7FF;
    if (exponent != 0) {
        if ((u32)exponent < 2047) {
            exponent = (s32)((u32)exponent + (u32)shift);
            if (exponent != 0) {
                if ((u32)exponent < 2047) {
                    bits->w.hi = (high & 0x800FFFFF) | ((exponent & 0x7FF) << 20);
                    return value;
                }
                if (shift >= 0) {
overflow:
                    current = bits->w.hi;
                    sign = current;
                    value = k_xmathScaleExponentOverflow;
                    current &= 0x7FFFFFFF;
                    current |= (sign >> 31) << 31;
                    bits->w.hi = current;
                    return k_xmathScaleExponentOverflow;
                }
                if ((u32)exponent < (u32)-53) {
                    value = 0.0;
                    bits->w.hi = (bits->w.hi & 0x7FFFFFFF) | ((high >> 31) << 31);
                    return value;
                }
            }
            bits->w.hi = (bits->w.hi & 0x800FFFFF) | 0x100000;
            value *= ScaleDoubleExponent(k_xmathScaleExponentUnit, exponent - 1);
            return value;
        }
        if ((high & 0xFFFFF) == 0 && bits->w.lo == 0) {
            if (shift >= 0) {
                goto overflow;
            }
            bits->w.hi = (high & 0x7FFFFFFF) | ((high >> 31) << 31);
        }
        return value;
    }
    if ((high & 0xFFFFF) == 0 && bits->w.lo == 0) {
        return value;
    }
    return ScaleDoubleExponent(value * ScaleDoubleExponent(k_xmathScaleExponentDenormalUnit, 53), shift - 53);
}

/**
 * Splits a double into a mantissa of magnitude 0.5 up to 1 and a power of two, like frexp.
 * @behavior Writes the power of two through exponent. No other side effects.
 * @param value finite number to split. Denormals, infinities and NaN are not handled.
 * @param exponent receives the power of two, or 0 when value is zero.
 * @return the mantissa with the sign of value, or 0.0 when value is zero.
 */
static inline f64 Frexp(f64 value, s32 *exponent) {
    DoubleBits bits;

    if (value != 0.0) {
        bits.d = value;
        *exponent = ((bits.w.hi >> 20) & 0x7FF) - 1022;
        bits.w.hi = (bits.w.hi & 0x800FFFFF) | 0x3FE00000;
        return bits.d;
    }
    *exponent = 0;
    return 0.0;
}

/**
 * Computes the natural logarithm of a double from its frexp parts and a rational approximation.
 * @behavior No side effects. The mantissa is re-centred around the square root of one half before the approximation, and the coefficients carry single precision.
 * @param value number whose logarithm is taken.
 * @return the natural logarithm, or negative infinity when value is zero or negative.
 * @note A positive infinity input gives a finite result of about 709.8.
 */
f64 NaturalLogDouble(f64 value) {
    s32 exponent;
    f64 x;
    f64 divisor;
    f64 z;
    f64 p;
    f64 q;
    f64 correction;

    if (value <= 0.0) {
        return -1.0 / 0.0;
    }
    x = Frexp(value, &exponent);
    if (0.7071067690849304 < x) {
        divisor = x * 0.5 + 0.5;
        x = x - 0.5;
        x = x - 0.5;
    } else {
        exponent--;
        x = x - 0.5;
        divisor = x * 0.5 + 0.5;
    }
    x = x / divisor;
    z = x * x;
    p = ((z * -0.7895611524581909) + 16.383943557739258) * z;
    q = (((z - 35.66797637939453) * z) + 312.0322265625) * z;
    z = z * (p - 64.12494659423828);
    z = z / (q - 769.4993286132812);
    correction = x * z;
    x = x + correction;
    return (exponent * -2.1219444170128557e-4 + x) + exponent * 0.693359375;
}

/**
 * Computes e to the power x by reducing by a multiple of ln 2 and applying a rational approximation.
 * @behavior No side effects. Calls ScaleDoubleExponent to apply the power of two.
 * @param x exponent. x divided by ln 2 MUST fit in a signed 32-bit integer.
 * @return e to the x, or 1.0 when the magnitude of x is below about 2.7e-20.
 */
static inline f64 exp_inline(f64 x) {
    f64 t;
    f64 r;
    f64 p;
    s32 k;

    if (-2.710504946537621e-20 < x && x < 2.710504946537621e-20) {
        return 1.0;
    }
    t = x * 1.4426950216293335;
    k = t;
    if (k < 0) {
        k--;
    }
    if (0.5 <= t - k) {
        k++;
    }
    r = x - k * 0.693359375 + k * 2.1219444170128557e-4;
    t = r * r;
    p = ((t * 1.652032915444579e-5 + 6.943599786609411e-3) * t + 0.25) * r;
    return ScaleDoubleExponent(p / ((t * 4.9586285604164e-4 + 5.55538684129715e-2) * t + 0.5 - p) + 0.5, k + 1);
}

/**
 * Raises x to the power y through NaturalLogDouble and an inline exponential.
 * @behavior No side effects. A negative x with a y that does not convert exactly to an integer takes a reciprocal-exponent test that decides between a negated power and negative infinity.
 * @param x base.
 * @param y exponent. For a negative x, y and 1/y MUST fit in a signed 32-bit integer.
 * @return 1.0 when y is zero; for a zero x, positive infinity when y is negative and 0.0 otherwise; for a positive x, x to the y; for a negative x and integer y, the power of its magnitude, negated when y is odd; for any other y, negated magnitude power or negative infinity.
 * @bug The reciprocal test checks y minus k times y, not 1/y minus k (k is 1/y truncated). Odd roots of negative numbers such as y equal to 1/3 therefore return negative infinity, while a non-integer y between 0.5 and 1 returns the negated power.
 */
f64 XMath_PowerDouble(f64 x, f64 y) {
    s32 k;
    f64 t;

    if (y == 0.0) {
        return 1.0;
    }
    if (x == 0.0) {
        if (y < 0.0) {
            return 1.0 / 0.0;
        }
        return 0.0;
    }
    if (x < 0.0) {
        k = y;
        if (k == y) {
            t = NaturalLogDouble(-x) * y;
            if (k & 1) {
                return -exp_inline(t);
            }
            return exp_inline(t);
        }
        k = 1.0 / y;
        if (!(-2.710504946537621e-20 < y - k * y && y - k * y < 2.710504946537621e-20 && (k & 1))) {
            return -1.0 / 0.0;
        }
        return -exp_inline(NaturalLogDouble(-x) * y);
    }
    return exp_inline(NaturalLogDouble(x) * y);
}

/**
 * Rounds a double toward negative infinity by adding and subtracting 2 to the 52.
 * @behavior No side effects. Negative values are handled as the negated XMath_CeilDouble of the magnitude.
 * @param value number to round.
 * @return the largest whole number not above value; values of 2 to the 52 or more are returned unchanged.
 */
static inline f64 floor_inline(f64 value) {
    f64 temp;
    f64 integral;
    f64 limit;

    limit = 4503599627370496.0;
    if (limit <= value) {
        return value;
    }
    if (value < 0.0) {
        return -XMath_CeilDouble(-value);
    }
    temp = value;
    temp += limit;
    temp -= limit;
    if (value < temp) {
        integral = temp - 1.0;
    } else {
        integral = temp;
    }
    return integral;
}

/**
 * Rounds a double toward positive infinity by adding and subtracting 2 to the 52.
 * @behavior No side effects. Negative values are handled as the negated floor_inline of the magnitude.
 * @param value number to round.
 * @return the smallest whole number not below value; values of 2 to the 52 or more are returned unchanged.
 */
static inline f64 ceil_inline(f64 value) {
    f64 temp;
    f64 integral;
    f64 limit;

    limit = 4503599627370496.0;
    if (limit <= value) {
        return value;
    }
    if (value < 0.0) {
        return -floor_inline(-value);
    }
    temp = value;
    temp += limit;
    temp -= limit;
    if (temp < value) {
        integral = temp + 1.0;
    } else {
        integral = temp;
    }
    return integral;
}

/**
 * Gives the remainder of x divided by y, with the sign of x, like fmod.
 * @behavior No side effects. The quotient is truncated toward zero with floor or ceiling and that multiple of y is subtracted from x.
 * @param x dividend.
 * @param y divisor. SHOULD NOT be zero.
 * @return x minus the truncated quotient times y.
 */
double FloatModulo(double x, double y) {
    f64 quotient = x / y;
    f64 zero = 0.0;

    if (zero > quotient) {
        return x - ceil_inline(quotient) * y;
    }
    return x - floor_inline(quotient) * y;
}

/**
 * Re-expresses the rotation Rz*Ry*Rx of three Euler angles as YXZ order (Ry*Rx*Rz), in place.
 * @behavior Overwrites all three angles. The X angle comes from a clamped arc sine; when its cosine magnitude is 1e-4 or less, the Y angle is set to 0 and the Z angle takes the whole remaining turn.
 * @param angles the X, Y and Z angles in radians; replaced by the YXZ-order X, Y and Z angles.
 * @bug In the singular case the Z angle has the wrong sign when the X angle is minus a quarter turn.
 */
void XMath_ConvertZyxToYxzAngles(f32 *angles) {
    f32 sinFirstAngle;
    f32 cosFirstAngle;
    f32 sinSecondAngle;
    f32 cosSecondAngle;
    f32 sinThirdAngle;
    f32 cosThirdAngle;
    f32 angle;
    f32 test;
    f32 out1;
    f32 out2;

    XMath_EvaluateSineCosine(angles[0], &sinFirstAngle, &cosFirstAngle);
    XMath_EvaluateSineCosine(angles[1], &sinSecondAngle, &cosSecondAngle);
    XMath_EvaluateSineCosine(angles[2], &sinThirdAngle, &cosThirdAngle);
    test = (cosFirstAngle * sinThirdAngle * sinSecondAngle) - (sinFirstAngle * cosThirdAngle);
    if ((1.0f) < test) {
        test = (1.0f);
    }
    if (test < (-1.0f)) {
        test = (-1.0f);
    }
    angle = XMath_EvaluateArcSine(-test);
    test = ((f32 (*)(f32))XMath_EvaluateCosine)(angle);
    if (((9.9999997473787516e-05f) < test) || (test < (-9.9999997473787516e-05f))) {
        f32 product = cosFirstAngle * cosThirdAngle;
        f32 cross = sinFirstAngle * sinThirdAngle;
        f32 first0 = (product * sinSecondAngle) + cross;
        f32 first1 = cosFirstAngle * cosSecondAngle;
        f32 second0 = cosSecondAngle * sinThirdAngle;
        f32 second1 = (cross * sinSecondAngle) + product;
        out1 = XMath_EvaluateArcTangentTwo(first0, first1);
        out2 = XMath_EvaluateArcTangentTwo(second0, second1);
    } else {
        out1 = 0.0f;
        out2 = XMath_EvaluateArcTangentTwo(-sinSecondAngle, cosSecondAngle * cosThirdAngle);
    }
    angles[0] = angle;
    angles[1] = out1;
    angles[2] = out2;
}

/**
 * Re-expresses the rotation Rz*Ry*Rx of three Euler angles as YZX order (Ry*Rz*Rx), in place.
 * @behavior Overwrites all three angles. The Z angle comes from a clamped arc sine; when its cosine magnitude is 1e-4 or less, the Y angle is set to 0 and the X angle takes the whole remaining turn.
 * @param angles the X, Y and Z angles in radians; replaced by the YZX-order X, Y and Z angles.
 * @bug In the singular case the X angle is wrong when the Z angle is minus a quarter turn: the result is half a turn minus the correct angle.
 */
void XMath_ConvertZyxToYzxAngles(CVector3 *angles) {
    f32 sinFirstAngle;
    f32 cosFirstAngle;
    f32 sinSecondAngle;
    f32 cosSecondAngle;
    f32 sinThirdAngle;
    f32 cosThirdAngle;
    f32 outX;
    f32 outZ;
    f32 clamped;
    f32 angle;
    f32 test;

    XMath_EvaluateSineCosine(angles->x, &sinFirstAngle, &cosFirstAngle);
    XMath_EvaluateSineCosine(angles->y, &sinSecondAngle, &cosSecondAngle);
    XMath_EvaluateSineCosine(angles->z, &sinThirdAngle, &cosThirdAngle);

    clamped = cosSecondAngle * sinThirdAngle;
    if ((1.0f) < clamped) {
        clamped = (1.0f);
    }
    if (clamped < (-1.0f)) {
        clamped = (-1.0f);
    }

    angle = XMath_EvaluateArcSine(clamped);
    test = ((f32 (*)(f32))XMath_EvaluateCosine)(angle);
    if (((9.9999997473787516e-05f) < test) || (test < (-9.9999997473787516e-05f))) {
        f32 saved18 = sinSecondAngle;
        f32 product = saved18 * sinThirdAngle;
        f32 saved10 = sinFirstAngle;
        f32 saved24 = cosThirdAngle;
        f32 secondArg = cosSecondAngle * saved24;
        f32 t = cosFirstAngle * product;

        outX = XMath_EvaluateArcTangentTwo((saved10 * saved24) - t,
                             (saved10 * product) + (cosFirstAngle * saved24));
        outZ = XMath_EvaluateArcTangentTwo(saved18, secondArg);
    } else {
        { f32 t = sinFirstAngle * sinSecondAngle * cosThirdAngle; outX = XMath_EvaluateArcTangentTwo(sinFirstAngle * cosSecondAngle, (cosFirstAngle * sinThirdAngle) - t); }
        outZ = 0.0f;
    }

    angles->x = outX;
    angles->y = outZ;
    angles->z = angle;
}

/**
 * Re-expresses the rotation Ry*Rz*Rx of three Euler angles as ZYX order (Rz*Ry*Rx), in place.
 * @behavior Overwrites all three angles. The Y angle comes from a clamped arc sine; when its cosine magnitude is 1e-4 or less, the Z angle is set to 0 and the X angle takes the whole remaining turn.
 * @param angles the X, Y and Z angles in radians in YZX order; replaced by the ZYX-order angles.
 * @bug In the singular case the X angle is returned with the opposite sign.
 */
void XMath_ConvertYzxToZyxAngles(CVector3 *angles) {
    f32 sinFirstAngle;
    f32 cosFirstAngle;
    f32 sinSecondAngle;
    f32 cosSecondAngle;
    f32 sinThirdAngle;
    f32 cosThirdAngle;
    f32 outX;
    f32 outZ;
    f32 clamped;
    f32 angle;
    f32 test;

    XMath_EvaluateSineCosine(angles->x, &sinFirstAngle, &cosFirstAngle);
    XMath_EvaluateSineCosine(angles->y, &sinSecondAngle, &cosSecondAngle);
    XMath_EvaluateSineCosine(angles->z, &sinThirdAngle, &cosThirdAngle);

    clamped = -sinSecondAngle * cosThirdAngle;
    if ((1.0f) < clamped) {
        clamped = (1.0f);
    }
    if (clamped < (-1.0f)) {
        clamped = (-1.0f);
    }

    angle = XMath_EvaluateArcSine(-clamped);
    test = ((f32 (*)(f32))XMath_EvaluateCosine)(angle);
    if (((9.9999997473787516e-05f) < test) || (test < (-9.9999997473787516e-05f))) {
        f32 product = sinSecondAngle * sinThirdAngle;
        f32 saved10 = sinFirstAngle;
        f32 saved20 = cosSecondAngle;
        f32 saved21 = sinThirdAngle;
        f32 secondArg = saved20 * cosThirdAngle;

        outX = XMath_EvaluateArcTangentTwo((cosFirstAngle * product) + (saved10 * saved20),
                             (-saved10 * product) + (saved20 * cosFirstAngle));
        outZ = XMath_EvaluateArcTangentTwo(saved21, secondArg);
    } else {
        outX = XMath_EvaluateArcTangentTwo(-cosThirdAngle * sinFirstAngle, cosThirdAngle * cosFirstAngle);
        outZ = 0.0f;
    }

    angles->x = outX;
    angles->y = angle;
    angles->z = outZ;
}

/**
 * Re-expresses the rotation Ry*Rx*Rz of three Euler angles as ZYX order (Rz*Ry*Rx), in place.
 * @behavior Overwrites all three angles. The Y angle comes from a clamped arc sine; when its cosine magnitude is 1e-4 or less, the Z angle is set to 0 and the X angle takes the whole remaining turn.
 * @param angles the X, Y and Z angles in radians in YXZ order; replaced by the ZYX-order angles.
 */
void XMath_ConvertYxzToZyxAngles(f32 *angles) {
    f32 sinFirstAngle;
    f32 cosFirstAngle;
    f32 sinSecondAngle;
    f32 cosSecondAngle;
    f32 sinThirdAngle;
    f32 cosThirdAngle;
    f32 angle;
    f32 test;
    f32 out0;
    f32 out2;

    XMath_EvaluateSineCosine(angles[0], &sinFirstAngle, &cosFirstAngle);
    XMath_EvaluateSineCosine(angles[1], &sinSecondAngle, &cosSecondAngle);
    XMath_EvaluateSineCosine(angles[2], &sinThirdAngle, &cosThirdAngle);
    test = (cosSecondAngle * sinFirstAngle * sinThirdAngle) - (sinSecondAngle * cosThirdAngle);
    if ((1.0f) < test) {
        test = (1.0f);
    }
    if (test < (-1.0f)) {
        test = (-1.0f);
    }
    angle = XMath_EvaluateArcSine(-test);
    test = ((f32 (*)(f32))XMath_EvaluateCosine)(angle);
    if (((9.9999997473787516e-05f) < test) || (test < (-9.9999997473787516e-05f))) {
        f32 product = cosSecondAngle * cosThirdAngle;
        f32 cross = sinSecondAngle * sinThirdAngle;
        f32 first0 = cross + (sinFirstAngle * product);
        f32 first1 = cosFirstAngle * cosSecondAngle;
        f32 second0 = cosFirstAngle * sinThirdAngle;
        f32 second1 = product + (cross * sinFirstAngle);
        out0 = XMath_EvaluateArcTangentTwo(first0, first1);
        out2 = XMath_EvaluateArcTangentTwo(second0, second1);
    } else {
        out0 = XMath_EvaluateArcTangentTwo(sinFirstAngle, cosFirstAngle * cosThirdAngle);
        out2 = 0.0f;
    }
    angles[0] = out0;
    angles[1] = angle;
    angles[2] = out2;
}

/**
 * Computes the sine of an angle by folding it into a half turn and evaluating a ninth-degree polynomial.
 * @behavior No side effects. The angle is brought into range by repeated addition or subtraction of a full turn, so run time grows with its magnitude.
 * @param angle angle in radians. MUST be finite and SHOULD be small.
 * @return the sine of angle.
 * @note For magnitudes above 8 pi, FloatModulo is called and its result is discarded; the loops still reduce the original angle.
 * @hazard An infinite angle, or one with a magnitude above 2 to the 27, never terminates because subtracting a turn no longer changes the value.
 */
f32 XMath_EvaluateSine(f32 angle) {
    f32 angleSquared;
    f32 result;
    f32 reducedAngle;
    f32 workingAngle;
    s32 resultSign;

    workingAngle = angle;
    resultSign = 1;
    reducedAngle = workingAngle;
    if (((25.132743835449219f) < workingAngle) || (workingAngle < (-25.13274383544922f))) {
        FloatModulo((f64)workingAngle, (6.2831859588623047));
    } else {
        if ((6.2831859588623047f) < workingAngle) {
            do {
                reducedAngle -= (6.2831859588623047f);
            } while ((6.2831859588623047f) < reducedAngle);
        }
        result = 0.0f;
        if (reducedAngle < result) {
            do {
                reducedAngle += (6.283185958862305f);
            } while (reducedAngle < result);
        }
    }
    if (workingAngle < (-1.5707963705062866f)) {
        do {
            workingAngle += (6.2831854820251465f);
        } while (workingAngle < (-1.5707963705062866f));
    }
    if ((4.7123889923095703f) < workingAngle) {
        do {
            workingAngle -= (6.2831854820251465f);
        } while ((4.7123889923095703f) < workingAngle);
    }
    if ((1.5707963705062866f) < workingAngle) {
        resultSign = -1;
        workingAngle -= (3.1415927410125732f);
    }
    angleSquared = workingAngle * workingAngle;
    result = (((((((angleSquared * (2.7557318844628753e-06f)) - (0.00019841270113829523f)) * angleSquared) + (0.0083333337679505348f)) * angleSquared) - (0.1666666716337204f)) * angleSquared * workingAngle) + workingAngle;
    if (resultSign < 0) {
        result = -result;
    }
    return result;
}

/**
 * Computes the sine and cosine of one angle by folding it into the first quadrant and evaluating two polynomials.
 * @behavior Writes both results through the pointers. Magnitudes above 8 pi are first reduced with FloatModulo, then the angle is brought into one turn.
 * @param angle angle in radians.
 * @param sinOut receives the sine.
 * @param cosOut receives the cosine.
 */
void XMath_EvaluateSineCosine(f32 angle, f32 *sinOut, f32 *cosOut) {
    f32 r;
    f32 zero;
    f32 s;
    f32 c;
    f32 sSquared;
    f32 c2;
    f32 ps;
    f32 pc;

    r = angle;
    if (((25.132743835449219f) < angle) || (angle < (-25.13274383544922f))) {
        r = FloatModulo((f64)angle, (6.2831859588623047));
    } else {
        if ((6.2831859588623047f) < angle) {
            do {
                r -= (6.2831859588623047f);
            } while ((6.2831859588623047f) < r);
        }
        zero = 0.0f;
        if (r < zero) {
            do {
                r += (6.283185958862305f);
            } while (r < zero);
        }
    }
    angle = r;
    zero = 0.0f;
    while (angle < zero) {
        angle += (6.2831854820251465f);
    }
    if ((6.2831854820251465f) <= angle) {
        do {
            angle -= (6.2831854820251465f);
        } while ((6.2831854820251465f) <= angle);
    }
    if ((3.1415929794311523f) <= angle) {
        if ((4.7123894691467285f) <= angle) {
            angle -= (4.7123894691467285f);
            s = angle - (1.5707964897155762f);
            c = angle;
        } else {
            angle -= (3.1415929794311523f);
            s = -angle;
            c = angle - (1.5707964897155762f);
        }
    } else if ((1.5707964897155762f) <= angle) {
        angle -= (1.5707964897155762f);
        s = (1.5707964897155762f) - angle;
        c = -angle;
    } else {
        s = angle;
        c = (1.5707964897155762f) - angle;
    }
    sSquared = s * s;
    c2 = c * c;
    ps = ((((((((sSquared * (2.7557318844628753e-06f)) - (0.00019841270113829523f)) * sSquared) + (0.008333333767950535f)) * sSquared) - (0.1666666716337204f)) * sSquared) + (1.0f)) * s;
    pc = ((((((((c2 * (2.7557318844628753e-06f)) - (0.00019841270113829523f)) * c2) + (0.008333333767950535f)) * c2) - (0.1666666716337204f)) * c2) + (1.0f)) * c;
    *sinOut = ps;
    *cosOut = pc;
}

/**
 * Computes e to the power x for the hyperbolic tangent; a second copy of exp_inline.
 * @behavior No side effects. Calls ScaleDoubleExponent to apply the power of two.
 * @param x exponent. x divided by ln 2 MUST fit in a signed 32-bit integer.
 * @return e to the x, or 1.0 when the magnitude of x is below about 2.7e-20.
 */
static inline f64 exp_inline_tanh(f64 x) {
    f64 t;
    f64 r;
    f64 p;
    s32 k;

    if (-2.710504946537621e-20 < x && x < 2.710504946537621e-20) {
        return 1.0;
    }
    t = x * 1.4426950216293335;
    k = t;
    if (k < 0) {
        k--;
    }
    if (0.5 <= t - k) {
        k++;
    }
    r = x - k * 0.693359375 + k * 2.1219444170128557e-4;
    t = r * r;
    p = ((t * 1.652032915444579e-5 + 6.943599786609411e-3) * t + 0.25) * r;
    return ScaleDoubleExponent(p / ((t * 4.9586285604164e-4 + 5.55538684129715e-2) * t + 0.5 - p) + 0.5, k + 1);
}

/**
 * Computes the hyperbolic tangent with an exponential form for large inputs and a rational series for small ones.
 * @behavior No side effects. The magnitude is evaluated and the sign of x restored.
 * @param x input value.
 * @return tanh of x; exactly 1 or -1 when the magnitude is above 25.3, and x itself when the magnitude is below 2.3e-10.
 */
f64 XMath_EvaluateHyperbolicTangent(f64 x) {
    f64 z;
    f64 s;
    f64 result;

    z = x;
    if (x < 0.0) {
        z = -x;
    }
    if (z > 25.299999237060547) {
        result = 1.0;
    } else if (z > 0.5493061542510986) {
        result = exp_inline_tanh(z + z);
        result = 0.5 - 1.0 / (result + 1.0);
        result = result + result;
    } else if (z < 2.3000000515249751e-10) {
        result = z;
    } else {
        s = z * z;
        result = z + z * (((s * -0.9643748998641968 - 99.2259292602539) * s - 1613.411865234375) * s)
                / (((s + 112.74474334716795) * s + 2233.77197265625) * s + 4840.23583984375);
    }
    if (x < 0.0) {
        result = -result;
    }
    return result;
}

/**
 * Computes the direction angle of the point (x, y) in radians, like atan2(y, x).
 * @behavior No side effects. Components with a magnitude below 1e-6 are treated as zero, axis points give exact multiples of a quarter turn, and other points use a polynomial plus the quadrant offset from k_xmathAtanQuadrantOffsets.
 * @param y vertical component.
 * @param x horizontal component.
 * @return the angle from -pi to pi; 0 when both components are zero and pi on the negative x axis.
 */
f32 XMath_EvaluateArcTangentTwo(f32 y, f32 x) {
    s32 quadrant;
    f32 ratio;
    f32 magnitude;
    f32 t;
    f32 tSquared;
    f32 angle;

    if (-1e-6f < x && x < 1e-6f) {
        x = 0.0f;
    }
    if (-1e-6f < y && y < 1e-6f) {
        y = 0.0f;
    }
    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    if (x == 0.0f) {
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    if (y == 0.0f) {
        if (x >= 0.0f) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    quadrant = 0;
    if (x < 0.0f) {
        quadrant = 1;
    }
    if (y < 0.0f) {
        quadrant |= 2;
    }
    ratio = y / x;
    magnitude = ratio;
    if (quadrant != 0 && quadrant != 3) {
        magnitude = -ratio;
    }
    if (magnitude < 1e-6f) {
        return k_xmathAtanQuadrantOffsets[quadrant];
    }
    magnitude = ratio;
    if (ratio < 0.0f) {
        magnitude = -ratio;
    }
    t = (magnitude - 1.0f) / (magnitude + 1.0f);
    tSquared = t * t;
    angle = (((((((-0.004054058f * tSquared + 0.021861229f) * tSquared - 0.055909887f) * tSquared + 0.09642004f) * tSquared
                 - 0.13908534f) * tSquared + 0.19946536f) * tSquared - 0.33329856f) * tSquared + 0.99999934f) * t
            + 0.7853982f;
    if (ratio < 0.0f) {
        angle = -angle;
    }
    return angle + k_xmathAtanQuadrantOffsets[quadrant];
}

/**
 * Takes a square root that gives 0 for zero or negative input.
 * @behavior No side effects.
 * @param value number to take the root of.
 * @return the square root of value, or 0.0 when value is not positive.
 */
static inline f32 safeSqrt(f32 value) {
    if (value <= 0.0f) {
        return 0.0f;
    }
    return Gu_Sqrtf(value);
}
/**
 * Computes the length of a three-float vector.
 * @behavior No side effects.
 * @param v vector of three floats.
 * @return the length.
 */
static inline f32 vectorLength(f32 *v) {
    return safeSqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}
/**
 * Computes the arc sine with a polynomial in the magnitude and a square root.
 * @behavior No side effects. The input is clamped to -1 and 1.
 * @param x sine value.
 * @return the angle in radians, from minus to plus a quarter turn.
 */
static inline f32 arcSin(f32 x) {
    s32 negative;
    f32 polynomial;
    f32 result;
    if (x > 1.0f) {
        x = 1.0f;
    }
    if (x < -1.0f) {
        x = -1.0f;
    }
    negative = 0;
    if (x < 0.0f) {
        negative = 1;
        x = -x;
    }
    polynomial = (((((x * -0.0116805276f + 0.0308918804f) * x - 0.0501743034f) * x + 0.0889789909f) * x - 0.214598805f) * x + 1.57079625f);
    result = 1.5707964f - safeSqrt(1.0f - x) * polynomial;
    if (negative) {
        result = -result;
    }
    return result;
}
/**
 * Computes the arc cosine as a quarter turn minus arcSin.
 * @behavior No side effects. The input is clamped to -1 and 1.
 * @param x cosine value.
 * @return the angle in radians, from 0 to pi.
 */
static inline f32 arcCos(f32 x) {
    return 1.5707964f - arcSin(x);
}
/**
 * Gives the unsigned angle between two three-float vectors.
 * @behavior No side effects. The normalized dot product is clamped to -1 and 1 before the arc cosine.
 * @param a first vector.
 * @param b second vector.
 * @return the angle in radians from 0 to pi, or 0 when the product of the two lengths is zero.
 */
f32 VectorAngle(f32 *a, f32 *b) {
    f32 lengthA = vectorLength(a);
    f32 lengthB = vectorLength(b);
    f32 product = lengthA * lengthB;
    f32 value;
    if (product == 0.0f) {
        return 0.0f;
    }
    value = (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) / product;
    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < -1.0f) {
        value = -1.0f;
    }
    return arcCos(value);
}

/**
 * Clips a polygon to the side of the plane a*x + b*y + c*z + d >= 0.
 * @behavior Walks the edges, writing each inside vertex and each plane crossing to out in order, and stores the number written through outCount. An edge nearly parallel to the plane (dot with the normal within 0.001 of zero) is cut at its midpoint.
 * @param out receives the clipped polygon. MUST NOT overlap in and MUST have room for n plus half of n points.
 * @param outCount receives the number of points written; 0 when n is 0.
 * @param in polygon vertices in order.
 * @param n number of vertices. MUST NOT be negative.
 * @param a plane normal x.
 * @param b plane normal y.
 * @param c plane normal z.
 * @param d plane offset.
 * @return 1 when at least one edge crossed the plane, otherwise 0. A polygon wholly inside or wholly outside returns 0.
 */
s32 XMath_ClipPolygonToPlane(CVector3 *out, s32 *outCount, CVector3 *in, s32 n, f32 a, f32 b, f32 c, f32 d) {
    CVector3 delta;
    CVector3 *prev;
    CVector3 *point;
    CVector3 *cur;
    s32 count;
    s32 clipped;
    s32 i;
    s32 prevInside;
    s32 inside;
    f32 dot;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 t;

    count = 0;
    clipped = 0;
    *outCount = 0;
    if (n == 0) {
        return 0;
    }
    prev = &in[n - 1];
    prevInside = prev->x * a + prev->y * b + prev->z * c + d >= 0.0f;
    for (i = 0; i < n; i++) {
        cur = &in[i];
        inside = cur->x * a + cur->y * b + cur->z * c + d >= 0.0f;
        if (prevInside) {
            *out++ = *prev;
            count++;
        }
        if (prevInside != inside) {
            dx = cur->x - prev->x;
            delta.x = dx;
            dx = a * delta.x;
            dy = cur->y - prev->y;
            delta.y = dy;
            dy = b * delta.y;
            dz = cur->z - prev->z;
            delta.z = dz;
            dz = c * delta.z;
            dot = dx + dy + dz;
            dist = a * prev->x + b * prev->y + c * prev->z + d;
            clipped = 1;
            point = out++;
            count++;
            dist = -dist;
            if (dot < 0.001f && (t = 0.5f, -0.001f < dot)) {
            } else {
                t = dist / dot;
            }
            point->x = prev->x + t * delta.x;
            point->y = prev->y + t * delta.y;
            point->z = prev->z + t * delta.z;
        }
        prev = cur;
        prevInside = inside;
    }
    *outCount = count;
    return clipped;
}


/**
 * Builds the rotation matrix Rz*Ry*Rx (X applied first) from three Euler angles.
 * @behavior Overwrites the whole matrix, with zero translation. When at most one angle is nonzero it clears the matrix with XPlus_FillBytes and sets only the cells needed.
 * @param matrix receives the column-major 4 by 4 matrix.
 * @param angles the X, Y and Z angles in radians.
 */
void MatrixFromAngles(MatrixF *matrix, f32 *angles) {
    u16 mask = 0;
    f32 sy, cy, sx, cx, sz, cz, one;
    if (angles[0] != 0.0f) mask = 4;
    if (angles[1] != 0.0f) mask |= 2;
    if (angles[2] != 0.0f) mask |= 1;
    switch (mask) {
    case 0:
        XPlus_FillBytes(matrix, 0, 64);
        one = k_xmathAngleMatrixIdentityUnit;
        matrix->m[0][0] = one; matrix->m[1][1] = one; matrix->m[2][2] = one; matrix->m[3][3] = one;
        return;
    case 2:
        XPlus_FillBytes(matrix, 0, 64);
        one = k_xmathAngleMatrixYUnit;
        matrix->m[0][0] = one; matrix->m[1][1] = one; matrix->m[2][2] = one; matrix->m[3][3] = one;
        XMath_EvaluateSineCosine(angles[1], &sy, &cy);
        matrix->m[2][0] = sy; matrix->m[0][0] = cy; matrix->m[0][2] = -sy; matrix->m[2][2] = cy;
        return;
    case 4:
        XPlus_FillBytes(matrix, 0, 64);
        one = k_xmathAngleMatrixXUnit;
        matrix->m[0][0] = one; matrix->m[1][1] = one; matrix->m[2][2] = one; matrix->m[3][3] = one;
        XMath_EvaluateSineCosine(angles[0], &sx, &cx);
        matrix->m[1][1] = cx; matrix->m[2][1] = -sx; matrix->m[1][2] = sx; matrix->m[2][2] = cx;
        return;
    case 1:
        XPlus_FillBytes(matrix, 0, 64);
        one = k_xmathAngleMatrixZUnit;
        matrix->m[0][0] = one; matrix->m[1][1] = one; matrix->m[2][2] = one; matrix->m[3][3] = one;
        XMath_EvaluateSineCosine(angles[2], &sz, &cz);
        matrix->m[0][0] = cz; matrix->m[1][0] = -sz; matrix->m[0][1] = sz; matrix->m[1][1] = cz;
        return;
    }
    XMath_EvaluateSineCosine(angles[0], &sx, &cx);
    XMath_EvaluateSineCosine(angles[1], &sy, &cy);
    XMath_EvaluateSineCosine(angles[2], &sz, &cz);
    {
        f32 sxsy = sx * sy;
        f32 cxcz = cx * cz;
        f32 cxsz = cx * sz;
        matrix->m[0][0] = cy * cz;
        matrix->m[1][0] = sxsy * cz - cxsz;
        matrix->m[2][0] = cxcz * sy + sx * sz;
        matrix->m[0][1] = cy * sz;
        matrix->m[1][1] = sxsy * sz + cxcz;
        matrix->m[2][1] = cxsz * sy - sx * cz;
        matrix->m[0][2] = -sy;
        matrix->m[1][2] = sx * cy;
        matrix->m[2][2] = cx * cy;
        matrix->m[0][3] = matrix->m[1][3] = matrix->m[2][3] = matrix->m[3][0] = matrix->m[3][1] = matrix->m[3][2] = 0.0f;
        matrix->m[3][3] = k_xmathAnglesMatrixHomogeneousUnit;
    }
}

/**
 * Builds the rotation matrix Ry*Rx*Rz (Z applied first) from three Euler angles.
 * @behavior Overwrites all sixteen cells, with zero translation and a corner of 1.0.
 * @param outputMatrix receives the column-major matrix.
 * @param angles the X, Y and Z angles in radians.
 */
void XMath_BuildYxzRotationMatrix(RotationMatrixWords *outputMatrix, CVector3 *angles) {
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;
    f32 sinZ;
    f32 cosZ;
    f32 sinXSinZ;
    f32 sinXCosZ;
    f32 cosYCosZ;
    f32 sinZCosY;
    f32 cosXSinY;
    f32 cosXSinZ;
    f32 cosXCosZ;
    f32 sinYCosZ;
    f32 cosXCosY;
    float sinYSinXCosZ;
    f32 matrixXContribution;
    f32 matrixYContribution;
    f32 cosYSinXSinZ;
    float sinYSinXSinZ;
    f32 sinYSinZ;
    f32 unusedCosYSinZ;
    XMath_EvaluateSineCosine(angles->x, &sinX, &cosX);
    XMath_EvaluateSineCosine(angles->y, &sinY, &cosY);
    XMath_EvaluateSineCosine(angles->z, &sinZ, &cosZ);
    sinXSinZ = sinX * sinZ;
    sinXCosZ = sinX * cosZ;
    sinYSinXSinZ = sinY * sinXSinZ;
    cosYCosZ = cosY * cosZ;
    sinZCosY = sinZ * cosY;
    cosXSinY = cosX * sinY;
    sinYSinXCosZ = sinY * sinXCosZ;
    cosXSinZ = cosX * sinZ;
    cosXCosZ = cosX * cosZ;
    sinYCosZ = sinY * cosZ;
    cosXCosY = cosX * cosY;
    matrixXContribution = sinYSinXSinZ;
    matrixYContribution = sinYSinXCosZ;
    cosYSinXSinZ = cosY * sinXSinZ;
    sinYSinZ = sinY * sinZ;
    unusedCosYSinZ = cosY * sinZ;
    outputMatrix->m21 = -sinX;
    outputMatrix->m20 = cosXSinY;
    outputMatrix->m01 = cosXSinZ;
    outputMatrix->m11 = cosXCosZ;
    outputMatrix->m03 = outputMatrix->m13 = outputMatrix->m23 = outputMatrix->m30 = outputMatrix->m31 = outputMatrix->m32 = 0.0f;
    outputMatrix->m22 = cosXCosY;
    outputMatrix->m33 = k_xmathRotationMatrixHomogeneousUnit;
    outputMatrix->m00 = cosYCosZ + matrixXContribution;
    outputMatrix->m10 = matrixYContribution - sinZCosY;
    outputMatrix->m02 = cosYSinXSinZ - sinYCosZ;
    outputMatrix->m12 = sinYSinZ + sinXCosZ * cosY;
}

/**
 * Recovers the YXZ-order Euler angles of a rotation matrix.
 * @behavior Writes the three angles. The X angle is the arc sine of the clamped, negated m21 cell; Y and Z come from two-argument arc tangents. The singular branch sets Y to 0.
 * @param inputMatrix column-major rotation matrix.
 * @param outputAngles receives the X, Y and Z angles in radians.
 * @bug The singular test accepts a cosine above or below the same +1e-4 tolerance instead of using a negative lower bound. The singular branch is therefore taken only when the cosine equals the tolerance, and near a quarter-turn X angle Y and Z come from near-zero cells.
 */
void XMath_ExtractYxzAngles(RotationMatrixWords *inputMatrix, CVector3 *outputAngles) {
    f32 clamped;
    f32 magnitude;
    f32 polynomial;
    f32 root;
    f32 delta;
    f32 test;
    f32 angle;
    f32 angle_temp;
    f32 out2;
    s32 negative;
    clamped = inputMatrix->m21;
    if (k_yxzExtractionClampAndZero < clamped) {
        clamped = k_yxzExtractionClampAndZero;
    }
    if (clamped < *(&k_yxzExtractionClampAndZero + 1)) {
        clamped = *(&k_yxzExtractionClampAndZero + 1);
    }
    magnitude = -clamped;
    if (k_yxzExtractionClampAndZero < magnitude) {
        magnitude = k_yxzExtractionClampAndZero;
    }
    if (magnitude < *(&k_yxzExtractionClampAndZero + 1)) {
        magnitude = *(&k_yxzExtractionClampAndZero + 1);
    }
    negative = 0;
    if (magnitude < 0.0f) {
        negative = 1;
        magnitude = -magnitude;
    }
    polynomial = (((((((((magnitude * k_yxzExtractionPolynomialCoefficientsHigh) + *(&k_yxzExtractionPolynomialCoefficientsHigh + 1)) * magnitude)
        - k_yxzExtractionPolynomialCoefficientsMiddle) * magnitude) + *(&k_yxzExtractionPolynomialCoefficientsMiddle + 1)) * magnitude)
        - k_yxzExtractionPolynomialCoefficientsLow) * magnitude) + *(&k_yxzExtractionPolynomialCoefficientsLow + 1);
    delta = k_yxzExtractionClampAndZero - magnitude;
    if (delta <= 0.0f) {
        root = 0.0f;
    } else {
        root = Gu_Sqrtf(delta);
    }
    angle_temp = k_yxzExtractionHalfPi - (root * polynomial);
    if (negative != 0) {
        angle_temp = -angle_temp;
    }
    angle = angle_temp;
    test = XMath_EvaluateSine(angle + k_yxzExtractionHalfPi);
    if ((*(&k_yxzExtractionHalfPi + 1) < test) || (test < *(&k_yxzExtractionHalfPi + 1))) {
        polynomial = XMath_EvaluateArcTangentTwo(inputMatrix->m20, inputMatrix->m22);
        out2 = XMath_EvaluateArcTangentTwo(inputMatrix->m01, inputMatrix->m11);
    } else {
        polynomial = 0.0f;
        out2 = XMath_EvaluateArcTangentTwo(inputMatrix->m02, inputMatrix->m00);
    }
    outputAngles->x = angle;
    outputAngles->y = polynomial;
    outputAngles->z = out2;
}
/**
 * Recovers the ZYX-order Euler angles of a rotation matrix.
 * @behavior Writes the three angles. The Y angle is the arc sine of the clamped, negated m02 cell. When the computed cosine of Y is exactly 0, Z is set to 0 and X takes the whole remaining turn.
 * @param inputMatrix column-major rotation matrix.
 * @param outputAngles receives the X, Y and Z angles in radians.
 */
void XMath_ExtractZyxAngles(RotationMatrixWords *inputMatrix, CVector3 *outputAngles) {
    f32 clamped;
    f32 magnitude;
    f32 polynomial;
    f32 root;
    f32 delta;
    f32 test;
    f32 angle;
    f32 angle_temp;
    f32 out2;
    s32 negative;
    clamped = inputMatrix->m02;
    if (k_zyxExtractionClampAndZero < clamped) {
        clamped = k_zyxExtractionClampAndZero;
    }
    if (clamped < *(&k_zyxExtractionClampAndZero + 1)) {
        clamped = *(&k_zyxExtractionClampAndZero + 1);
    }
    magnitude = -clamped;
    if (k_zyxExtractionClampAndZero < magnitude) {
        magnitude = k_zyxExtractionClampAndZero;
    }
    if (magnitude < *(&k_zyxExtractionClampAndZero + 1)) {
        magnitude = *(&k_zyxExtractionClampAndZero + 1);
    }
    negative = 0;
    if (magnitude < 0.0f) {
        negative = 1;
        magnitude = -magnitude;
    }
    polynomial = (((((((((magnitude * k_zyxExtractionPolynomialCoefficientsHigh) + *(&k_zyxExtractionPolynomialCoefficientsHigh + 1)) * magnitude)
        - k_zyxExtractionPolynomialCoefficientsMiddle) * magnitude) + *(&k_zyxExtractionPolynomialCoefficientsMiddle + 1)) * magnitude)
        - k_zyxExtractionPolynomialCoefficientsLow) * magnitude) + *(&k_zyxExtractionPolynomialCoefficientsLow + 1);
    delta = k_zyxExtractionClampAndZero - magnitude;
    if (delta <= 0.0f) {
        root = 0.0f;
    } else {
        root = Gu_Sqrtf(delta);
    }
    angle_temp = k_zyxExtractionHalfPi - (root * polynomial);
    if (negative != 0) {
        angle_temp = -angle_temp;
    }
    angle = angle_temp;
    test = XMath_EvaluateSine(angle + k_zyxExtractionHalfPi);
    if ((0.0f < test) || (test < 0.0f)) {
        polynomial = XMath_EvaluateArcTangentTwo(inputMatrix->m12, inputMatrix->m22);
        out2 = XMath_EvaluateArcTangentTwo(inputMatrix->m01, inputMatrix->m00);
    } else {
        polynomial = XMath_EvaluateArcTangentTwo(-inputMatrix->m21, inputMatrix->m11);
        out2 = 0.0f;
    }
    outputAngles->x = polynomial;
    outputAngles->y = angle;
    outputAngles->z = out2;
}

/**
 * Multiplies two column-major 4 by 4 matrices as left times right.
 * @behavior Writes the product to the output. An operand that is the output matrix is copied to the stack first.
 * @param matrix address of the output matrix.
 * @param leftMatrix address of the left operand.
 * @param rightMatrix address of the right operand.
 * @hazard Only exact aliasing is detected; a partly overlapping operand gives a wrong product.
 */
void XMath_MultiplyMatrices(s32 matrix, s32 leftMatrix, s32 rightMatrix) {
    Matrix temporary;
    Matrix *out = (Matrix *)matrix;
    Matrix *a = (Matrix *)leftMatrix;
    Matrix *b = (Matrix *)rightMatrix;
    s32 row;

    if (out == a) {
        temporary = *a;
        if (a == b) {
            b = &temporary;
        }
        a = &temporary;
    } else if (out == b) {
        temporary = *b;
        b = &temporary;
    }

    {
        f32 *destination = out->m;
        f32 *left = a->m;
        f32 *right = b->m;
        row = 0;
        do {
            destination[0] = left[0] * right[0] +
                left[4] * right[1] +
                left[8] * right[2] +
                left[12] * right[3];
            destination[1] = left[1] * right[0] +
                left[5] * right[1] +
                left[9] * right[2] +
                left[13] * right[3];
            destination[2] = left[2] * right[0] +
                left[6] * right[1] +
                left[10] * right[2] +
                left[14] * right[3];
            destination[3] = left[3] * right[0] +
                left[7] * right[1] +
                left[11] * right[2] +
                left[15] * right[3];
            destination += 4;
            right += 4;
        } while (++row < 4);
    }
}

/**
 * Takes a square root that gives 0 for zero or negative input, for the normalize helpers.
 * @behavior No side effects.
 * @param x number to take the root of.
 * @return the square root of x, or 0.0 when x is not positive.
 */
static inline f32 safe_sqrt_invert(f32 x) {
    if (x <= 0.0f) {
        return 0.0f;
    }
    return Gu_Sqrtf(x);
}

/**
 * Scales a vector to unit length, using the unit constant of the first basis axis.
 * @behavior Overwrites the vector. Reads k_xmathNormalizeXUnit.
 * @param v vector to normalize. MUST NOT be zero length, which divides by zero.
 */
static inline void normalize_x(CVector3 *v) {
    f32 scale;

    scale = k_xmathNormalizeXUnit / safe_sqrt_invert(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/**
 * Scales a vector to unit length, using the unit constant of the second basis axis.
 * @behavior Overwrites the vector. Reads k_xmathNormalizeYUnit.
 * @param v vector to normalize. MUST NOT be zero length, which divides by zero.
 */
static inline void normalize_y(CVector3 *v) {
    f32 scale;

    scale = k_xmathNormalizeYUnit / safe_sqrt_invert(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/**
 * Computes the cross product a times b.
 * @behavior No side effects.
 * @param a left vector.
 * @param b right vector.
 * @return the cross product by value.
 */
static inline CVector3 cross(CVector3 *a, CVector3 *b) {
    CVector3 r;

    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    return r;
}

/**
 * Rebuilds the three basis vectors of a matrix so they are mutually perpendicular.
 * @behavior Normalizes the first and second vectors, sets the third to first cross second, then the second to third cross first. Writes all three back; the fourth word of each is untouched.
 * @param m the first three matrix columns, each read as the normal of one plane record. The first two MUST NOT be zero length.
 * @note Only the first vector is guaranteed unit length. The second and third have the length of the sine of the angle between the two input vectors.
 */
void XMath_OrthogonalizeMatrixBasis(struct PlaneEquation *m) {
    CVector3 x;
    CVector3 y;
    CVector3 z;

    x.x = m[0].normal.x;
    x.y = m[0].normal.y;
    x.z = m[0].normal.z;
    y.x = m[1].normal.x;
    y.y = m[1].normal.y;
    y.z = m[1].normal.z;
    normalize_x(&x);
    normalize_y(&y);
    z = cross(&x, &y);
    y = cross(&z, &x);
    {
        CVector3 *p = &x;

        m[0].normal.x = p->x;
        m[0].normal.y = p->y;
        m[0].normal.z = p->z;
    }
    m[1].normal.x = y.x;
    m[1].normal.y = y.y;
    m[1].normal.z = y.z;
    m[2].normal.x = z.x;
    m[2].normal.y = z.y;
    m[2].normal.z = z.z;
}

/**
 * Inverts a column-major affine matrix from its 3 by 3 part and translation.
 * @behavior On success writes all sixteen cells with a bottom row of 0, 0, 0, 1. The input's bottom row is not used. An input equal to out is copied first.
 * @param out receives the inverse; untouched on failure.
 * @param input matrix to invert.
 * @return 0 on success, or 1 when the magnitude of the 3 by 3 determinant is below 1e-4.
 * @hazard Only exact aliasing of out and input is handled.
 */
s32 XMath_InvertAffineMatrix(f32 *out, f32 *input)
{
  struct CQuatern_t copy[4];
  f32 *m;
  f32 determinant;
  f32 absoluteDeterminant;
  f32 reciprocal;
  f32 negativeReciprocal;
  f32 m5;
  f32 m10;
  f32 m6;
  f32 m9;
  f32 m4;
  f32 m8;
  f32 minor0;
  f32 affineOne;
  s32 result;
  m = input;
  if (input == out)
  {
    struct CQuatern_t *dst = copy;
    struct CQuatern_t *src = (struct CQuatern_t *) out;
    struct CQuatern_t *end = src + 4;
    do
    {
      *dst = *src;
      src++;
      dst++;
    }
    while (src != end);
    m = (f32 *) copy;
  }
  m5 = m[5];
  m10 = m[10];
  m6 = m[6];
  m9 = m[9];
  minor0 = (m5 * m10) - (m6 * m9);
  m4 = m[4];
  m8 = m[8];
  determinant = ((m[0] * minor0) - (m[1] * ((m4 * m10) - (m6 * m8)))) + (m[2] * ((m4 * m9) - (m5 * m8)));
  reciprocal = determinant;
  absoluteDeterminant = reciprocal;
  if (!(reciprocal >= 0.0f))
  {
    absoluteDeterminant = -determinant;
  }
  result = 1;
  if (!(absoluteDeterminant < k_xmathMatrixDeterminantTolerance))
  {
    affineOne = k_xmathAffineMatrixUnit;
    reciprocal = affineOne / determinant;
    out[0] = reciprocal * minor0;
    negativeReciprocal = -reciprocal;
    out[1] = negativeReciprocal * ((m[1] * m[10]) - (m[2] * m[9]));
    out[2] = reciprocal * ((m[1] * m[6]) - (m[2] * m[5]));
    out[3] = 0.0f;
    out[4] = negativeReciprocal * ((m[4] * m[10]) - (m[6] * m[8]));
    out[5] = reciprocal * ((m[0] * m[10]) - (m[2] * m[8]));
    out[6] = negativeReciprocal * ((m[0] * m[6]) - (m[2] * m[4]));
    out[7] = 0.0f;
    out[8] = reciprocal * ((m[4] * m[9]) - (m[5] * m[8]));
    out[9] = negativeReciprocal * ((m[0] * m[9]) - (m[1] * m[8]));
    out[10] = reciprocal * ((m[0] * m[5]) - (m[1] * m[4]));
    out[11] = 0.0f;
    out[12] = -(((m[12] * out[0]) + (m[13] * out[4])) + (m[14] * out[8]));
    out[13] = -(((m[12] * out[1]) + (m[13] * out[5])) + (m[14] * out[9]));
    out[14] = -(((m[12] * out[2]) + (m[13] * out[6])) + (m[14] * out[10]));
    result = 0;
    out[15] = affineOne;
  }
  return result;
}

/**
 * Inverts a general 4 by 4 matrix by Gauss-Jordan elimination with partial pivoting.
 * @behavior Works on a stack copy and writes output only after elimination succeeds, so output MAY be the input.
 * @param output receives the inverse; untouched on failure.
 * @param input matrix to invert.
 * @return 0 on success, or 1 when a pivot is exactly zero.
 */
s32 InvertMatrix(struct MatrixF *output, struct MatrixF *input)
{
    f32 augmented[4][8];
    s32 rowOrder[4];
    s32 i, j, elementIndex, pivotRow, otherRow;
    f32 value, entry, absoluteEntry;
    for (j = 0; j < 4; j++) {
        for (elementIndex = 0; elementIndex < 4; elementIndex++) {
            augmented[j][elementIndex] = input->m[j][elementIndex];
            augmented[j][elementIndex + 4] = 0.0f;
        }
        augmented[j][j + 4] = 1.0f;
        rowOrder[j] = j;
    }
    for (i = 0; i < 4; i++) {
        elementIndex = i;
        if (0.0f <= augmented[rowOrder[elementIndex]][elementIndex]) {
            value = augmented[rowOrder[elementIndex]][elementIndex];
        } else {
            value = -augmented[rowOrder[elementIndex]][elementIndex];
        }
        for (j = elementIndex + 1; j < 4; j++) {
            entry = augmented[rowOrder[j]][i];
            if (!(0.0f <= entry)) {
                absoluteEntry = -entry;
            } else {
                absoluteEntry = entry;
            }
            if (value < absoluteEntry) {
                elementIndex = j;
                if (!(0.0f <= entry)) {
                    value = -entry;
                } else {
                    value = entry;
                }
                absoluteEntry = value;
            }
        }
        pivotRow = rowOrder[elementIndex];
        rowOrder[elementIndex] = rowOrder[i];
        rowOrder[i] = pivotRow;
        value = augmented[pivotRow][i];
        if (value == 0.0f) return 1;
        augmented[pivotRow][i] = 1.0f;
        for (elementIndex = i + 1; elementIndex < 8; elementIndex++) augmented[pivotRow][elementIndex] /= value;
        for (j = i + 1; j < 4; j++) {
            otherRow = rowOrder[j];
            value = -augmented[otherRow][i];
            if (value != 0.0f) {
                augmented[otherRow][i] = 0.0f;
                for (elementIndex = i + 1; elementIndex < 8; elementIndex++) augmented[otherRow][elementIndex] += value * augmented[pivotRow][elementIndex];
            }
        }
    }
    for (i = 3; i > 0; i--) {
        pivotRow = rowOrder[i];
        for (j = i - 1; j >= 0; j--) {
            otherRow = rowOrder[j];
            value = augmented[otherRow][i];
            for (elementIndex = i; elementIndex < 8; elementIndex++) augmented[otherRow][elementIndex] -= value * augmented[pivotRow][elementIndex];
        }
    }
    for (j = 0; j < 4; j++) {
        otherRow = rowOrder[j];
        for (elementIndex = 0; elementIndex < 4; elementIndex++) output->m[j][elementIndex] = augmented[otherRow][elementIndex + 4];
    }
    return 0;
}

/**
 * Rounds a double toward negative infinity; the inline floor used by XMath_CeilDouble.
 * @behavior No side effects. Negative values are handled as the negated XMath_CeilDouble of the magnitude.
 * @param value number to round.
 * @return the largest whole number not above value; values of 2 to the 52 or more are returned unchanged.
 */
static inline f64 round_down(f64 value) {
    f64 temp;
    f64 integral;
    f64 limit;

    limit = k_xmathCeilIntegralLimit;
    if (limit <= value) {
        return value;
    }
    if (value < k_xmathCeilSignBoundary) {
        return -XMath_CeilDouble(-value);
    }
    temp = value;
    temp += limit;
    temp -= limit;
    if (value < temp) {
        integral = temp - k_xmathCeilIntegralBias;
    } else {
        integral = temp;
    }
    return integral;
}

#if defined(VERSION_US_REV1)
const unsigned int k_xmathSplitdoubleexponentCoefficientWords[9] = {
    0x3F800000, 0xBF800000, 0xBC3F5FAF, 0x3CFD10F8, 0x3D4D8392, 0x3DB63A9E, 0x3E5BBFCA, 0x3FC90FDA,
    0x3FC90FDB,
};
#endif
#if defined(VERSION_US_REV1)
const unsigned int k_xmathSplitdoubleexponentDataZero[2] = {
    0x00000000, 0x00000000,
};
#endif
/**
 * Startup hook of the math module, which needs no setup.
 * @behavior Does nothing.
 */
void XMath_InitializeMath(void) {
}

/**
 * Shutdown hook of the math module, which needs no teardown.
 * @behavior Does nothing.
 */
void XMath_ShutdownMath(void) {
}

/**
 * Squares a float.
 * @behavior No side effects.
 * @param value number to square.
 * @return value times value.
 */
f32 XMath_SquareFloat(f32 value) {
    return value * value;
}

/**
 * Takes the square root of a positive value and discards it.
 * @behavior Calls Gu_Sqrtf when value is not zero or negative. Writes nothing and returns nothing.
 * @param value number to take the root of.
 * @note The C signature is void, so callers MUST NOT rely on a result.
 */
void XMath_EvaluatePositiveSquareRoot(f32 value) {
    if (!(value <= 0.0f)) {
        Gu_Sqrtf(value);
    }
}

/**
 * Computes one divided by the square root of a value.
 * @behavior No side effects.
 * @param value number to take the root of. SHOULD be positive.
 * @return 1.0 over the square root; a value that is zero or negative divides by a zero root and gives positive infinity.
 */
f32 XMath_EvaluateReciprocalSquareRoot(f32 value) {
    f32 squareRoot;

    if (value <= 0.0f) {
        squareRoot = 0.0f;
    } else {
        squareRoot = Gu_Sqrtf(value);
    }
    return k_xmathReciprocalSquareRootUnit / squareRoot;
}

/**
 * Takes the remainder of value by divisor and adds the divisor when the remainder is less than it.
 * @behavior No side effects. Calls FloatModulo.
 * @param value dividend.
 * @param divisor divisor. SHOULD NOT be zero.
 * @return the remainder, plus divisor when the remainder is below divisor.
 * @bug The test compares with the divisor instead of zero. A positive divisor is always added, giving a result above 0 and below twice the divisor; a negative divisor is never added.
 */
f32 XMath_OffsetFloatRemainder(f32 value, f32 divisor) {
    f32 result;
    result = (f32) FloatModulo((f64) value, (f64) divisor);
    if (result < divisor) {
        result += divisor;
    }
    return result;
}

/**
 * Rounds a double toward negative infinity.
 * @behavior No side effects. Negative values are handled as the negated XMath_CeilDouble of the magnitude.
 * @param value number to round.
 * @return the largest whole number not above value; values of 2 to the 52 or more are returned unchanged.
 */
f64 XMath_FloorDouble(f64 value) {
    f64 temp;
    f64 integral;
    f64 limit;

    limit = k_xmathFloorIntegralLimit;
    if (limit <= value) {
        return value;
    }
    if (value < k_xmathFloorSignBoundary) {
        return -XMath_CeilDouble(-value);
    }
    temp = value;
    temp += limit;
    temp -= limit;
    if (value < temp) {
        integral = temp - k_xmathFloorIntegralBias;
    } else {
        integral = temp;
    }
    return integral;
}

/**
 * Rounds a double toward positive infinity.
 * @behavior No side effects. Negative values are handled as the negated floor of the magnitude.
 * @param value number to round.
 * @return the smallest whole number not below value; values of 2 to the 52 or more are returned unchanged.
 */
f64 XMath_CeilDouble(f64 value) {
    f64 temp;
    f64 integral;
    f64 limit;

    limit = k_xmathCeilIntegralLimit;
    if (limit <= value) {
        return value;
    }
    if (value < k_xmathCeilSignBoundary) {
        return -round_down(-value);
    }
    temp = value;
    temp += limit;
    temp -= limit;
    if (temp < value) {
        integral = temp + k_xmathCeilRoundUpUnit;
    } else {
        integral = temp;
    }
    return integral;
}

/**
 * Splits a double into its floor and the fraction above it.
 * @behavior Stores the whole part through whole. Unlike C modf, the whole part rounds toward negative infinity.
 * @param value number to split.
 * @param whole receives the largest whole number not above value.
 * @return value minus the whole part, from 0 up to 1 (a tiny negative value can round to 1).
 */
f64 XMath_SplitDoubleFraction(f64 value, f64 *whole) {
    f64 temp;
    f64 integral;
    f64 limit;

    limit = k_xmathFractionIntegralLimit;
    if (limit <= value) {
        integral = value;
    } else {
        if (value < k_xmathFractionSignBoundary) {
            integral = -XMath_CeilDouble(-value);
        } else {
            temp = value;
            temp += limit;
            temp -= limit;
            if (value < temp) {
                integral = temp - k_xmathFractionIntegralBias;
            } else {
                integral = temp;
            }
        }
    }
    *whole = integral;
    return value - integral;
}

/**
 * Gives the absolute value of a float.
 * @behavior No side effects.
 * @param value input number.
 * @return value when it is zero or more, otherwise its negation.
 */
f32 XMath_AbsoluteFloat(f32 value) {
    if (value >= 0.0f) {
        return value;
    }
    return -value;
}

/**
 * Gives the absolute value of an integer.
 * @behavior No side effects.
 * @param value input number.
 * @return the magnitude of value.
 * @note The most negative 32-bit integer is returned unchanged.
 */
s32 XMath_AbsoluteInteger(s32 value) {
    if (value < 0) {
        if (value) {
            return -value;
        } else {
            return -value;
        }
    }
    return value;
}

/**
 * Computes the base 10 logarithm as the natural logarithm times one over ln 10.
 * @behavior No side effects. Calls NaturalLogDouble.
 * @param value number whose logarithm is taken.
 * @return the logarithm, or negative infinity when value is zero or negative.
 */
f64 Log10Double(f64 value) {
    return NaturalLogDouble(value) * k_xmathNaturalLogToDecimalScale;
}

/**
 * Computes e to the power x by reducing by a multiple of ln 2 and applying a rational approximation.
 * @behavior No side effects. Reads the k_xmathExponential constants and calls ScaleDoubleExponent.
 * @param x exponent. x divided by ln 2 MUST fit in a signed 32-bit integer.
 * @return e to the x, or 1.0 when the magnitude of x is below about 2.7e-20.
 */
f64 XMath_EvaluateExponentialDouble(f64 x) {
    f64 r;
    f64 t;
    f64 p;
    f64 q;
    s32 k;

    if (k_xmathExponentialUpperLimit < x) {
        f64 result = k_xmathExponentialInitialResult;
        if (x < k_xmathExponentialLowerLimit) return result;
    }
    t = x * k_xmathExponentialToBinaryScale;
    k = t;
    if (k < 0) {
        k--;
    }
    if (k_xmathExponentialRoundingAndDenominatorConstant <= t - k) {
        k++;
    }
    r = x - k * k_xmathExponentialReductionLeadingTerm + k * k_xmathExponentialReductionTrailingTerm;
    t = r * r;
    p = ((t * k_xmathExponentialNumeratorCubicCoefficient + k_xmathExponentialNumeratorLinearCoefficient) * t + k_xmathExponentialNumeratorConstant) * r;
    q = (t * k_xmathExponentialDenominatorQuadraticCoefficient + k_xmathExponentialDenominatorLinearCoefficient) * t + k_xmathExponentialRoundingAndDenominatorConstant;
    return ScaleDoubleExponent(p / (q - p) + k_xmathExponentialRoundingAndDenominatorConstant, k + 1);
}

/**
 * Splits a double into a mantissa of magnitude 0.5 up to 1 and a power of two, like frexp.
 * @behavior Writes the power of two through exponent.
 * @param value finite number to split. Denormals, infinities and NaN are not handled.
 * @param exponent receives the power of two, or 0 when value equals k_xmathExponentSpecialValue (zero).
 * @return the mantissa with the sign of value, or zero for a zero input.
 */
f64 XMath_SplitDoubleExponent(f64 value, s32 *exponent) {
    DoubleBits u;
    f64 special;

    special = k_xmathExponentSpecialValue;
    if (value != special) {
        if (k_xmathExponentSpecialValue || exponent) {
            goto normal;
        } else {
            goto normal;
        }
    }
    *exponent = 0;
    return special;
normal:
    u.d = value;

    *exponent = ((u.w.hi >> 20) & 0x7FF) - 1022;
    u.w.hi = (u.w.hi & 0x800FFFFF) | 0x3FE00000;
    return u.d;
}

/**
 * Computes the cosine as the sine of the angle plus a quarter turn.
 * @behavior Calls XMath_EvaluateSine and has no other side effects.
 * @param angle angle in radians.
 * @note Declared void, but the cosine is left in the float return register and the Euler conversion functions read it through a function pointer cast.
 */
void XMath_EvaluateCosine(f32 angle) {
    ((s32 (*)(f32))XMath_EvaluateSine)(angle + k_xmathCosinePhaseOffset);
}

/**
 * Computes the tangent as the sine of the angle over the sine of the angle plus a quarter turn.
 * @behavior No side effects. Calls XMath_EvaluateSine twice.
 * @param angle angle in radians. SHOULD NOT be at an odd multiple of a quarter turn, where the divisor approaches zero.
 * @return the tangent.
 */
f32 XMath_EvaluateTangent(f32 angle) {
    f32 r1 = XMath_EvaluateSine(angle);
    f32 r2 = XMath_EvaluateSine(angle + k_xmathTangentCosinePhaseOffset);
    return r1 / r2;
}

/**
 * Computes the arc tangent with a polynomial in (m - 1)/(m + 1), where m is the magnitude.
 * @behavior No side effects. The sign of the input is restored on the result.
 * @param value tangent value.
 * @return the angle in radians, between minus and plus a quarter turn.
 */
f32 XMath_EvaluateArcTangent(f32 value) {
    f32 reducedValueSquared;
    f32 reducedValue;
    f32 result;
    f32 magnitude;

    magnitude = value;
    if (value < 0.0f) {
        magnitude = -value;
    }
    reducedValue = (magnitude - k_xmathArcTangentReductionUnit) / (magnitude + k_xmathArcTangentReductionUnit);
    reducedValueSquared = reducedValue * reducedValue;
    result = (((((((((((((((reducedValueSquared * k_xmathArcTangentPolynomialLeadingCoefficient) + k_xmathArcTangentCoefficientPairHigh) * reducedValueSquared) - *(&k_xmathArcTangentCoefficientPairHigh + 1)) * reducedValueSquared) + k_xmathArcTangentCoefficientPairMiddle) * reducedValueSquared) - *(&k_xmathArcTangentCoefficientPairMiddle + 1)) * reducedValueSquared) + k_xmathArcTangentCoefficientPairLow) * reducedValueSquared) - *(&k_xmathArcTangentCoefficientPairLow + 1)) * reducedValueSquared) + k_xmathArcTangentCoefficientAndOffset) * reducedValue) + *(&k_xmathArcTangentCoefficientAndOffset + 1);
    if (value < 0.0f) {
        result = -result;
    }
    return result;
}

/**
 * Computes the arc sine with a polynomial in the magnitude and a square root.
 * @behavior No side effects. The input is clamped to -1 and 1.
 * @param x sine value.
 * @return the angle in radians, from minus to plus a quarter turn.
 */
f32 XMath_EvaluateArcSine(f32 x) {
    s32 negative;
    f32 poly;
    f32 root;
    f32 result;

    if (k_xmathArcSineClampConstants < x) {
        x = k_xmathArcSineClampConstants;
    }
    do {
        if (x < *(&k_xmathArcSineClampConstants + 1)) {
            x = *(&k_xmathArcSineClampConstants + 1);
        }
        negative = 0;
        if (x < 0.0f) {
            negative = 1;
            x = -x;
        }
        poly = (((((x * k_xmathArcSineCoefficientPairHigh + *(&k_xmathArcSineCoefficientPairHigh + 1)) * x - k_xmathArcSineCoefficientPairMiddle) * x + *(&k_xmathArcSineCoefficientPairMiddle + 1)) * x
                 - k_xmathArcSineCoefficientPairLow) * x) + *(&k_xmathArcSineCoefficientPairLow + 1);
        x = k_xmathArcSineClampConstants - x;
        if (x <= 0.0f) {
            root = 0.0f;
        } else {
            root = Gu_Sqrtf(x);
        }
    } while (0);
    result = k_xmathArcSineResultConstants - root * poly;
    if (negative) {
        result = -result;
    }
    return result;
}

/**
 * Computes the arc cosine as a quarter turn minus the polynomial arc sine.
 * @behavior No side effects. The input is clamped to -1 and 1.
 * @param x cosine value.
 * @return the angle in radians, from 0 to pi.
 */
f32 XMath_EvaluateArcCosine(f32 x) {
    s32 negative;
    f32 poly;
    f32 root;
    f32 result;

    if (*(&k_xmathArcSineResultConstants + 1) < x) {
        x = *(&k_xmathArcSineResultConstants + 1);
    }
    do {
        if (x < k_xmathArcCosineLowerClamp) {
            x = k_xmathArcCosineLowerClamp;
        }
        negative = 0;
        if (x < 0.0f) {
            negative = 1;
            x = -x;
        }
        poly = (((((x * (-0.011680527590215206f) + k_xmathArcCosineCoefficientPairHigh) * x - *(&k_xmathArcCosineCoefficientPairHigh + 1)) * x + k_xmathArcCosineCoefficientPairLow) * x
                 - *(&k_xmathArcCosineCoefficientPairLow + 1)) * x) + k_xmathArcCosineCoefficientAndOffset;
        x = *(&k_xmathArcSineResultConstants + 1) - x;
        if (x <= 0.0f) {
            root = 0.0f;
        } else {
            root = Gu_Sqrtf(x);
        }
    } while (0);
    result = *(&k_xmathArcCosineCoefficientAndOffset + 1) - root * poly;
    if (negative) {
        result = -result;
    }
    return *(&k_xmathArcCosineCoefficientAndOffset + 1) - result;
}

/**
 * Wraps an angle into one positive turn; the first stage of XMath_WrapAngleCentered.
 * @behavior No side effects. Magnitudes above 8 pi go through FloatModulo; others are stepped by a full turn until in range.
 * @param angle angle in radians.
 * @return the angle from 0 to 2 pi, except as noted below.
 * @bug An angle below -8 pi returns the FloatModulo result unadjusted, from -2 pi to 0.
 */
inline static f32 wrap_centered(f32 angle)
{
  f32 angleReductionValue;
  f32 value;

  f32 originalAngle;
  value = angle;
  originalAngle = value;
  if (1)
  {
    if (((long long) (k_xmathCenteredAngleUpperThreshold < originalAngle)) || (originalAngle < k_xmathCenteredAngleLowerThreshold))
    {
      value = (f32) FloatModulo((f64) value, k_xmathCenteredAnglePeriodDouble);
    }
    else
    {
      if (k_xmathCenteredAngleUpperLimit < value)
      {
        angleReductionValue = k_xmathCenteredAngleUpperLimit;
        do
        {
          value -= angleReductionValue;
          if (1)
          {
          }
        }
        while (angleReductionValue < value);
      }
      if (value < 0.0f)
      {
        do
        {
          value += k_xmathCenteredAnglePeriod;
        }
        while (value < (angleReductionValue = 0.0f));
      }
    }
  }
  return value;
}

/**
 * Wraps an angle into one positive turn.
 * @behavior No side effects. Magnitudes above 8 pi go through FloatModulo; others are stepped by a full turn until in range.
 * @param angle angle in radians.
 * @return the angle from 0 to 2 pi, except as noted below.
 * @bug An angle below -8 pi returns the FloatModulo result unadjusted, from -2 pi to 0.
 */
f32 XMath_WrapAnglePositive(f32 angle)
{
  f32 angleReductionValue;
  f32 value;
  f32 *angleWrapConstants;
  f32 originalAngle;
  value = angle;
  originalAngle = value;
  if (1)
  {
    if (((long long) (k_xmathPositiveAngleModuloThreshold < originalAngle)) || (originalAngle < (-25.13274383544922f)))
    {
      value = (f32) FloatModulo((f64) value, k_xmathPositiveAnglePeriodDouble);
    }
    else
    {
      if (k_xmathPositiveAngleWrapConstants[0] < value)
      {
        angleReductionValue = k_xmathPositiveAngleWrapConstants[0];
        do
        {
          value -= angleReductionValue;
          if (1)
          {
          }
        }
        while (angleReductionValue < value);
      }
      if (value < 0.0f)
      {
        do
        {
          angleWrapConstants = k_xmathPositiveAngleWrapConstants;
          value += angleWrapConstants[1];
        }
        while (value < (angleReductionValue = 0.0f));
      }
    }
  }
  return value;
}

/**
 * Wraps an angle to within half a turn of zero by adding pi, wrapping and subtracting pi.
 * @behavior No side effects.
 * @param x angle in radians.
 * @return the angle from -pi to pi, except as noted below.
 * @bug When x plus pi is below -8 pi the result lies from -3 pi to -pi.
 */
f32 XMath_WrapAngleCentered(f32 x)
{
  f32 centerOffset;
  float shiftedAngle;
  f32 wrappedAngle;
  centerOffset = k_xmathAngleCenterOffset;
  wrappedAngle = x + centerOffset;
  {
    shiftedAngle = wrappedAngle;
  }
  wrappedAngle = wrap_centered(shiftedAngle);
  return wrappedAngle - k_xmathCenteredAngleOffset;
}







/**
 * Wraps an angle into one positive turn; the first stage of centered.
 * @behavior No side effects. Magnitudes above 8 pi go through FloatModulo; others are stepped by a full turn until in range.
 * @param angle angle in radians.
 * @return the angle from 0 to 2 pi, except as noted below.
 * @bug An angle below -8 pi returns the FloatModulo result unadjusted, from -2 pi to 0.
 */
inline static f32 wrap(f32 angle)
{
  f32 angleReductionValue;
  f32 value;
  f32 *angleWrapConstants;
  f32 originalAngle;
  value = angle;
  originalAngle = value;
  if (1)
  {
    if (((long long) (k_xmathVectorAngleUpperThreshold < originalAngle)) || (originalAngle < k_xmathVectorAngleLowerThreshold))
    {
      value = (f32) FloatModulo((f64) value, k_xmathVectorAnglePeriodDouble);
    }
    else
    {
      if (k_xmathVectorAngleWrapConstants[0] < value)
      {
        angleReductionValue = k_xmathVectorAngleWrapConstants[0];
        do
        {
          value -= angleReductionValue;
          if (1)
          {
          }
        }
        while (angleReductionValue < value);
      }
      if (value < 0.0f)
      {
        do
        {
          angleWrapConstants = k_xmathVectorAngleWrapConstants;
          value += angleWrapConstants[1];
        }
        while (value < (angleReductionValue = 0.0f));
      }
    }
  }
  return value;
}


/**
 * Wraps an angle to within half a turn of zero; the body of XMath_SubtractAnglesCentered.
 * @behavior No side effects. Adds pi, calls wrap and subtracts pi.
 * @param x angle in radians.
 * @return the angle from -pi to pi, except as noted below.
 * @bug When x plus pi is below -8 pi the result lies from -3 pi to -pi.
 */
static inline f32 centered(f32 x)
{
  f32 centerOffset;
  float shiftedAngle;
  f32 wrappedAngle;
  centerOffset = k_xmathVectorAngleCenterOffset;
  wrappedAngle = x + centerOffset;
  {
    shiftedAngle = wrappedAngle;
  }
  wrappedAngle = wrap(shiftedAngle);
  return wrappedAngle - k_xmathVectorAngleCenterResultOffset;
}



/**
 * Takes a square root that gives 0 for zero or negative input, for Vector3Normalize.
 * @behavior No side effects.
 * @param x number to take the root of.
 * @return the square root of x, or 0.0 when x is not positive.
 */
static inline f32 safe_sqrt(f32 x) {
    if (x <= 0.0f) {
        return 0.0f;
    }
    return Gu_Sqrtf(x);
}

/**
 * Gives the shortest signed turn from angle b to angle a.
 * @behavior No side effects.
 * @param a first angle in radians.
 * @param b angle in radians subtracted from a.
 * @return a minus b wrapped from -pi to pi, except as noted below.
 * @bug When a minus b plus pi is below -8 pi the result lies from -3 pi to -pi.
 */
f32 XMath_SubtractAnglesCentered(f32 a, f32 b) { return centered(a - b); }

/**
 * Clears a three-float vector.
 * @behavior Writes 0 to all three components.
 * @param vector vector to clear.
 */
void Vector3Zero(float *vector) {
    vector[0] = vector[1] = vector[2] = 0.0f;
}

/**
 * Stores three components in a vector.
 * @behavior Overwrites the three components.
 * @param destination three-float vector that receives the values.
 * @param xValue x component.
 * @param yValue y component.
 * @param zValue z component.
 */
void Vector3Set(void *destination, float xValue, float yValue, float zValue) {
    CVector3 *vector = destination;
    vector->x = xValue;
    vector->y = yValue;
    vector->z = zValue;
}

/**
 * Copies the three components of a vector into separate floats.
 * @behavior Writes x, then y, then z through the pointers.
 * @param source vector to read.
 * @param xOut receives x.
 * @param yOut receives y.
 * @param zOut receives z.
 */
void Vector3Unpack(float *source, float *xOut, float *yOut, float *zOut) {
    *xOut = source[0];
    *yOut = source[1];
    *zOut = source[2];
}

/**
 * Copies a vector.
 * @behavior Overwrites the destination with the source.
 * @param destination vector that receives the copy.
 * @param source vector to copy.
 */
void Vector3Copy(Triple *destination, Triple *source) {
    *destination = *source;
}

/**
 * Adds two vectors component by component.
 * @behavior Writes the sum to destination, which MAY be either input.
 * @param destination vector that receives the sum.
 * @param leftVector left vector.
 * @param rightVector right vector.
 */
void Vector3Add(void *destination, void *leftVector, void *rightVector) {
    CVector3 *destinationVector = destination;
    CVector3 *left = leftVector;
    CVector3 *right = rightVector;
    destinationVector->x = left->x + right->x;
    destinationVector->y = left->y + right->y;
    destinationVector->z = left->z + right->z;
}

/**
 * Subtracts the right vector from the left one.
 * @behavior Writes the difference to destination, which MAY be either input.
 * @param destination vector that receives the difference.
 * @param leftVector vector subtracted from.
 * @param rightVector vector subtracted.
 */
void Vector3Subtract(void *destination, void *leftVector, void *rightVector) {
    CVector3 *destinationVector = destination;
    CVector3 *left = leftVector;
    CVector3 *right = rightVector;
    destinationVector->x = left->x - right->x;
    destinationVector->y = left->y - right->y;
    destinationVector->z = left->z - right->z;
}

/**
 * Multiplies a vector by a scalar.
 * @behavior Writes the product to destination, which MAY be the source.
 * @param destination vector that receives the result.
 * @param source vector to scale.
 * @param scaleFactor multiplier.
 */
void Vector3Scale(void *destination, void *source, f32 scaleFactor) {
    CVector3 *sourceVector = source;
    CVector3 *destinationVector = destination;
    destinationVector->x = sourceVector->x * scaleFactor;
    destinationVector->y = sourceVector->y * scaleFactor;
    destinationVector->z = sourceVector->z * scaleFactor;
}

/**
 * Negates a vector.
 * @behavior Writes the opposite vector to destination, which MAY be the source.
 * @param destination vector that receives the result.
 * @param source vector to negate.
 */
void Vector3Negate(void *destination, void *source) {
    CVector3 *destinationVector = destination;
    CVector3 *sourceVector = source;
    destinationVector->x = -sourceVector->x;
    destinationVector->y = -sourceVector->y;
    destinationVector->z = -sourceVector->z;
}

/**
 * Computes the distance between two points and discards it.
 * @behavior Calls Gu_Sqrtf when the squared distance is above zero. Writes nothing and returns nothing.
 * @param a first point as three floats.
 * @param b second point as three floats.
 * @note The C signature is void, so callers MUST NOT rely on a result.
 */
void Vector3Distance(f32 *a, f32 *b) {
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];
    f32 sum;

    sum = ((dx * dx) + (dy * dy)) + (dz * dz);
    if (!(((dx * dx) + (dy * dy)) + (dz * dz) <= 0.0f)) {
        sum = dz;
        Gu_Sqrtf(((dx * dx) + (dy * dy)) + (sum * sum));
    }
}

/**
 * Computes the dot product of two three-float vectors.
 * @behavior No side effects.
 * @param a first vector.
 * @param b second vector.
 * @return the dot product.
 */
f32 Vector3Dot(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/**
 * Computes the cross product lhs times rhs.
 * @behavior Builds the result on the stack and then writes it to out, which MAY be either input.
 * @param out receives the product.
 * @param lhs left vector.
 * @param rhs right vector.
 */
void Vector3Cross(CVector3 *out, CVector3 *lhs, CVector3 *rhs) {
    CVector3 result;

    result.x = (lhs->y * rhs->z) - (lhs->z * rhs->y);
    result.y = (lhs->z * rhs->x) - (lhs->x * rhs->z);
    result.z = (lhs->x * rhs->y) - (lhs->y * rhs->x);
    *out = result;
}

/**
 * Computes the length of a vector and discards it.
 * @behavior Calls Gu_Sqrtf when the squared length is above zero. Writes nothing and returns nothing.
 * @param vector vector to measure.
 * @note The C signature is void, so callers MUST NOT rely on a result.
 */
void XMath_EvaluateVectorLength(CVector3 *vector)
{
  f32 sum;
  sum = ((vector->x * vector->x) + (vector->y * vector->y)) + (vector->z * vector->z);
  if (!((((vector->x * vector->x) + (vector->y * vector->y)) + (vector->z * vector->z)) <= 0.0f))
  {
    sum = vector->z;
    Gu_Sqrtf(((vector->x * vector->x) + (vector->y * vector->y)) + (sum * sum));
  }
}

/**
 * Scales a vector to unit length in place.
 * @behavior Overwrites all three components. Reads k_xmathVectorNormalizeUnit.
 * @param vector vector of three floats. MUST NOT be zero length, which divides by zero and yields NaN components.
 */
void Vector3Normalize(f32 *vector) {
    f32 mag;
    f32 scale;

    mag = safe_sqrt((vector[0] * vector[0]) + (vector[1] * vector[1]) + (vector[2] * vector[2]));
    scale = k_xmathVectorNormalizeUnit / mag;
    vector[0] = vector[0] * scale;
    vector[1] = vector[1] * scale;
    vector[2] = vector[2] * scale;
}

/**
 * Rotates a vector about the x axis.
 * @behavior Writes the rotated vector to destination, which MAY be the source.
 * @param destination receives the rotated vector.
 * @param source vector to rotate.
 * @param angle angle in radians.
 */
void Vector3RotatePitch(CVector3 *destination, CVector3 *source, f32 angle) {
    CVector3 rotated;
    f32 sinOut;
    f32 cosOut;

    XMath_EvaluateSineCosine(angle, &sinOut, &cosOut);
    rotated.x = source->x;
    rotated.y = (cosOut * source->y) - (sinOut * source->z);
    rotated.z = (cosOut * source->z) + (sinOut * source->y);
    *destination = rotated;
}

/**
 * Rotates a vector about the y axis.
 * @behavior Writes the rotated vector to destination, which MAY be the source.
 * @param destination receives the rotated vector.
 * @param source vector to rotate.
 * @param angle angle in radians.
 */
void Vector3RotateYaw(CVector3 *destination, CVector3 *source, f32 angle) {
    CVector3 rotated;
    f32 sineAngle;
    f32 cosineAngle;

    XMath_EvaluateSineCosine(angle, &sineAngle, &cosineAngle);
    rotated.x = (cosineAngle * source->x) + (sineAngle * source->z);
    rotated.y = source->y;
    rotated.z = (cosineAngle * source->z) - (sineAngle * source->x);
    *destination = rotated;
}

/**
 * Rotates a vector about the z axis.
 * @behavior Writes the rotated vector to destination, which MAY be the source.
 * @param destination receives the rotated vector.
 * @param source vector to rotate.
 * @param angle angle in radians.
 */
void Vector3RotateRoll(CVector3 *destination, CVector3 *source, f32 angle) {
    CVector3 rotated;
    f32 sineAngle;
    f32 cosineAngle;

    XMath_EvaluateSineCosine(angle, &sineAngle, &cosineAngle);
    rotated.x = (cosineAngle * source->x) - (sineAngle * source->y);
    rotated.y = (cosineAngle * source->y) + (sineAngle * source->x);
    rotated.z = source->z;
    *destination = rotated;
}

/**
 * Gives the pitch and yaw of a direction vector, with upward directions giving negative pitch.
 * @behavior Writes the yaw, atan2(x, z), and then the pitch, minus atan2(y, horizontal length).
 * @param vector direction as three floats.
 * @param pitchOut receives the pitch in radians.
 * @param yawOut receives the yaw in radians. MUST NOT alias the y component of vector.
 */
void Vector3Angles(f32 *vector, f32 *pitchOut, f32 *yawOut) {
    f32 magnitude_squared;
    f32 magnitude;
    f32 x;
    f32 z;

    x = vector[0];
    z = vector[2];
    x *= x;
    z *= z;
    x += z;
    magnitude_squared = x;
    if (magnitude_squared <= 0.0f) {
        magnitude = 0.0f;
    } else {
        magnitude = Gu_Sqrtf(magnitude_squared);
    }
    *yawOut = XMath_EvaluateArcTangentTwo(vector[0], vector[2]);
    *pitchOut = -XMath_EvaluateArcTangentTwo(vector[1], magnitude);
}

/**
 * Gives the pitch and yaw of a direction vector with both signs opposite to Vector3Angles.
 * @behavior Writes the yaw as minus atan2(x, z) and the pitch as atan2(y, horizontal length).
 * @param vector direction as three floats.
 * @param pitchOut receives the pitch in radians.
 * @param yawOut receives the negated yaw in radians. MUST NOT alias the y component of vector.
 */
void Vector3AnglesInverse(f32 *vector, f32 *pitchOut, f32 *yawOut) {
    f32 magnitude_squared;
    f32 magnitude;
    f32 x;
    f32 z;

    x = vector[0];
    z = vector[2];
    x *= x;
    z *= z;
    x += z;
    magnitude_squared = x;
    if (magnitude_squared <= 0.0f) {
        magnitude = 0.0f;
    } else {
        magnitude = Gu_Sqrtf(magnitude_squared);
    }
    *yawOut = XMath_EvaluateArcTangentTwo(vector[0], vector[2]);
    *pitchOut = XMath_EvaluateArcTangentTwo(vector[1], magnitude);
    *yawOut = -*yawOut;
}



/**
 * Projects points by dividing x and y by depth and applying a scale and offset.
 * @behavior Writes n points. A point with z above 0.01 keeps its z; any other point becomes all zeros. out MAY equal in.
 * @param out receives the projected points.
 * @param in points to project.
 * @param n number of points.
 * @param ox x offset.
 * @param sx x scale.
 * @param oy y offset.
 * @param sy y scale.
 */
void Vector3ProjectArray(CVector3 *out, CVector3 *in, s32 n, f32 ox, f32 sx, f32 oy, f32 sy) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (in[i].z > 0.01f) {
            out[i].x = ox + sx * (in[i].x / in[i].z);
            out[i].y = oy + sy * (in[i].y / in[i].z);
            out[i].z = in[i].z;
        } else {
            out[i].x = 0.0f;
            out[i].y = 0.0f;
            out[i].z = 0.0f;
        }
    }
}

/**
 * Intersects the line through two points with the plane normal dot p plus offset equals 0.
 * @behavior Writes the point start plus t times (end minus start). t is not clamped to the segment; it is 0.5 when the normal dot the line direction is within 0.001 of zero.
 * @param intersectionOut receives the intersection point.
 * @param lineStart first point of the line.
 * @param lineEnd second point of the line.
 * @param normalX plane normal x.
 * @param normalY plane normal y.
 * @param normalZ plane normal z.
 * @param planeOffset plane offset.
 */
void Vector3IntersectPlane(CVector3 *intersectionOut, CVector3 *lineStart, CVector3 *lineEnd, f32 normalX, f32 normalY, f32 normalZ, f32 planeOffset) {
    CVector3 delta;
    f32 numerator;
    f32 denominator;
    f32 fraction;

    delta.x = lineEnd->x - lineStart->x;
    delta.y = lineEnd->y - lineStart->y;
    delta.z = lineEnd->z - lineStart->z;
    numerator = -((normalX * lineStart->x) + (normalY * lineStart->y) + (normalZ * lineStart->z) + planeOffset);
    denominator = (normalX * delta.x) + (normalY * delta.y) + (normalZ * delta.z);
    if (!(denominator < k_xmathPlaneDenominatorUpperTolerance) || (fraction = k_xmathPlaneParallelFraction, !(k_xmathPlaneDenominatorLowerTolerance < denominator))) {
        fraction = numerator / denominator;
    }
    intersectionOut->x = lineStart->x + (fraction * delta.x);
    intersectionOut->y = lineStart->y + (fraction * delta.y);
    intersectionOut->z = lineStart->z + (fraction * delta.z);
}

/**
 * Copies a 4 by 4 matrix.
 * @behavior Overwrites the destination matrix with the source.
 * @param destination matrix that receives the copy.
 * @param source matrix to copy.
 */
void XMath_CopyMatrix(void *destination, void *source) {
    *(Matrix *)destination = *(Matrix *)source;
}

/**
 * Fills the matrix of a matrix record from sixteen values given row by row.
 * @behavior Writes all sixteen cells in column-major storage. The record header is untouched. In the parameter names the first digit is the row and the second the column.
 * @param matrix record whose matrix receives the values.
 * @param element00 row 0 column 0.
 * @param element01 row 0 column 1.
 * @param element02 row 0 column 2.
 * @param element03 row 0 column 3.
 * @param element10 row 1 column 0.
 * @param element11 row 1 column 1.
 * @param element12 row 1 column 2.
 * @param element13 row 1 column 3.
 * @param element20 row 2 column 0.
 * @param element21 row 2 column 1.
 * @param element22 row 2 column 2.
 * @param element23 row 2 column 3.
 * @param element30 row 3 column 0.
 * @param element31 row 3 column 1.
 * @param element32 row 3 column 2.
 * @param element33 row 3 column 3.
 */
void XMath_SetMatrixElements(MatrixRecord *matrix, float element00, float element01, float element02,
                    float element03, float element10, float element11, float element12,
                    float element13, float element20, float element21, float element22,
                    float element23, float element30, float element31, float element32, float element33) {
    matrix->matrix.m[0] = element00;
    matrix->matrix.m[4] = element01;
    matrix->matrix.m[8] = element02;
    matrix->matrix.m[12] = element03;
    matrix->matrix.m[1] = element10;
    matrix->matrix.m[5] = element11;
    matrix->matrix.m[9] = element12;
    matrix->matrix.m[13] = element13;
    matrix->matrix.m[2] = element20;
    matrix->matrix.m[6] = element21;
    matrix->matrix.m[10] = element22;
    matrix->matrix.m[14] = element23;
    matrix->matrix.m[3] = element30;
    matrix->matrix.m[7] = element31;
    matrix->matrix.m[11] = element32;
    matrix->matrix.m[15] = element33;
}

/**
 * Zeroes a 4 by 4 matrix.
 * @behavior Fills 64 bytes with zero through XPlus_FillBytes.
 * @param destination matrix address.
 */
void XMath_ClearMatrix(s32 destination) {
    XPlus_FillBytes(destination, 0, 64);
}

/**
 * Sets a matrix to the identity.
 * @behavior Clears 64 bytes through XPlus_FillBytes and writes 1.0 to the diagonal.
 * @param matrixAddress matrix address.
 */
void XMath_SetIdentityMatrix(s32 matrixAddress) {
    Matrix *matrix = (Matrix *)matrixAddress;

    XPlus_FillBytes(matrixAddress, 0, 64);
    matrix->m[15] = matrix->m[10] = matrix->m[5] = matrix->m[0] = (f32)k_xmathIdentityMatrixUnit;
}

/**
 * Transposes a 4 by 4 matrix in place.
 * @behavior Swaps each pair of cells across the diagonal.
 * @param matrix sixteen floats to transpose.
 */
void XMath_TransposeMatrix(f32 *matrix) {
    s32 i;
    s32 j;
    s32 offset1;
    s32 offset2;
    f32 temp;

    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            offset2 = j * 16 + i * 4;
            offset1 = i * 16 + j * 4;
            temp = *(f32 *)((u8 *)matrix + offset2);
            *(f32 *)((u8 *)matrix + offset2) =
                *(f32 *)((u8 *)matrix + offset1);
            *(f32 *)((u8 *)matrix + offset1) = temp;
        }
    }
}

/**
 * Writes three scale factors onto the diagonal of a matrix.
 * @behavior Overwrites the first three diagonal cells only; other cells are kept.
 * @param matrix matrix to change.
 * @param scale x, y and z factors.
 */
void XMath_SetMatrixScaleDiagonal(Matrix *matrix, CVector3 *scale) {
    matrix->m[0] = scale->x;
    matrix->m[5] = scale->y;
    matrix->m[10] = scale->z;
}

/**
 * Scales the x, y and z rows of a column-major matrix, translation included, by separate factors.
 * @behavior Multiplies twelve cells in place, which applies the scale after the matrix's transform. The bottom row is kept.
 * @param matrix matrix to scale.
 * @param scale three-float vector of x, y and z factors.
 */
void XMath_ScaleMatrixRows(void *matrix, void *scale) {
    Matrix *m = (Matrix *)matrix;
    CVector3 *v = (CVector3 *)scale;

    m->m[0] = m->m[0] * v->x;
    m->m[4] = m->m[4] * v->x;
    m->m[8] = m->m[8] * v->x;
    m->m[1] = m->m[1] * v->y;
    m->m[5] = m->m[5] * v->y;
    m->m[9] = m->m[9] * v->y;
    m->m[2] = m->m[2] * v->z;
    m->m[6] = m->m[6] * v->z;
    m->m[10] = m->m[10] * v->z;
    m->m[12] = m->m[12] * v->x;
    m->m[13] = m->m[13] * v->y;
    m->m[14] = m->m[14] * v->z;
}

/**
 * Writes one scale factor onto the three diagonal cells of a matrix.
 * @behavior Overwrites the first three diagonal cells only; other cells are kept.
 * @param matrix matrix to change.
 * @param value scale factor.
 */
void XMath_SetUniformMatrixScaleDiagonal(Matrix *matrix, float value) {
    matrix->m[0] = value;
    matrix->m[5] = value;
    matrix->m[10] = value;
}

/**
 * Scales the x, y and z rows of a matrix, translation included, by one factor.
 * @behavior Multiplies twelve cells in place. The bottom row is kept.
 * @param matrix matrix to scale.
 * @param scale scale factor.
 */
void XMath_ScaleMatrixUniformly(void *matrix, f32 scale) {
    Matrix *o = (Matrix *)matrix;

    o->m[0] = o->m[0] * scale;
    o->m[4] = o->m[4] * scale;
    o->m[8] = o->m[8] * scale;
    o->m[1] = o->m[1] * scale;
    o->m[5] = o->m[5] * scale;
    o->m[9] = o->m[9] * scale;
    o->m[2] = o->m[2] * scale;
    o->m[6] = o->m[6] * scale;
    o->m[10] = o->m[10] * scale;
    o->m[12] = o->m[12] * scale;
    o->m[13] = o->m[13] * scale;
    o->m[14] = o->m[14] * scale;
}

/**
 * Sets the 3 by 3 part of a matrix to the identity, dropping rotation and scale.
 * @behavior Overwrites nine cells; the translation and the fourth word of each column are kept.
 * @param matrix matrix viewed as its first three four-float columns.
 */
void XMath_ResetMatrixRotation(Matrix3x4 *matrix) {
    s32 col;
    s32 row;

    col = 0;
    row = 0;
    do {
        row = 0;
        do {
            matrix->m[row][col] = 0;
            row += 1;
        } while (row < 3);
        col += 1;
    } while (col < 3);
    matrix->m[0][0] = k_xmathRotationResetUnit;
    matrix->m[1][1] = k_xmathRotationResetUnit;
    matrix->m[2][2] = k_xmathRotationResetUnit;
}

/**
 * Premultiplies a matrix by the rotation of three Euler angles.
 * @behavior Builds Rz*Ry*Rx with MatrixFromAngles and replaces the matrix with rotation times matrix, so the rotation applies after the existing transform, translation included.
 * @param matrix address of the matrix to update.
 * @param angles the X, Y and Z angles in radians.
 */
void XMath_PremultiplyEulerRotation(s32 matrix, f32 *angles) {
    f32 buf[16];
    MatrixFromAngles(buf, angles);
    XMath_MultiplyMatrices(matrix, buf, matrix);
}

/**
 * Premultiplies a matrix by a rotation about the x axis.
 * @behavior Replaces the matrix with rotation times matrix, so the rotation applies after the existing transform. A zero angle changes nothing.
 * @param destinationMatrix address of the matrix to update.
 * @param angle angle in radians.
 */
void XMath_PremultiplyPitchRotation(s32 destinationMatrix, f32 angle) {
    Matrix matrix;
    f32 sineAngle;
    f32 cosineAngle;
    Matrix *p;

    if (angle != 0.0f) {
        XMath_EvaluateSineCosine(angle, &sineAngle, &cosineAngle);
        p = &matrix;
        XPlus_FillBytes(p, 0, 64);
        p->m[0] = k_xmathPitchRotationUnit;
        {
            f32 cosineValue = cosineAngle;
            f32 sineValue = sineAngle;
            p->m[5] = k_xmathPitchRotationUnit;
            p->m[10] = k_xmathPitchRotationUnit;
            p->m[15] = k_xmathPitchRotationUnit;
            matrix.m[5] = cosineValue;
            matrix.m[9] = -sineValue;
            matrix.m[6] = sineValue;
            matrix.m[10] = cosineValue;
        }
        XMath_MultiplyMatrices(destinationMatrix, (s32) p, destinationMatrix);
    }
}

/**
 * Premultiplies a matrix by a rotation about the y axis.
 * @behavior Replaces the matrix with rotation times matrix, so the rotation applies after the existing transform. A zero angle changes nothing.
 * @param matrixAddress address of the matrix to update.
 * @param radians angle in radians.
 */
void XMath_PremultiplyYawRotation(s32 matrixAddress, f32 radians) {
    Matrix matrix;
    f32 sinAngle;
    f32 cosAngle;
    Matrix *p;

    if (radians != 0.0f) {
        XMath_EvaluateSineCosine(radians, &sinAngle, &cosAngle);
        p = &matrix;
        XPlus_FillBytes(p, 0, 64);
        p->m[0] = k_xmathYawRotationUnit;
        {
            f32 cosineValue = cosAngle;
            f32 sineValue = sinAngle;
            f32 negativeSine;
            p->m[5] = k_xmathYawRotationUnit;
            p->m[10] = k_xmathYawRotationUnit;
            p->m[15] = k_xmathYawRotationUnit;
            negativeSine = -sineValue;
            matrix.m[8] = sineValue;
            matrix.m[0] = cosineValue;
            matrix.m[2] = negativeSine;
            matrix.m[10] = cosineValue;
        }
        XMath_MultiplyMatrices(matrixAddress, (s32) p, matrixAddress);
    }
}

/**
 * Premultiplies a matrix by a rotation about the z axis.
 * @behavior Replaces the matrix with rotation times matrix, so the rotation applies after the existing transform. A zero angle changes nothing.
 * @param matrixAddress address of the matrix to update.
 * @param radians angle in radians.
 */
void XMath_PremultiplyRollRotation(s32 matrixAddress, f32 radians) {
    Matrix matrix;
    f32 sinAngle;
    f32 cosAngle;
    Matrix *p;

    if (radians != 0.0f) {
        XMath_EvaluateSineCosine(radians, &sinAngle, &cosAngle);
        p = &matrix;
        XPlus_FillBytes(p, 0, 64);
        p->m[0] = k_xmathRollRotationUnit;
        {
            f32 cosineValue = cosAngle;
            f32 sineValue = sinAngle;
            f32 negativeSine;
            p->m[5] = k_xmathRollRotationUnit;
            p->m[10] = k_xmathRollRotationUnit;
            p->m[15] = k_xmathRollRotationUnit;
            negativeSine = -sineValue;
            matrix.m[0] = cosineValue;
            matrix.m[4] = negativeSine;
            matrix.m[1] = sineValue;
            matrix.m[5] = cosineValue;
        }
        XMath_MultiplyMatrices(matrixAddress, (s32) p, matrixAddress);
    }
}

/**
 * Zeroes the translation of a matrix.
 * @behavior Writes 0 to cells 12 to 14.
 * @param matrix matrix to change.
 */
void XMath_ClearMatrixTranslation(Matrix *matrix) {
    matrix->m[12] = 0;
    matrix->m[13] = 0;
    matrix->m[14] = 0;
}

/**
 * Sets the translation of a matrix.
 * @behavior Overwrites cells 12 to 14.
 * @param matrix matrix to change.
 * @param translation three floats to store.
 */
void XMath_SetMatrixTranslation(Matrix *matrix, float *translation) {
    matrix->m[12] = translation[0];
    matrix->m[13] = translation[1];
    matrix->m[14] = translation[2];
}

/**
 * Reads the translation of a matrix.
 * @behavior Copies cells 12 to 14 into output.
 * @param object matrix address.
 * @param output receives three floats.
 */
void XMath_GetMatrixTranslation(char *object, float *output) {
    output[0] = ((Matrix *)(object))->m[12];
    output[1] = ((Matrix *)(object))->m[13];
    output[2] = ((Matrix *)(object))->m[14];
}

/**
 * Adds a vector to the translation of a matrix.
 * @behavior Updates cells 12 to 14 in place.
 * @param matrix matrix to change.
 * @param translation three-float vector to add.
 */
void XMath_AddMatrixTranslation(Matrix *matrix, void *translation) {
    CVector3 *offset = translation;
    matrix->m[12] = matrix->m[12] + offset->x;
    matrix->m[13] = matrix->m[13] + offset->y;
    matrix->m[14] = matrix->m[14] + offset->z;
}

/**
 * Sets the rows of the 3 by 3 part of a column-major matrix.
 * @behavior Overwrites nine cells; translation and bottom row are kept.
 * @param matrix sixteen floats to change.
 * @param rowX first row.
 * @param rowY second row.
 * @param rowZ third row.
 */
void XMath_SetMatrixRows(float *matrix, float *rowX, float *rowY, float *rowZ) {
    matrix[0] = rowX[0];
    matrix[4] = rowX[1];
    matrix[8] = rowX[2];
    matrix[1] = rowY[0];
    matrix[5] = rowY[1];
    matrix[9] = rowY[2];
    matrix[2] = rowZ[0];
    matrix[6] = rowZ[1];
    matrix[10] = rowZ[2];
}

/**
 * Reads the rows of the 3 by 3 part of a column-major matrix.
 * @behavior Writes three floats to each output.
 * @param inputMatrix matrix to read.
 * @param rowX receives the first row.
 * @param rowY receives the second row.
 * @param rowZ receives the third row.
 */
void XMath_GetMatrixRows(float *inputMatrix, float *rowX, float *rowY, float *rowZ) {
    rowX[0] = inputMatrix[0];
    rowX[1] = inputMatrix[4];
    rowX[2] = inputMatrix[8];
    rowY[0] = inputMatrix[1];
    rowY[1] = inputMatrix[5];
    rowY[2] = inputMatrix[9];
    rowZ[0] = inputMatrix[2];
    rowZ[1] = inputMatrix[6];
    rowZ[2] = inputMatrix[10];
}

/**
 * Sets the columns of the 3 by 3 part of a column-major matrix.
 * @behavior Overwrites nine cells; translation and bottom row are kept.
 * @param matrix sixteen floats to change.
 * @param columnX first column.
 * @param columnY second column.
 * @param columnZ third column.
 */
void XMath_SetMatrixColumns(float *matrix, float *columnX, float *columnY, float *columnZ) {
    matrix[0] = columnX[0];
    matrix[1] = columnX[1];
    matrix[2] = columnX[2];
    matrix[4] = columnY[0];
    matrix[5] = columnY[1];
    matrix[6] = columnY[2];
    matrix[8] = columnZ[0];
    matrix[9] = columnZ[1];
    matrix[10] = columnZ[2];
}

/**
 * Reads the columns of the 3 by 3 part of a column-major matrix.
 * @behavior Writes three floats to each output.
 * @param inputMatrix matrix to read.
 * @param columnX receives the first column.
 * @param columnY receives the second column.
 * @param columnZ receives the third column.
 */
void XMath_GetMatrixColumns(float *inputMatrix, float *columnX, float *columnY, float *columnZ) {
    columnX[0] = inputMatrix[0];
    columnX[1] = inputMatrix[1];
    columnX[2] = inputMatrix[2];
    columnY[0] = inputMatrix[4];
    columnY[1] = inputMatrix[5];
    columnY[2] = inputMatrix[6];
    columnZ[0] = inputMatrix[8];
    columnZ[1] = inputMatrix[9];
    columnZ[2] = inputMatrix[10];
}

/**
 * Replaces a matrix with leftMatrix times itself.
 * @behavior Writes the product to the destination through XMath_MultiplyMatrices.
 * @param destinationMatrix address of the matrix to update.
 * @param leftMatrix address of the left operand.
 */
void XMath_PremultiplyMatrix(int destinationMatrix, int leftMatrix) {
    XMath_MultiplyMatrices(destinationMatrix, leftMatrix, destinationMatrix);
}

/**
 * Replaces a matrix with itself times rightMatrix.
 * @behavior Writes the product to the destination through XMath_MultiplyMatrices.
 * @param destinationMatrix address of the matrix to update.
 * @param rightMatrix address of the right operand.
 */
void XMath_PostmultiplyMatrix(s32 destinationMatrix, s32 rightMatrix) {
    XMath_MultiplyMatrices(destinationMatrix, destinationMatrix, rightMatrix);
}

/**
 * Transforms an array of points by the 3 by 3 part of a matrix and adds its translation.
 * @behavior Writes pointCount points; nothing when the count is zero or negative. The output MAY be the input array.
 * @param matrix column-major transform matrix.
 * @param outputPoints receives the transformed points.
 * @param inputPoints points to transform.
 * @param pointCount number of points.
 */
void XMath_TransformPointArray(void *matrix, void *outputPoints, void *inputPoints, s32 pointCount) {
    Matrix *m = (Matrix *)matrix;
    s32 i;
    f32 vx, vy, vz;

    i = 0;
    if (pointCount > 0) {
        do {
            CVector3 *v = (CVector3 *)inputPoints + i;
            CVector3 *out = (CVector3 *)outputPoints + i;

            vx = v->x;
            vy = v->y;
            vz = v->z;
            out->x = (m->m[0] * vx) + (m->m[4] * vy) + (m->m[8] * vz) + m->m[12];
            out->y = (m->m[1] * vx) + (m->m[5] * vy) + (m->m[9] * vz) + m->m[13];
            out->z = (m->m[2] * vx) + (m->m[6] * vy) + (m->m[10] * vz) + m->m[14];
            i += 1;
        } while (i < pointCount);
    }
}

/**
 * Builds the right-handed rotation matrix about an axis.
 * @behavior Overwrites all sixteen cells, with zero translation.
 * @param matrixF receives the column-major matrix.
 * @param axis rotation axis. MUST be unit length; it is not normalized here.
 * @param radians angle in radians.
 */
void XMath_BuildAxisAngleMatrix(struct MatrixF *matrixF, CVector3 *axis, f32 radians) {
    f32 sine;
    f32 cosine;
    f32 cosine_value;
    f32 one;
    f32 one_minus_cosine;
    f32 tx;
    f32 ty;
    f32 tz;
    f32 txx;
    f32 txy;
    f32 txz;
    f32 tyy;
    f32 tyz;
    f32 tzz;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 zero;

    XMath_EvaluateSineCosine(radians, &sine, &cosine);
    cosine_value = cosine;
    one = k_xmathAxisAngleUnit;
    one_minus_cosine = one - cosine_value;
    tx = one_minus_cosine * axis->x;
    ty = one_minus_cosine * axis->y;
    tz = one_minus_cosine * axis->z;
    txx = tx * axis->x;
    txy = tx * axis->y;
    txz = tx * axis->z;
    tyy = ty * axis->y;
    tyz = ty * axis->z;
    tzz = tz * axis->z;
    sx = sine * axis->x;
    sy = sine * axis->y;
    sz = sine * axis->z;
    zero = 0.0f;
    matrixF->m[3][2] = zero;
    matrixF->m[3][1] = zero;
    matrixF->m[3][0] = zero;
    matrixF->m[2][3] = zero;
    matrixF->m[1][3] = zero;
    matrixF->m[0][3] = zero;
    matrixF->m[3][3] = one;
    matrixF->m[0][0] = txx + cosine_value;
    matrixF->m[0][1] = txy + sz;
    matrixF->m[0][2] = txz - sy;
    matrixF->m[1][0] = txy - sz;
    matrixF->m[1][1] = tyy + cosine_value;
    matrixF->m[1][2] = tyz + sx;
    matrixF->m[2][0] = txz + sy;
    matrixF->m[2][1] = tyz - sx;
    matrixF->m[2][2] = tzz + cosine_value;
}

/**
 * Builds a matrix that scales, then rotates, then translates a point.
 * @behavior Builds the rotation with MatrixFromAngles, scales its first three columns by x, y and z, and adds the translation.
 * @param matrix receives the column-major matrix.
 * @param scale x, y and z scale factors.
 * @param angles the X, Y and Z angles in radians.
 * @param translation position to add.
 */
void XMath_BuildScaleRotationTranslationMatrix(void *matrix, CVector3 *scale, void *angles, CVector3 *translation) {
    Matrix *m = matrix;

    MatrixFromAngles(matrix, angles);

    m->m[0] = m->m[0] * scale->x;
    m->m[1] = m->m[1] * scale->x;
    m->m[2] = m->m[2] * scale->x;
    m->m[4] = m->m[4] * scale->y;
    m->m[5] = m->m[5] * scale->y;
    m->m[6] = m->m[6] * scale->y;
    m->m[8] = m->m[8] * scale->z;
    m->m[9] = m->m[9] * scale->z;
    m->m[10] = m->m[10] * scale->z;
    m->m[12] = m->m[12] + translation->x;
    m->m[13] = m->m[13] + translation->y;
    m->m[14] = m->m[14] + translation->z;
}




/* Unit scale of each angle-matrix builder (Matrix_FromAngles and its axis variants). */
float k_xmathAngleMatrixIdentityUnit = 1.0f;
float k_xmathAngleMatrixYUnit = 1.0f;
float k_xmathAngleMatrixXUnit = 1.0f;
float k_xmathAngleMatrixZUnit = 1.0f;
float k_xmathAnglesMatrixHomogeneousUnit = 1.0f;

#if !(defined(VERSION_US_REV1))
const float k_xmathUnit[1] = {
    1.0f,
};
#endif

/* YXZ and ZYX Euler extraction: clamp bounds, the arcsine polynomial coefficient and addend of each Horner step, half pi and the sine tolerance (each second word is read through the first one's address); then the vector-normalize, determinant-tolerance and affine units. */
float k_yxzExtractionClampAndZero = 1.0f;
float k_yxzExtractionClampMinimum = -1.0f;
float k_yxzExtractionPolynomialCoefficientsHigh = -0.0116805276f;
float k_yxzExtractionPolynomialCoefficientsHighAddend = 0.0308918804f;
float k_yxzExtractionPolynomialCoefficientsMiddle = 0.0501743034f;
float k_yxzExtractionPolynomialCoefficientsMiddleAddend = 0.0889789909f;
float k_yxzExtractionPolynomialCoefficientsLow = 0.214598805f;
float k_yxzExtractionPolynomialCoefficientsLowAddend = 1.57079625f;
float k_yxzExtractionHalfPi = 1.57079637f;
float k_yxzExtractionSineTolerance = 9.99999975e-05f;
float k_zyxExtractionClampAndZero = 1.0f;
float k_zyxExtractionClampMinimum = -1.0f;
float k_zyxExtractionPolynomialCoefficientsHigh = -0.0116805276f;
float k_zyxExtractionPolynomialCoefficientsHighAddend = 0.0308918804f;
float k_zyxExtractionPolynomialCoefficientsMiddle = 0.0501743034f;
float k_zyxExtractionPolynomialCoefficientsMiddleAddend = 0.0889789909f;
float k_zyxExtractionPolynomialCoefficientsLow = 0.214598805f;
float k_zyxExtractionPolynomialCoefficientsLowAddend = 1.57079625f;
float k_zyxExtractionHalfPi = 1.57079637f;
float k_xmathNormalizeXUnit = 1.0f;
float k_xmathNormalizeYUnit = 1.0f;
float k_xmathMatrixDeterminantTolerance = 9.99999975e-05f;
float k_xmathAffineMatrixUnit = 1.0f;






#if defined(VERSION_US_REV1)

const float k_xmathUnit[1] = {
    1.0f,
};

#endif

#if !(defined(VERSION_US_REV1))
const float k_xmathEvaluatereciprocalsquarerootUnit[1] = {
    1.0f,
};
#endif



/* Keep the original four-byte constant-pool alignment; the linked coefficient
 * arrays themselves remain eight-byte aligned at their ROM addresses. */



#if defined(VERSION_US_REV1)
const float k_xmathEvaluatereciprocalsquarerootUnit[1] = {
    1.0f,
};

#endif
















/* Retained data for this translation unit. */

#if defined(VERSION_US_REV1)
const float k_XmathSplitdoubleexponentHalfPiWords[1] = {
    1.5707964f,
};
#endif
#if defined(VERSION_US_REV1)
const float k_xmathSplitdoubleexponentHalfPiCopy[1] = {
    1.5707964f,
};
#endif
#if defined(VERSION_US_REV1)
const double k_xmathSplitdoubleexponentPolynomialDoubles[5] = {
    0.007812505457518838, 2.648880056980157e-16, 3.90505195515418e-11, 1.3156112606732471e-08,
    0.0078124599427304665,
};
#endif
#if defined(VERSION_US_REV1)
const float k_xmathSplitdoubleexponentSigns[2] = {
    1.0f, -1.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float k_xmathSubtractanglescenteredRangeFloats[8] = {
    3.1415927f, 25.132744f, -25.132744f, 2.392699f, -0.0f, 6.283186f, 6.283186f, 3.1415927f,
};
#endif
#if defined(VERSION_US_REV1)
const float k_xmathSubtractanglescenteredUnit[1] = {
    1.0f,
};
#endif
#if defined(VERSION_US_REV1)
const float k_vectorIntersectPlaneUnitScales[6] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};
#endif
const f64 k_xmathFloorIntegralLimit = 4503599627370496.0;
const f64 k_xmathFloorSignBoundary = 0.0;
const f64 k_xmathFloorIntegralBias = 1.0;
const f64 k_xmathCeilIntegralLimit = 4503599627370496.0;
const f64 k_xmathCeilSignBoundary = 0.0;
const f64 k_xmathCeilIntegralBias = 1.0;
const f64 k_xmathCeilRoundUpUnit = 1.0;
const f64 k_xmathFractionIntegralLimit = 4503599627370496.0;
const f64 k_xmathFractionSignBoundary = 0.0;
const f64 k_xmathFractionIntegralBias = 1.0;
double k_xmathNaturalLogToDecimalScale = 0.4342944920063018;
double k_xmathExponentialUpperLimit = -2.7105049465376212e-20;
double k_xmathExponentialLowerLimit = 2.7105049465376212e-20;
double k_xmathExponentialInitialResult = 1.0;
double k_xmathExponentialToBinaryScale = 1.4426950216293335;
double k_xmathExponentialRoundingAndDenominatorConstant = 0.5;
double k_xmathExponentialReductionLeadingTerm = 0.693359375;
double k_xmathExponentialReductionTrailingTerm = 0.00021219444170128557;
double k_xmathExponentialNumeratorCubicCoefficient = 1.652032915444579e-05;
double k_xmathExponentialNumeratorLinearCoefficient = 0.006943599786609411;
double k_xmathExponentialDenominatorQuadraticCoefficient = 0.00049586285604164;
double k_xmathExponentialDenominatorLinearCoefficient = 0.0555538684129715;
double k_xmathExponentialNumeratorConstant = 0.25;
#if !defined(VERSION_US_REV1)
double k_xmathExponentSpecialValue = 0.0;
float k_xmathCosinePhaseOffset = 1.57079637f;
float k_xmathTangentCosinePhaseOffset = 1.57079637f;
float k_xmathArcTangentReductionUnit = 1.0f;
float k_xmathArcTangentPolynomialLeadingCoefficient = -0.00405405788f;
#endif

#if !defined(VERSION_US_REV1)
/* Arctangent and arcsine polynomial coefficient and addend of each Horner step (each second word is read through the first one's address), the arctangent quarter-pi offset and the arcsine/arccosine clamps. */
float k_xmathArcTangentCoefficientPairHigh = 0.0218612291f;
float k_xmathArcTangentCoefficientPairHighAddend = 0.055909887f;
float k_xmathArcTangentCoefficientPairMiddle = 0.0964200422f;
float k_xmathArcTangentCoefficientPairMiddleAddend = 0.139085338f;
float k_xmathArcTangentCoefficientPairLow = 0.199465364f;
float k_xmathArcTangentCoefficientPairLowAddend = 0.333298564f;
float k_xmathArcTangentCoefficientAndOffset = 0.999999344f;
float k_xmathArcTangentQuarterPi = 0.785398185f;
float k_xmathArcSineClampConstants = 1.0f;
float k_xmathArcSineClampMinimum = -1.0f;
float k_xmathArcSineCoefficientPairHigh = -0.0116805276f;
float k_xmathArcSineCoefficientPairHighAddend = 0.0308918804f;
float k_xmathArcSineCoefficientPairMiddle = 0.0501743034f;
float k_xmathArcSineCoefficientPairMiddleAddend = 0.0889789909f;
float k_xmathArcSineCoefficientPairLow = 0.214598805f;
float k_xmathArcSineCoefficientPairLowAddend = 1.57079625f;
float k_xmathArcSineResultConstants = 1.57079637f;
float k_xmathArcCosineUpperClamp = 1.0f;
float k_xmathArcCosineLowerClamp = -1.0f;
#endif

/* Arccosine polynomial coefficient and addend of each Horner step, its offset and half pi, and the positive-angle wrap threshold. */
float k_xmathArcCosineCoefficientPairHigh = 0.0308918804f;
float k_xmathArcCosineCoefficientPairHighAddend = 0.0501743034f;
float k_xmathArcCosineCoefficientPairLow = 0.0889789909f;
float k_xmathArcCosineCoefficientPairLowAddend = 0.214598805f;
float k_xmathArcCosineCoefficientAndOffset = 1.57079625f;
float k_xmathArcCosineHalfPi = 1.57079637f;
float k_xmathPositiveAngleModuloThreshold = 25.1327438f;

#if defined(VERSION_US) || defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X)
/* Plane-intersection tolerances and the identity, rotation and axis-angle units. */
float k_xmathPlaneDenominatorUpperTolerance = 0.00100000005f;
float k_xmathPlaneDenominatorLowerTolerance = -0.00100000005f;
float k_xmathPlaneParallelFraction = 0.5f;
float k_xmathIdentityMatrixUnit = 1.0f;
float k_xmathRotationResetUnit = 1.0f;
float k_xmathPitchRotationUnit = 1.0f;
float k_xmathYawRotationUnit = 1.0f;
float k_xmathRollRotationUnit = 1.0f;
float k_xmathAxisAngleUnit = 1.0f;
#endif

#if defined(VERSION_US) || defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X)
/* Angle wrap periods, thresholds and offsets, vector-angle and plane tolerances, and the rotation units read by the angle helpers. */
double k_xmathPositiveAnglePeriodDouble = 6.2831859588623047;
f32 k_xmathPositiveAngleWrapConstants[2] = { 6.28318596f, 6.28318596f };
float k_xmathAngleCenterOffset = 3.14159274f;
float k_xmathCenteredAngleUpperThreshold = 25.1327438f;
float k_xmathCenteredAngleLowerThreshold = -25.1327438f;
double k_xmathCenteredAnglePeriodDouble = 6.2831859588623047;
float k_xmathCenteredAngleUpperLimit = 6.28318596f;
float k_xmathCenteredAnglePeriod = 6.28318596f;
float k_xmathCenteredAngleOffset = 3.14159274f;
float k_xmathVectorAngleCenterOffset = 3.14159274f;
float k_xmathVectorAngleUpperThreshold = 25.1327438f;
float k_xmathVectorAngleLowerThreshold = -25.1327438f;
double k_xmathVectorAnglePeriodDouble = 6.2831859588623047;
f32 k_xmathVectorAngleWrapConstants[2] = { 6.28318596f, 6.28318596f };
f32 k_xmathVectorAngleCenterResultOffset = 3.14159274f;
float k_xmathVectorNormalizeUnit = 1.0f;
#endif

/* Constants for decimal parsing, retained in their original data slots. */
double k_decimalInitialSign = 1.0;
double k_decimalInitialFraction = 0.0;
double k_decimalNegativeSign = -1.0;
double k_decimalInitialInteger = 0.0;
double k_decimalIntegerRadix = 10.0;
double k_decimalFractionZero = 0.0;
double k_decimalFractionRadix = 10.0;
double k_decimalInitialExponentSign = 1.0;
double k_decimalNegativeExponentSign = -1.0;
double k_decimalInitialExponent = 0.0;
double k_decimalExponentRadix = 10.0;
double k_decimalDirectExponentLimit = 30.0;
double k_decimalExponentLoopLimit = 0.0;
double k_decimalInitialExponentScale = 1.0;
double k_decimalExponentScaleRadix = 10.0;
double k_decimalPowerRadix = 10.0;
double k_decimalOverflowExponentLimit = 0.0;

/* ScaleDoubleExponent constants; the reference holds them at the fact addresses (v7). */
const f64 k_xmathScaleExponentOverflow = 1e999;
const f64 k_xmathScaleExponentUnit = 1.0;
const f64 k_xmathScaleExponentDenormalUnit = 1.0;
/* US-rev1 angle wrap and plane intersection constants (v7). */
#if defined(VERSION_US_REV1)
double k_xmathPositiveAnglePeriodDouble = 6.2831859588623047;
f32 k_xmathPositiveAngleWrapConstants[2] = { 6.28318596f, 6.28318596f };
float k_xmathAngleCenterOffset = 3.14159274f;
float k_xmathCenteredAngleUpperThreshold = 25.1327438f;
float k_xmathCenteredAngleLowerThreshold = -25.1327438f;
double k_xmathCenteredAnglePeriodDouble = 6.2831859588623047;
float k_xmathCenteredAngleUpperLimit = 6.28318596f;
float k_xmathCenteredAnglePeriod = 6.28318596f;
float k_xmathCenteredAngleOffset = 3.14159274f;
float k_xmathPlaneDenominatorUpperTolerance = 0.00100000005f;
float k_xmathPlaneDenominatorLowerTolerance = -0.00100000005f;
float k_xmathPlaneParallelFraction = 0.5f;
#endif
