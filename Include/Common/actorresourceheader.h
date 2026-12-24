#ifndef COMMON_ACTORRESOURCEHEADER_H
#define COMMON_ACTORRESOURCEHEADER_H
#include "types.h"
struct Node75;
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"

/**
 * Section zero of a model resource.
 * @behavior Readers MUST reach the record through section zero of the resource chosen by the actor's resource key.
 */
typedef struct ActorResourceHeader {
    Box bounds; /* model-space bounds */
    s8 headTrackStartNode; /* first node turned by head tracking */
    s8 headTrackEndNode; /* last node turned by head tracking */
    s8 headTrackFactor; /* head tracking weight */
    u16 variation; /* model variation id */
    u16 particleScale; /* particle scale: float stored as its high sixteen bits */
} ActorResourceHeader;

/**
 * Node record of model section five.
 * @behavior Records MUST be indexed with the byte stride stored in the section header.
 */
typedef struct ModelBoneRecord {
    CVector3 boundsCorners[8]; /* corners of the node's bounding box */
    f32 maxBounds; /* largest bounds extent */
    s8 parent; /* parent node index; -1 marks a root */
    u8 flags; /* node symbol bits; bits 0 and 1 both set block impact twist */
    u8 materialType; /* surface material of the node; node zero sets the render mode */
    f32 damageScaler; /* damage multiplier of a hit on the node */
    u32 eventMask; /* bits tested against the actor's mask before an event fires */
} ModelBoneRecord;
struct LevelActor;
struct CGameRegion_t;
struct SceneObject;
struct DrawContext;
/**
 * AI state of an actor, starting at LevelActor::behaviorFlags.
 * @behavior Impact twist MUST NOT start in mode 60 or while the countdown is 23 or more.
 */
typedef struct ActorBoneTwistState {
    s32 flags; /* AI behaviour flags */
    s32 health; /* current health */
    s32 startHealth; /* health at spawn */
    u32 modelFlags; /* AI model flags */
    u8 tranqHealth; /* health left before tranquilizing */
    s8 pad11; /* alignment byte of the original layout */
    s8 flinchCountdown; /* remaining twist steps */
    s8 flinchTime; /* duration of the flinch */
    s8 flinchNode[4]; /* hit node followed by its three ancestors */
    CVector3 flinchAxis; /* unit twist axis of the flinch */
    f32 headTurn; /* head turn angle */
    f32 headTilt; /* head tilt angle */
    void *modeTable; /* AI mode table */
    void *modeInfo; /* entry of the running mode */
    s8 mode; /* running AI mode */
    s8 modeLastFrame; /* mode of the previous frame */
    s8 modeBefore; /* mode before the running one */
    s8 action; /* running action */
    u32 modeLastFrameFlags; /* mode flags of the previous frame */
    u32 modeFlags; /* flags of the running mode */
    f32 modeTime; /* time in the running mode */
    f32 actionTime; /* time in the running action */
    CVector3 positionLastFrame; /* position of the previous frame */
    CVector3 desiredPosition; /* movement goal */
    f32 yawLastFrame; /* heading of the previous frame */
    f32 moveTime; /* time spent moving */
    struct LevelActor *leader; /* actor being followed */
    CVector3 targetOffset; /* aim offset from the target */
    struct LevelActor *targetOverride; /* forced target */
    f32 targetOverrideTime; /* time left on the forced target */
    struct LevelActor *sightTarget; /* actor in sight */
    struct CGameRegion_t *pathAvoidRegion; /* region the path avoids */
    struct LevelActor *pathTarget; /* actor the path leads to */
    f32 pathYaw; /* heading along the path */
    f32 pathHeight; /* height along the path */
    s32 pathTrack[2]; /* route cursor words */
    f32 startYaw; /* heading at spawn */
    CVector3 startPosition; /* position at spawn */
    struct CGameRegion_t *startRegion; /* region at spawn */
    CVector3 leashPosition; /* centre of the leash */
    struct CGameRegion_t *leashRegion; /* region of the leash */
    f32 animationSpeed; /* animation rate */
    f32 modeAnimationSpeed; /* animation rate of the mode */
    s16 animationType; /* running animation type */
    s8 animationIndex; /* animation variant */
    s8 animationPlayed; /* nonzero once the animation has played */
    u8 aggression; /* aggression level */
    u8 freezeTime; /* time left frozen */
    s8 pathFindCount; /* path finding attempts */
    s8 framesSinceLastPainSound; /* frames since the last pain sound */
    f32 deathRegionTimer; /* time in a death region */
    f32 onFireTimer; /* time left burning */
    CVector3 boreTarget; /* target of the bore */
    CVector3 boreCollisionNormal; /* surface normal hit by the bore */
    CVector3 laserSightSource; /* origin of the laser sight */
    void *attachedLoopingSound; /* looping sound on the actor */
    s8 useAlternateModel; /* nonzero selects the alternate model */
    s16 limbStatus; /* limb state bits */
    s8 pad104; /* alignment byte of the original layout */
    void (*advance)(void *, void *); /* per step update */
    void (*draw)(struct SceneObject *, void *, struct DrawContext *); /* draws the actor into a display list */
    void (*decreaseHealth)(void); /* damage handler */
    void (*collision)(void); /* collision handler */
    void (*hitByParticle)(void); /* particle hit handler */
    void (*calculateOrientation)(struct SceneObject *, void *); /* rebuilds the orientation matrix */
} ActorBoneTwistState;



