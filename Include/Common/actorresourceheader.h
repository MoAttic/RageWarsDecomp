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
/**
 * Leading part of an actor's AI state, starting at LevelActor::behaviorFlags.
 * @behavior Impact twist MUST NOT start in mode 60 or while the countdown is 23 or more.
 */
typedef struct ActorBoneTwistState {
    s32 flags; /* AI behaviour flags */
    s32 health; /* current health */
    s32 startHealth; /* health at spawn */
    u32 modelFlags; /* AI model flags */
    u8 tranqHealth; /* health left before tranquilizing */
    s8 flinchCountdown __attribute__((aligned(2))); /* remaining twist steps */
    s8 flinchTime; /* duration of the flinch */
    s8 flinchNode[4]; /* hit node followed by its three ancestors */
    CVector3 flinchAxis; /* unit twist axis of the flinch */
    f32 headTurn; /* head turn angle */
    f32 headTilt; /* head tilt angle */
    void *modeTable; /* AI mode table */
    void *modeInfo; /* entry of the running mode */
    s8 mode; /* running AI mode */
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
