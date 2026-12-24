#ifndef COMMON_PACKEDMESHMATERIAL_H
#define COMMON_PACKEDMESHMATERIAL_H
#include "types.h"
#include "Common/sharedplayer.h"
/**
 * Section zero of a packed mesh material, named after the original CROMSection record.
 *
 * @behavior Rumble_ExpandMeshMaterial MUST expand it into a MeshMaterial.
 */
typedef struct CROMSection {
    /** Id of the texture set. @behavior A value of -1 MUST mean no texture. */
    s32 textureId;
    /** Material flag bits. @behavior Flag 0x40 MUST set the low render mode bit. */
    s32 flags;
    /** Material number. @behavior The expansion MUST double it. */
    u16 renderMode;
    /** Node type of the material. @behavior The expansion MUST copy it. */
    u8 mode;
    /** Byte after the node type. @readers none. @behavior Meaning unproven. */
    u8 pad;
    /** Primary RGBA color. @behavior The expansion MUST copy it. */
    u8 primaryColor[4];
    /** Secondary RGBA color. @behavior The expansion MUST copy it. */
    u8 secondaryColor[4];
    /** Texture width multiplier. @behavior The expansion MUST copy it. */
    u16 width;
    /** Texture height multiplier. @behavior The expansion MUST copy it. */
    u16 height;
} CROMSection;
/**
 * Runtime material of a mesh, named after the original CGameSection record.
 *
 * @behavior Drawing reads its flags, render mode, texture and colors to set the graphics state.
 */
typedef struct MeshMaterial {
    /** Material flag bits. @behavior Drawing MUST test them for the texture and blend setup. */
    s32 flags;
    /** Render mode derived from the material number. @behavior Bit 0 MUST follow flag 0x40. */
    s16 renderMode;
    /** Node type of the material. @behavior Drawing MUST select its passes by it. */
    u8 mode;
    /** Texture frame last loaded. @behavior Texture setup MUST reload when it changes. */
    u8 lastTextureFrame;
    /** Texture set resource. @behavior A null value MUST mean an untextured material. */
    s32 texture;
    /** Size of the texture set. @behavior Texture lookup MUST set it with the resource. */
    u32 textureSetSize;
    /** Primary RGBA color. @behavior Drawing MUST use it as the primitive color. */
    u8 primaryColor[4];
    /** Secondary RGBA color. @behavior Drawing MUST use it as the environment color. */
    u8 secondaryColor[4];
    /** Texture width multiplier. @behavior Drawing MUST scale the S coordinate by it. */
    u16 width;
    /** Texture height multiplier. @behavior Drawing MUST scale the T coordinate by it. */
    u16 height;
} MeshMaterial;



struct Shared_Particle;


struct RncHeader;







struct ResourcePayloadSize;




extern const float g_packedFloatRandomScale;








extern float g_particleMaximumSearchDistance;




struct ResourcePayloadSize;




struct RncHeader;








extern float g_particleNearestEffectDistanceTuning;





extern double g_packedFloatRandomBias;





#endif
