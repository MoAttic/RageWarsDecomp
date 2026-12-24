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
 * Display list mesh segment linked into a material group.
 *
 * @behavior Draws one list with its matrix, auxiliary data and texture scales.
 */
struct Mesh {
    /** Display list address. @behavior Drawing MUST call it. */
    u32 list;
    /** Matrix address. @behavior Drawing MUST load it first. */
    u32 matrix;
    /** Auxiliary address, the lights of the mesh. @behavior Lighting setup MUST read it. */
    u32 aux;
    /** Vertex address. @behavior Drawing MUST bind it as a segment. */
    u32 vertices;
    /** Texture scale in S. @behavior Texture setup MUST apply it. */
    u16 scaleS;
    /** Texture scale in T. @behavior Texture setup MUST apply it. */
    u16 scaleT;
    /** Set when addresses are segmented. @behavior Drawing MUST choose the address form by it. */
    s32 segmented;
    /** Word before the next mesh link. @readers none. @behavior Meaning unproven. */
    s32 pad;
    /** Next mesh of the group. @behavior MUST be null at the end. */
    struct Mesh *next;
};

struct Mesh;
typedef struct Mesh Mesh;

struct Material18;
/**
 * Material record of a model group.
 *
 * @behavior Drawing reads the flag word and the alpha byte when it blends the group.
 */
struct Material18 {
    /** Material flag bits. @behavior Bits 0x2000 and 0x4000 MUST select tiled and deferred drawing. */
    u32 flags;
    /** Render mode of the material. @behavior Blending MUST leave it unchanged. */
    s16 renderMode;
    /** Node type of the material. @behavior Blending MUST leave it unchanged. */
    u8 nodeType;
    /** Texture frame last loaded. @behavior Texture setup MUST own it. */
    u8 lastTextureFrame;
    /** Texture set resource. @behavior MAY be zero. */
    s32 texture;
    /** Size of the texture set. @behavior Blending MUST leave it unchanged. */
    u32 textureSetSize;
    /** Primary RGBA color. @behavior Blending MUST leave it unchanged. */
    u8 primaryColor[4];
    /** Red, green and blue of the secondary color. @behavior Blending MUST leave them unchanged. */
    u8 secondaryColor[3];
    /** Alpha of the secondary color. @behavior Blended drawing MUST use it as the primitive alpha. */
    u8 alpha;
};

struct Material18;
typedef struct Material18 Material18;

struct Group18;
/**
 * Model geometry group with a render mode, its material, its meshes and its links.
 *
 * @behavior The material group list draws each group in list order.
 */
struct Group18 {
    /** Upper bytes of the group key. @behavior Drawing MUST NOT read them.
     *  @readers Geometry_DrawMaterialGroups */
    u8 keyUpperBytes[3];
    /** Render pass, the low byte of the key. @behavior Material setup MUST receive it. */
    s8 mode;
    /** Material of the group. @behavior MUST NOT be null. */
    struct Material18 *material;
    /** First mesh of the group. @behavior MAY be null for an empty group. */
    struct Mesh *meshes;
    /** Last mesh of the group. @behavior Grouping MUST append after it. */
    struct Mesh *meshTail;
    /** Previous group. @behavior MAY be null at the front. */
    struct Group18 *previous;
    /** Next group. @behavior Deferred drawing MAY relink it. */
    struct Group18 *next;
};

struct GeometryModelInstanceEntry;
/**
 * Queued model instance waiting in a material group.
 *
 * @behavior Carries the display list data and parameters of one instance until the batch is drawn.
 */
struct GeometryModelInstanceEntry {
    /** Display list of the instance. @behavior Drawing MUST call it. */
    s32 *data;
    /** First model parameter, the matrix. @behavior Drawing MUST load it. */
    s32 modelParamFirst;
    /** Second model parameter, the lights. @behavior Lighting setup MUST read it. */
    s32 modelParamSecond;
    /** Third model parameter, the vertices. @behavior Drawing MUST bind it. */
    s32 modelParamThird;
    /** Texture scale in S from the material. @behavior Grouping MUST copy it. */
    u16 sourceHalfFirst;
    /** Texture scale in T from the material. @behavior Grouping MUST copy it. */
    u16 sourceHalfSecond;
    /** Segmented address flag. @behavior Drawing MUST choose the address form by it. */
    s32 modelParamFourth;
    /** Word before the next instance link. @readers none. @behavior Meaning unproven. */
    s32 pad;
    /** Next queued instance. @behavior MUST be null at the end. */
    struct GeometryModelInstanceEntry *next;
};

struct ResourceSource;
/**
 * Material read while model instances are grouped.
 *
 * @behavior Supplies the group key and the texture scales of each queued instance.
 */
struct ResourceSource {
    /** Material flag bits. @behavior Bits 0x700 MUST place the group in the translucent tree. */
    s32 flags;
    /** Material number. @behavior The group key MUST use it. */
    u16 id;
    /** Node type of the material. @behavior Grouping MUST leave it unchanged. */
    u8 nodeType;
    /** Texture frame last loaded. @behavior Grouping MUST leave it unchanged. */
    u8 lastTextureFrame;
    /** Texture set resource. @behavior MAY be zero. */
    s32 texture;
    /** Size of the texture set. @behavior Grouping MUST leave it unchanged. */
    u32 textureSetSize;
    /** Primary RGBA color. @behavior Grouping MUST leave it unchanged. */
    u8 primaryColor[4];
    /** Secondary RGBA color. @behavior Grouping MUST leave it unchanged. */
    u8 secondaryColor[4];
    /** Texture scale in S. @behavior Grouping MUST copy it to the instance. */
    u16 copiedHalfFirst;
    /** Texture scale in T. @behavior Grouping MUST copy it to the instance. */
    u16 copiedHalfSecond;
};

struct GeometryModelInstanceEntry;
struct NodeGeometryGroupModelInstances;
struct ResourceSource;
/**
 * Tree node keyed by material that holds the list of queued model instances.
 *
 * @behavior Groups instances of one material so they draw with one state setup.
 */
struct NodeGeometryGroupModelInstances {
    /** Material number and pass. @behavior Tree order MUST follow it. */
    u32 key;
    /** Material of the group. @behavior MUST match the key. */
    struct ResourceSource *source;
    /** First queued instance. @behavior MAY be null. */
    struct GeometryModelInstanceEntry *head;
    /** Last queued instance. @behavior New instances MUST append after it. */
    struct GeometryModelInstanceEntry *tail;
    /** Previous group in list order. @behavior MAY be null at the front. */
    struct NodeGeometryGroupModelInstances *prev;
    /** Next group in list order. @behavior MAY be null at the back. */
    struct NodeGeometryGroupModelInstances *next;
    /** Left child of the search tree. @behavior Keys under it MUST be smaller. */
    struct NodeGeometryGroupModelInstances *left;
    /** Right child of the search tree. @behavior Keys under it MUST be larger. */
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
