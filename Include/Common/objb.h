#ifndef COMMON_OBJB_H
#define COMMON_OBJB_H
#include <Pr/ultratypes.h>
/**
 * @behavior Holds one of the eight 0x18 byte dynamic light pool records, linked into its lists by m_pPrev at +0 and m_pNext at +4.
 */
struct CDLight_t {
    struct CDLight_t *m_pPrev; /* previous light of the list */
    struct CDLight_t *m_pNext; /* next light of the list */
    struct LightData *m_pROMLight; /* light description from the ROM */
    f32 m_ColorFade; /* color fade amount */
    s16 x, y, z; /* light position */
    s16 m_bEnabled; /* nonzero while the light is in use */
};
#include "types.h"
#include "Common/level_track.h"
#include "Common/resident_event_handler.h"
#include "Common/audio_callbacks.h"
#include "Common/sharedplayer.h"
#include "Common/packed.h"
#include "Common/vector4f.h"
#include "Common/level_input.h"
#include "Common/particle_lighting.h"

struct CollisionBuildVertex;
struct LevelPlacedActorRecord;
struct Player;
struct Shared_Placed;




struct ObjB;
typedef struct ObjB ObjB;

struct Shared_World;


struct CROMLevel_t;
/**
 * @behavior Holds the ROM level lighting header with grid distance, directional and ambient light colors, lighting flags and light direction.
 */
struct CROMLevel_t {
    f32 m_GridDistance; /* world units per grid cell */
    u8 m_BlackRed, m_BlackGreen, m_BlackBlue; /* m_BlackColor of the level data, not read by the game code */
    u8 m_WhiteRed, m_WhiteGreen, m_WhiteBlue; /* m_WhiteColor of the level data, not read by the game code */
    u8 m_DirectionalLight[3]; /* directional light color */
    u8 m_AmbientLight[3]; /* ambient light color */
    u8 lightingFlags; /* +0x10: bit2 selects the scene fog effect */
    signed char m_Direction[3]; /* directional light direction */
};
struct CROMLevel_t;

struct ScreenMessageOwner;


struct ScreenMessageOwner;






struct CDLight_t;
typedef struct CDLight_t CDLight;

typedef IntrusiveList ListRec;


struct Floats;
typedef struct Floats Floats;


struct Node_Items_FindPlacedObjectsByKey;

struct ObjA;
typedef struct ObjA ObjA;










struct Node_Items_FindPlacedObjectsByKey;





struct CDLight_t;
struct CGameDynamicLight_t;

extern const float g_lightDirectionLength;

struct ObjA;







struct Shared_Placed;


extern short g_firstConnectedControllerPort;




struct Scene;





struct Scene;


struct Floats;
/**
 * @behavior Holds a block of six floats addressed by their byte offsets from 0x4 to 0x14.
 */
struct Floats {
    f32 reservedFloat;
    f32 floatAt4; /* float at 0x4 */
    f32 floatAt8; /* float at 0x8 */
    f32 floatAtC; /* float at 0xC */
    f32 floatAt10; /* float at 0x10 */
    f32 floatAt14; /* float at 0x14 */
};



struct ItemsHandleOwner;
/**
 * @behavior Views the owner of a resource handle and exposes two words at offset 0x11BC.
 */
struct ItemsHandleOwner {
    char pad[0x11BC];
    s32 first; /* first sound voice handle */
    s32 second; /* second sound voice handle */
};
typedef struct ItemsHandleOwner ResourceHandleOwner;


struct ObjB;
/**
 * @behavior Holds a placed scene object with its state, type, id, position, placement matrices, bounds, render state, timer and distance fade.
 */
struct ObjA {
    s8 state; /* placement state */
    s8 type; /* model variant */
    s8 shadowModel; /* shadow model variant */
    s8 texture; /* texture variant */
    u16 id; /* placement id */
    CVector3 position; /* +0x08: world position */
    void *segment; /* path segment of the object */
    struct StaticModelAnimationDescriptor *descriptor; /* +0x18 */
    s32 owner; /* model directory key */
    void **block; /* +0x20: cached resource block */
    FixedPointMatrix transform __attribute__((aligned(8))); /* +0x28: fixed placement matrix */
    char matrix[0x40]; /* +0x68: placement and attachment transform */
    s32 geometryIndex; /* +0xA8: selected model variant, initialized to -1 */
    s32 geometryKey; /* +0xAC: resource key of the selected variant */
    s32 geometrySize; /* +0xB0: resource size of the selected variant */
    void *geometryResource; /* +0xB4: held geometry resource */
    Box bounds; /* +0xB8: world bounds */
    s32 flagsD0; /* resource serial number */
    s32 surfaceType; /* +0xD4: placement surface selection */
    u16 flagsD8; /* instance flags */
    u8 colorFrame; /* colour animation frame */
    u32 timer; /* squared camera distance */
    s8 fade; /* signed: distance fade clamps negative values */
};

