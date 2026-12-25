#ifndef COMMON_ACTORRESOURCEHEADER_H
#define COMMON_ACTORRESOURCEHEADER_H
#include "types.h"
#include "Common/vector.h"

struct Player;
struct LevelActor;
struct CGameRegion_t;
struct SceneObject;
struct DrawContext;
struct CCollisionInfo2_t;
struct InteractionModeInfo;

/**
 * The leading words of an intelligence record, ahead of its type settings.
 * @behavior The type settings MUST follow at the next word boundary.
 */
typedef struct IntelligenceHead {
    /** Intelligence type. @behavior MUST select the settings layout. */
    s32 kind;
    /** Intelligence flags. @behavior MUST match the intelligence record. */
    s32 flags;
    /** Squared level of detail distance. @behavior MUST match the intelligence record. */
    f32 lodDistanceSquared;
    /** Definition id. @behavior MUST match the intelligence record. */
    s16 id;
    /** Model. @behavior MUST match the intelligence record. */
    u8 model;
    /** Second model. @behavior MUST match the intelligence record. */
    u8 secondModel;
    /** Shadow model. @behavior MUST match the intelligence record. */
    u8 shadowModel;
    /** Second shadow model. @behavior MUST match the intelligence record. */
    u8 secondShadowModel;
    /** Texture. @behavior MUST match the intelligence record. */
    u8 texture;
} IntelligenceHead;

/**
 * AI state of an actor, starting at LevelActor::behaviorFlags.
 * @behavior Impact twist MUST NOT start in mode 60 or while the countdown is 23 or more.
 */
