#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The integral limit is 2^52. The hyperbolic tangent block stores
 * double precision reduction thresholds and rational coefficients. */
const struct {
    f64 epsilon[2];
    f64 rounding[2][5];
    f64 zero;
    char range[12];
    char nonnegative[8];
    char positive[8];
    f32 unit;
    char rotations[12];
    f32 limits[4][6];
    f32 endpoints[4];
    f32 inverseCoefficients[6];
    f32 rotationLimits[5];
    f64 fullTurn;
    f32 sineAngles[11];
    f32 sineCoefficients[5];
    char outputs[8];
    f32 pairedAngles[13];
    f32 pairedCoefficients[2][5];
    f32 phase;
    f64 tanhLimits[8];
    f64 numerator[3];
    f64 denominator[3];
    f64 origin;
    f32 scales[2];
    f32 atanCoefficients[8];
    f32 quadrantOffsets[9];
} __attribute__((packed)) g_earlyAngleMath = {
    { -2.7105049465376212e-20, 2.7105049465376212e-20 },
    {
        { 4503599627370496.0, 0.0, 4503599627370496.0, 4503599627370496.0, 1.0 },
        { 4503599627370496.0, 0.0, 4503599627370496.0, 4503599627370496.0, 1.0 },
    },
    0.0, "Range > 0", "x>=0", "x > 0", 1.0f, "Rotations",
    {
        { 1.0f, 1.0f, -1.0f, -1.0f, 0.0001f, -0.0001f },
        { 1.0f, 1.0f, -1.0f, -1.0f, 0.0001f, -0.0001f },
        { 1.0f, 1.0f, -1.0f, -1.0f, 0.0001f, -0.0001f },
        { 1.0f, 1.0f, -1.0f, -1.0f, 0.0001f, -0.0001f },
    },
    { 1.0f, 1.0f, -1.0f, -1.0f },
    { -0.0116805276f, 0.0308918804f, 0.0501743034f, 0.0889789909f, 0.214598805f, 1.57079625f },
    { 1.0f, 1.57079637f, 1.57079637f, 25.1327419f, -25.1327419f },
    6.2831854820251465,
    { 6.28318548f, 6.28318548f, 6.28318548f, 3.14159274f, 3.14159274f, -1.57079637f, 6.28318548f, 4.71238899f, 6.28318548f, 1.57079637f, 3.14159274f },
    { 2.75573188e-06f, 0.000198412701f, 0.00833333377f, 0.166666672f, 1.0f },
    "S && C",
    { 6.28318548f, 6.28318548f, 6.28318548f, 3.14159274f, 4.71238899f, 4.71238899f, 1.57079637f, 3.14159274f, 1.57079637f, 1.57079637f, 1.57079637f, 1.57079637f, 1.57079637f },
    {
        { 2.75573188e-06f, 0.000198412701f, 0.00833333377f, 0.166666672f, 1.0f },
        { 2.75573188e-06f, 0.000198412701f, 0.00833333377f, 0.166666672f, 1.0f },
    },
    1.57079637f,
    { 0.0, 25.299999237060547, 1.0, 0.5493061542510986, 1.0, 1.0, 0.5, 2.300000051524975e-10 },
    { -0.9643748998641968, 99.2259292602539, 1613.411865234375 },
    { 112.74474334716795, 2233.77197265625, 4840.23583984375 },
    0.0, { 1.0f, 1.0f },
    { -0.00405405788f, 0.0218612291f, 0.055909887f, 0.0964200422f, 0.139085338f, 0.199465364f, 0.333298564f, 0.999999344f },
    { 0.785398185f, -9.99999997e-07f, 9.99999997e-07f, -9.99999997e-07f, 9.99999997e-07f, 1.57079637f, -1.57079637f, 3.14159274f, 9.99999997e-07f },
};

const struct {
    f32 limits[4];
    char vertices[12];
    char distinct[12];
    f32 tolerance;
    char endpoints[16];
    f32 clipping[3];
    char outputCount[8];
    f32 scales[8];
    char rotation[12];
    f32 unit;
    char matrix[20];
    char destination[20];
    f32 coefficients[11];
    char translation[12];
    char left[8];
    char right[8];
    char scale[8];
    char transform[44];
    char normal[8];
} g_earlyPolygonChecks = {
    { 1.0f, 1.0f, -1.0f, -1.0f },
    "NVerts > 0",
    "Dest != Src",
    0.00999999978f,
    "CV && V0 && V1",
    { 0.00100000005f, -0.00100000005f, 0.5f },
    "NDest",
    {
        134217728.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
    },
    "Rotation",
    1.0f,
    "M && Va && Vb && Vc",
    "Dest && Rotation",
    {
        1.0f, 1.0f, 1.0f, -1.0f, -1.0f,
        9.99999975e-05f, 9.99999975e-05f, 1.0f, 1.0f, -1.0f,
        -1.0f,
    },
    "Translation",
    "Left",
    "Right",
    "Scale",
    "Dest && Scale && Rotation && Translation",
    "Normal",
};
#endif