struct LevelActor;



struct Node75;

extern const float g_maskedModelViewEffectScale;





struct Camera;
typedef struct Camera Camera;



struct LevelActor;



struct Scratch;
/**
 * Scratch area for matrix and vector math.
 * @behavior Callers MAY use any member as a temporary; no value persists between uses.
 */
struct Scratch {
    f32 first[4]; /* first temporary quad */
    f32 second[4]; /* second temporary quad */
    f32 in[4]; /* transform input */
    f32 out[4]; /* transform output */
    CVector3 position; /* temporary position */
    f32 positionPadding; /* fourth word behind the position */
    char matrix[64]; /* temporary matrix */
};

struct Scratch;
typedef struct Scratch Scratch;


struct LevelActor;

struct Camera;
/**
 * Draw settings seen by the projected model pass.
 * @behavior Callers MUST pass the same record that drives the normal model draw.
 */
struct Camera {
    s32 drawModel; /* nonzero draws the model */
    s32 drawShadow; /* nonzero draws the shadow */
    s32 cameraMatrices; /* address of the camera's matrix block */
    s32 view; /* model resource of the normal draw */
    s32 shadowModel; /* model resource of the projected draw */
};


extern const float g_actorDefaultOffsetValue;

extern const float g_affinePackUnsignedThresholdPairs[6][2];


union NavActor;

union NavActor;



struct AnimInfo;
typedef struct AnimInfo AnimInfo;



struct AnimInfo;
/**
 * Prepared animation sample of one model pose.
 * @behavior The frame fields MUST be prepared before any joint is sampled from this record.
 */
struct AnimInfo {
    char * boneIndexPairs; /* per-node translation and rotation track indices */
    char * initialOrientations; /* per-node CROMInitialOrientation_t records */
    void *translationFrames; /* translation track sections */
    void * rotationFrames; /* rotation track sections */
    s32 rotationFirst; /* word offset of the current rotation frame */
    s32 rotationNext; /* word offset of the next rotation frame */
    s32 translationFirst; /* word offset of the current translation frame */
    s32 translationNext; /* word offset of the next translation frame */
    f32 frameBlend; /* blend from the current to the next frame */
};



struct Shared_CollisionActor;



extern void Gobjinst_EuropeNoOperation(void);
extern void Gobjinst_EuropeAlternateNoOperation(void);
extern void Gobjinst_EuropeExtendedNoOperation(void);
extern void Gobjinst_EuropeExtendedAlternateNoOperation(void);
/**
 * Head of model section five: the section header and node zero.
 * @behavior Render mode MUST be read from the material type of node zero.
 */
struct ActorFrameMetadata {
    s32 nodeSize; /* byte stride of a node record */
    s32 nodeCount; /* number of node records */
    ModelBoneRecord rootNode; /* node zero */
};

extern void Graphu64_MultiplyMatrices(f32 *, f32 *, f32 *);
extern void Geometry_DrawResourceModel(s32, s32, void *, s32, void *, s32, s32);

extern CVector3 *Region_GetNodeEdgeCross(CVector3 *out, struct Node75 *node);

extern const char g_unitScaleMultiplierAnimObjectInfoRev1Text[];
extern char g_Geometry_ExpandExtendedModelAddress;
extern const char s_animModelIndexText[];
extern const char s_animatedModelText[];
/**
 * Initial pose of one bone.
 * @behavior Untracked joints MUST take their pose from this record.
 */
typedef struct CROMInitialOrientation_t {
    CVector3 position; /* joint translation */
    s16 m_RotX; /* quaternion x, fixed point */
    s16 m_RotY; /* quaternion y, fixed point */
    s16 m_RotZ; /* quaternion z, fixed point */
    s16 m_RotW; /* quaternion w, fixed point */
} CROMInitialOrientation_t;
/**
 * Event that an animation triggers at one frame.
 * @behavior Consumers MUST fire the event only for its frame and a node whose event mask passes.
 */
typedef struct CROMEventEntry_t {
    u16 frame; /* trigger frame */
    u16 effect; /* event or effect id */
    s16 bone; /* node index */
    CVector3 local; /* offset from the node */
    struct IntPair params; /* event parameters */
} CROMEventEntry;

#endif
