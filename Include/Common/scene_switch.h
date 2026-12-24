#ifndef COMMON_SCENE_SWITCH_H
#define COMMON_SCENE_SWITCH_H
#include <Pr/ultratypes.h>
/**
 * @behavior Axis aligned 2D rectangle that stores minimum and maximum X and Z bounds.
 */
typedef struct Bounds2D37 {
    /** Smallest x. @behavior MUST NOT exceed maxX. */
    f32 minX;
    /** Smallest z. @behavior MUST NOT exceed maxZ. */
    f32 minZ;
    /** Largest x. @behavior MUST NOT be below minX. */
    f32 maxX;
    /** Largest z. @behavior MUST NOT be below minZ. */
    f32 maxZ;
} Bounds2D37;
#include "types.h"
#include "Common/vector4f.h"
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
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/sharedplayer.h"
struct SceneStreamPair;
struct LevelActor;


struct SceneModelIdTable;
typedef struct SceneModelIdTable SceneModelIdTable;

struct Shared_World;

struct Entity;


struct SceneSwitchDescriptor;
typedef struct SceneSwitchDescriptor SceneSwitchDescriptor;

struct SceneModelIdTable;
/**
 * Table of 16-bit model ids of a level.
 *
 * @behavior A scene switch picks a model from it by index.
 */
struct SceneModelIdTable {
    /** Byte stride of an entry. @behavior Readers MUST NOT assume it from the entry type. */
    s32 stride;
    /** Number of entries. @behavior Searches MUST stop at it. */
    s32 count;
    /** Model ids. @behavior MUST hold count values. */
    u16 entries[1];
};


struct SceneSwitchDescriptor;
/**
 * Descriptor of a scene change object.
 *
 * @behavior Scene_FindTrackedActors reads it to enable or disable the switch objects of a stage.
 */
struct SceneSwitchDescriptor {
    /** Definition type. @behavior 13 MUST mark a tracked switch. */
    s32 type;
    /** Flag word. @behavior Bit 4 MUST disable the switch. */
    s32 flags;
    /** Squared level of detail distance. @behavior The switch code MUST leave it unchanged. */
    f32 lodDistanceSquared;
    /** Model id of the switch. @behavior 3371 to 3374 MUST choose a stage preset record. */
    s16 model;
    /** Definition bytes 0xE to 0x1F. @readers none through this layout. @behavior Fields unproven. */
    char padE[0x20 - 0xE];
    /** Kind number. @behavior 3380 to 3383 MUST select the preset gated switches. */
    s32 kind;
};

struct SceneSwitchDescriptor;





struct Entity;



struct GlobalMode;


struct SceneModelIdTable;


struct GlobalMode;


struct ObjectSceneChangeInstanceModel;
#include "Common/model_instance.h"


struct ObjectSceneChangeInstanceModel;



struct ResourceBitGrid;
struct Pack;
extern void Visdata_DecodeRegionGrid(struct ResourceBitGrid *, s32, s32, struct Pack *, CVector3 *);

/**
 * @behavior Pair of float values that holds a first and a second streamed scene coordinate, such as the camera volume maximum Y and Z.
 */
typedef struct SceneStreamPair {
    /** First streamed value. @behavior For the camera volume it MUST be the maximum Y. */
    f32 first;
    /** Second streamed value. @behavior For the camera volume it MUST be the maximum Z. */
    f32 second;
} SceneStreamPair;
extern struct SceneStreamPair g_cameraVolumeMaxYzPair;
#endif
