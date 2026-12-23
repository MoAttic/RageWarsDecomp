#ifndef COMMON_PACKEDMESHMATERIAL_H
#define COMMON_PACKEDMESHMATERIAL_H
#include "types.h"
#include "Common/sharedplayer.h"
/**
 * @behavior Holds section zero of packed and expanded mesh resources: texture id, flags, render mode, colors and texture size.
 */
typedef struct CROMSection {
    s32 textureId;
    s32 flags;
    u16 renderMode;
    u8 mode;
    u8 reservedB;
    u8 primaryColor[4];
    u8 secondaryColor[4];
    u16 width;
    u16 height;
} CROMSection;
/**
 * @behavior Holds one mesh material with its flags, render mode, texture pointer, primary and secondary colors and texture size.
 */
typedef struct MeshMaterial {
    s32 flags;
    s16 renderMode;
    u8 mode;
    u8 reserved7;
    s32 texture;
    u8 reservedC[4];
    u8 primaryColor[4];
    u8 secondaryColor[4];
    u16 width;
    u16 height;
} MeshMaterial;



struct Shared_Particle;


struct RncCompressedResourceHeaderView;
typedef struct RncCompressedResourceHeaderView RncCompressedResourceHeaderView;







struct ResourcePayloadSizeView;
typedef struct ResourcePayloadSizeView ResourcePayloadSizeView;




extern const float g_packedFloatRandomScale;








extern float g_particleMaximumSearchDistance;




struct ResourcePayloadSizeView;




struct RncCompressedResourceHeaderView;








extern float g_particleNearestEffectDistanceTuning;





extern double g_packedFloatRandomBias;





#endif
