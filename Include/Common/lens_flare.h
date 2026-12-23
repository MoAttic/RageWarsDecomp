#ifndef COMMON_LENS_FLARE_H
#define COMMON_LENS_FLARE_H
#include "types.h"

/**
 * @behavior Radius of each of the seven lens flare elements.
 */
typedef struct FlareRadii { f32 value[7]; } FlareRadii;
/**
 * @behavior Opacity of each of the seven lens flare elements.
 */
typedef struct FlareAlphas { s32 value[7]; } FlareAlphas;
/**
 * @behavior Red, green and blue components of each of the seven lens flare elements, stored as 21 words.
 */
typedef struct FlareColors { s32 value[21]; } FlareColors;
extern FlareRadii k_lensFlareRadii;
extern FlareAlphas k_lensFlareAlphas;
extern FlareColors k_lensFlareColors;
#endif