typedef struct ActorBoneTwistState {
    /** AI behaviour flags. @behavior Behaviour code MUST test them. */
    s32 flags;
    /** Current health. @behavior Damage MUST lower it. */
    s32 health;
    /** Health at spawn. @behavior Setup MUST set it. */
    s32 startHealth;
    /** AI model flags. @behavior Damage and drawing code MAY test them. */
    u32 modelFlags;
    /** Health left before tranquilizing. @behavior Setup MUST set it. */
    u8 tranqHealth;
    s8 pad11; /* alignment byte of the original layout */
    /** Remaining twist steps. @behavior An impact MUST start it. */
    s8 flinchCountdown;
    /** Duration of the flinch. @behavior Setup MUST give it a default. */
    s8 flinchTime;
    /** Hit node followed by its three ancestors. @behavior A value of -1 MUST mean no node. */
    s8 flinchNode[4];
    /** Unit twist axis of the flinch. @behavior An impact MUST set it. */
    CVector3 flinchAxis;
    /** Head turn angle. @behavior Setup MUST clear it. */
    f32 headTurn;
    /** Head tilt angle. @behavior Setup MUST clear it. */
    f32 headTilt;
    /** AI mode table. @behavior MUST drive the running mode. */
    void *modeTable;
    /** Entry of the running mode. @behavior MAY be null. */
    struct InteractionModeInfo *modeInfo;
    /** Running AI mode. @behavior State requests MUST set it. */
    s8 mode;
    /** Mode of the previous frame. @behavior -1 MUST force a mode entry. */
    s8 modeLastFrame;
    union {
        /** Mode before the running one. @behavior A request MUST save the running mode here. */
        s8 modeBefore;
        /** Team owning a flag or frag tag object. @behavior MUST alias modeBefore. */
        s8 ownerTeam;
    };
    /** Running action. @behavior Platforms and doors MUST keep their motion stage here. */
    s8 action;
    /** Mode flags of the previous frame. @behavior MUST hold the flags replaced on a mode change. */
    u32 modeLastFrameFlags;
    /** Flags of the running mode. @behavior MUST come from the mode entry. */
    u32 modeFlags;
    /** Time in the running mode. @behavior A mode change MUST reset it. */
    f32 modeTime;
    /** Time in the running action. @behavior Updates MUST advance it. */
    f32 actionTime;
    /** Position of the previous frame. @behavior Setup MUST seed it from the spawn position. */
    CVector3 positionLastFrame;
    union {
        /** Movement goal. @behavior Movement MUST steer toward it. */
        CVector3 desiredPosition;
        /** Position a moving platform carries the actor to. @behavior MUST alias desiredPosition. */
        CVector3 carried;
    };
    union {
        /** Heading of the previous frame. @behavior MUST be saved each frame. */
        f32 yawLastFrame;
        /** Height a platform keeps in the same word. @behavior MUST alias yawLastFrame. */
        f32 height;
    };
    union {
        /** Time spent moving. @behavior Turrets MUST track their progress in it. */
        f32 moveTime;
        /** Motion amount or delay of a device. @behavior MUST alias moveTime. */
        f32 speed;
        /** Time until the next charge cue of a weapon. @behavior MUST alias moveTime. */
        f32 cueTimer;
    };
    union {
        /** Actor being followed. @behavior MAY be null. */
        struct LevelActor *leader;
        /** Player a device acts on. @behavior MUST alias leader. */
        struct Player *target;
    };
    /** Aim offset from the target. @behavior Targeting MUST add it. */
    CVector3 targetOffset;
    /** Forced target. @behavior MAY be null. */
    struct LevelActor *targetOverride;
    /** Time left on the forced target. @behavior MUST run down to zero. */
    f32 targetOverrideTime;
    /** Actor in sight. @behavior MAY be null. */
    struct LevelActor *sightTarget;
    /** Region the path avoids. @behavior MAY be null. */
    struct CGameRegion_t *pathAvoidRegion;
    /** Actor the path leads to. @behavior MAY be null. */
    struct LevelActor *pathTarget;
    /** Heading along the path. @behavior Path following MUST set it. */
    f32 pathYaw;
    /** Height along the path. @behavior Path following MUST set it. */
    f32 pathHeight;
    union {
        /** Route cursor words. @behavior Path following MUST keep them. */
        s32 pathTrack[2];
        /** Route fields a platform or door keeps in the cursor words. @behavior MUST alias pathTrack. */
        struct {
            /** Route mode. @behavior 1 MUST mean a shuttle between two points. */
            s8 routeMode;
            /** Route number. @behavior MUST index the level routes. */
            u8 route;
            /** First point of the route. @behavior A reset MUST head from here. */
            u16 start;
            /** Point the motion heads to. @behavior A reset MUST set it to start. */
            u16 destination;
        };
    };
    /** Heading at spawn. @behavior Turning limits MUST be measured from it. */
    f32 startYaw;
    /** Position at spawn. @behavior Platform and turret tracks MUST start from it. */
    CVector3 startPosition;
    /** Region at spawn. @behavior MUST match startPosition. */
    struct CGameRegion_t *startRegion;
    /** Centre of the leash. @behavior Leashed movement MUST stay around it. */
    CVector3 leashPosition;
    /** Region of the leash. @behavior MUST match leashPosition. */
    struct CGameRegion_t *leashRegion;
    /** Animation rate. @behavior Playback MUST scale by it. */
    f32 animationSpeed;
    /** Animation rate of the mode. @behavior A mode change MUST set it. */
    f32 modeAnimationSpeed;
    /** Running animation type. @behavior Animation requests MUST set it. */
    s16 animationType;
    union {
        /** Animation variant. @behavior Damage states MUST match it against the definition animation. */
        s8 animationIndex;
        /** Team or animation that touched a damageable object. @behavior MUST alias animationIndex. */
        s8 contactTeam;
    };
    /** Nonzero once the animation has played. @behavior Devices MUST read it as their finished cycle count. */
    s8 animationPlayed;
    /** Aggression level. @behavior AI choices MAY scale by it. */
    u8 aggression;
    /** Time left frozen. @behavior MUST run down to zero. */
    u8 freezeTime;
    /** Path finding attempts. @behavior Path finding MUST raise it. */
    s8 pathFindCount;
    /** Frames since the last pain sound. @behavior A pain sound MUST reset it. */
    s8 framesSinceLastPainSound;
    /** Time in a death region. @behavior MUST advance while inside one. */
    f32 deathRegionTimer;
    /** Time left burning. @behavior MUST run down to zero. */
    f32 onFireTimer;
    /** Target of the bore. @behavior The bore attack MUST set it. */
    CVector3 boreTarget;
    /** Surface normal hit by the bore. @behavior The bore attack MUST set it. */
    CVector3 boreCollisionNormal;
    /** Origin of the laser sight. @behavior Sight drawing MUST start there. */
    CVector3 laserSightSource;
    /** Looping sound on the actor. @behavior MAY be null. */
    void *attachedLoopingSound;
    /** Nonzero selects the alternate model. @behavior Drawing MUST honour it. */
    s8 useAlternateModel;
    /** Limb state bits. @behavior Damage MUST update them. */
    s16 limbStatus;
    s8 pad104; /* alignment byte of the original layout */
    /** Per step update. @behavior MAY be null. */
    void (*advance)(void *, void *);
    /** Draws the actor into a display list. @behavior MAY be null. */
    void (*draw)(struct SceneObject *, void *, struct DrawContext *);
    /** Damage handler. @behavior MAY be null. */
    void (*decreaseHealth)(void);
    /** Collision handler. @behavior MAY be null. */
    void (*collision)(void);
    /** Particle hit handler. @behavior MAY be null. */
    void (*hitByParticle)(void);
    /** Rebuilds the orientation matrix. @behavior MAY be null. */
    void (*calculateOrientation)(struct SceneObject *, void *);
} ActorBoneTwistState;

struct Node75;
#include "Common/sharedplayer.h"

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

/* Last, because the headers this reaches embed the records above. */
#include "Common/runtime_declarations.h"
#endif
