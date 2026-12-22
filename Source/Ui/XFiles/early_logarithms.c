#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The pool contains double precision constants. Some segment boundaries
 * split the high and low words of a double. */
const u32 g_earlyMathPadding = 0;

const struct {
    u32 infinityLow;
    f64 units[2];
    char source[48];
    char exponentCheck[8];
    f64 zeros[2];
} __attribute__((packed)) g_earlyExponentChecks = {
    0, { 1.0, 1.0 },
    "C:/Projects/DM/n64/Source/Ui/X_files/x_math.cpp", "eptr", { 0 },
};

const u32 g_earlyLogZeroWords[3] = { 0 };

/* NaturalLogDouble reduces the mantissa about sqrt(0.5). Its rational
 * polynomial is followed by the exp_inline reduction and coefficients. */
const struct {
    f64 sqrtHalf;
    f64 halves[7];
    f64 logNumerator[3];
    f64 logDenominator[3];
    f64 logCorrection[2];
    f64 logToDecimal;
    f64 expBounds[2];
    f64 expUnit;
    f64 toBinary;
    f64 rounding;
    f64 reduction[2];
    f64 expNumerator[3];
    f64 expDenominator[2];
    f64 expHalves[2];
} g_earlyLogAndExp = {
    0.7071067690849304,
    { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5 },
    { -0.7895611524581909, 16.383943557739258, 64.12494659423828 },
    { 35.66797637939453, 312.0322265625, 769.4993286132812 },
    { -0.00021219444170128557, 0.693359375 },
    0.4342944920063018,
    { -2.7105049465376212e-20, 2.7105049465376212e-20 },
    1.0, 1.4426950216293335, 0.5,
    { 0.693359375, 0.00021219444170128557 },
    { 1.652032915444579e-05, 0.006943599786609411, 0.25 },
    { 0.00049586285604164, 0.0555538684129715 },
    { 0.5, 0.5 },
};

#if defined(VERSION_EU)
const u32 g_earlyPositiveInfinityHigh = 0x7FF00000;
#endif
const u32 g_earlyPositiveInfinityLow = 0;
#if defined(VERSION_EU)
const u32 g_earlyNegativeInfinityHigh = 0xFFF00000;
#endif

const struct {
    u32 negativeInfinityLow;
    f64 values[7];
} __attribute__((packed)) g_earlyPowerSpecialCases = {
    0, { 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0 },
};
#endif
