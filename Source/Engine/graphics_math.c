#include "Rsp/random_direction_and_affine_math.h"
#include "Common/pooled_floats.h"
#include "Common/aiprofile.h"

#include "Engine/gregion.h"
#include "Data/data_address_symbols.h"
#include "Engine/graphics_math.h"

/* GRAPHU64_PACKFIXEDMATRIX.CPP */

/**
 * Transforms an axis-aligned box by a matrix.
 *
 * @behavior Starts the new minimum and maximum at the matrix translation and, for every matrix entry, adds the smaller of its products with the old minimum and maximum to the new minimum and the larger to the new maximum.
 * @param m Transform matrix.
 * @param box Source box.
 * @param out Receives the bounds of the transformed box.
 */
void Graphu64_TransformBoundingBox(f32 m[4][4], ModelBoundingBox *box, ModelBoundingBox *out) {
    f32 min[3];
    f32 max[3];
    f32 newMin[3];
    f32 newMax[3];
    f32 a;
    f32 b;
    s32 i;
    s32 j;

    min[0] = box->min[0];
    min[1] = box->min[1];
    min[2] = box->min[2];
    max[0] = box->max[0];
    max[1] = box->max[1];
    max[2] = box->max[2];
    newMin[0] = newMax[0] = m[3][0];
    newMin[1] = newMax[1] = m[3][1];
    newMin[2] = newMax[2] = m[3][2];
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            a = m[j][i] * min[j];
            b = m[j][i] * max[j];
            if (a < b) {
                newMin[i] += a;
                newMax[i] += b;
            } else {
                newMin[i] += b;
                newMax[i] += a;
            }
        }
    }
    out->min[0] = newMin[0];
    out->min[1] = newMin[1];
    out->min[2] = newMin[2];
    out->max[0] = newMax[0];
    out->max[1] = newMax[1];
    out->max[2] = newMax[2];
}

/**
 * Invert a row-major affine 4x4 transform, copying singular inputs unchanged.
 *
 * @name CMtxF__Invert
 * @param out Destination for the 16-float inverse; it must not overlap `m`.
 * @param m Source matrix stored as four contiguous rows. Its last column is
 *          (0, 0, 0, 1), its final row holds translation, and it transforms
 *          row vectors.
 *
 * Computes the determinant and adjugate of the upper-left 3x3 linear block,
 * scales them by the reciprocal determinant, then derives the inverse
 * translation as -translation * inverse_linear. If the determinant is exactly
 * zero, all 16 source elements are copied to `out` instead.
 *
 * Game role: Callers invert model or camera transforms so positions can be
 * moved from world space into object-local or view space for spatial and
 * rendering calculations.
 *
 * @behavior Writes the inverse of the affine matrix, or a copy of the source when its linear block has a zero determinant.
 */
void Graphu64_InvertAffineMatrix(f32 *out, f32 *m) {
    f32 determinant;
    f32 reciprocalDeterminant;
    f32 m01TimesM22;
    f32 m00TimesM12;
    f32 inverseTranslationZNumeratorPartial;
    f32 affineHomogeneousOne;

    determinant = m[0] * m[5] * m[10]
                - m[0] * m[9] * m[6]
                - m[4] * m[1] * m[10]
                + m[4] * m[9] * m[2]
                + m[8] * m[1] * m[6]
                - m[8] * m[5] * m[2];

    if (determinant == 0.0f) {
        out[0] = m[0];
        out[1] = m[1];
        out[2] = m[2];
        out[3] = m[3];
        out[4] = m[4];
        out[5] = m[5];
        out[6] = m[6];
        out[7] = m[7];
        out[8] = m[8];
        out[9] = m[9];
        out[10] = m[10];
        out[11] = m[11];
        out[12] = m[12];
        out[13] = m[13];
        out[14] = m[14];
        out[15] = m[15];
        return;
    }

    affineHomogeneousOne = g_directionMatrixUnitConstants_de[0].x;
    reciprocalDeterminant = affineHomogeneousOne / determinant;
    out[0] = (m[5] * m[10] - m[9] * m[6]) * reciprocalDeterminant;
    m01TimesM22 = m[1] * m[10];
    out[1] = (m[9] * m[2] - m01TimesM22) * reciprocalDeterminant;
    out[2] = (m[1] * m[6] - m[5] * m[2]) * reciprocalDeterminant;
    out[3] = 0.0f;
    out[4] = (-m[4] * m[10] + m[8] * m[6]) * reciprocalDeterminant;
    out[5] = (m[0] * m[10] - m[8] * m[2]) * reciprocalDeterminant;
    m00TimesM12 = m[0] * m[6];
    out[6] = (m[4] * m[2] - m00TimesM12) * reciprocalDeterminant;
    out[7] = 0.0f;
    out[8] = -(-m[4] * m[9] + m[8] * m[5]) * reciprocalDeterminant;
    out[9] = (-m[0] * m[9] + m[8] * m[1]) * reciprocalDeterminant;
    out[10] = -(-m[0] * m[5] + m[4] * m[1]) * reciprocalDeterminant;
    out[11] = 0.0f;
    out[12] = (-m[4] * m[9] * m[14]
             + m[4] * m[10] * m[13]
             + m[8] * m[5] * m[14]
             - m[8] * m[6] * m[13]
             - m[12] * m[5] * m[10]
             + m[12] * m[9] * m[6]) * reciprocalDeterminant;
    out[13] = (m[0] * m[9] * m[14]
             - m[0] * m[10] * m[13]
             - m[8] * m[1] * m[14]
             + m[8] * m[2] * m[13]
             + m[12] * m[1] * m[10]
             - m[12] * m[9] * m[2]) * reciprocalDeterminant;
    inverseTranslationZNumeratorPartial = m[0] * m[5] * m[14]
                                        - m[0] * m[6] * m[13]
                                        - m[4] * m[1] * m[14]
                                        + m[4] * m[2] * m[13]
                                        + m[12] * m[1] * m[6];
    out[14] = (m[12] * m[5] * m[2] - inverseTranslationZNumeratorPartial) * reciprocalDeterminant;
    out[15] = affineHomogeneousOne;
}

/**
 * Builds a look-at view matrix.
 *
 * @behavior The forward axis is the normalised direction from the target back to the eye, the right axis is the normalised cross product of up and forward, and the true up axis is their normalised cross product. Each is written as a matrix column with the negated eye projections as the translation row. A forward or right axis that is too short falls back to the x axis.
 * @param mtx Receives the view matrix.
 * @param eye Eye position.
 * @param target Point looked at.
 * @param up Up vector.
 */
void Graphu64_ComputeViewMatrix(MatrixF *mtx, CVector3 *eye, CVector3 *target, CVector3 *up) {
    CVector3 upward;
    CVector3 forward;
    CVector3 right;
    f32 length;

    Graphu64_SubtractVectors(&forward, target, eye);
    length = Gu_Sqrtf(forward.x * forward.x + forward.y * forward.y + forward.z * forward.z);
    if (0.001f < length) {
        length = -1.0f / length;
        forward.x *= length;
        forward.y *= length;
        forward.z *= length;
    } else {
        forward.x = 1.0f;
        forward.y = 0.0f;
        forward.z = 0.0f;
    }

    Graphu64_CrossVectors(&right, up, &forward);
    length = Gu_Sqrtf(right.x * right.x + right.y * right.y + right.z * right.z);
    if (0.001f < length) {
        length = 1.0f / length;
        right.x *= length;
        right.y *= length;
        right.z *= length;
    } else {
        right.x = 1.0f;
        right.y = 0.0f;
        right.z = 0.0f;
    }

    Graphu64_CrossVectors(&upward, &forward, &right);
    length = 1.0f / Gu_Sqrtf(upward.x * upward.x + upward.y * upward.y + upward.z * upward.z);
    upward.x *= length;
    upward.y *= length;
    upward.z *= length;

    mtx->m[0][0] = right.x;
    mtx->m[1][0] = right.y;
    mtx->m[2][0] = right.z;
    mtx->m[3][0] = -(eye->x * right.x + eye->y * right.y + eye->z * right.z);
    mtx->m[0][1] = upward.x;
    mtx->m[1][1] = upward.y;
    mtx->m[2][1] = upward.z;
    mtx->m[3][1] = -(eye->x * upward.x + eye->y * upward.y + eye->z * upward.z);
    mtx->m[0][2] = forward.x;
    mtx->m[1][2] = forward.y;
    mtx->m[2][2] = forward.z;
    mtx->m[3][2] = -(eye->x * forward.x + eye->y * forward.y + eye->z * forward.z);
    mtx->m[0][3] = 0.0f;
    mtx->m[1][3] = 0.0f;
    mtx->m[2][3] = 0.0f;
    mtx->m[3][3] = 1.0f;
}

/**
 * Multiplies two affine 4x4 matrices.
 *
 * @behavior Writes the product of the upper 3x3 blocks, adds the left translation transformed by the right matrix to the right translation, and sets the last column to 0, 0, 0 and the homogeneous scale.
 * @param out Receives the product.
 * @param left Left matrix.
 * @param right Right matrix.
 */
void Graphu64_MultiplyAffineMatrices(f32 *out, f32 *left, f32 *right)
{
    out[(0) * 4 + (0)] = (left[(0) * 4] * right[(0)]) + (left[(0) * 4 + 1] * right[4 + (0)]) + (left[(0) * 4 + 2] * right[8 + (0)]);
    out[(0) * 4 + (1)] = (left[(0) * 4] * right[(1)]) + (left[(0) * 4 + 1] * right[4 + (1)]) + (left[(0) * 4 + 2] * right[8 + (1)]);
    out[(0) * 4 + (2)] = (left[(0) * 4] * right[(2)]) + (left[(0) * 4 + 1] * right[4 + (2)]) + (left[(0) * 4 + 2] * right[8 + (2)]);
    out[(1) * 4 + (0)] = (left[(1) * 4] * right[(0)]) + (left[(1) * 4 + 1] * right[4 + (0)]) + (left[(1) * 4 + 2] * right[8 + (0)]);
    out[(1) * 4 + (1)] = (left[(1) * 4] * right[(1)]) + (left[(1) * 4 + 1] * right[4 + (1)]) + (left[(1) * 4 + 2] * right[8 + (1)]);
    out[(1) * 4 + (2)] = (left[(1) * 4] * right[(2)]) + (left[(1) * 4 + 1] * right[4 + (2)]) + (left[(1) * 4 + 2] * right[8 + (2)]);
    out[(2) * 4 + (0)] = (left[(2) * 4] * right[(0)]) + (left[(2) * 4 + 1] * right[4 + (0)]) + (left[(2) * 4 + 2] * right[8 + (0)]);
    out[(2) * 4 + (1)] = (left[(2) * 4] * right[(1)]) + (left[(2) * 4 + 1] * right[4 + (1)]) + (left[(2) * 4 + 2] * right[8 + (1)]);
    out[(2) * 4 + (2)] = (left[(2) * 4] * right[(2)]) + (left[(2) * 4 + 1] * right[4 + (2)]) + (left[(2) * 4 + 2] * right[8 + (2)]);
    out[12] = (left[12] * right[0]) + (left[13] * right[4]) +
              (left[14] * right[8]) + right[12];
    out[13] = (left[12] * right[1]) + (left[13] * right[5]) +
              (left[14] * right[9]) + right[13];
    out[14] = (left[12] * right[2]) + (left[13] * right[6]) +
              (left[14] * right[10]) + right[14];
    out[3] = out[7] = out[11] = 0.0f;
    out[15] = g_matrixUnpackHomogeneousScale;
}
/**
 * Multiplies two full 4x4 matrices.
 *
 * @behavior Writes all 16 entries of the product, each the sum of a row of the left matrix times a column of the right matrix.
 * @param out Receives the product.
 * @param left Left matrix.
 * @param right Right matrix.
 */
void Graphu64_MultiplyMatrices(f32 *out, f32 *left, f32 *right)
{
    out[(0) * 4 + (0)] = (left[(0) * 4] * right[(0)]) + (left[(0) * 4 + 1] * right[4 + (0)]) + (left[(0) * 4 + 2] * right[8 + (0)]) + (left[(0) * 4 + 3] * right[12 + (0)]);
    out[(0) * 4 + (1)] = (left[(0) * 4] * right[(1)]) + (left[(0) * 4 + 1] * right[4 + (1)]) + (left[(0) * 4 + 2] * right[8 + (1)]) + (left[(0) * 4 + 3] * right[12 + (1)]);
    out[(0) * 4 + (2)] = (left[(0) * 4] * right[(2)]) + (left[(0) * 4 + 1] * right[4 + (2)]) + (left[(0) * 4 + 2] * right[8 + (2)]) + (left[(0) * 4 + 3] * right[12 + (2)]);
    out[(0) * 4 + (3)] = (left[(0) * 4] * right[(3)]) + (left[(0) * 4 + 1] * right[4 + (3)]) + (left[(0) * 4 + 2] * right[8 + (3)]) + (left[(0) * 4 + 3] * right[12 + (3)]);
    out[(1) * 4 + (0)] = (left[(1) * 4] * right[(0)]) + (left[(1) * 4 + 1] * right[4 + (0)]) + (left[(1) * 4 + 2] * right[8 + (0)]) + (left[(1) * 4 + 3] * right[12 + (0)]);
    out[(1) * 4 + (1)] = (left[(1) * 4] * right[(1)]) + (left[(1) * 4 + 1] * right[4 + (1)]) + (left[(1) * 4 + 2] * right[8 + (1)]) + (left[(1) * 4 + 3] * right[12 + (1)]);
    out[(1) * 4 + (2)] = (left[(1) * 4] * right[(2)]) + (left[(1) * 4 + 1] * right[4 + (2)]) + (left[(1) * 4 + 2] * right[8 + (2)]) + (left[(1) * 4 + 3] * right[12 + (2)]);
    out[(1) * 4 + (3)] = (left[(1) * 4] * right[(3)]) + (left[(1) * 4 + 1] * right[4 + (3)]) + (left[(1) * 4 + 2] * right[8 + (3)]) + (left[(1) * 4 + 3] * right[12 + (3)]);
    out[(2) * 4 + (0)] = (left[(2) * 4] * right[(0)]) + (left[(2) * 4 + 1] * right[4 + (0)]) + (left[(2) * 4 + 2] * right[8 + (0)]) + (left[(2) * 4 + 3] * right[12 + (0)]);
    out[(2) * 4 + (1)] = (left[(2) * 4] * right[(1)]) + (left[(2) * 4 + 1] * right[4 + (1)]) + (left[(2) * 4 + 2] * right[8 + (1)]) + (left[(2) * 4 + 3] * right[12 + (1)]);
    out[(2) * 4 + (2)] = (left[(2) * 4] * right[(2)]) + (left[(2) * 4 + 1] * right[4 + (2)]) + (left[(2) * 4 + 2] * right[8 + (2)]) + (left[(2) * 4 + 3] * right[12 + (2)]);
    out[(2) * 4 + (3)] = (left[(2) * 4] * right[(3)]) + (left[(2) * 4 + 1] * right[4 + (3)]) + (left[(2) * 4 + 2] * right[8 + (3)]) + (left[(2) * 4 + 3] * right[12 + (3)]);
    out[(3) * 4 + (0)] = (left[(3) * 4] * right[(0)]) + (left[(3) * 4 + 1] * right[4 + (0)]) + (left[(3) * 4 + 2] * right[8 + (0)]) + (left[(3) * 4 + 3] * right[12 + (0)]);
    out[(3) * 4 + (1)] = (left[(3) * 4] * right[(1)]) + (left[(3) * 4 + 1] * right[4 + (1)]) + (left[(3) * 4 + 2] * right[8 + (1)]) + (left[(3) * 4 + 3] * right[12 + (1)]);
    out[(3) * 4 + (2)] = (left[(3) * 4] * right[(2)]) + (left[(3) * 4 + 1] * right[4 + (2)]) + (left[(3) * 4 + 2] * right[8 + (2)]) + (left[(3) * 4 + 3] * right[12 + (2)]);
    out[(3) * 4 + (3)] = (left[(3) * 4] * right[(3)]) + (left[(3) * 4 + 1] * right[4 + (3)]) + (left[(3) * 4 + 2] * right[8 + (3)]) + (left[(3) * 4 + 3] * right[12 + (3)]);
}

/* Converts a float matrix element to its 16.16 fixed-point word; values past the threshold constant wrap into the sign bit. */
#define GRAPHU64_FLOAT_TO_FIXED(word, element, constants) \
    do { \
        f32 scaled = (element) * (constants)[0]; \
        if (!((constants)[1] <= scaled)) { \
            (word) = (s32)scaled; \
        } else { \
            (word) = (s32)(scaled - (constants)[1]); \
            (word) |= SIGN_BIT_32; \
        } \
    } while (0)

/* The same conversion, stepping the output pointers once the element is scaled. */
#define GRAPHU64_FLOAT_TO_FIXED_AFTER(word, element, constants, step) \
    do { \
        f32 scaled = (element) * (constants)[0]; \
        step; \
        if (!((constants)[1] <= scaled)) { \
            (word) = (s32)scaled; \
        } else { \
            (word) = (s32)(scaled - (constants)[1]); \
            (word) |= SIGN_BIT_32; \
        } \
    } while (0)

/* Port hazard (FPU conversion UB / FE_INVALID): direct float-to-fixed (s32) conversions can
 * trap on out-of-range or NaN inputs under unmasked guest FP exceptions on native targets;
 * ports guard these with bit-level IEEE-754 conversion. Kept verbatim for 100% ROM matching. */
