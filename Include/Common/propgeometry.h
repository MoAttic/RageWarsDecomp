#ifndef COMMON_PROPGEOMETRY_H
#define COMMON_PROPGEOMETRY_H
#include "types.h"
#include "Common/sharedplayer.h"
#include <platform_sdk.h>
#include "Common/resident_event_handler.h"
#include "Common/manager.h"
#include "Common/runtime_declarations.h"
#include "Common/probe.h"
#include "Simpinst/simpinst_drawgroundshadow.h"





extern float g_simpleObjectScaleTransitionTiming;


extern float g_simpleObjectAlternateScaleTransitionTarget;







struct PropGeometry;
typedef struct PropGeometry PropGeometry;



struct PackedPlacedPropDefinition;
/**
 * @behavior Stores the packed on-disk definition of a placed prop with its scale, ids, model, extents and grid cell.
 */
struct PackedPlacedPropDefinition {
    s32 value;
    f32 scale;
    u16 id;
    u16 segment;
    u16 flags;
    u16 model;
    s16 height;
    s8 extents[6];
    u8 placement;
    u8 cellX;
    u8 cellZ;
};



struct PlacedPropRecord;
/**
 * @behavior Holds one unpacked placed prop with its position, scale, extents, ids, model, flags and rotation bytes.
 */
struct PlacedPropRecord {
    s32 value;
    CVector3 position;
    CVector3 scale;
    char pad1C[0];
    u16 extents[6];
    u16 id;
    u16 segment;
    u16 model;
    u8 flags;
    s8 rotation[4];
};

struct PropGeometry;
/**
 * @behavior Describes the collision geometry of a prop with its kind, radius, variant, material, speed and squared radius.
 */
struct PropGeometry {
    s32 kind;
    char pad4[4];
    f32 radius;
    char padC[2];
    s8 variant;
    char padF[3];
    u8 material;
    char pad13[0xD];
    f32 speed;
    u32 radiusSquared;
};

struct StaticModelAnimationDescriptor;
typedef struct StaticModelAnimationDescriptor StaticModelAnimationDescriptor;


struct StaticModelAnimationDescriptor;
/**
 * @behavior Describes the animation of a static model with its kind, gate, keys, argument, scene visibility flags and period.
 */
struct StaticModelAnimationDescriptor {
    s32 kind;
    s32 gate;
    char pad8[6];
    s8 key;
    s8 key2;
    char pad10[2];
    s8 argument;
    char pad13;
    s32 flags; /* +0x14: scene visibility */
    char pad18[0xC];
    s32 period;
};

struct StaticModelAnimationDescriptor;




extern float g_simpleObjectViewEffectScale;








struct StaticModelMaterialDescriptor;
/**
 * @behavior Describes the material of a static model with its key byte at offset 0xE and its argument byte.
 */
struct StaticModelMaterialDescriptor {
    char pad0[0xE];
    s8 key;
    char padF[3];
    s8 argument;
};
struct StaticModelMaterialDescriptor;



extern f32 g_staticObjectSharedAngle;


struct PlacedPropRecord;
typedef struct PlacedPropRecord PlacedPropRecord;

extern float g_simpleObjectAlternateScaleTransitionFactor;




struct PackedPlacedPropDefinition;
typedef struct PackedPlacedPropDefinition PackedPlacedPropDefinition;

extern float g_simpleObjectAlternateScaleTransitionTiming;







extern char g_Simpinst_BuildLitGeometryResourceAddress;

extern const char s_litVerticesText[];

/**
 * @behavior Overlays a resource owner to expose its key, index, selected entry, size and resource pointer.
 */
typedef struct ResourceOwner { u8 pad0[0x1c]; s32 key; u8 pad20[0x88]; s32 index; s32 selected; s32 size; void *resource; } ResourceOwner;
extern const char s_statModelsIndexText[];
extern const char s_statModelText[];
extern char g_Geometry_ExpandBasicModelAddressDe[];

extern char s_staticObjectResourceTag[];

extern s32 Geometry_GetViewEffect(void);
#endif
