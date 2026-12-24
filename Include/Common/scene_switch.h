#ifndef COMMON_SCENE_SWITCH_H
#define COMMON_SCENE_SWITCH_H
#include <Pr/ultratypes.h>
/**
 * @behavior Axis aligned 2D rectangle that stores minimum and maximum X and Z bounds.
 */
typedef struct Bounds2D37 { f32 minX,minZ,maxX,maxZ; } Bounds2D37;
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
 * @behavior Variable length table of 16-bit model ids that a scene switch picks from, with an entry count.
 */
struct SceneModelIdTable {
    s32 unused;
    s32 count;
    u16 entries[1];
};


struct SceneSwitchDescriptor;
/**
 * @behavior Descriptor of a scene change object that holds its type, flags, model id and kind.
 */
struct SceneSwitchDescriptor {
    s32 type;
    s32 flags;
    char pad8[4];
    s16 model;
    char padE[0x20 - 0xE];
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
typedef struct SceneStreamPair { f32 first, second; } SceneStreamPair;
extern struct SceneStreamPair g_cameraVolumeMaxYzPair;
#endif