/**
 * Packs a float matrix into the split 16.16 fixed-point form.
 *
 * @behavior Converts the 16 matrix elements two at a time. Each pair of 16.16 words is written as its integer halves in the upper words and its fraction halves in the lower words. Elements past the conversion threshold wrap into the sign bit.
 * @hazard Direct float to s32 conversions can trap on out-of-range or NaN inputs under unmasked FP exceptions on a native host. The conversion is kept as written to match the ROM.
 * @param src Float matrix, 16 elements.
 * @param dst Receives the packed matrix.
 */
void GraphU64_PackFixedMatrix(f32 *src, FixedPointMatrix *dst) {
    u32 *upper = dst->upper;
    u32 *lower = dst->lower;
    f32 value;
    s32 a;
    s32 b;
    value = (src[(0) * 2]) * (g_fullFixedMatrixElement0ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement0ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_fullFixedMatrixElement0ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[(0) * 2 + 1]) * (g_fullFixedMatrixElement1ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement1ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_fullFixedMatrixElement1ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;
    value = (src[(1) * 2]) * (g_fullFixedMatrixElement2ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement2ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_fullFixedMatrixElement2ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[(1) * 2 + 1]) * (g_fullFixedMatrixElement3ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement3ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_fullFixedMatrixElement3ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;
    value = (src[(2) * 2]) * (g_fullFixedMatrixElement4ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement4ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_fullFixedMatrixElement4ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[(2) * 2 + 1]) * (g_fullFixedMatrixElement5ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement5ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_fullFixedMatrixElement5ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;
    value = (src[(3) * 2]) * (g_fullFixedMatrixElement6ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement6ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_fullFixedMatrixElement6ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[(3) * 2 + 1]) * (g_fullFixedMatrixElement7ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement7ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_fullFixedMatrixElement7ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;
    value = (src[(4) * 2]) * (g_fullFixedMatrixElement8ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement8ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_fullFixedMatrixElement8ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[(4) * 2 + 1]) * (g_fullFixedMatrixElement9ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement9ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_fullFixedMatrixElement9ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;
    value = (src[(5) * 2]) * (g_fullFixedMatrixElement10ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement10ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_fullFixedMatrixElement10ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[(5) * 2 + 1]) * (g_fullFixedMatrixElement11ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement11ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_fullFixedMatrixElement11ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;
    value = (src[(6) * 2]) * (g_fullFixedMatrixElement12ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement12ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_fullFixedMatrixElement12ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[(6) * 2 + 1]) * (g_fullFixedMatrixElement13ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement13ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_fullFixedMatrixElement13ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;
    value = (src[(7) * 2]) * (g_fullFixedMatrixElement14ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement14ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_fullFixedMatrixElement14ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[(7) * 2 + 1]) * (g_fullFixedMatrixElement15ConversionConstants);
    if (!(*(&(g_fullFixedMatrixElement15ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_fullFixedMatrixElement15ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;
}

/* Port hazard (FPU conversion UB / FE_INVALID): scaled matrix float-to-fixed (s32) conversions
 * can trap on out-of-range or NaN inputs under unmasked guest FP exceptions on native targets;
 * ports guard these with bit-level IEEE-754 conversion. Kept verbatim for 100% ROM matching. */
/**
 * Converts an affine float matrix to the split 16.16 fixed-point form.
 *
 * @behavior Converts the matrix elements in pairs. Each pair of 16.16 words is written as its integer halves in the upper words and its fraction halves in the lower words. Elements past the conversion threshold wrap into the sign bit.
 * @hazard Direct float to s32 conversions can trap on out-of-range or NaN inputs under unmasked FP exceptions on a native host. The conversion is kept as written to match the ROM.
 * @param src Float matrix.
 * @param dst Receives the fixed-point matrix.
 */
void Graphu64_ConvertMatrixToFixed(f32 *src, FixedPointMatrix *dst) {
    u32 *upper = dst->upper;
    u32 *lower = dst->lower;
    f32 value;
    s32 a;
    s32 b;
    value = (src[0]) * (g_affineFixedMatrixElement0ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement0ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_affineFixedMatrixElement0ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[1]) * (g_affineFixedMatrixElement1ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement1ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_affineFixedMatrixElement1ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;

    value = (src[2]) * (g_affineFixedMatrixElement2ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement2ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_affineFixedMatrixElement2ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    *upper = a & 0xFFFF0000;
    *lower = a << 16;
    upper++;
    lower++;

    value = (src[4]) * (g_affineFixedMatrixElement4ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement4ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_affineFixedMatrixElement4ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[5]) * (g_affineFixedMatrixElement5ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement5ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_affineFixedMatrixElement5ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;

    value = (src[6]) * (g_affineFixedMatrixElement6ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement6ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_affineFixedMatrixElement6ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    *upper = a & 0xFFFF0000;
    *lower = a << 16;
    upper++;
    lower++;

    value = (src[8]) * (g_affineFixedMatrixElement8ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement8ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_affineFixedMatrixElement8ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[9]) * (g_affineFixedMatrixElement9ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement9ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_affineFixedMatrixElement9ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;

    value = (src[10]) * (g_affineFixedMatrixElement10ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement10ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_affineFixedMatrixElement10ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    *upper = a & 0xFFFF0000;
    *lower = a << 16;
    upper++;
    lower++;

    value = (src[12]) * (g_affineFixedMatrixElement12ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement12ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_affineFixedMatrixElement12ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    value = (src[13]) * (g_affineFixedMatrixElement13ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement13ConversionConstants) + 1) <= value)) { (b) = (s32)value;
    } else { (b) = (s32)(value - *(&(g_affineFixedMatrixElement13ConversionConstants) + 1));
    (b) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | ((u32)b >> 16);
    *lower = (a << 16) | (b & 0xFFFF);
    upper++;
    lower++;

    value = (src[14]) * (g_affineFixedMatrixElement14ConversionConstants);
    if (!(*(&(g_affineFixedMatrixElement14ConversionConstants) + 1) <= value)) { (a) = (s32)value;
    } else { (a) = (s32)(value - *(&(g_affineFixedMatrixElement14ConversionConstants) + 1));
    (a) |= 0x80000000;
    };
    *upper = (a & 0xFFFF0000) | 1;
    *lower = a << 16;
}

/**
 * Unpacks a split 16.16 fixed-point matrix into floats.
 *
 * @behavior Joins the integer and fraction halves of each element pair and scales every element by the unpack scale.
 * @param dst Receives the float matrix.
 * @param src Packed fixed-point matrix.
 */
void Graphu64_UnpackFixedMatrix(f32 *dst, FixedPointMatrix *src) {
    u32 upper;
    u32 lower;
    f32 scale = g_quaternionMatrixUnitScale;

    upper = src->upper[0];
    lower = src->lower[0];
    dst[(0) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(0) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[1];
    lower = src->lower[1];
    dst[(1) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(1) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[2];
    lower = src->lower[2];
    dst[(2) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(2) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[3];
    lower = src->lower[3];
    dst[(3) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(3) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[4];
    lower = src->lower[4];
    dst[(4) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(4) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[5];
    lower = src->lower[5];
    dst[(5) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(5) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[6];
    lower = src->lower[6];
    dst[(6) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(6) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[7];
    lower = src->lower[7];
    dst[(7) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(7) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
}

/* Unpacks a fixed-point 4x4 matrix held as separate integer and fraction halves into floats scaled by g_quaternionInterpolationUnitScale, zeroing the fourth column and setting the last element to g_matrixAndSlerpUnitConstants[0]. */

/**
 * Unpacks a fixed-point matrix into floats for the lighting code.
 *
 * @behavior Joins the integer and fraction halves of each element pair, scales every element by the interpolation unit scale, and zeroes the fourth column.
 * @param dst Receives the float matrix.
 * @param src Packed fixed-point matrix.
 */
void Graphu64_ConvertMatrixToFloat(f32 *dst, FixedPointMatrix *src) {
    u32 upper;
    u32 lower;
    f32 scale = g_quaternionInterpolationUnitScale;
    upper = src->upper[0];
    lower = src->lower[0];
    dst[(0) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(0) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[1];
    lower = src->lower[1];
    dst[(1) * 2] = (f32)(s32)(upper | (lower >> 16)) * scale;
    dst[(1) * 2 + 1] = 0.0f;
    upper = src->upper[2];
    lower = src->lower[2];
    dst[(2) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(2) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[3];
    lower = src->lower[3];
    dst[(3) * 2] = (f32)(s32)(upper | (lower >> 16)) * scale;
    dst[(3) * 2 + 1] = 0.0f;
    upper = src->upper[4];
    lower = src->lower[4];
    dst[(4) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(4) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    upper = src->upper[5];
    lower = src->lower[5];
    dst[(5) * 2] = (f32)(s32)(upper | (lower >> 16)) * scale;
    dst[(5) * 2 + 1] = 0.0f;
    upper = src->upper[6];
    lower = src->lower[6];
    dst[(6) * 2] = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
    dst[(6) * 2 + 1] = (f32)(s32)((upper << 16) | (lower & 0xFFFF)) * scale;
    {
        f32 last;
        upper = src->upper[7];
        lower = src->lower[7];
        last = (f32)(s32)((upper & 0xFFFF0000) | (lower >> 16)) * scale;
        dst[15] = g_matrixAndSlerpUnitConstants[0];
        dst[14] = last;
    }
}

/**
 * Interpolates between two quaternions along the arc.
 *
 * @behavior Uses the second quaternion or its negation, whichever has the larger dot product with the first, so the shorter arc is taken. It then blends the two by the sines of the angle between them. Quaternions with a zero sine give a copy of the first.
 * @param out Receives the interpolated quaternion.
 * @param amount Blend from 0 (first) to 1 (second).
 * @param a First quaternion.
 * @param b Second quaternion.
 */
void Graphu64_InterpolateQuaternionArc(CQuatern *out, f32 amount, CQuatern *a, CQuatern *b) {
    CQuatern negative;
    CQuatern *other;
    f32 dot;
    f32 negativeDot;
    f32 angle;
    f32 sine;
    f32 inverseSine;
    f32 scaleA;
    f32 scaleB;

    other = b;
    negative = *b;
    negative.x = -negative.x;
    negative.y = -negative.y;
    negative.z = -negative.z;
    negative.w = -negative.w;

    dot = (a->x * b->x) + (a->y * b->y) + (a->z * b->z) + (a->w * b->w);
    negativeDot = (a->x * negative.x) + (a->y * negative.y) +
                  (a->z * negative.z) + (a->w * negative.w);
    if (dot < negativeDot) {
        dot = negativeDot;
        other = &negative;
    }

    angle = Graphu64_ArcCos(dot);
    sine = Gu_Sinf(angle);
    if (sine == 0.0f) {
        *out = *a;
        return;
    }

    inverseSine = g_matrixAndSlerpUnitConstants[1] / sine;
    scaleA = Gu_Sinf((g_matrixAndSlerpUnitConstants[1] - amount) * angle) * inverseSine;
    scaleB = Gu_Sinf(amount * angle) * inverseSine;
    if (dot < negativeDot) {
        other = &negative;
    }

    out->x = (scaleA * a->x) + (scaleB * other->x);
    out->y = (scaleA * a->y) + (scaleB * other->y);
    out->z = (scaleA * a->z) + (scaleB * other->z);
    out->w = (scaleA * a->w) + (scaleB * other->w);
}

/**
 * Interpolates between two quaternions, falling back to a linear blend.
 *
 * @behavior Uses the second quaternion or its negation, whichever has the larger dot product with the first, so the shorter arc is taken. A dot product above the threshold blends linearly and renormalises. Otherwise it blends by the sines of the angle, and a zero sine gives a copy of the first.
 * @param out Receives the interpolated quaternion.
 * @param amount Blend from 0 (first) to 1 (second).
 * @param a First quaternion.
 * @param b Second quaternion.
 */
void Graphu64_InterpolateQuaternionWithLinearFallback(CQuatern *out, f32 amount, CQuatern *a, CQuatern *b) {
    CQuatern negative;
    CQuatern *other;
    f32 dot;
    f32 negativeDot;
    f32 angle;
    f32 sine;
    f32 inverseSine;
    f32 scaleA;
    f32 scaleB;

    other = b;
    negative = *b;
    negative.x = -negative.x;
    negative.y = -negative.y;
    negative.z = -negative.z;
    negative.w = -negative.w;

    dot = (a->x * b->x) + (a->y * b->y) + (a->z * b->z) + (a->w * b->w);
    negativeDot = (a->x * negative.x) + (a->y * negative.y) +
                  (a->z * negative.z) + (a->w * negative.w);
    if (dot < negativeDot) {
        dot = negativeDot;
        other = &negative;
    }

    if (g_quaternionInterpolationThresholdConstants < dot) {
        f32 magnitude;
        f32 scale;

        out->x = a->x + amount * (other->x - a->x);
        out->y = a->y + amount * (other->y - a->y);
        out->z = a->z + amount * (other->z - a->z);
        out->w = a->w + amount * (other->w - a->w);
        magnitude = Gu_Sqrtf((out->x * out->x) + (out->y * out->y) +
                                  (out->z * out->z) + (out->w * out->w));
        if (magnitude != 0.0f) {
            scale = k_quaternionInterpolationThresholdConstantsTail / magnitude;
            out->x *= scale;
            out->y *= scale;
            out->z *= scale;
            out->w *= scale;
        }
    } else {
        angle = Graphu64_ArcCos(dot);
        sine = Gu_Sinf(angle);
        if (sine == 0.0f) {
            *out = *a;
            return;
        }

        inverseSine = g_quaternionSlerpUnitScale / sine;
        scaleA = Gu_Sinf((g_quaternionSlerpUnitScale - amount) * angle) * inverseSine;
        scaleB = Gu_Sinf(amount * angle) * inverseSine;
        if (dot < negativeDot) {
            other = &negative;
        }

        out->x = (scaleA * a->x) + (scaleB * other->x);
        out->y = (scaleA * a->y) + (scaleB * other->y);
        out->z = (scaleA * a->z) + (scaleB * other->z);
        out->w = (scaleA * a->w) + (scaleB * other->w);
    }
}

/**
 * Blends a direction with a random direction.
 *
 * @behavior Draws a random vector with each component between -10000 and 9999 and normalises it. It normalises the input in place, then returns the input moved toward the random vector by the amount.
 * @param in Direction to scatter.
 * @param amount Weight of the random vector.
 * @return The blended direction.
 */
CVector3 Graphu64_BlendRandomDirection(CVector3 *in, f32 amount) {
    CVector3 random;
    CVector3 result;
    CVector3 *randomPtr;
    f32 randomMagnitude;
    f32 randomScale;
    f32 inputMagnitude;
    f32 inputScale;

    random.x = (f32)((Graphu64_NextRandom() % 20000) - 10000);
    random.y = (f32)((Graphu64_NextRandom() % 20000) - 10000);
    random.z = (f32)((Graphu64_NextRandom() % 20000) - 10000);
    randomPtr = &random;

    randomMagnitude = Gu_Sqrtf((randomPtr->x * randomPtr->x) +
                                    (randomPtr->y * randomPtr->y) +
                                    (randomPtr->z * randomPtr->z));
    if (randomMagnitude != 0.0f) {
        randomScale = g_randomDirectionNormalizeScale / randomMagnitude;
        randomPtr->x *= randomScale;
        randomPtr->y *= randomScale;
        randomPtr->z *= randomScale;
    }

    inputMagnitude = Gu_Sqrtf((in->x * in->x) +
                                   (in->y * in->y) +
                                   (in->z * in->z));
    if (inputMagnitude != 0.0f) {
        inputScale = g_inputDirectionNormalizeScale[0] / inputMagnitude;
        in->x *= inputScale;
        in->y *= inputScale;
        in->z *= inputScale;
    }

    result.x = in->x + amount * (randomPtr->x - in->x);
    result.y = in->y + amount * (randomPtr->y - in->y);
    result.z = in->z + amount * (randomPtr->z - in->z);
    return result;
}

/**
 * Blends a direction with a random value on the x axis.
 *
 * @behavior Draws a random x between -10000 and 9999, scaled, and keeps the input y and z as the random vector. It normalises the random vector and the input and returns the input moved toward the random vector by the amount.
 * @param in Direction to scatter.
 * @param amount Weight of the random vector.
 * @return The blended direction.
 */
CVector3 Graphu64_BlendRandomXDirection(CVector3 *in, f32 amount) {
    CVector3 random;
    CVector3 result;
    CVector3 *randomPtr;
    f32 randomMagnitude;
    f32 randomScale;
    f32 inputMagnitude;
    f32 inputScale;

    random.x = (f32)((Graphu64_NextRandom() % 20000) - 10000) *
               g_inputDirectionNormalizeScale[1];
    random.y = in->y;
    random.z = in->z;
    randomPtr = &random;

    randomMagnitude = Gu_Sqrtf((randomPtr->x * randomPtr->x) +
                                    (randomPtr->y * randomPtr->y) +
                                    (randomPtr->z * randomPtr->z));
    if (randomMagnitude != 0.0f) {
        randomScale = g_randomDirectionPairNormalizeConstants[0] / randomMagnitude;
        randomPtr->x *= randomScale;
        randomPtr->y *= randomScale;
        randomPtr->z *= randomScale;
    }

    inputMagnitude = Gu_Sqrtf((in->x * in->x) +
                                   (in->y * in->y) +
                                   (in->z * in->z));
    if (inputMagnitude != 0.0f) {
        inputScale = g_randomDirectionPairNormalizeConstants[1] / inputMagnitude;
        in->x *= inputScale;
        in->y *= inputScale;
        in->z *= inputScale;
    }

    result.x = in->x + amount * (randomPtr->x - in->x);
    result.y = in->y + amount * (randomPtr->y - in->y);
    result.z = in->z + amount * (randomPtr->z - in->z);
    return result;
}

/**
 * Blends a direction with a random value on the y axis.
 *
 * @behavior Draws a random y inside the y range and keeps the input x and z as the random vector. It normalises the random vector and the input and returns the input moved toward the random vector by the amount.
 * @param in Direction to scatter.
 * @param amount Weight of the random vector.
 * @return The blended direction.
 */
CVector3 Graphu64_BlendRandomYDirection(CVector3 *in, f32 amount) {
    CVector3 random;
    CVector3 result;
    CVector3 *randomPtr;
    f32 randomMagnitude;
    f32 randomScale;
    f32 inputMagnitude;
    f32 inputScale;

    random.x = in->x;
    random.y = ((f32)(Graphu64_NextRandom() % 20000) - g_randomDirectionYRangeConstants) * k_randomDirectionYRangeConstantsTail;
    random.z = in->z;
    randomPtr = &random;

    randomMagnitude = Gu_Sqrtf((randomPtr->x * randomPtr->x) +
                                    (randomPtr->y * randomPtr->y) +
                                    (randomPtr->z * randomPtr->z));
    if (randomMagnitude != 0.0f) {
        randomScale = g_randomDirectionRotationNormalizeConstants[0] / randomMagnitude;
        randomPtr->x *= randomScale;
        randomPtr->y *= randomScale;
        randomPtr->z *= randomScale;
    }

    inputMagnitude = Gu_Sqrtf((in->x * in->x) +
                                   (in->y * in->y) +
                                   (in->z * in->z));
    if (inputMagnitude != 0.0f) {
        inputScale = g_randomDirectionRotationNormalizeConstants[1] / inputMagnitude;
        in->x *= inputScale;
        in->y *= inputScale;
        in->z *= inputScale;
    }

    result.x = in->x + amount * (randomPtr->x - in->x);
    result.y = in->y + amount * (randomPtr->y - in->y);
    result.z = in->z + amount * (randomPtr->z - in->z);
    return result;
}

/**
 * Blends a direction with a random value on the z axis.
 *
 * @behavior Draws a random z inside the z range and keeps the input x and y as the random vector. It normalises the random vector and the input and writes the input moved toward the random vector by the amount.
 * @param out Receives the blended direction.
 * @param in Direction to scatter.
 * @param amount Weight of the random vector.
 * @return The out pointer.
 */
CVector3 *Graphu64_BlendRandomZDirection(CVector3 *out, CVector3 *in, f32 amount) {
    CVector3 random;
    CVector3 result;
    CVector3 *randomPtr;

    random.x = in->x;
    random.y = in->y;
    random.z = ((f32)(Graphu64_NextRandom() % 20000) - g_randomDirectionZRangeConstants) *
               k_randomDirectionZRangeConstantsTail;

    randomPtr = &random;
    {
        f32 magnitude;
        f32 scale;

        magnitude = Gu_Sqrtf((randomPtr->x * randomPtr->x) +
                                  (randomPtr->y * randomPtr->y) +
                                  (randomPtr->z * randomPtr->z));
        if (magnitude != 0.0f) {
            scale = g_quaternionNormalizeConstants[0] / magnitude;
            randomPtr->x *= scale;
            randomPtr->y *= scale;
            randomPtr->z *= scale;
        }
    }
    {
        f32 magnitude;
        f32 scale;

        magnitude = Gu_Sqrtf((in->x * in->x) +
                                  (in->y * in->y) +
                                  (in->z * in->z));
        if (magnitude != 0.0f) {
            scale = g_quaternionNormalizeConstants[1] / magnitude;
            in->x *= scale;
            in->y *= scale;
            in->z *= scale;
        }
    }

    result.x = in->x + amount * (randomPtr->x - in->x);
    result.y = in->y + amount * (randomPtr->y - in->y);
    result.z = in->z + amount * (randomPtr->z - in->z);
    *out = result;
    return out;
}

/**
 * Builds the quaternion that turns the forward axis onto a direction.
 *
 * @behavior A zero direction gives the identity. Otherwise it normalises the direction and builds the half-angle quaternion about the axis perpendicular to the +z axis and the direction. A direction nearly parallel or opposite to +z uses a zero angle and records the sine in the turret aim sine.
 * @param input Direction to face.
 * @return The rotation quaternion.
 */
CQuatern Graphu64_BuildDirectionQuaternion(CVector3 *input) {
    CQuatern result;
    CVector3 normalized;
    CVector3 basis;
    CVector3 axis;
    f32 magnitude;
    f32 angle;
    f32 axisMagnitude;

    magnitude = Gu_Sqrtf((input->x * input->x) +
                              (input->y * input->y) +
                              (input->z * input->z));
    if (magnitude == 0.0f) {
        result.z = 0.0f;
        result.y = 0.0f;
        result.x = 0.0f;
        result.w = g_quaternionIdentityW;
    } else {
        f32 normalizationScale;

        normalizationScale = g_quaternionDirectionUnitScale / magnitude;
        normalized.x = input->x * normalizationScale;
        normalized.y = input->y * normalizationScale;
        normalized.z = input->z * normalizationScale;

        basis.x = 0.0f;
        basis.y = 0.0f;
        basis.z = g_quaternionDirectionUnitScale;

        if (normalized.z < 0.0f) {
            if (g_quaternionOppositeDirectionThreshold < -normalized.z) {
                goto pole;
            }
            goto general;
        }
        if (g_quaternionParallelDirectionThreshold < normalized.z) {
pole:
        {
            f32 halfAngle;
            f32 scale;

            halfAngle = 0.0f;
            scale = Gu_Sinf(halfAngle);
            result.z = normalized.z * scale;
            g_turretAimSine = scale;
            result.x = halfAngle;
            result.y = halfAngle;
            result.w = Math_Cosf(halfAngle);
        }
        } else {
general:
        {
            f32 halfAngle;
            f32 scale;

            angle = Graphu64_ArcCos((normalized.x * basis.x) +
                                  (normalized.y * basis.y) +
                                  (normalized.z * basis.z));
            axis.x = (basis.y * normalized.z) - (basis.z * normalized.y);
            axis.y = (basis.z * normalized.x) - (basis.x * normalized.z);
            axis.z = (basis.x * normalized.y) - (basis.y * normalized.x);

            axisMagnitude = Gu_Sqrtf((axis.x * axis.x) +
                                          (axis.y * axis.y) +
                                          (axis.z * axis.z));
            if (axisMagnitude != 0.0f) {
                f32 axisScale;

                axisScale = g_quaternionAxisNormalizeScale / axisMagnitude;
                axis.x *= axisScale;
                axis.y *= axisScale;
                axis.z *= axisScale;
            }

            halfAngle = angle * g_quaternionHalfAngleScale;
            scale = Gu_Sinf(halfAngle);
            result.x = axis.x * scale;
            result.y = axis.y * scale;
            result.z = axis.z * scale;
            g_turretAimSine = scale;
            result.w = Math_Cosf(halfAngle);
        }
        }
    }
    return result;
}

/* GRAPHU64_GETANGLEDISTANCE.CPP */

/**
 * Gives the heading of a direction in the horizontal plane.
 *
 * @behavior Returns 0 for a zero length horizontal direction. Otherwise it returns the arc cosine of the dominant horizontal axis over the horizontal length, clamped to -1 through 1.
 * @param direction Direction vector.
 * @return Heading angle in radians.
 */
f32 Graphu64_GetHorizontalAngle(CVector3 *direction) {
    f32 x = direction->x;
    f32 z = direction->z;
    f32 length = x * x + z * z;
    f32 angle;
    f32 arcCosAngle;
    if (length == 0.0f) {
        return 0.0f;
    }
    length = Gu_Sqrtf(length);
    if (length == 0.0f) {
        return 0.0f;
    }
    if (RW_ABS(x) < RW_ABS(z)) {
        x /= length;
        x = RW_MAX_GT(-1.0f, RW_MIN(x, 1.0f));
        arcCosAngle = Graphu64_ArcCos(x);
        angle = -arcCosAngle;
        if (z < 0.0f) {
            angle = arcCosAngle;
        }
        angle -= 1.5707964f;
    } else {
        z /= length;
        z = RW_MAX_GT(-1.0f, RW_MIN(z, 1.0f));
        arcCosAngle = Graphu64_ArcCos(-z);
        angle = -arcCosAngle;
        if (x < 0.0f) {
            angle = arcCosAngle;
        }
    }
    return angle;
}



/**
 * Wrap an angle into [-pi, pi].
 * @param angle Angle in radians.
 * @return The same angle within the range.
 */
static inline f32 WrapAngle(f32 angle) {
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    while (angle > 3.1415927f) {
        angle -= 6.2831855f;
    }
    return angle;
}
#define ANGLE_ABS(arcCosAngle) (-(arcCosAngle) < 0.0f ? (arcCosAngle) : -(arcCosAngle))
/**
 * Measures the angle between two headings.
 *
 * @behavior Wraps the current heading and the difference into -pi through pi and returns the absolute value.
 * @param target Target heading.
 * @param current Current heading.
 * @return Absolute angle between the headings.
 */
f32 Graphu64_GetAngleDistance(f32 target, f32 current) {
    return ANGLE_ABS(WrapAngle(target - WrapAngle(current)));
}

/**
 * Multiplies two vectors component by component.
 *
 * @behavior Stores left.x times right.x, left.y times right.y and left.z times right.z in the result.
 * @param result Receives the product.
 * @param left Left vector.
 * @param right Right vector.
 */
void Graphu64_MultiplyVectorComponents(CVector3 *result, CVector3 *left, CVector3 *right) {
    result->x = left->x * right->x;
    result->y = left->y * right->y;
    result->z = left->z * right->z;
}

/**
 * Adds two vectors.
 *
 * @behavior Stores the component-wise sum of the left and right vectors in the result.
 * @param result Receives the sum.
 * @param left Left vector.
 * @param right Right vector.
 */
void Graphu64_AddVec3(CVector3 *result, CVector3 *left, CVector3 *right) {
    result->x = left->x + right->x;
    result->y = left->y + right->y;
    result->z = left->z + right->z;
}

/**
 * Subtracts one vector from another.
 *
 * @behavior Stores the left vector minus the right vector in the difference, component by component.
 * @param difference Receives the difference.
 * @param leftVector Vector subtracted from.
 * @param rightVector Vector subtracted.
 */
void Graphu64_SubtractVectors(CVector3 *difference, CVector3 *leftVector, CVector3 *rightVector) {
    difference->x = leftVector->x - rightVector->x;
    difference->y = leftVector->y - rightVector->y;
    difference->z = leftVector->z - rightVector->z;
}

/**
 * Scales a vector by a number.
 *
 * @behavior Stores each component of the input times the scale factor in the output. The output may be the input.
 * @param output Receives the scaled vector.
 * @param input Vector to scale.
 * @param scaleFactor Scale factor.
 */
void Graphu64_ScaleVector(void *output, void *input, f32 scaleFactor) {
    CVector3 *scaledVector = output;
    CVector3 *inputVector = input;
    (scaledVector)->x = (inputVector)->x * scaleFactor;
    (scaledVector)->y = (inputVector)->y * scaleFactor;
    (scaledVector)->z = (inputVector)->z * scaleFactor;
}

/**
 * Interpolates linearly between two vectors.
 *
 * @behavior Stores start plus t times (end minus start) in the result, component by component.
 * @param result Receives the interpolated vector.
 * @param t Blend from 0 (start) to 1 (end).
 * @param start Start vector.
 * @param end End vector.
 */
void Graphu64_InterpolateVector(CVector3 *result, f32 t, CVector3 *start, CVector3 *end) {
    result->x = (start)->x + (t * ((end)->x - (start)->x));
    result->y = (start)->y + (t * ((end)->y - (start)->y));
    result->z = (start)->z + (t * ((end)->z - (start)->z));
}

/**
 * Computes the cross product of two vectors.
 *
 * @behavior Writes left cross right straight into the output. The output must not be one of the inputs.
 * @param out Receives the cross product.
 * @param left Left vector.
 * @param right Right vector.
 */
void Graphu64_CrossVectors(CVector3 *out, CVector3 *left, CVector3 *right) {
    out->x = (left->y * right->z) - (left->z * right->y);
    out->y = (left->z * right->x) - (left->x * right->z);
    out->z = (left->x * right->y) - (left->y * right->x);
}

/**
 * Scales a vector to unit length in place.
 *
 * @behavior Divides the unit scale by the vector's length and multiplies each component by the result. A zero vector is left alone.
 * @param vectorComponents Three floats, normalised in place.
 */
void Graphu64_NormalizeVec3(f32 *vectorComponents) {
    f32 mag;
    f32 scale;

    mag = Gu_Sqrtf((vectorComponents[0] * vectorComponents[0]) + (vectorComponents[1] * vectorComponents[1]) + (vectorComponents[2] * vectorComponents[2]));
    if (mag != 0.0f) {
        scale = g_vectorNormalizeUnitScale / mag;
        vectorComponents[0] = vectorComponents[0] * scale;
        vectorComponents[1] = vectorComponents[1] * scale;
        vectorComponents[2] = vectorComponents[2] * scale;
    }
}

/**
 * Finds where a line crosses a horizontal plane.
 *
 * @behavior A line with no height change returns the start point. Otherwise it interpolates x and z at the fraction where the line reaches height y and stores that point.
 * @param out Receives the crossing point.
 * @param start Line start.
 * @param end Line end.
 * @param y Height of the plane.
 */
void Graphu64_InterpolateAtHeight(CVector3 *out, CVector3 *start, CVector3 *end, f32 y) {
    f32 dy = end->y - start->y;

    if (dy == 0.0f) {
        *out = *start;
        return;
    }

    {
        f32 t = (y - start->y) / dy;
        out->x = start->x + (t * (end->x - start->x));
        out->y = y;
        out->z = start->z + (t * (end->z - start->z));
    }
}

/**
 * Bounces a vector off a plane.
 *
 * @behavior Removes the part of the vector along the plane normal and removes the same part again scaled by the restitution, so a restitution of 1 mirrors the vector and 0 slides it along the plane.
 * @param result Receives the bounced vector.
 * @param remaining Incoming vector.
 * @param planeNormal Unit normal of the plane.
 * @param restitution Share of the normal part sent back.
 * @return The result pointer.
 */
void *Graphu64_ReflectVector(CVector3 *result, CVector3 *remaining, CVector3 *planeNormal, f32 restitution) {
    CVector3 projectedVector;
    f32 normalScale;
    f32 normalDot;
    f32 normalX;
    f32 inputX;

    inputX = remaining->x;
    normalX = planeNormal->x;
    normalDot = (inputX * normalX) + (remaining->y * planeNormal->y) + (remaining->z * planeNormal->z);
    normalScale = (restitution * normalDot) + normalDot;
    projectedVector.x = inputX - (normalScale * normalX);
    projectedVector.y = remaining->y - (normalScale * planeNormal->y);
    projectedVector.z = remaining->z - (normalScale * planeNormal->z);
    *result = projectedVector;
    return result;
}

/**
 * Slides a vector along a plane.
 *
 * @behavior Removes the part of the vector along the plane normal, leaving the part that lies in the plane.
 * @param result Receives the projected vector.
 * @param remaining Incoming vector.
 * @param planeNormal Unit normal of the plane.
 * @return The result pointer.
 */
void *Graphu64_ProjectVectorOntoPlane(CVector3 *result, CVector3 *remaining, CVector3 *planeNormal) {
    CVector3 projectedVector;
    f32 normalDot;
    f32 normalX;
    f32 inputX;

    inputX = remaining->x;
    normalX = planeNormal->x;
    normalDot = (inputX * normalX) + (remaining->y * planeNormal->y) + (remaining->z * planeNormal->z);
    projectedVector.x = inputX - (normalDot * normalX);
    projectedVector.y = remaining->y - (normalDot * planeNormal->y);
    projectedVector.z = remaining->z - (normalDot * planeNormal->z);
    *result = projectedVector;
    return result;
}

/* Keep this source unit's macros local to its body. */
#undef ANGLE_ABS

/* GRAPHU64_PROJECTONTOCROSSNORMAL.CPP */

/**
 * Scales a normal to the projection unit length. A zero vector is left alone.
 * @param normal Normal, changed in place.
 */
static inline void normalizeProjectionNormal(CVector3 *normal) {
    f32 length;
    f32 inverse;
    length = Gu_Sqrtf(normal->x * normal->x + normal->y * normal->y + normal->z * normal->z);
    if (length != 0.0f) {
        inverse = g_vectorVerticalAngleLowerConstants / length;
        normal->x *= inverse;
        normal->y *= inverse;
        normal->z *= inverse;
    }
}

/**
 * Computes the cross product of two vectors.
 * @param normal Receives the product.
 * @param a First vector.
 * @param b Second vector.
 */
static inline void projectionCross(CVector3 *normal, CVector3 *a, CVector3 *b) {
    normal->x = a->y * b->z - a->z * b->y;
    normal->y = a->z * b->x - a->x * b->z;
    normal->z = a->x * b->y - a->y * b->x;
}

/**
 * Scales a normal by a projection length.
 * @param out Receives the scaled vector.
 * @param normal Normal to scale.
 * @param projection Length along the normal.
 */
static inline void projectionScale(CVector3 *out, CVector3 *normal, f32 projection) {
    out->x = normal->x * projection;
    out->y = normal->y * projection;
    out->z = normal->z * projection;
}

/**
 * Projects a vector onto the normal of two other vectors.
 *
 * @behavior Takes the normalised cross product of a and b as a normal and returns that normal scaled by the dot product of the value with it.
 * @param out Receives the projection.
 * @param value Vector to project.
 * @param a First edge vector.
 * @param b Second edge vector.
 * @return The out pointer.
 */
CVector3 *Graphu64_ProjectOntoCrossNormal(CVector3 *out, CVector3 *value, CVector3 *a, CVector3 *b) {
    CVector3 normal;
    CVector3 projected;
    f32 length;
    f32 projection;
    projectionCross(&normal, a, b);
    normalizeProjectionNormal(&normal);
    projection = value->x * normal.x + value->y * normal.y + value->z * normal.z;
    projectionScale(&projected, &normal, projection);
    *out = projected;
    return out;
}

/* GRAPHU64_MATRIXFROMEULERXYZ.CPP */


/**
 * Projects a vector onto a plane by removing its part along the normal.
 * @param vector Vector to project.
 * @param planeNormal Unit normal of the plane.
 * @return The projected vector.
 */
static __inline__ CVector3 project(CVector3 *vector, CVector3 *planeNormal) {
    CVector3 projected;
    f32 dot;

    dot = (vector->x * planeNormal->x) + (vector->y * planeNormal->y) + (vector->z * planeNormal->z);
    projected.x = vector->x - (dot * planeNormal->x);
    projected.y = vector->y - (dot * planeNormal->y);
    projected.z = vector->z - (dot * planeNormal->z);
    return projected;
}


/**
 * Slides a vector along a plane and keeps its length.
 *
 * @behavior Projects the vector onto the plane, then scales the result back to the length of the original. A projection of zero length stays zero.
 * @param remaining Incoming vector.
 * @param planeNormal Unit normal of the plane.
 * @return The projected vector.
 */
CVector3 Graphu64_ProjectVectorPreservingLength(CVector3 *remaining, CVector3 *planeNormal) {
    CVector3 projected;
    f32 projectedMagnitude;
    f32 magnitudeRatio;

    projected = project(remaining, planeNormal);

    projectedMagnitude = Gu_Sqrtf((projected.x * projected.x) +
                                       (projected.y * projected.y) +
                                       (projected.z * projected.z));
    if (projectedMagnitude != 0.0f) {
        magnitudeRatio = Gu_Sqrtf((remaining->x * remaining->x) +
                                       (remaining->y * remaining->y) +
                                       (remaining->z * remaining->z)) / projectedMagnitude;

        projected.x *= magnitudeRatio;
        projected.y *= magnitudeRatio;
        projected.z *= magnitudeRatio;
    }

    return projected;
}

/**
 * Shortens a vector that is longer than a limit.
 *
 * @behavior When the vector is longer than the limit it is scaled down to the limit in place. A shorter or zero vector is left alone.
 * @param vectorComponents Three floats, changed in place.
 * @param maximumLength Longest allowed length.
 * @return 1 when the vector was shortened, otherwise 0.
 */
s32 Graphu64_LimitVectorLength(f32 *vectorComponents, f32 maximumLength) {
    f32 magSq;
    f32 mag;
    f32 scale;

    magSq = (vectorComponents[0] * vectorComponents[0]) + (vectorComponents[1] * vectorComponents[1]) + (vectorComponents[2] * vectorComponents[2]);
    if ((maximumLength * maximumLength) < magSq) {
        mag = Gu_Sqrtf(magSq);
        if (mag == 0.0f) {
            return 0;
        }
        scale = maximumLength / mag;
        vectorComponents[0] = vectorComponents[0] * scale;
        vectorComponents[1] = vectorComponents[1] * scale;
        vectorComponents[2] = vectorComponents[2] * scale;
        return 1;
    }
    return 0;
}

/**
 * Placeholder with no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Graphu64_NoOperation(void) {
}

/**
 * Gives the elevation angle of a direction above the horizontal plane.
 *
 * @behavior Returns 0 when the vertical part or the length is 0, or when the vertical share is outside the table range. Otherwise it returns the arc cosine of the vertical share minus a quarter turn.
 * @param delta Direction as x, y, z.
 * @return Elevation angle in radians.
 */
f32 Graphu64_GetVerticalAngle(f32 *delta) {
    f32 y;
    f32 zero;
    f32 x;
    f32 z;
    f32 magnitudeSquared;
    f32 ratio;

    y = delta[1];
    zero = 0.0f;
    x = delta[0];
    z = delta[2];
    if (y == zero) {
        return zero;
    }
    magnitudeSquared = (x * x) + (y * y) + (z * z);
    if (magnitudeSquared == zero) {
        return zero;
    }
    ratio = y / Gu_Sqrtf(magnitudeSquared);
    if (ratio < *(&g_vectorVerticalAngleLowerConstants + 1)) {
        return zero;
    }
    if (g_vectorVerticalAngleUpperConstants < ratio) {
        goto return_zero;
    }
    return Graphu64_ArcCos(ratio) - *(&g_vectorVerticalAngleUpperConstants + 1);

return_zero:
    return zero;
}

/**
 * Measures the squared distance between two points.
 *
 * @behavior Returns the sum of the squared x, y and z differences.
 * @param a First point.
 * @param b Second point.
 * @return Squared distance.
 */
f32 Graphu64_GetSquaredDistance(f32 *a, f32 *b) {
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];
    return (dx * dx) + (dy * dy) + (dz * dz);
}

/**
 * Measures the distance between two points.
 *
 * @behavior Returns the square root of the sum of the squared x, y and z differences.
 * @param a First point.
 * @param b Second point.
 * @return Distance.
 */
f32 Graphu64_GetPointDistance(f32 *a, f32 *b) {
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];
    return Gu_Sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}

/**
 * Shortens a motion vector that is longer than a limit.
 *
 * @behavior When the motion is longer than the limit it is scaled down to the limit in place. A shorter motion is left alone.
 * @param motion Motion vector, changed in place.
 * @param maximumLength Longest allowed length.
 */
void Graphu64_ClampMotionLength(CVector3 *motion, f32 maximumLength) {
    f32 magSq;
    f32 mag;
    f32 scale;

    magSq = (motion->x * motion->x) + (motion->y * motion->y) + (motion->z * motion->z);
    if ((maximumLength * maximumLength) < magSq) {
        mag = Gu_Sqrtf(magSq);
        scale = maximumLength / mag;
        motion->x = motion->x * scale;
        motion->y = motion->y * scale;
        motion->z = motion->z * scale;
    }
}

/**
 * Resets a matrix to the identity.
 *
 * @behavior Sets the diagonal to the identity constant and every other entry to 0.
 * @param matrixStorage Matrix to reset.
 */
void Graphu64_IdentityMatrix(Matrix *matrixStorage) {
    f32 zero = 0.0f;

    matrixStorage->m[15] = g_identityAndFixedMatrixConstants;
    matrixStorage->m[10] = g_identityAndFixedMatrixConstants;
    matrixStorage->m[5] = g_identityAndFixedMatrixConstants;
    matrixStorage->m[0] = g_identityAndFixedMatrixConstants;
    matrixStorage->m[14] = zero;
    matrixStorage->m[13] = zero;
    matrixStorage->m[12] = zero;
    matrixStorage->m[11] = zero;
    matrixStorage->m[9] = zero;
    matrixStorage->m[8] = zero;
    matrixStorage->m[7] = zero;
    matrixStorage->m[6] = zero;
    matrixStorage->m[4] = zero;
    matrixStorage->m[3] = zero;
    matrixStorage->m[2] = zero;
    matrixStorage->m[1] = zero;
}

/**
 * Clamps every matrix entry to the range a fixed-point matrix can hold.
 *
 * @behavior Replaces each of the 16 entries above the upper limit with the upper limit and each below the lower limit with the lower limit.
 * @param matrixComponents Sixteen floats, changed in place.
 */
void Graphu64_ClampMatrixToFixedRange(f32 *matrixComponents) {
    f32 *rowCursor;
    f32 *elementCursor;
    f32 elementValue;
    s32 i;
    s32 j;
    f32 maxVal;
    f32 minVal;

    maxVal = *(&g_identityAndFixedMatrixConstants + 1);
    minVal = g_matrixClampAndProjectionConstants;
    rowCursor = matrixComponents;
    j = 0;
    do {
        i = 0;
        elementCursor = rowCursor;
        do {
            elementValue = *elementCursor;
            if (maxVal < elementValue) {
                *elementCursor = maxVal;
            } else if (elementValue < minVal) {
                *elementCursor = minVal;
            }
            i += 1;
            elementCursor += 1;
        } while (i < 4);
        j += 1;
        rowCursor += 4;
    } while (j < 4);
}

/**
 * Transforms a point by a matrix.
 *
 * @behavior Multiplies the point by the upper 3x3 block and adds the translation row.
 * @param matrix Transform matrix.
 * @param inputPoint Point to transform.
 * @param transformedPoint Receives the transformed point.
 */
void Graphu64_TransformPoint(Matrix *matrix, void *inputPoint, void *transformedPoint) {
    CVector3 *v = inputPoint;
    CVector3 *out = transformedPoint;

    out->x = (matrix->m[0] * v->x)
           + (matrix->m[4] * v->y)
           + (matrix->m[8] * v->z)
           + matrix->m[12];
    out->y = (matrix->m[1] * v->x)
           + (matrix->m[5] * v->y)
           + (matrix->m[9] * v->z)
           + matrix->m[13];
    out->z = (matrix->m[2] * v->x)
           + (matrix->m[6] * v->y)
           + (matrix->m[10] * v->z)
           + matrix->m[14];
}

/* Transforms a count of points by the affine part of a 4x4 matrix, writing each transformed point to an output array. */
/**
 * Transforms a list of points by a matrix.
 *
 * @behavior For each point, multiplies it by the upper 3x3 block and adds the translation row.
 * @param m Transform matrix.
 * @param in First input point, three floats each.
 * @param out First output point.
 * @param count Number of points.
 */
void Graphu64_TransformPoints(f32 *m, f32 *in, f32 *out, u32 count) {
    f32 vx, vy, vz;

    while (count-- != 0) {
        vx = in[0];
        vy = in[1];
        vz = in[2];
        out[0] = (m[0] * vx) + (m[4] * vy) + (m[8] * vz) + m[12];
        out[1] = (m[1] * vx) + (m[5] * vy) + (m[9] * vz) + m[13];
        out[2] = (m[2] * vx) + (m[6] * vy) + (m[10] * vz) + m[14];
        in += 3;
        out += 3;
    }
}

/**
 * Transforms a point by a full 4x4 matrix with a perspective divide.
 *
 * @behavior Multiplies the point by the matrix with its translation row, computes the homogeneous w, and divides the result by w when w is not zero.
 * @param matrix Transform matrix.
 * @param inputPoint Point to transform.
 * @param localDirection Receives the projected point.
 */
void Graphu64_ProjectPoint(Matrix *matrix, void *inputPoint, CVector3 *localDirection) {
    CVector3 *v = inputPoint;
    f32 w;
    f32 scale;

    localDirection->x = (matrix->m[0] * v->x)
                       + (matrix->m[4] * v->y)
                       + (matrix->m[8] * v->z)
                       + matrix->m[12];
    localDirection->y = (matrix->m[1] * v->x)
                       + (matrix->m[5] * v->y)
                       + (matrix->m[9] * v->z)
                       + matrix->m[13];
    localDirection->z = (matrix->m[2] * v->x)
                       + (matrix->m[6] * v->y)
                       + (matrix->m[10] * v->z)
                       + matrix->m[14];
    w = (matrix->m[3] * v->x)
        + (matrix->m[7] * v->y)
        + (matrix->m[11] * v->z)
        + matrix->m[15];
    if (w != 0.0f) {
        scale = *(&g_matrixClampAndProjectionConstants + 1) / w;
        localDirection->x = localDirection->x * scale;
        localDirection->y = localDirection->y * scale;
        localDirection->z = localDirection->z * scale;
    }
}

/**
 * Transforms a direction by a matrix.
 *
 * @behavior Multiplies the direction by the upper 3x3 block and ignores the translation row.
 * @param matrix Transform matrix.
 * @param inputDirection Direction to transform.
 * @param transformedDirection Receives the transformed direction.
 */
void Graphu64_TransformDirection(Matrix *matrix, void *inputDirection, void *transformedDirection) {
    CVector3 *v = inputDirection;
    CVector3 *out = transformedDirection;

    out->x = (matrix->m[0] * v->x)
                       + (matrix->m[4] * v->y)
                       + (matrix->m[8] * v->z);
    out->y = (matrix->m[1] * v->x)
                       + (matrix->m[5] * v->y)
                       + (matrix->m[9] * v->z);
    out->z = (matrix->m[2] * v->x)
                       + (matrix->m[6] * v->y)
                       + (matrix->m[10] * v->z);
}

/**
 * Transforms a direction by the transpose of a matrix's upper 3x3 block.
 *
 * @behavior Multiplies the direction by the transposed rotation part and ignores the translation row.
 * @param matrix Transform matrix.
 * @param inputDirection Direction to transform.
 * @param outputDirection Receives the transformed direction.
 */
void Graphu64_TransformDirectionTranspose(Matrix *matrix, void *inputDirection, void *outputDirection) {
    CVector3 *v = inputDirection;
    CVector3 *out = outputDirection;

    out->x = (matrix->m[0] * v->x)
                       + (matrix->m[1] * v->y)
                       + (matrix->m[2] * v->z);
    out->y = (matrix->m[4] * v->x)
                       + (matrix->m[5] * v->y)
                       + (matrix->m[6] * v->z);
    out->z = (matrix->m[8] * v->x)
                       + (matrix->m[9] * v->y)
                       + (matrix->m[10] * v->z);
}

/**
 * Builds a translation matrix.
 *
 * @behavior Sets the matrix to the identity with the given offsets in the translation row.
 * @param matrix Receives the matrix.
 * @param translationX X offset.
 * @param translationY Y offset.
 * @param translationZ Z offset.
 */
void Graphu64_BuildTranslationMatrix(Matrix *matrix, f32 translationX, f32 translationY, f32 translationZ) {
    f32 val = g_translationAndScaleMatrixUnitConstants;
    f32 zero = 0.0f;

    matrix->m[12] = translationX;
    matrix->m[13] = translationY;
    matrix->m[14] = translationZ;
    matrix->m[15] = val;
    matrix->m[10] = val;
    matrix->m[5] = val;
    matrix->m[0] = val;
    matrix->m[11] = zero;
    matrix->m[9] = zero;
    matrix->m[8] = zero;
    matrix->m[7] = zero;
    matrix->m[6] = zero;
    matrix->m[4] = zero;
    matrix->m[3] = zero;
    matrix->m[2] = zero;
    matrix->m[1] = zero;
}

/**
 * Builds a scale matrix.
 *
 * @behavior Sets the diagonal to the three scale factors and the homogeneous entry to 1, and every other entry to 0.
 * @param matrix Receives the matrix.
 * @param scaleX X scale.
 * @param scaleY Y scale.
 * @param scaleZ Z scale.
 */
void Graphu64_BuildScaleMatrix(Matrix *matrix, f32 scaleX, f32 scaleY, f32 scaleZ) {
    f32 val = *(&g_translationAndScaleMatrixUnitConstants + 1);
    f32 zero = 0.0f;

    matrix->m[0] = scaleX;
    matrix->m[5] = scaleY;
    matrix->m[10] = scaleZ;
    matrix->m[15] = val;
    matrix->m[14] = zero;
    matrix->m[13] = zero;
    matrix->m[12] = zero;
    matrix->m[11] = zero;
    matrix->m[9] = zero;
    matrix->m[8] = zero;
    matrix->m[7] = zero;
    matrix->m[6] = zero;
    matrix->m[4] = zero;
    matrix->m[3] = zero;
    matrix->m[2] = zero;
    matrix->m[1] = zero;
}

/**
 * Builds a rotation matrix about an axis.
 *
 * @behavior Fills the upper 3x3 block with the rotation of Theta radians about the axis (X, Y, Z), which must be a unit vector. The fourth column and the translation row are 0 and the homogeneous entry is 1.
 * @param mfThis Receives the 4x4 matrix.
 * @param Theta Rotation angle in radians.
 * @param X Axis x.
 * @param Y Axis y.
 * @param Z Axis z.
 */
void Graphu64_BuildAxisAngleMatrix(f32 (*mfThis)[4], f32 Theta, f32 X, f32 Y, f32 Z) {
    f32 sine;
    f32 cosine;
    f32 ab, bc, ca, t, one;

    sine = Gu_Sinf(Theta);
    cosine = Math_Cosf(Theta);

    one = g_inverseAffineHomogeneousScale;
    t = one - cosine;
    ab = X * Y * t;
    bc = Y * Z * t;
    ca = Z * X * t;

    mfThis[0][3] = mfThis[1][3] = mfThis[2][3] =
    mfThis[3][0] = mfThis[3][1] = mfThis[3][2] = 0.0f;
    mfThis[3][3] = one;

    t = X * X;
    X *= sine;
    mfThis[0][0] = t + cosine * (one - t);
    mfThis[2][1] = bc - X;
    mfThis[1][2] = bc + X;

    t = Y * Y;
    Y *= sine;
    mfThis[1][1] = t + cosine * (one - t);
    mfThis[2][0] = ca + Y;
    mfThis[0][2] = ca - Y;

    t = Z * Z;
    Z *= sine;
    mfThis[2][2] = t + cosine * (one - t);
    mfThis[1][0] = ab - Z;
    mfThis[0][1] = ab + Z;
}

/**
 * Builds a rotation matrix from three Euler angles.
 *
 * @behavior Fills the upper 3x3 block from the sines and cosines of the x, y and z angles and clears the translation row.
 * @param m Receives the 4x4 matrix.
 * @param x Rotation about x in radians.
 * @param y Rotation about y in radians.
 * @param z Rotation about z in radians.
 */
void Graphu64_MatrixFromEulerXYZ(f32 *m, f32 x, f32 y, f32 z)
{
  f32 zero;
  f32 ax = Gu_Sinf(x);
  f32 bx = Math_Cosf(x);
  f32 ay = Gu_Sinf(y);
  f32 by = Math_Cosf(y);
  int firstMatrixElement;
  f32 az = Gu_Sinf(z);
  f32 bz = Math_Cosf(z);
  firstMatrixElement = 0;
  m[firstMatrixElement] = by * bz;
  m[1] = by * az;
  m[2] = -ay;
  zero = 0.0f;
  m[14] = zero;
  m[13] = zero;
  m[12] = zero;
  m[11] = zero;
  m[7] = zero;
  m[3] = zero;
  m[4] = ((ax * ay) * bz) - (bx * az);
  m[5] = ((ax * ay) * az) + (bx * bz);
  m[6] = ax * by;
  m[8] = ((bx * ay) * bz) + (ax * az);
  m[9] = ((bx * ay) * az) - (ax * bz);
  m[10] = bx * by;
  m[15] = g_eulerMatrixHomogeneousScale;
}

/**
 * Waits through a short delay loop.
 *
 * @behavior Counts down from 3 and has no other effect.
 */
void Graphu64_RunCountdown(void) {
    s32 count;

    count = 3;
    do {
        count -= 1;
    } while (count >= 0);
}

/* BUILDDIRECTIONMATRIX.CPP */

/* Builds an orientation matrix whose third row is the given direction: the first row is the cross product of the up vector g_directionMatrixUnitConstants_us_rev1 with it, or the X axis when the direction is within the vertical thresholds, the second row is the cross product of the first row with it, all three rows are normalised and the rest is identity. */

/* Copies a 4x4 float matrix while scaling its first three rows by three per-row factors, zeroing their fourth column and setting the last element to the canonical unit constant. */

/* Expands a 4x4 transform into an affine 4x4 matrix with its second and third rows swapped, a zero last column and the pooled corner g_translationAndSwappedBasisUnitConstants[1]. */

/* Expands a 4x4 transform into an affine 4x4 matrix with its second and third columns swapped, a zero last column and the pooled corner g_swappedCoordinatesAndWrapConstants. */

/**
 * Copies a 4x4 matrix.
 *
 * @behavior Copies all 16 floats from the source to the destination.
 * @param destinationMatrix Receives the copy.
 * @param sourceMatrix Matrix to copy.
 */
void CopyMatrix(float *destinationMatrix, float *sourceMatrix) {
    destinationMatrix[0] = sourceMatrix[0];
    destinationMatrix[1] = sourceMatrix[1];
    destinationMatrix[2] = sourceMatrix[2];
    destinationMatrix[3] = sourceMatrix[3];
    destinationMatrix[4] = sourceMatrix[4];
    destinationMatrix[5] = sourceMatrix[5];
    destinationMatrix[6] = sourceMatrix[6];
    destinationMatrix[7] = sourceMatrix[7];
    destinationMatrix[8] = sourceMatrix[8];
    destinationMatrix[9] = sourceMatrix[9];
    destinationMatrix[10] = sourceMatrix[10];
    destinationMatrix[11] = sourceMatrix[11];
    destinationMatrix[12] = sourceMatrix[12];
    destinationMatrix[13] = sourceMatrix[13];
    destinationMatrix[14] = sourceMatrix[14];
    destinationMatrix[15] = sourceMatrix[15];
}

/**
 * Copies a matrix with its upper 3x3 block transposed.
 *
 * @behavior Copies the 16 floats, then writes the rotation block back with its rows and columns exchanged.
 * @param destination Receives the matrix.
 * @param source Matrix to copy.
 */
void Graphu64_TransposeMatrixBasis(f32 *destination, f32 *source) {
    char *destinationRow;
    char *destinationCell;
    char *sourceRow;
    s32 col;
    s32 row;
    s32 coloff;
    f32 last;

    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
    destination[4] = source[4];
    destination[5] = source[5];
    destination[6] = source[6];
    destination[7] = source[7];
    destination[8] = source[8];
    destination[9] = source[9];
    destination[10] = source[10];
    destination[11] = source[11];
    destination[12] = source[12];
    destination[13] = source[13];
    destination[14] = source[14];
    last = source[15];
    col = 0;
    destination[15] = last;

    destinationRow = (char *)destination;
    do {
        row = 0;
        coloff = col * 4;
        destinationCell = destinationRow;
        sourceRow = (char *)source;
        do {
            *(f32 *)destinationCell = *(f32 *)(coloff + (s32)sourceRow);
            sourceRow += sizeof(CQuatern);
            row += 1;
            destinationCell += 4;
        } while (row < 3);
        col += 1;
        destinationRow += sizeof(CQuatern);
    } while (col < 3);
}

/**
 * Builds the matrix that projects points along a direction onto a horizontal plane.
 *
 * @behavior Starts from the identity, drops the y row and adds the x and z slopes of the direction per unit of height, so each point slides along the direction until it reaches the plane height.
 * @param projection Receives the matrix.
 * @param projectionDirection Direction of the projection, with a nonzero y.
 * @param plane Height of the plane.
 */
void Graphu64_BuildPlaneProjectionMatrix(void *projection, CVector3 *projectionDirection, f32 plane) {
    Matrix *o = projection;
    f32 zero = 0.0f;
    f32 unit;
    f32 slopeZ;
    f32 slopeX;
    f32 inverseVertical;

    unit = g_planeProjectionAndDirectionConstants;
    o->m[15] = unit;
    o->m[10] = unit;
    o->m[0] = unit;
    o->m[14] = zero;
    o->m[13] = zero;
    o->m[12] = zero;
    o->m[11] = zero;
    o->m[9] = zero;
    o->m[8] = zero;
    o->m[7] = zero;
    o->m[3] = zero;
    o->m[2] = zero;
    o->m[1] = zero;
    inverseVertical = unit / projectionDirection->y;
    slopeX = projectionDirection->x * inverseVertical;
    slopeZ = projectionDirection->z * inverseVertical;
    o->m[13] = plane;
    o->m[5] = zero;
    o->m[4] = -slopeX;
    o->m[6] = -slopeZ;
    o->m[12] = plane * slopeX;
    o->m[14] = plane * slopeZ;
}

/**
 * Builds a rotation matrix that faces a direction.
 *
 * @behavior Takes the direction as the forward axis. The right axis is up cross the direction, or the x axis when the direction is nearly vertical, and the up axis is right cross the direction. All three axes are normalised and the matrix has no translation.
 * @param matrix Receives the matrix.
 * @param direction Direction to face.
 */
void BuildDirectionMatrix(CMatrix4 *matrix, CVector3 *direction) {
    CVector3 up;
    CVector3 *upVector = (void *)&g_directionMatrixUnitConstants_de[0].y;

    up = *upVector;
    if (direction->y < 0.0f ? (&g_planeProjectionAndDirectionConstants)[1] <= -direction->y : g_directionVerticalThreshold.value <= direction->y) {
        matrix->right.y = 0;
        matrix->right.z = 0;
        matrix->right.x = g_directionFallbackAxisScale;
    } else {
        Graphu64_CrossVectors(&matrix->right, &up, direction);
    }
    Graphu64_CrossVectors(&matrix->up, &matrix->right, direction);
    matrix->forward = *direction;
    Graphu64_NormalizeVec3(&matrix->right);
    Graphu64_NormalizeVec3(&matrix->up);
    Graphu64_NormalizeVec3(&matrix->forward);
    matrix->m03 = matrix->m13 = matrix->m23 = matrix->m30 = matrix->m31 = matrix->m32 = 0.0f;
    matrix->m33 = g_directionMatrixHomogeneousScale;
}

/**
 * Reads the translation of a matrix.
 *
 * @behavior Copies the three translation row floats of the matrix to the output.
 * @param object Matrix.
 * @param output Receives x, y and z.
 */
void Graphu64_GetMatrixTranslation(char *object, float *output) {
    Matrix *matrix = (void *)object;
    output[0] = matrix->m[12];
    output[1] = matrix->m[13];
    output[2] = matrix->m[14];
}

/**
 * Reads the scale of a matrix.
 *
 * @behavior Writes the length of each of the three axis rows as the x, y and z scale.
 * @param matrix Matrix.
 * @param scaleOutput Receives the three scales.
 */
void Graphu64_GetMatrixScale(Matrix *matrix, f32 *scaleOutput) {
    CVector3 axisVector;

    axisVector.x = matrix->m[0];
    axisVector.y = matrix->m[1];
    axisVector.z = matrix->m[2];
    scaleOutput[0] = Gu_Sqrtf((axisVector.x * axisVector.x) + (axisVector.y * axisVector.y) + (axisVector.z * axisVector.z));

    axisVector.x = matrix->m[4];
    axisVector.y = matrix->m[5];
    axisVector.z = matrix->m[6];
    scaleOutput[1] = Gu_Sqrtf((axisVector.x * axisVector.x) + (axisVector.y * axisVector.y) + (axisVector.z * axisVector.z));

    axisVector.x = matrix->m[8];
    axisVector.y = matrix->m[9];
    axisVector.z = matrix->m[10];
    scaleOutput[2] = Gu_Sqrtf((axisVector.x * axisVector.x) + (axisVector.y * axisVector.y) + (axisVector.z * axisVector.z));
}

/**
 * Moves a matrix along its own axes.
 *
 * @behavior Adds the offset, expressed in the matrix's own right, up and forward axes, to the translation row.
 * @param matrix Matrix to move.
 * @param tiltX Offset along the right axis.
 * @param lift Offset along the up axis.
 * @param translationZ Offset along the forward axis.
 */
void TranslateMatrixLocal(Matrix *matrix, f32 tiltX, f32 lift, f32 translationZ) {

    matrix->m[12] = matrix->m[12] + (tiltX * matrix->m[0] + lift * matrix->m[4] + translationZ * matrix->m[8]);
    matrix->m[13] = matrix->m[13] + (tiltX * matrix->m[1] + lift * matrix->m[5] + translationZ * matrix->m[9]);
    matrix->m[14] = matrix->m[14] + (tiltX * matrix->m[2] + lift * matrix->m[6] + translationZ * matrix->m[10]);
}

/**
 * Moves a matrix in world space.
 *
 * @behavior Adds the offsets to the translation row.
 * @param object Matrix to move.
 * @param x X offset.
 * @param y Y offset.
 * @param z Z offset.
 */
void TranslateMatrix(char *object, float x, float y, float z) {
    Matrix *matrix = (void *)object;
    matrix->m[12] += x;
    matrix->m[13] += y;
    matrix->m[14] += z;
}

/**
 * Scales the axes of a matrix.
 *
 * @behavior Multiplies the right, up and forward axis rows by sx, sy and sz and leaves the translation alone.
 * @param matrix Matrix to scale.
 * @param sx Scale of the right axis.
 * @param sy Scale of the up axis.
 * @param sz Scale of the forward axis.
 */
void ScaleMatrixLocal(Matrix *matrix, f32 sx, f32 sy, f32 sz) {

    matrix->m[0] = matrix->m[0] * sx;
    matrix->m[1] = matrix->m[1] * sx;
    matrix->m[2] = matrix->m[2] * sx;
    matrix->m[4] = matrix->m[4] * sy;
    matrix->m[5] = matrix->m[5] * sy;
    matrix->m[6] = matrix->m[6] * sy;
    matrix->m[8] = matrix->m[8] * sz;
    matrix->m[9] = matrix->m[9] * sz;
    matrix->m[10] = matrix->m[10] * sz;
}

/**
 * Copies a matrix and scales its axes.
 *
 * @behavior Copies the source with the right, up and forward axis rows multiplied by sx, sy and sz.
 * @param destination Receives the scaled matrix.
 * @param source Matrix to copy.
 * @param sx Scale of the right axis.
 * @param sy Scale of the up axis.
 * @param sz Scale of the forward axis.
 */
void Graphu64_CopyScaledMatrix(f32 *destination, f32 *source, f32 sx, f32 sy, f32 sz) {
    destination[0] = source[0] * sx;
    destination[1] = source[1] * sx;
    destination[2] = source[2] * sx;
    destination[4] = source[4] * sy;
    destination[5] = source[5] * sy;
    destination[6] = source[6] * sy;
    destination[8] = source[8] * sz;
    destination[9] = source[9] * sz;
    destination[10] = source[10] * sz;
    destination[12] = source[12];
    destination[13] = source[13];
    destination[14] = source[14];
    destination[3] = destination[7] = destination[11] = 0.0f;
    destination[15] = g_scaledMatrixHomogeneousScale;
}

/**
 * Scales a matrix in world space.
 *
 * @behavior Multiplies the x, y and z columns of the whole matrix, translation row included, by sx, sy and sz.
 * @param matrix Matrix to scale.
 * @param sx Scale of x.
 * @param sy Scale of y.
 * @param sz Scale of z.
 */
void Graphu64_ScaleMatrixWorld(Matrix *matrix, f32 sx, f32 sy, f32 sz) {

    matrix->m[0] = matrix->m[0] * sx;
    matrix->m[4] = matrix->m[4] * sx;
    matrix->m[8] = matrix->m[8] * sx;
    matrix->m[12] = matrix->m[12] * sx;
    matrix->m[1] = matrix->m[1] * sy;
    matrix->m[5] = matrix->m[5] * sy;
    matrix->m[9] = matrix->m[9] * sy;
    matrix->m[13] = matrix->m[13] * sy;
    matrix->m[2] = matrix->m[2] * sz;
    matrix->m[6] = matrix->m[6] * sz;
    matrix->m[10] = matrix->m[10] * sz;
    matrix->m[14] = matrix->m[14] * sz;
}

/**
 * Builds a rotation matrix about the x axis.
 *
 * @behavior Sets the upper 3x3 block to a rotation of pitchAngle radians about x and clears everything else, with the homogeneous entry at 1.
 * @param rest Receives the matrix.
 * @param pitchAngle Rotation angle in radians.
 */
void BuildPitchMatrix(struct CMatrix4 *rest, f32 pitchAngle) {
    f32 sinAngle;
    f32 cosAngle;
    f32 zero;
    f32 identity;

    sinAngle = Gu_Sinf(pitchAngle);
    zero = 0;
    identity = g_pitchAndRollMatrixUnitConstants[0];
    rest->forward.y = -sinAngle;
    rest->up.z = sinAngle;
    rest->right.y = zero;
    rest->up.x = zero;
    rest->right.z = zero;
    rest->forward.x = zero;
    rest->m32 = zero;
    rest->m31 = zero;
    rest->m30 = zero;
    rest->m23 = zero;
    rest->m13 = zero;
    rest->m03 = zero;
    rest->m33 = identity;
    rest->right.x = identity;
    cosAngle = Math_Cosf(pitchAngle);
    rest->forward.z = cosAngle;
    rest->up.y = cosAngle;
}

/**
 * Builds a rotation matrix about the y axis.
 *
 * @behavior Sets the upper 3x3 block to a rotation of yawAngle radians about y and clears everything else, with the homogeneous entry at 1.
 * @param matrixStorage Receives the matrix.
 * @param yawAngle Rotation angle in radians.
 */
void BuildYawMatrix(CMatrix4 *matrixStorage, f32 yawAngle)
{
  struct CMatrix4 *matrix = matrixStorage;
  f32 sinAngle;
  f32 cosAngle;
  f32 zero;
  f32 identity;
  zero = 0;
  sinAngle = Gu_Sinf(yawAngle);
  identity = g_pitchAndRollMatrixUnitConstants[1];
  matrix->forward.x = sinAngle;
  matrix->right.y = zero;
  matrix->right.z = -sinAngle;
  matrix->up.x = zero;
  matrix->up.z = zero;
  matrix->forward.y = zero;
  matrix->m32 = zero;
  matrix->m31 = zero;
  matrix->m30 = zero;
  matrix->m23 = zero;
  matrix->m13 = zero;
  matrix->m03 = zero;
  matrix->m33 = identity;
  matrix->up.y = identity;
  cosAngle = Math_Cosf(yawAngle);
  matrix->forward.z = cosAngle;
  matrix->right.x = cosAngle;
}

/**
 * Builds a rotation matrix about the z axis.
 *
 * @behavior Sets the upper 3x3 block to a rotation of rollAngle radians about z and clears everything else, with the homogeneous entry at 1.
 * @param matrix Receives the matrix.
 * @param rollAngle Rotation angle in radians.
 */
void BuildRollMatrix(struct CMatrix4 *matrix, f32 rollAngle) {
    f32 sinAngle;
    f32 cosAngle;
    f32 zero;
    f32 one;

    sinAngle = Gu_Sinf(rollAngle);
    zero = (f32) 0;
    one = g_translationAndSwappedBasisUnitConstants[0];
    matrix->right.z = zero;
    matrix->forward.x = zero;
    matrix->up.z = zero;
    matrix->forward.y = zero;
    matrix->m32 = zero;
    matrix->m31 = zero;
    matrix->m30 = zero;
    matrix->m23 = zero;
    matrix->m13 = zero;
    matrix->m03 = zero;
    matrix->forward.z = one;
    matrix->m33 = one;
    cosAngle = Math_Cosf(rollAngle);
    matrix->up.y = cosAngle;
    matrix->right.x = cosAngle;
    matrix->up.x = -sinAngle;
    matrix->right.y = sinAngle;
}

/**
 * Pitches a matrix about its own right axis.
 *
 * @behavior Rotates the up and forward axes of the matrix against each other by pitchAngle radians and leaves the right axis and the translation alone.
 * @param matrixStorage Matrix, changed in place.
 * @param pitchAngle Rotation angle in radians.
 */
void PitchMatrixLocal(CMatrix4 *matrixStorage, f32 pitchAngle) {
    struct CMatrix4 *matrix = matrixStorage;
    f32 sinAngle;
    f32 cosAngle;
    f32 negatedSin;
    f32 savedComponent;

    sinAngle = Gu_Sinf(pitchAngle);
    cosAngle = Math_Cosf(pitchAngle);
    negatedSin = -sinAngle;

    savedComponent = matrix->up.x;
    matrix->up.x = (cosAngle * savedComponent) + (sinAngle * matrix->forward.x);
    matrix->forward.x = (negatedSin * savedComponent) + (cosAngle * matrix->forward.x);

    savedComponent = matrix->up.y;
    matrix->up.y = (cosAngle * savedComponent) + (sinAngle * matrix->forward.y);
    matrix->forward.y = (negatedSin * savedComponent) + (cosAngle * matrix->forward.y);

    savedComponent = matrix->up.z;
    matrix->up.z = (cosAngle * savedComponent) + (sinAngle * matrix->forward.z);
    matrix->forward.z = (negatedSin * savedComponent) + (cosAngle * matrix->forward.z);
}

/**
 * Pitches a matrix about the world x axis.
 *
 * @behavior Rotates the y and z components of every axis row and of the translation by pitchAngle radians.
 * @param matrixStorage Matrix, changed in place.
 * @param pitchAngle Rotation angle in radians.
 */
void PitchMatrix(CMatrix4 *matrixStorage, f32 pitchAngle) {
    struct CMatrix4 *matrix = matrixStorage;
    f32 sinAngle;
    f32 cosAngle;
    f32 negatedSin;
    f32 savedComponent;

    sinAngle = Gu_Sinf(pitchAngle);
    cosAngle = Math_Cosf(pitchAngle);
    negatedSin = -sinAngle;

    savedComponent = matrix->right.y;
    matrix->right.y = (savedComponent * cosAngle) + (matrix->right.z * negatedSin);
    matrix->right.z = (savedComponent * sinAngle) + (matrix->right.z * cosAngle);

    savedComponent = matrix->up.y;
    matrix->up.y = (savedComponent * cosAngle) + (matrix->up.z * negatedSin);
    matrix->up.z = (savedComponent * sinAngle) + (matrix->up.z * cosAngle);

    savedComponent = matrix->forward.y;
    matrix->forward.y = (savedComponent * cosAngle) + (matrix->forward.z * negatedSin);
    matrix->forward.z = (savedComponent * sinAngle) + (matrix->forward.z * cosAngle);

    savedComponent = matrix->m31;
    matrix->m31 = (savedComponent * cosAngle) + (matrix->m32 * negatedSin);
    matrix->m32 = (savedComponent * sinAngle) + (matrix->m32 * cosAngle);
}

/**
 * Yaws a matrix about its own up axis.
 *
 * @behavior Rotates the right and forward axes of the matrix against each other by yawAngle radians and leaves the up axis and the translation alone.
 * @param matrix Matrix, changed in place.
 * @param yawAngle Rotation angle in radians.
 */
void YawMatrixLocal(CMatrix4 *matrix, f32 yawAngle) {
    struct CMatrix4 *matrixView = matrix;
    f32 sinAngle;
    f32 cosAngle;
    f32 negatedSin;
    f32 savedComponent;

    sinAngle = Gu_Sinf(yawAngle);
    cosAngle = Math_Cosf(yawAngle);
    negatedSin = -sinAngle;

    savedComponent = matrixView->right.x;
    matrixView->right.x = (cosAngle * savedComponent) + (negatedSin * matrixView->forward.x);
    matrixView->forward.x = (sinAngle * savedComponent) + (cosAngle * matrixView->forward.x);

    savedComponent = matrixView->right.y;
    matrixView->right.y = (cosAngle * savedComponent) + (negatedSin * matrixView->forward.y);
    matrixView->forward.y = (sinAngle * savedComponent) + (cosAngle * matrixView->forward.y);

    savedComponent = matrixView->right.z;
    matrixView->right.z = (cosAngle * savedComponent) + (negatedSin * matrixView->forward.z);
    matrixView->forward.z = (sinAngle * savedComponent) + (cosAngle * matrixView->forward.z);
}

/**
 * Yaws a matrix about the world y axis.
 *
 * @behavior Rotates the x and z components of every axis row and of the translation by yawAngle radians.
 * @param matrix Matrix, changed in place.
 * @param yawAngle Rotation angle in radians.
 */
void YawMatrix(CMatrix4 *matrix, f32 yawAngle) {
    struct CMatrix4 *matrixView = matrix;
    f32 sinAngle;
    f32 cosAngle;
    f32 negatedSin;
    f32 savedComponent;

    sinAngle = Gu_Sinf(yawAngle);
    cosAngle = Math_Cosf(yawAngle);
    negatedSin = -sinAngle;

    savedComponent = matrixView->right.x;
    matrixView->right.x = (savedComponent * cosAngle) + (matrixView->right.z * sinAngle);
    matrixView->right.z = (savedComponent * negatedSin) + (matrixView->right.z * cosAngle);

    savedComponent = matrixView->up.x;
    matrixView->up.x = (savedComponent * cosAngle) + (matrixView->up.z * sinAngle);
    matrixView->up.z = (savedComponent * negatedSin) + (matrixView->up.z * cosAngle);

    savedComponent = matrixView->forward.x;
    matrixView->forward.x = (savedComponent * cosAngle) + (matrixView->forward.z * sinAngle);
    matrixView->forward.z = (savedComponent * negatedSin) + (matrixView->forward.z * cosAngle);

    savedComponent = matrixView->m30;
    matrixView->m30 = (savedComponent * cosAngle) + (matrixView->m32 * sinAngle);
    matrixView->m32 = (savedComponent * negatedSin) + (matrixView->m32 * cosAngle);
}

/**
 * Rolls a matrix about its own forward axis.
 *
 * @behavior Rotates the right and up axes of the matrix against each other by rollAngle radians and leaves the forward axis and the translation alone.
 * @param matrix Matrix, changed in place.
 * @param rollAngle Rotation angle in radians.
 */
void RollMatrixLocal(CMatrix4 *matrix, f32 rollAngle) {
    struct CMatrix4 *matrixView = matrix;
    f32 sinAngle;
    f32 cosAngle;
    f32 negatedSin;
    f32 savedComponent;

    sinAngle = Gu_Sinf(rollAngle);
    cosAngle = Math_Cosf(rollAngle);
    negatedSin = -sinAngle;

    savedComponent = matrixView->right.x;
    matrixView->right.x = (cosAngle * savedComponent) + (sinAngle * matrixView->up.x);
    matrixView->up.x = (negatedSin * savedComponent) + (cosAngle * matrixView->up.x);

    savedComponent = matrixView->right.y;
    matrixView->right.y = (cosAngle * savedComponent) + (sinAngle * matrixView->up.y);
    matrixView->up.y = (negatedSin * savedComponent) + (cosAngle * matrixView->up.y);

    savedComponent = matrixView->right.z;
    matrixView->right.z = (cosAngle * savedComponent) + (sinAngle * matrixView->up.z);
    matrixView->up.z = (negatedSin * savedComponent) + (cosAngle * matrixView->up.z);
}

/**
 * Rolls a matrix about the world z axis.
 *
 * @behavior Rotates the x and y components of every axis row and of the translation by rollAngle radians.
 * @param matrixStorage Matrix, changed in place.
 * @param rollAngle Rotation angle in radians.
 */
void RollMatrix(CMatrix4 *matrixStorage, f32 rollAngle) {
    struct CMatrix4 *matrix = matrixStorage;
    f32 sinAngle;
    f32 cosAngle;
    f32 negatedSin;
    f32 savedComponent;

    sinAngle = Gu_Sinf(rollAngle);
    cosAngle = Math_Cosf(rollAngle);
    negatedSin = -sinAngle;

    savedComponent = matrix->right.x;
    matrix->right.x = (savedComponent * cosAngle) + (matrix->right.y * negatedSin);
    matrix->right.y = (savedComponent * sinAngle) + (matrix->right.y * cosAngle);

    savedComponent = matrix->up.x;
    matrix->up.x = (savedComponent * cosAngle) + (matrix->up.y * negatedSin);
    matrix->up.y = (savedComponent * sinAngle) + (matrix->up.y * cosAngle);

    savedComponent = matrix->forward.x;
    matrix->forward.x = (savedComponent * cosAngle) + (matrix->forward.y * negatedSin);
    matrix->forward.y = (savedComponent * sinAngle) + (matrix->forward.y * cosAngle);

    savedComponent = matrix->m30;
    matrix->m30 = (savedComponent * cosAngle) + (matrix->m31 * negatedSin);
    matrix->m31 = (savedComponent * sinAngle) + (matrix->m31 * cosAngle);
}

/**
 * Exchanges the up and forward axes of a matrix.
 *
 * @behavior Swaps the x, y and z of the up axis with those of the forward axis.
 * @param object Matrix, changed in place.
 */
void SwapMatrixUpForward(struct CMatrix4 *object) {
    float t;
    t = object->up.x;
    object->up.x = object->forward.x;
    object->forward.x = t;

    t = object->up.y;
    object->up.y = object->forward.y;
    object->forward.y = t;

    t = object->up.z;
    object->up.z = object->forward.z;
    object->forward.z = t;
}

/**
 * Copies a matrix with its up and forward axes exchanged.
 *
 * @behavior Copies the right axis and the translation as they are, writes the source forward axis as the up axis and the source up axis as the forward axis, and sets the fourth column to 0 and the homogeneous entry to 1.
 * @param dst Receives the matrix.
 * @param src Matrix to copy.
 */
void Graphu64_CopySwappedMatrixBasis(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[4] = src[8];
    dst[5] = src[9];
    dst[6] = src[10];
    dst[8] = src[4];
    dst[9] = src[5];
    dst[10] = src[6];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[3] = dst[7] = dst[11] = 0.0f;
    dst[15] = g_translationAndSwappedBasisUnitConstants[1];
}

/**
 * Exchanges the y and z coordinates of a matrix.
 *
 * @behavior Swaps the y and z of each of the three axes and of the translation.
 * @param object Matrix, changed in place.
 */
void Graphu64_SwapMatrixCoordinates(struct CMatrix4 *object) {
    float t;
    t = object->right.y;
    object->right.y = object->right.z;
    object->right.z = t;

    t = object->up.y;
    object->up.y = object->up.z;
    object->up.z = t;

    t = object->forward.y;
    object->forward.y = object->forward.z;
    object->forward.z = t;

    t = object->m31;
    object->m31 = object->m32;
    object->m32 = t;
}

/**
 * Copies a matrix with its y and z coordinates exchanged.
 *
 * @behavior Writes the y and z of each axis and of the translation in swapped order, and sets the fourth column to 0 and the homogeneous entry to 1.
 * @param dst Receives the matrix.
 * @param src Matrix to copy.
 */
void Graphu64_CopySwappedMatrixCoordinates(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[2];
    dst[2] = src[1];
    dst[4] = src[4];
    dst[5] = src[6];
    dst[6] = src[5];
    dst[8] = src[8];
    dst[9] = src[10];
    dst[10] = src[9];
    dst[12] = src[12];
    dst[13] = src[14];
    dst[14] = src[13];
    dst[3] = dst[7] = dst[11] = 0.0f;
    dst[15] = g_swappedCoordinatesAndWrapConstants[0];
}

/**
 * Interpolates between two values of a periodic quantity along the shorter way round.
 *
 * @behavior Wraps both values into one period, moves the second by one period when that makes the gap shorter, interpolates by the fraction and wraps the result.
 * @param fraction Blend from 0 (first) to 1 (second).
 * @param first First value.
 * @param second Second value.
 * @return The interpolated value inside one period.
 */
f32 Graphu64_InterpolateWrappedValue(f32 fraction, f32 first, f32 second) {
    f32 wrappedDifference;
    f32 result;

    Graphu64_WrapPeriodicValue(&first);
    Graphu64_WrapPeriodicValue(&second);
    if (first > second) {
        wrappedDifference = second + g_swappedCoordinatesAndWrapConstants[1];
        if ((wrappedDifference - first) < (first - second)) {
            second = wrappedDifference;
        }
    } else {
        wrappedDifference = second - g_wrappedInterpolationPeriod;
        if ((first - wrappedDifference) < (second - first)) {
            second = wrappedDifference;
        }
    }
    result = first + (fraction * (second - first));
    Graphu64_WrapPeriodicValue(&result);
    return result;
}

/**
 * Measures the signed gap between two values of a periodic quantity.
 *
 * @behavior Wraps both values into one period, moves the second by one period when that makes the gap shorter, and returns the first minus the second.
 * @param firstValue First value.
 * @param secondValue Second value.
 * @return The signed difference by the shorter way round.
 */
f32 Graphu64_GetWrappedDifference(f32 firstValue, f32 secondValue) {
    f32 wrappedSecond;

    Graphu64_WrapPeriodicValue(&firstValue);
    Graphu64_WrapPeriodicValue(&secondValue);
    if (firstValue > secondValue) {
        wrappedSecond = secondValue + g_wrappedDifferenceUpperPeriod;
        if ((wrappedSecond - firstValue) < (firstValue - secondValue)) {
            secondValue = wrappedSecond;
        }
    } else {
        wrappedSecond = secondValue - g_wrappedDifferenceAndApproachConstants[0];
        if ((firstValue - wrappedSecond) < (secondValue - firstValue)) {
            secondValue = wrappedSecond;
        }
    }
    return firstValue - secondValue;
}

/**
 * Wraps a periodic value into one period.
 *
 * @behavior Adds the period step while the value is below the lower limit, then subtracts the wrap step while it is at or above the upper limit.
 * @param value Value, wrapped in place.
 */
void Graphu64_WrapPeriodicValue(f32 *value)
{
    {
        f32 wrappedValue;
        f32 limit;
        f32 step;

        wrappedValue = *value;
        limit = g_wrappedDifferenceAndApproachConstants[1];
        if (wrappedValue < limit) {
            step = g_boundedApproachStepConstants[0];
            do {
                wrappedValue += step;
                *value = wrappedValue;
            } while (wrappedValue < limit);
        }
    }
    {
        f32 wrappedValue;
        f32 limit;
        f32 step;

        wrappedValue = *value;
        limit = g_boundedApproachStepConstants[1];
        if (limit <= wrappedValue) {
            step = g_wrappedApproachStep;
            do {
                wrappedValue -= step;
                *value = wrappedValue;
            } while (limit <= wrappedValue);
        }
    }
}

/**
 * Multiplies two quaternions.
 *
 * @behavior Writes the Hamilton product of the left and right quaternions, stored as x, y, z, w.
 * @param productQuaternion Receives the product.
 * @param leftQuaternion Left quaternion.
 * @param rightQuaternion Right quaternion.
 */
void MultiplyQuaternions(void *productQuaternion, void *leftQuaternion, void *rightQuaternion) {
    f32 *out = (f32 *)productQuaternion;
    f32 *savedComponent = (f32 *)leftQuaternion;
    f32 *b = (f32 *)rightQuaternion;

    out[0] = ((b[3] * savedComponent[0]) - (b[2] * savedComponent[1]))
             + (b[1] * savedComponent[2]) + (b[0] * savedComponent[3]);
    out[1] = ((b[2] * savedComponent[0]) + (b[3] * savedComponent[1]))
             - (b[0] * savedComponent[2]) + (b[1] * savedComponent[3]);
    out[2] = (-b[1] * savedComponent[0]) + (b[0] * savedComponent[1])
             + (b[3] * savedComponent[2]) + (b[2] * savedComponent[3]);
    out[3] = ((-b[0] * savedComponent[0]) - (b[1] * savedComponent[1]))
             - (b[2] * savedComponent[2]) + (b[3] * savedComponent[3]);
}

/**
 * Scales a quaternion to unit length in place.
 *
 * @behavior Divides each of the four components by the quaternion's length. A zero quaternion is left alone.
 * @param rotation Quaternion as x, y, z, w.
 */
void Graphu64_NormalizeQuaternion(f32 *rotation) {
    f32 mag;
    f32 scale;

    mag = Gu_Sqrtf((rotation[0] * rotation[0]) + (rotation[1] * rotation[1]) + (rotation[2] * rotation[2]) + (rotation[3] * rotation[3]));
    if (mag != 0.0f) {
        scale = g_planeProjectionNormalScale / mag;
        rotation[0] = rotation[0] * scale;
        rotation[1] = rotation[1] * scale;
        rotation[2] = rotation[2] * scale;
        rotation[3] = rotation[3] * scale;
    }
}

/* Builds a rotation matrix from a quaternion with zero translation and a unit homogeneous corner. */

/**
 * Builds a rotation matrix from a quaternion.
 *
 * @behavior Fills the upper 3x3 block of the 4x4 matrix with the rotation the quaternion describes, sets the fourth column and the translation row to 0 and the homogeneous entry to 1.
 * @param q Quaternion as x, y, z, w.
 * @param m Receives the 4x4 matrix.
 */
void MatrixFromQuaternion(f32 *q, f32 *m)
{
  f32 x = q[0];
  f32 xx = x * x;
  f32 y = q[1];
  f32 yy = y * y;
  f32 z = q[2];
  f32 zz = z * z;
  f32 w = q[3];
  f32 ww = w * w;
  f32 x2 = x + x;
  f32 xy = x2 * y;
  f32 w2 = w + w;
  f32 wz = w2 * z;
  f32 xz = x2 * z;
  f32 wy = w2 * y;
  f32 yz = (y + y) * z;
  f32 r0 = ((ww + xx) - yy) - zz;
  f32 r1 = xy + wz;
  f32 r2 = xz - wy;
  f32 r4 = xy - wz;
  f32 r5 = ((ww - xx) + yy) - zz;
  f32 r6 = yz + (w2 * x);
  f32 r8 = xz + wy;
  f32 r9 = yz - (w2 * x);
  f32 r10 = ((ww - xx) - yy) + zz;
  m[3] = 0.0f;
  m[7] = 0.0f;
  m[11] = 0.0f;
  m[12] = 0.0f;
  m[13] = 0.0f;
  m[14] = 0.0f;
  m[15] = g_axisAngleMatrixHomogeneousScale;
  m[0] = r0;
  m[1] = r1;
  m[2] = r2;
  m[4] = r4;
  m[5] = r5;
  m[6] = r6;
  m[8] = r8;
  m[9] = r9;
  m[10] = r10;
}

/**
 * Blends two quaternions component by component.
 *
 * @behavior Stores left plus t times (right minus left) for each component. The result is not renormalised.
 * @param cQuatern Receives the blend.
 * @param t Blend from 0 (left) to 1 (right).
 * @param savedComponent Left quaternion.
 * @param b Right quaternion.
 */
void Graphu64_InterpolateQuaternionComponents(CQuatern *cQuatern, f32 t, void *savedComponent, void *b) {
    CQuatern *left = savedComponent;
    CQuatern *right = b;

    cQuatern->x = left->x + (t * (right->x - left->x));
    cQuatern->y = left->y + (t * (right->y - left->y));
    cQuatern->z = left->z + (t * (right->z - left->z));
    cQuatern->w = left->w + (t * (right->w - left->w));
}

/**
 * Turns a rotation toward a target rotation over time.
 *
 * @behavior Measures the angle between the two quaternions. A nonzero angle moves the rotation toward the target by a step that scales with the angle and the frame time, clamped to 0 through 1, using the linear fallback interpolation.
 * @param rotation Rotation quaternion, changed in place.
 * @param target Target quaternion.
 */
void Graphu64_ApproachQuaternion(CQuatern *rotation, CQuatern *target) {
    CQuatern result;
    f32 angle;
    f32 blend;
    f32 t;

    angle = Graphu64_ArcCos((rotation->x * target->x) + (rotation->y * target->y) + (rotation->z * target->z) + (rotation->w * target->w));
    if (angle != 0.0f) {
        t = 1.0f - ((angle - (((angle * 0.1388889f) + 1.7453293e-4f) * g_frameElapsedTime)) / angle);
        if ((1.0f < t) || !(t < 0.0f)) {
            blend = 1.0f;
            if (!(blend < t)) {
                blend = t;
            }
        } else {
            blend = 0.0f;
        }
        Graphu64_InterpolateQuaternionWithLinearFallback(&result, blend, rotation, target);
        *rotation = result;
    }
}

/* GRAPHU64_BUILDLOOKATMATRIX.CPP */

/* Random results keep 31 bits so they are never negative. */
#define RANDOM_VALUE_MASK 0x7FFFFFFF

/* Builds a look-at view matrix (ultralib guLookAtF) from an eye, a target and an up vector,
   substituting a fallback x component when the up vector is parallel to the view direction.
 */

/* Returns the normalised cross product of a path node's two edge vectors, cached in g_cachedSurfaceNormal for the last node seen, with a default up vector for a null node. */

/**
 * Computes the cross product of a node's two ceiling edges and keeps it for the last node seen. Without a node it
 * is the default ceiling normal.
 * @param out Receives the product.
 * @param node Collision node, or null.
 * @return The output address.
 */
static inline CVector3 *cross_edges(CVector3 *out, Node75 *node) {
    CVector3 a;
    CVector3 b;
    CollisionBuildVertex *p;
    CollisionBuildVertex *q;

    if (node == 0) {
        g_cachedCeilingCrossProduct.x = 0;
        g_cachedCeilingCrossProduct.z = 0;
        g_cachedCeilingCrossProduct.y = g_defaultCeilingNormalY;
    } else if ((int)node != g_cachedCeilingCrossProductNode) {
        p = node->cur;
        q = node->prev;
        a.x = (p)->x - (q)->x;
        p = node->cur;
        q = node->prev;
        a.y = (p)->ceiling - (q)->ceiling;
        p = node->cur;
        q = node->prev;
        a.z = (p)->z - (q)->z;
        p = node->next;
        q = node->cur;
        b.x = (p)->x - (q)->x;
        p = node->next;
        q = node->cur;
        b.y = (p)->ceiling - (q)->ceiling;
        p = node->next;
        q = node->cur;
        b.z = (p)->z - (q)->z;
        Graphu64_CrossVectors(&g_cachedCeilingCrossProduct, &b, &a);
    }
    g_cachedCeilingCrossProductNode = (int)node;
    *out = g_cachedCeilingCrossProduct;
    return out;
}

/**
 * Placeholder with no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Graphu64_ReturnWithoutWork(void) {
}

/**
 * Resets both random number seeds.
 *
 * @behavior Sets the primary and secondary seeds to 0xE3F635E3.
 */
void Graphu64_ResetRandomSeeds(void) {
    g_primaryRandomSeed = 0xE3F635E3;
    g_secondaryRandomSeed = 0xE3F635E3;
}

/**
 * Draws a random number from the primary seed.
 *
 * @behavior Steps the primary seed with a linear congruential generator and returns its halves swapped, masked to the random value range.
 * @return The random number.
 */
s32 Graphu64_NextRandom(void) {
    u32 seed;

    seed = (g_primaryRandomSeed * 0xA84A5B53) + 0x58348C2D;
    g_primaryRandomSeed = seed;
    return ((seed << 16) | (seed >> 16)) & RANDOM_VALUE_MASK;
}

/**
 * Draws a random number from the secondary seed.
 *
 * @behavior Steps the secondary seed with the same generator as the primary seed and returns its halves swapped, masked to the random value range.
 * @return The random number.
 */
s32 Graphu64_NextRandomValue(void) {
    u32 seed;

    seed = (g_secondaryRandomSeed * 0xA84A5B53) + 0x58348C2D;
    g_secondaryRandomSeed = seed;
    return ((seed << 16) | (seed >> 16)) & RANDOM_VALUE_MASK;
}

/**
 * Draws a random float scaled by a range.
 *
 * @behavior Steps the primary seed, takes 15 bits of it and returns that scaled to the range times a fixed factor.
 * @param range Scale of the result.
 * @return A random float from 0 up to about the range.
 */
f32 Graphu64_RandomFloat(f32 range) {
    f64 value;
    s32 randomBits;
    u32 seed;

    seed = (g_primaryRandomSeed * 0xA84A5B53) + 0x58348C2D;
    randomBits = (s32)((seed >> 16) & 0x7FFF);
    value = (f64)randomBits;
    g_primaryRandomSeed = seed;
    if (randomBits < 0) {
        value = value + g_randomUnsignedFloatCorrection;
    }
    return (f32)value * range * g_randomFloatRangeScale;
}

/**
 * Computes an arc cosine from a lookup table.
 *
 * @behavior Scales the cosine into a table position and interpolates between the two nearest table samples. Negative inputs use the mirrored table and subtract the angle from the negative base angle.
 * @param cosineValue Cosine from -1 to 1.
 * @return Angle in radians.
 */
f32 Graphu64_ArcCos(f32 cosineValue) {
    f32 tableCoordinate;
    f32 interpolatedAngle;
    f32 lowerSample;
    s32 sampleIndex;
    s32 negativeInput;

    negativeInput = 1;
    if (cosineValue < 0.0f) {
        tableCoordinate = cosineValue * g_arcCosNegativeInputScale;
    } else {
        tableCoordinate = cosineValue * g_arcCosPositiveInputScale;
        negativeInput = 0;
    }
    sampleIndex = (s32) tableCoordinate;
    if ((f32) sampleIndex < g_arcCosInterpolationLimit) {
        lowerSample = g_arcCosLowerSamples[sampleIndex];
        interpolatedAngle = lowerSample + ((tableCoordinate - (f32) sampleIndex) * (g_arcCosUpperSamples[sampleIndex] - lowerSample));
        if (negativeInput != 0) {
            return g_arcCosNegativeAngleBase - interpolatedAngle;
        }
        return interpolatedAngle;
    }
    if (negativeInput != 0) {
        tableCoordinate = g_arcCosEndpoint;
        return g_arcCosNegativeEndpointBase - tableCoordinate;
    }
    return g_arcCosEndpoint;
}

/**
 * Moves a value by a velocity and keeps it inside a limit.
 *
 * @behavior Returns the value unchanged when the velocity pushes it further past the limit on either side. A velocity that works against the sign of the value is scaled up. Otherwise it adds the velocity times the frame time and clamps the result to the negative and positive limit.
 * @param value Current value.
 * @param velocity Change per tick.
 * @param limit Largest allowed absolute value.
 * @return The new value.
 */
f32 Graphu64_IntegrateBoundedValue(f32 value, f32 velocity, f32 limit) {
    if (velocity < 0.0f) {
        if (value <= -limit) {
            return value;
        }
    }
    if (0.0f < velocity) {
        if (limit <= value) {
            return value;
        }
    }
    if ((value < 0.0f && 0.0f < velocity) ||
        (0.0f < value && velocity < 0.0f)) {
        velocity *= g_boundedIntegrationAndEaseConstants[0];
    }
    value += velocity * g_frameElapsedTime;
    if (velocity < 0.0f) {
        if (value < -limit) {
            value = -limit;
        }
    } else if (limit < value) {
        value = limit;
    }
    return value;
}

/**
 * Moves a value toward zero over time.
 *
 * @behavior Reduces the magnitude of the value by the rate times the frame time and stops at 0 instead of passing it.
 * @param value Current value.
 * @param rate Change per tick.
 * @return The new value.
 */
f32 Graphu64_DecayToZero(f32 value, f32 rate) {
    f32 zero;

    zero = 0.0f;
    if (zero < value) {
        value -= rate * g_frameElapsedTime;
        if (value < zero) {
            value = zero;
        }
    } else if (value < zero) {
        value += rate * g_frameElapsedTime;
        if (zero < value) {
            value = zero;
        }
    }
    return value;
}

/**
 * Moves a value toward a target over time.
 *
 * @behavior Changes the value by the rate times the frame time toward the target and stops at the target instead of passing it.
 * @param current Current value.
 * @param target Target value.
 * @param rate Change per tick.
 * @return The new value.
 */
f32 Graphu64_ApproachValue(f32 current, f32 target, f32 rate) {
    f32 value;
    value = current;
    if (value < target) {
        value += rate * g_frameElapsedTime;
        if (target < value) {
            value = target;
        }
    }
    else if (target < value) {
        value -= rate * g_frameElapsedTime;
        if (value < target) {
            value = target;
        }
    }
    return value;
}

/**
 * Eases a value toward a target over time.
 *
 * @behavior A rate equal to the snap constant sets the value to the target at once. Otherwise it adds the remaining distance times the rate and the frame time and stops at the target instead of passing it.
 * @param value Value, changed in place.
 * @param target Target value.
 * @param rate Easing rate.
 */
void Graphu64_EaseValueToward(f32 *value, f32 target, f32 rate) {
    f32 current;
    f32 next;

    current = *value;
    next = (target - current) * rate * g_frameElapsedTime;
    if (rate == g_boundedIntegrationAndEaseConstants[1]) {
        *value = target;
    } else if (current < target) {
        *value += next;
        if (target < *value) {
            *value = target;
        }
    } else if (target < current) {
        *value += next;
        if (*value < target) {
            *value = target;
        }
    }
}

/**
 * Moves an integer by a velocity and keeps it inside a limit.
 *
 * @behavior Adds the velocity times the frame time, truncated, to the value. A negative velocity clamps to the negated limit and any other velocity clamps to the limit.
 * @param value Current value.
 * @param velocity Change per tick.
 * @param limit Largest allowed absolute value.
 * @return The new value.
 */
s32 Graphu64_IntegrateBoundedInteger(s32 value, s32 velocity, s32 limit)
{
  f32 velocityFloat;
  s32 nextValue;
  s32 directionalLimit;
  s32 exceedsLimit;
  directionalLimit = limit;
  velocityFloat = (f32) velocity;
  nextValue = value + ((s32) (velocityFloat * g_frameElapsedTime));
  if (velocityFloat < 0.0f)
  {
    directionalLimit = -directionalLimit;
    exceedsLimit = nextValue < directionalLimit;
  }
  else
  {
    exceedsLimit = directionalLimit < nextValue;
  }
  if (exceedsLimit != 0)
  {
    directionalLimit = directionalLimit;
    nextValue = directionalLimit;
  }
  if (directionalLimit)
  {
    return nextValue;
  }
  else
  {
    return nextValue;
  }
}

/**
 * Wraps a periodic value into one period and negates it.
 *
 * @behavior Adds the lower period step while the value is below the lower limit, subtracts the upper period step while it is above the upper limit, and returns the negation.
 * @param value Value to wrap.
 * @return The wrapped value with its sign flipped.
 */
f32 Graphu64_NegateWrappedValue(f32 value)
{
  unsigned char lowerBoundIndex;
  f32 val;
  val = value;
  lowerBoundIndex = 0;
  if (val < g_wrappedValueLowerConstants[lowerBoundIndex])
  {
    do
    {
      val += g_wrappedValueLowerConstants[1];
    }
    while (val < g_wrappedValueLowerConstants[lowerBoundIndex]);
  }
  if (g_wrappedValueUpperConstants[lowerBoundIndex] < val)
  {
    do
    {
      val -= g_wrappedValueUpperConstants[1];
    }
    while (g_wrappedValueUpperConstants[lowerBoundIndex] < val);
  }
  return -val;
}

/**
 * Measures the wrapped difference between two angles with its sign flipped.
 *
 * @behavior Wraps the second angle into one period, subtracts it from the first, wraps that difference into one period and returns the negation.
 * @param angleA First angle.
 * @param angleB Second angle.
 * @return The negated wrapped difference.
 */
f32 Graphu64_GetNegatedWrappedDifference(f32 angleA, f32 angleB) {
    f32 difference;
    f32 wrappedB;

    wrappedB = angleB;
    if (wrappedB < g_wrappedAngleLowerConstants) {
        do {
            wrappedB += *(&g_wrappedAngleLowerConstants + 1);
        } while (wrappedB < g_wrappedAngleLowerConstants);
    }
    if (g_wrappedAngleUpperConstants < wrappedB) {
        do {
            wrappedB -= *(&g_wrappedAngleUpperConstants + 1);
        } while (g_wrappedAngleUpperConstants < wrappedB);
    }
    difference = angleA - wrappedB;
    if (difference < g_wrappedDifferenceLowerConstants) {
        do {
            difference += *(&g_wrappedDifferenceLowerConstants + 1);
        } while (difference < g_wrappedDifferenceLowerConstants);
    }
    if (g_wrappedDifferenceUpperConstants < difference) {
        do {
            difference -= *(&g_wrappedDifferenceUpperConstants + 1);
        } while (g_wrappedDifferenceUpperConstants < difference);
    }
    return -difference;
}

/**
 * Draws a random value between two numbers.
 *
 * @behavior Steps the primary seed, reduces the draw to 10000 steps and mixes the two numbers by that share.
 * @param shakeMin Number mixed in by the draw.
 * @param shakeMax Number mixed in by the rest of the draw.
 * @return A value between the two numbers.
 */
f32 Graphu64_RandomBetween(f32 shakeMin, f32 shakeMax) {
    f32 blend;
    u32 seed;
    s32 randomValue;

    seed = (g_primaryRandomSeed * 0xA84A5B53) + 0x58348C2D;
    randomValue = ((seed << 16) | (seed >> 16)) & RANDOM_VALUE_MASK;
    randomValue = randomValue % 10000;
    blend = (f32)randomValue * g_randomBlendScale;
    g_primaryRandomSeed = seed;
    return (blend * shakeMin) + ((g_randomBlendUnitScale - blend) * shakeMax);
}

/**
 * Counts a timer down by the frame time.
 *
 * @behavior Subtracts the frame time from the countdown. A countdown that reaches 0 or below is set to 0 and reported as expired.
 * @param countdown Timer in ticks, changed in place.
 * @return 1 when the countdown expired, otherwise 0.
 */
s32 Graphu64_UpdateCountdown(f32 *countdown)
{
  f32 *expiredCountdown;
  float zeroCountdown;
  f32 *countdownPointer;
  f32 remaining;
  remaining = (*countdown) - g_frameElapsedTime;
  *countdown = remaining;
  countdownPointer = countdown;
  expiredCountdown = countdownPointer;
  zeroCountdown = 0.0f;
  if ((remaining <= 0.0f) == 0)
  {
    if (g_frameElapsedTime)
    {
      remaining = 0;
      return remaining;
    }
    else
    {
      remaining = 0;
      return remaining;
    }
  }
  *expiredCountdown = zeroCountdown;
  return 1;
}

/**
 * Builds a ground plane edge from two points.
 *
 * @behavior Stores both end points and the direction between them, and a horizontal normal perpendicular to the direction in the x and z plane.
 * @param geometryEdge Receives the edge.
 * @param startPoint Edge start.
 * @param endPoint Edge end.
 */
void Graphu64_InitializeEdge(GeometryEdge *geometryEdge, void *startPoint, void *endPoint) {
    CVector3 *a = startPoint;
    CVector3 *b = endPoint;
    f32 zdiff;

    geometryEdge->start = *a;
    geometryEdge->end = *b;
    geometryEdge->direction.x = b->x - a->x;
    geometryEdge->direction.y = b->y - a->y;
    zdiff = b->z - a->z;
    geometryEdge->normal.y = 0.0f;
    geometryEdge->normal.z = -geometryEdge->direction.x;
    geometryEdge->direction.z = zdiff;
    geometryEdge->normal.x = zdiff;
}

/**
 * Stores the unit direction of an edge scaled by its horizontal length.
 *
 * @behavior Divides the edge direction by its length in the x and z plane. A vertical edge gets a zero unit direction.
 * @param geometryEdge Edge, whose unit direction is written.
 */
void Graphu64_NormalizeEdgeHorizontal(GeometryEdge *geometryEdge)
{
    f32 magSq;
    f32 mag;
    f32 zOut;

    magSq = (geometryEdge->direction.x * geometryEdge->direction.x) +
            (geometryEdge->direction.z * geometryEdge->direction.z);
    zOut = 0.0f;
    if (magSq != 0.0f) {
        mag = Gu_Sqrtf(magSq);
        magSq = *(f32 *)&g_horizontalEdgeNormalizeScale / mag;
        geometryEdge->unitDirection.x = geometryEdge->direction.x * magSq;
        geometryEdge->unitDirection.y = geometryEdge->direction.y * magSq;
        zOut = geometryEdge->direction.z * magSq;
    } else {
        geometryEdge->unitDirection.x = 0.0f;
        geometryEdge->unitDirection.y = 0.0f;
    }
    geometryEdge->unitDirection.z = zOut;
}

/**
 * Stores the unit direction of an edge.
 *
 * @behavior Divides the edge direction by its full length. A zero length edge gets a zero unit direction.
 * @param geometryEdge Edge, whose unit direction is written.
 */
void Graphu64_NormalizeEdgeDirection(GeometryEdge *geometryEdge)
{
    f32 magSq;
    f32 mag;
    f32 zOut;

    magSq = (geometryEdge->direction.x * geometryEdge->direction.x) +
            (geometryEdge->direction.y * geometryEdge->direction.y) +
            (geometryEdge->direction.z * geometryEdge->direction.z);
    zOut = 0.0f;
    if (magSq != 0.0f) {
        mag = Gu_Sqrtf(magSq);
        magSq = g_edgeDirectionNormalizeScale / mag;
        geometryEdge->unitDirection.x = geometryEdge->direction.x * magSq;
        geometryEdge->unitDirection.y = geometryEdge->direction.y * magSq;
        zOut = geometryEdge->direction.z * magSq;
    } else {
        geometryEdge->unitDirection.x = 0.0f;
        geometryEdge->unitDirection.y = 0.0f;
    }
    geometryEdge->unitDirection.z = zOut;
}

/**
 * Finds where one edge crosses the line of another in the ground plane.
 *
 * @behavior Fails when the intersecting edge runs parallel to the edge plane's normal direction. Otherwise it writes the distance along the intersecting edge's direction at which the crossing happens.
 * @param edgePlane Edge that gives the line, as a geometry edge record.
 * @param intersectingEdge Edge that crosses it.
 * @param parameterOutput Receives the distance parameter.
 * @return 1 when a crossing exists, otherwise 0.
 */
s32 Graphu64_GetHorizontalIntersectionParameter(f32 *edgePlane, f32 *intersectingEdge, f32 *parameterOutput) {
    CVector3 delta;
    f32 directionDotNormal;
    s32 result;

    delta.x = intersectingEdge[0] - edgePlane[0];
    delta.z = intersectingEdge[2] - edgePlane[2];
    directionDotNormal = (intersectingEdge[6] * edgePlane[12]) + (intersectingEdge[8] * edgePlane[14]);
    result = 0;
    if (directionDotNormal != 0.0f) {
        result = 1;
        *parameterOutput = ((delta.x * edgePlane[12]) + (delta.z * edgePlane[14])) / -directionDotNormal;
    }
    return result;
}

/**
 * Tells which side of an edge a point lies on in the ground plane.
 *
 * @behavior Dots the vector from the edge start to the point with the edge's horizontal normal.
 * @param geometryEdge Edge.
 * @param pointPosition Point to test.
 * @return 1 when the point is on the positive side, otherwise 0.
 */
s32 Graphu64_IsPointOnPositiveEdgeSide(GeometryEdge *geometryEdge, void *pointPosition) {
    CVector3 *point = pointPosition;
    CVector3 normal;
    CVector3 delta;
    s32 result;

    normal = geometryEdge->normal;
    delta.x = point->x - geometryEdge->start.x;
    delta.z = point->z - geometryEdge->start.z;
    result = 0;
    if (!(((normal.x * delta.x) + (normal.z * delta.z)) <= 0.0f)) {
        result = 1;
    }
    return result;
}

/**
 * Builds a look-at matrix from an eye, a target and an up vector.
 *
 * @behavior Starts from the identity, takes the normalised look direction, builds the right axis from up cross look with a fallback when they are parallel, and builds the true up axis from look cross right. The axes and the negated eye projections fill the matrix.
 * @param mf Receives the 4x4 matrix.
 * @param xEye Eye x.
 * @param yEye Eye y.
 * @param zEye Eye z.
 * @param xAt Target x.
 * @param yAt Target y.
 * @param zAt Target z.
 * @param xUp Up x.
 * @param yUp Up y.
 * @param zUp Up z.
 */
void Graphu64_BuildLookAtMatrix(float mf[4][4], float xEye, float yEye, float zEye,
                   float xAt, float yAt, float zAt,
                   float xUp, float yUp, float zUp)
{
    float one, len, xLook, yLook, zLook, xRight, yRight, zRight;

    guMtxIdentF(mf);

    xLook = xAt - xEye;
    yLook = yAt - yEye;
    zLook = zAt - zEye;

    len = g_lookAtNormalizeAndFallbackConstants / Gu_Sqrtf(xLook * xLook + yLook * yLook + zLook * zLook);
    xLook *= len;
    yLook *= len;
    zLook *= len;

    xRight = yUp * zLook - zUp * yLook;
    yRight = zUp * xLook - xUp * zLook;
    zRight = xUp * yLook - yUp * xLook;
    if (xRight == 0.0f && yRight == 0.0f && zRight == 0.0f) {
        xRight = (&g_lookAtNormalizeAndFallbackConstants)[1];
    }
    one = g_lookAtHomogeneousScale;
    len = one / Gu_Sqrtf(xRight * xRight + yRight * yRight + zRight * zRight);
    xRight *= len;
    yRight *= len;
    zRight *= len;

    xUp = yLook * zRight - zLook * yRight;
    yUp = zLook * xRight - xLook * zRight;
    zUp = xLook * yRight - yLook * xRight;
    len = one / Gu_Sqrtf(xUp * xUp + yUp * yUp + zUp * zUp);
    xUp *= len;
    yUp *= len;
    zUp *= len;

    mf[0][0] = xRight;
    mf[1][0] = yRight;
    mf[2][0] = zRight;
    mf[3][0] = -(xEye * xRight + yEye * yRight + zEye * zRight);

    mf[0][1] = xUp;
    mf[1][1] = yUp;
    mf[2][1] = zUp;
    mf[3][1] = -(xEye * xUp + yEye * yUp + zEye * zUp);

    mf[0][2] = xLook;
    mf[1][2] = yLook;
    mf[2][2] = zLook;
    mf[3][2] = -(xEye * xLook + yEye * yLook + zEye * zLook);

    mf[0][3] = 0;
    mf[1][3] = 0;
    mf[2][3] = 0;
    mf[3][3] = one;
}

/**
 * Gives the unit surface normal of a path node.
 *
 * @behavior Returns the normalised cross product of the node's two edges, cached for the last node seen. A null node gives a vector straight up.
 * @param out Receives the unit normal.
 * @param node Path node, or 0.
 * @return The out pointer.
 */
CVector3 *Graphu64_GetCachedSurfaceNormal(CVector3 *out, Node75 *node) {
    if (node == 0) {
        ((CVector3 *)&g_cachedSurfaceNormal)->x = 0;
        ((CVector3 *)&g_cachedSurfaceNormal)->z = 0;
        ((CVector3 *)&g_cachedSurfaceNormal)->y = g_cachedSurfaceDefaultNormalY;
    } else if ((int)node != g_cachedSurfaceNormalNode) {
        cross_edges((CVector3 *)&g_cachedSurfaceNormal, node);
        Graphu64_NormalizeVec3((CVector3 *)&g_cachedSurfaceNormal);
    }
    *out = *(CVector3 *)&g_cachedSurfaceNormal;
    g_cachedSurfaceNormalNode = (int)node;
    return out;
}

/**
 * Gives the height of a path node's ceiling plane at a point.
 *
 * @behavior A null node gives 0. Otherwise it uses the cached cross product of the node's ceiling edges, recomputed for a new node, and solves the plane for the height at (x, z).
 * @param node Path node, or 0.
 * @param x World x.
 * @param z World z.
 * @return Plane height at the point.
 */
f32 Graphu64_GetTrianglePlaneHeight(Node75 *node, f32 x, f32 z) {
    CVector3 normal;
    CVector3 point;
    CVector3 a;
    CVector3 b;
    CollisionBuildVertex *p;
    CollisionBuildVertex *q;

    if (node == 0) {
        return 0.0f;
    }
    if ((int)node != g_cachedCeilingCrossProductNode) {
        p = node->cur;
        q = node->prev;
        a.x = (p)->x - (q)->x;
        p = node->cur;
        q = node->prev;
        a.y = (p)->ceiling - (q)->ceiling;
        p = node->cur;
        q = node->prev;
        a.z = (p)->z - (q)->z;
        p = node->next;
        q = node->cur;
        b.x = (p)->x - (q)->x;
        p = node->next;
        q = node->cur;
        b.y = (p)->ceiling - (q)->ceiling;
        p = node->next;
        q = node->cur;
        b.z = (p)->z - (q)->z;
        Graphu64_CrossVectors(&g_cachedCeilingCrossProduct, &b, &a);
    }
    normal = g_cachedCeilingCrossProduct;
    g_cachedCeilingCrossProductNode = (int)node;
    if (normal.y == 0.0f) {
        return (((CollisionBuildVertex *)node->prev)->ceiling +
                ((CollisionBuildVertex *)node->cur)->ceiling +
                ((CollisionBuildVertex *)node->next)->ceiling) * g_cachedSurfaceCeilingAverageScale;
    }
    p = node->prev;
    point.x = (p)->x;
    p = node->prev;
    point.y = (p)->ceiling;
    p = node->prev;
    point.z = (p)->z;
    return (((point.z - z) * normal.z) +
            ((point.x - x) * normal.x) + (point.y * normal.y)) /
           normal.y;
}

/* Keep this source unit's macros local to its body. */
#undef RANDOM_VALUE_MASK

/* GRAPHU64_INVERTAFFINEMATRIX_DATA.CPP */



/* DIRECTION_MATRIX_DEFAULT_UP_WORDS_DATA.CPP */


/* GRAPHU64.CPP */



#if defined(VERSION_US_REV1)
/* Scale and clamp pair per element of a full 4x4 matrix packed to s15.16 fixed point. */
const float g_fullMatrixFixedConversionPairs[16][2] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f,
};
#endif

#if defined(VERSION_US_REV1)
/* Scale and clamp pair per element of the 3x4 affine part of a matrix (rows 0-2 and translation, column 3 skipped). */
const float g_affineMatrixFixedConversionPairs[12][2] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
};
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const float g_fullMatrixFixedConversionPairs[16][2] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f,
};
#endif


#if defined(VERSION_EU)
const float g_affineMatrixFixedConversionPairs[12][2] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
};
#endif

/* GRAPHU64_CONVERT_MATRIX_TO_FIXED_CONSTANT_WORDS3_DATA.CPP */

#if defined(VERSION_US)
const float g_affineMatrixFixedConversionPairs[12][2] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
};
#endif

#if defined(VERSION_DE)
const float g_fullMatrixFixedConversionPairs[16][2] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f,
};
#endif

#if defined(VERSION_DE)
const float g_affineMatrixFixedConversionPairs[12][2] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
};
#endif

/* G_VECTORNORMALIZEUNITSCALE.CPP */


/* GRAPHU64_PROJECTONTOCROSSNORMAL_DATA.CPP */



/* K_GRAPHU64ENCODEDWORDS.CPP */



/* GRAPHU64_IDENTITYMATRIX_DATA.CPP */



/* G_MATRIXFIXEDRANGELIMITS.CPP */



/* GRAPHU64_PROJECT_POINT_CONSTANT_WORDS_DATA.CPP */



/* GRAPHU64_BUILDTRANSLATIONMATRIX_DATA.CPP */



/* GRAPHU64_BUILD_SCALE_MATRIX_CONSTANT_WORDS_DATA.CPP */



/* GRAPHU64_BUILDAXISANGLEMATRIX_DATA.CPP */



/* GRAPHU64_MATRIXFROMEULERXYZ_DATA.CPP */



/* GRAPHU64_BUILDPLANEPROJECTIONMATRIX_DATA.CPP */



/* K_GRAPHU64NEARONEANDONEFLOATS_US_REV1.CPP */



/* GRAPHU64_COPYSCALEDMATRIX_DATA.CPP */



/* BUILDPITCHMATRIX_DATA.CPP */



/* BUILD_YAW_MATRIX_CONSTANT_WORDS_DATA.CPP */



/* BUILDROLLMATRIX_DATA.CPP */



/* GRAPHU64_COPY_SWAPPED_MATRIX_BASIS_CONSTANT_WORDS_DATA.CPP */



/* GRAPHU64_COPYSWAPPEDMATRIXCOORDINATES_DATA.CPP */



/* GRAPHU64_INTERPOLATE_WRAPPED_VALUE_CONSTANT_WORDS_DATA.CPP */



/* GRAPHU64_GETWRAPPEDDIFFERENCE_DATA.CPP */



/* GRAPHU64_NORMALIZEQUATERNION_DATA.CPP */



/* MATRIXFROMQUATERNION_DATA.CPP */



/* GRAPHU64_NEGATEWRAPPEDVALUE_DATA.CPP */











/* GRAPHU64_GETNEGATEDWRAPPEDDIFFERENCE_DATA.CPP */





/* GRAPHU64_NORMALIZEEDGEHORIZONTAL_DATA.CPP */



/* GRAPHU64_NORMALIZEEDGEDIRECTION_DATA.CPP */



/* GRAPHU64_BUILDLOOKATMATRIX_DATA.CPP */









/* GRAPHU64_GETCACHEDSURFACENORMAL_DATA.CPP */





/* G_ARCCOSINETABLE_DE.CPP */



/* G_ARCCOSENDPOINT.CPP */


/* GRAPHU64_CONVERTMATRIXTOFIXED_DATA.CPP */

#if defined(VERSION_EU_X)
const float g_affineMatrixFixedConversionPairs[12][2] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
};
#endif

/* G_ARCCOSTABLE_EU_X.CPP */



/* G_PICKUPTRAILINGRODATAEUX.CPP */


/* GRAPHU64_PACKFIXEDMATRIX_DATA.CPP */

#if defined(VERSION_US)

#endif

/* STATINST_ADVANCERESOURCEKEY_DATA.CPP */


/* XPLUS_NEXTRANDOMINTEGER_DATA.CPP */

/* Retained data for this translation unit. */

const float g_invertAffineMatrixConstants[1] = {
    1.0f,
};

const float g_multiplyAffineMatricesConstants[1] = {
    1.0f,
};

const float g_projectOntoCrossNormalConstants[1] = {
    1.0f,
};

const float g_graphicsAngleConstants[3] = {
    -1.0f, 1.0f, 1.5707964f,
};

const float g_identityMatrixConstants[1] = {
    1.0f,
};

const float g_matrixFixedRangeLimits[2] = {
    32767.0f, -32767.0f,
};

const float g_projectPointConstants[1] = {
    1.0f,
};

const float g_buildTranslationMatrixConstants[1] = {
    1.0f,
};

const float g_buildScaleMatrixConstants[1] = {
    1.0f,
};

const float g_buildAxisAngleMatrixConstants[1] = {
    1.0f,
};

const float g_matrixFromEulerXYZConstants[1] = {
    1.0f,
};

const float g_buildPlaneProjectionMatrixConstants[1] = {
    1.0f,
};

const float k_nearUnitThresholdAndUnitFloats[4] = {
    0.999999f, 0.999999f, 1.0f, 1.0f,
};

const float g_copyScaledMatrixConstants[1] = {
    1.0f,
};

const float k_buildPitchMatrixUnit[1] = {
    1.0f,
};

const float g_buildYawMatrixConstants[1] = {
    1.0f,
};

const float k_buildRollMatrixUnit[1] = {
    1.0f,
};

const float g_copySwappedMatrixBasisConstants[1] = {
    1.0f,
};

const float g_copySwappedMatrixCoordinatesConstants[1] = {
    1.0f,
};

const float g_interpolateWrappedValueConstants[2] = {
    6.2831855f, 6.2831855f,
};

const float g_normalizeQuaternionConstants[1] = {
    1.0f,
};

const float k_matrixFromQuaternionUnit[1] = {
    1.0f,
};

const float g_wrappedValueScaleConstants[3] = {
    3.0e+01f, 0.0f, 3.051851e-05f,
};

const float g_arcCosConstants[5] = {
    -1023.0f, 1023.0f, 1023.0f, 3.1415927f, 3.1415927f,
};

const float g_integrateBoundedValueConstants[1] = {
    1.5f,
};

const float g_decayToZeroUnitConstant[1] = {
    1.0f,
};

const float g_graphuNegatewrappedvalueData[4] = {
    -3.1415927f, 6.2831855f, 3.1415927f, 6.2831855f,
};

const float g_graphuGetnegatedwrappeddifferenceData[8] = {
    -3.1415927f, 6.2831855f, 3.1415927f, 6.2831855f, -3.1415927f, 6.2831855f,
    3.1415927f, 6.2831855f,
};

const float g_randomBetweenConstants[2] = {
    0.00010001f, 1.0f,
};

const float g_normalizeEdgeHorizontalConstants[1] = {
    1.0f,
};

const float g_normalizeEdgeDirectionConstants[1] = {
    1.0f,
};

const float g_graphuBuildlookatmatrixData[3] = {
    -1.0f, 1.0f, 1.0f,
};

const float g_getCachedSurfaceNormalConstants[2] = {
    -1.0f, -1.0f,
};

const float g_getTrianglePlaneHeightConstants[1] = {
    0.33333334f,
};
#if defined(VERSION_US)
const float g_graphU_PackFixedMatrixConstantWords[32] = {
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f, 65536.0f, 2.1474836e+09f,
    65536.0f, 2.1474836e+09f,
};
#endif

const float g_vectorNormalizeUnitScale = 1.0f;
