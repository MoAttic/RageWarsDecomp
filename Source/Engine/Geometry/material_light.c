#include "types.h"

/* The second half of the 16 byte light DMA starts at Light_t.dir. */
signed char g_geometryMaterialLightDirection[3] = { 0, 0, 0 };

/* The next eight bytes are outside the light transfer. */
#if defined(VERSION_DE)
f32 g_materialLightTail[2] __attribute__((aligned(8))) = { 0.0f, 1.5707964f };
#elif defined(VERSION_EU)
u32 g_materialLightTail[2] __attribute__((aligned(8))) = { 2814880, 2814880 };
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
f32 g_materialLightTail[2] __attribute__((aligned(8))) = { 0.08846038f, 0.07660268f };
#elif defined(VERSION_US)
char g_materialLightTail[8] __attribute__((aligned(8))) = "MPACT_FL";
#endif
