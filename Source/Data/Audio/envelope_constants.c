#include "types.h"

/* Envelope rates use a 16 bit fractional part. */
f32 g_audioEnvelopeRateScale = 1.0f / 65536.0f;
f32 g_audioEnvelopeFallbackRate = 1.0f;

/* The normalization loops load separate copies of the two half constants. */
const f64 g_audioFrexpZero = 0.0;
const f64 g_audioFrexpUpperLimit = 1.0;
const f64 g_audioFrexpHalvingScale = 0.5;
const f64 g_audioFrexpLowerLimit = 0.5;
const f64 g_audioFrexpRestoreSignThreshold = 0.0;

/* No known consumer for the bytes before the resampler constants. */
#if defined(VERSION_DE)
const u8 g_audioEnvelopeTrailingBytes[8] = { 0x38 };
#elif defined(VERSION_EU)
const u8 g_audioEnvelopeTrailingBytes[8] = { 0x44, 0x16, 0, 0, 0x3F, 0x33, 0x33, 0x33 };
#elif defined(VERSION_US)
const u8 g_audioEnvelopeTrailingBytes[8] = { '_', 't', 12, 'm', '_', 'G', 'a', 'm' };
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
const u8 g_audioEnvelopeTrailingBytes[8] = { 0 };
#endif
