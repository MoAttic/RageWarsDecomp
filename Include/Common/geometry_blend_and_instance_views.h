#ifndef COMMON_GEOMETRY_BLEND_AND_INSTANCE_VIEWS_H
#define COMMON_GEOMETRY_BLEND_AND_INSTANCE_VIEWS_H
#include "types.h"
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
#include "Common/runtime_declarations.h"
struct Material18;
struct SharedModelTintMaterial;

struct Mesh;
/**
 * @behavior Display list mesh segment holding the list, matrix, auxiliary and vertex addresses, texture scales, segmented flag and the next mesh link.
 */
struct Mesh {
    u32 list;
    u32 matrix;
    u32 aux;
    u32 vertices;
    u16 scaleS;
    u16 scaleT;
    s32 segmented;
    s32 unused;
    struct Mesh *next;
};

struct Mesh;
typedef struct Mesh Mesh;

struct Material18;
/**
 * @behavior Partial material record exposing the flag word and the alpha byte used when blending a model group.
 */
struct Material18 {
    u32 flags;
    char pad4[0x13];
    u8 alpha;
};

struct Material18;
typedef struct Material18 Material18;

struct Group18;
/**
 * @behavior Model geometry group holding a render mode, its material, the list of meshes and the next group link.
 */
struct Group18 {
    char pad0[3];
    s8 mode;
    struct Material18 *material;
    struct Mesh *meshes;
    char padc[8];
    struct Group18 *next;
};

struct GeometryModelInstanceEntry;
/**
 * @behavior Queued model instance holding a data pointer, model parameters, two source half words and the next entry link.
 */
struct GeometryModelInstanceEntry {
    s32 *data;
    s32 modelParamFirst;
    s32 modelParamSecond;
    s32 modelParamThird;
    u16 sourceHalfFirst;
    u16 sourceHalfSecond;
    s32 modelParamFourth;
    s32 reservedWord;
    struct GeometryModelInstanceEntry *next;
};

struct ResourceSource;
/**
 * @behavior Resource source record holding flags, an identifier and two half words copied into model instance entries.
 */
struct ResourceSource {
    s32 flags;
    u16 id;
    u8 pad6[0x12];
    u16 copiedHalfFirst;
    u16 copiedHalfSecond;
};

struct GeometryModelInstanceEntry;
struct NodeGeometryGroupModelInstances;
struct ResourceSource;
/**
 * @behavior Tree node keyed by resource that holds the head and tail of its model instance list, with prev, next, left and right links.
 */
struct NodeGeometryGroupModelInstances {
    u32 key;
    struct ResourceSource *source;
    struct GeometryModelInstanceEntry *head;
    struct GeometryModelInstanceEntry *tail;
    struct NodeGeometryGroupModelInstances *prev;
    struct NodeGeometryGroupModelInstances *next;
    struct NodeGeometryGroupModelInstances *left;
    struct NodeGeometryGroupModelInstances *right;
};

extern void Geometry_BeginModelBatch(void);

struct Material;

extern void Geometry_InvalidateMaterialKeys(void);

struct GeometryModelInstanceEntry;
typedef struct GeometryModelInstanceEntry GeometryModelInstanceEntry;

extern u32 g_geometryPreviousModePreset;

extern void Geometry_SelectEffectModes(void);

extern float g_geometryLightDirectionScale;


struct ResourceSource;
typedef struct ResourceSource ResourceSource;

struct Owner104;

extern int g_geometryOverrideMaterial;



struct NodeGeometryGroupModelInstances;
typedef struct NodeGeometryGroupModelInstances NodeGeometryGroupModelInstances;

struct Material;

struct Owner104;


struct Group18;
typedef struct Group18 Group18;

extern void Geometry_NoOperation(void);

extern void Geometry_InitializeModelRenderState(void);

extern void Geometry_FlushModelBatch(void);

struct SharedModelTintMaterial;


struct Shared_World;
struct ObjectSceneChangeInstanceModel;

struct MeshMaterial;
struct CROMSection;
#endif
