#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier matrix and vector diagnostics. The alternate image starts at the unit scales. */

const struct {
#if defined(VERSION_EU)
    char healthSuffix[8];
    f32 componentLimits[4];
#endif
    f32 units[10];
    char sourcePath[48];
    char distinctMatrices[16];
    char firstRow[20];
    char secondRow[20];
    char thirdRow[20];
    char fourthRow[20];
    char failure[8];
    f32 lightScales[3];
    char lightDirection[28];
    f32 constants[85];
} g_graphicsMatrixChecks = {
#if defined(VERSION_EU)
    "ALTH25\004", { 32767.0f, 32767.0f, -32767.0f, -32767.0f },
#endif
    {
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    },
    "C:/Projects/DM/n64/Source/Engine/graphu64.cpp",
    "mfThis != mfIn",
    "mfIn[0][3] == 0.0f",
    "mfIn[1][3] == 0.0f",
    "mfIn[2][3] == 0.0f",
    "mfIn[3][3] == 1.0f",
    "FALSE",
    { 1.0f, 1.0f, 1.0f },
    "pvLightDirection->y != 0.0f",
    {
        1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        0.999998987f, 0.999998987f, 1.0f, 1.0f, -1.0f,
        1.0f, 1.0f, 1.0f, 1.0f, 0.00100000005f,
        -1.0f, 1.0f, 0.00100000005f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f, 65536.0f,
        2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f,
        65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f,
        2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f,
        65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f,
        2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f,
        65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f,
        2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f,
        65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f,
        2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f,
        65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f,
        2.14748365e+09f, 65536.0f, 2.14748365e+09f, 65536.0f, 2.14748365e+09f,
    },
};

const struct {
    f32 constants[30];
    char magnitude[12];
    f32 rotation[52];
    char theta[8];
} g_graphicsVectorChecks = {
    {
        1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f,
        1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f,
        1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f,
        1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f,
        1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f,
        1.52587891e-05f, 1.52587891e-05f, 1.52587891e-05f, 1.0f, 1.0f,
    },
    "mag != 0.0f",
    {
        1.0f, 1.0f, 1.0f, 0.707106769f, 1.0f,
        1.0f, 0.138888881f, 0.000174532921f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        9.99999975e-05f, 10000.0f, 9.99999975e-05f, 10000.0f, 9.99999975e-05f,
        1.0f, 1.0f, 1.0f, 1.0f, 0.999989986f,
        0.999989986f, 2.0f, 2.0f, 1.0f, -1.0f,
        1.0f, 1.0f, -1.0f, -1.0f, 1.57079637f,
        1.0f, -1.0f, 1.0f, 1.0f, -1.0f,
        -1.0f, -1.0f, 1.0f, 1.57079637f, 0.0f,
        30.0f, 0.0f, 3.05185094e-05f, 6.28318548f, 6.28318548f,
        6.28318548f, 6.28318548f,
    },
    "pTheta",
};
#endif

#if defined(VERSION_EU)
const f32 g_graphicsLeadingConstants[4] = { 15.0f, 5.0f, 256.0f, 256.0f };
const char g_graphicsHealthPrefix[4] = "R_HE";
const char g_graphicsMatrixSuffix[4] = "m";
#endif
