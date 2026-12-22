#include "Common/lens_flare.h"

#define FLARE_ALPHAS { { 24, 24, 24, 24, 24, 24, 24 } }
#define FLARE_COLORS { { \
    255, 150, 150, 255, 255, 150, 150, 255, 150, 150, 255, 255, \
    150, 150, 255, 200, 150, 255, 255, 150, 255 } }

FlareAlphas k_lensFlareAlphas = FLARE_ALPHAS;
FlareColors k_lensFlareColors = FLARE_COLORS;

#if defined(VERSION_EU)
/* The earlier image stores both arrays in one palette. */
struct {
    FlareAlphas alphas;
    FlareColors colors;
} g_skyLayerColorComponents = { FLARE_ALPHAS, FLARE_COLORS };
#endif