/**
 * @behavior Holds a placed model object with its room, definition, cached model resource, four matrices, bounds, scale, lighting and cached display list.
 */
struct ObjB {
    u8 state; /* instance category */
    s8 type; /* model variant */
    s8 shadowModel; /* shadow model variant */
    s8 material; /* texture variant */
    u16 id; /* object type */
    CVector3 position; /* +0x08: world position */
    void *room; /* region the object stands in */
    struct ActorDefinitionHeader *definition; /* +0x18 */
    CVector3 effectPosition; /* +0x1C: Simpinst_SpawnModelEffect */
    CVector3 motionAngles; /* +0x28: motion state cleared with the actor motion */
    void *attached; /* +0x34: attached actor */
    s32 motionState; /* +0x38 */
    s32 motionIndex; /* +0x3C */
    f32 floorHeight; /* +0x40 */
    CVector3 floorDirection; /* +0x44 */
    s32 animationKey; /* +0x50: model directory key */
    s32 loadedType; /* +0x54: cached model variant */
    s32 resource; /* model resource key */
    s32 resourceSize; /* model resource size */
    void **block; /* +0x60: cached paired geometry resource */
    FixedPointMatrix matrices[4] __attribute__((aligned(8))); /* +0x68: per buffer model, then shadow matrices */
    s32 collisionState; /* +0x168 */
    f32 collisionScale; /* +0x16C */
    s32 collisionFlags; /* +0x170 */
    f32 angle; /* +0x174: yaw */
    s32 angleState; /* +0x178 */
    Box bounds; /* +0x17C: world bounds */
    f32 scale; /* uniform model scale */
    f32 height; /* height above the position */
    u16 flags; /* instance flags */
    u16 placementId; /* bit index in the level's instance mask */
    f32 scaleTime; /* progress of the scale transition */
    f32 frameDelta; /* animation advance this frame */
    Shared_ParticleLighting lights; /* lighting sampled for the object */
    s32 scene; /* view bits of the room */
    Gfx *cached; /* cached display list */
};

extern void **Cache_RequestWordCountedResource(s32,void **,s32,void *,s32);
extern s32 g_sceneParticleEffectSectionTag;
extern s32 g_sceneGeometrySectionTag;
extern const char g_cartridgeIndex[];
extern char g_sceneDirectoryResourceTag;
extern const char g_textureSetsIndex[];
extern const char g_objectTypesText[];
extern const char g_objectsIndex[];
extern char g_sceneGeometryResourceTag;
extern const char g_particleEffects[];
extern const char g_binariesIndexText[];
extern const char g_particleSwooshes[];
extern char g_dynamicLightsResourceTag;
extern const char g_warpDests[];
extern const char g_curves[];
extern const char g_rumbleLabels[];
extern char g_rumbleTypesResourceTag;
extern const char g_graphicsetType[];
extern const char g_graphicsetIndex[];
extern const char g_cinemasIndexText[];
extern const char g_linkGroupTypes[];
extern const char g_constructBlLevelDataIndex[];
extern const char g_bloodlustWeaponData[];

extern void Geometry_ExpandModelWithSentinel(s32, s32);
extern const u8 g_constructMapObjectIndex[];
extern const char g_constructMapSimpModelsIndex[];
extern const u8 g_constructMapSimpleModel[];

/**
 * @behavior Holds one collision build vertex with its X, Y and Z coordinates and the ceiling height.
 */
typedef struct CollisionBuildVertex {
    f32 x; /* X coordinate */
    f32 y; /* Y coordinate */
    f32 z; /* Z coordinate */
    f32 ceiling; /* ceiling height */
} CollisionBuildVertex;
/**
 * @behavior Holds one collision build triangle with its kind, flags, three vertices, three adjacent triangles and a mask, or the packed region form.
 */
typedef union CollisionBuildTriangle {
    struct {
        u16 kind; /* triangle kind */
        u16 flags; /* triangle flags */
        struct CollisionBuildVertex *v[3]; /* corners */
        union CollisionBuildTriangle *adj[3]; /* adjacent triangles */
        s32 mask; /* mask word */
    } fields; /* named form */
    CGameRegion canonical; /* packed region form */
    s32 words[8]; /* whole record as words */
} CollisionBuildTriangle;
typedef Packed CollisionBuildFace;
extern void SetN64_TransposeRecords(void *src, void *dst, s32 copyBack);

extern void *memcpy(void *, const void *, unsigned int);
struct Node75;
extern struct Node75 *g_spawnReferenceFloorPolygon;
extern void Player_InitActorParts(struct Player *player, struct LevelPlacedActorRecord *rec, struct Node75 *mode, s32 index);
#endif
