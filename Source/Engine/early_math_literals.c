#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The image splits the envelope log table after its first two samples. */
const struct {
    u32 padding;
    f64 logSamples[2];
} __attribute__((packed)) g_earlyLogStart = {
    0,
    { -0.9125369787216187, -0.7520719766616821 },
};

const struct {
    f64 logSamples[6];
    f32 unit;
    u32 padding;
    f64 bounds[8];
    f64 bins;
    f64 lnTwo;
    f64 scale;
    f64 initialRate;
    f64 fractionalLimit;
    f32 volumeScale;
    f32 maximum;
    f64 normalization[5];
    char symbol[4];
} __attribute__((packed)) g_earlyEnvelopeRates = {
    {
        -0.607683002948761, -0.4764379858970642, -0.3561440110206604,
        -0.24511200189590454, -0.14201900362968445, -0.04580400139093399,
    },
    1.0f, 0,
    { 1.0, 0.0, 1073741824.0, 0.0, 1.0, 0.5, 0.5, 0.0 },
    16.0,
    0.6931471824645996, 1073741824.0, 1.0, 65535.0,
    1.0f / 65536.0f, 1.0f,
    { 0.0, 1.0, 0.5, 0.5, 0.0 },
    "ARTe",
};

const struct {
    f32 maximumRate;
    f32 scale;
    f32 inverseScale;
    f32 zero;
} g_earlyReverbScales = {
    1.99996f, 32768.0f, 1.0f / 32768.0f, 0.0f,
};

/* The low word of piLow is stored in the next asset in both copies. */
struct EarlySineSeries {
    f64 polynomial[5];
    f64 inversePi;
    f64 piHigh;
    u32 piLowUpper;
} __attribute__((packed));

#define EARLY_SINE_SERIES { \
    { 1.0, -0.16666659550427756, 0.008333066246082155, \
      -0.0001980960290193795, 2.605780637968037e-06 }, \
    0.3183098861837907, 3.1415926218032837, 0x3E6110B4 \
}

const struct EarlySineSeries g_earlySineSeries = EARLY_SINE_SERIES;

const struct {
    f32 projection[2][6];
    struct EarlySineSeries sine;
} g_earlyProjectionSeries = {
    {
        { 0.0174532924f, 0.5f, -1.0f, 2.0f, 131072.0f, 2147483648.0f },
        { 0.0174532924f, 0.5f, -1.0f, 2.0f, 131072.0f, 2147483648.0f },
    },
    EARLY_SINE_SERIES,
};

/* The printf powers continue in the next section, starting inside 1e64. */
const struct {
    char symbol[8];
    f64 powers[6];
    u32 power64Upper;
} __attribute__((packed)) g_earlyDecimalPowers = {
    "PECIAL_P",
    { 10.0, 100.0, 10000.0, 100000000.0, 1e16, 1e32 },
    0x4D384F03,
};
#endif
