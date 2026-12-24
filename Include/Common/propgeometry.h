#ifndef COMMON_PROPGEOMETRY_H
#define COMMON_PROPGEOMETRY_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include "Common/resident_event_handler.h"
#include "Common/manager.h"
#include "Common/runtime_declarations.h"
#include "Common/probe.h"
#include "Common/objb.h"
#include "Simpinst/simpinst_drawgroundshadow.h"





extern float g_simpleObjectScaleTransitionTiming;


extern float g_simpleObjectAlternateScaleTransitionTarget;







struct PackedPlacedPropDefinition;
/**
 * @behavior Stores the packed on-disk definition of a placed prop with its scale, ids, model, extents and grid cell.
 */
struct PackedPlacedPropDefinition {
    s32 value; /* surface type of the placement */
    f32 scale; /* uniform scale */
    u16 id; /* placement id */
    u16 segment; /* path segment index */
    u16 flags; /* instance flags */
    u16 model; /* actor definition index */
    s16 height; /* height in grid units */
    s8 extents[6]; /* bounds around the position */
    u8 placement; /* quarter turn and mirror bits */
    u8 cellX; /* grid cell x */
    u8 cellZ; /* grid cell z */
};



struct PlacedPropRecord;
/**
 * @behavior Holds one unpacked placed prop with its position, scale, extents, ids, model, flags and rotation bytes.
 */
struct PlacedPropRecord {
    s32 value; /* surface type of the placement */
    CVector3 position; /* world position */
    CVector3 scale; /* model scale */
    u16 extents[6]; /* bounds around the position, as float high halves */
    u16 id; /* placement id */
    u16 segment; /* path segment index */
    u16 model; /* actor definition index */
    u8 flags; /* instance flags */
    s8 rotation[4]; /* rotation quaternion scaled by 127 */
};

struct StaticModelAnimationDescriptor;
typedef struct StaticModelAnimationDescriptor StaticModelAnimationDescriptor;


struct StaticModelAnimationDescriptor;
/**
 * @behavior Describes the animation of a static model with its kind, gate, keys, argument, scene visibility flags and period.
 */
struct StaticModelAnimationDescriptor {
    s32 kind; /* definition kind */
    s32 gate; /* scene mask that shows the object */
    f32 radius; /* collision and draw radius */
    s16 character; /* definition id */
    s8 key; /* near model variant, -1 for none */
    s8 key2; /* far model variant, -1 for none */
    s8 shadowModel; /* near shadow model variant */
    s8 shadowModel2; /* far shadow model variant */
    s8 argument; /* texture variant */
    s32 flags; /* +0x14: scene visibility */
    u8 pad18[8];
    f32 speed; /* animation speed */
    union {
        s32 period; /* squared distance that selects the far model at twice this value */
        u32 radiusSquared; /* radius squared, stored when an instance is placed */
    };
};

struct StaticModelAnimationDescriptor;




extern float g_simpleObjectViewEffectScale;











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
 * Static instance seen as the owner of its cached model geometry.
 *
 * @behavior Geometry acquisition reads the directory key and caches the selected variant on the instance.
 */
struct ResourceOwner {
    struct ObjA instance; /* static instance that holds the geometry */
};
typedef struct ResourceOwner ResourceOwner;
extern const char s_statModelsIndexText[];
extern const char s_statModelText[];
extern char g_Geometry_ExpandBasicModelAddressDe[];

extern char s_staticObjectResourceTag[];

extern s32 Geometry_GetViewEffect(void);
#endif
