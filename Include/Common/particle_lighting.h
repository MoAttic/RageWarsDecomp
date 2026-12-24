#ifndef COMMON_PARTICLE_LIGHTING_H
#define COMMON_PARTICLE_LIGHTING_H
#include "types.h"

struct Shared_ParticleLighting;
typedef struct Shared_ParticleLighting Shared_ParticleLighting;
/**
 * @behavior Holds particle lighting with ambient and diffuse colors, a copy of each, and a signed light direction.
 */
struct Shared_ParticleLighting {
    u8 ambient[3], unusedAfterAmbient;
    u8 ambientCopy[3], unusedAfterAmbientCopy;
    u8 diffuse[3], reservedB;
    u8 diffuseCopy[3], reservedF;
    s8 direction[3];
    u8 padAfterDirection[5];
} __attribute__((aligned(4)));
extern struct Shared_ParticleLighting g_defaultParticleLighting;
#endif
