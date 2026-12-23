#ifndef COMMON_LIGHTDATA_H
#define COMMON_LIGHTDATA_H
#include "types.h"

extern float g_cosineEaseAngleScale;

struct LightData;
/**
 * @behavior Light definition holding a falloff value, a near distance and a four byte color.
 */
struct LightData {
    u16 falloff;
    u16 near;
    u8 color[4];
};

struct LightData;
typedef struct LightData LightData;


extern int Defs_IsAddressInBufferRanges(u32 address);

struct UnitLight;
typedef struct UnitLight UnitLight;

extern int Defs_GetBitArrayByteCount(int bitCount);


struct UnitLight;
/**
 * @behavior Light in unit form holding a direction vector, a four byte color, a falloff, a near distance and a range.
 */
struct UnitLight {
    s16 dir[3];
    u8 color[4];
    s16 falloff;
    u16 near;
    u16 range;
};

extern void Defs_ToggleBit(u8 *bits, s32 bitIndex);

extern float g_cosineEaseUpperBound;


extern float g_cosineEaseOutputConstants;

extern f32 Defs_CosineEase(f32 fraction);

extern void Defs_NoOperation(void);
#endif
