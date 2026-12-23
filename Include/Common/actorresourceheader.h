#ifndef COMMON_ACTORRESOURCEHEADER_H
#define COMMON_ACTORRESOURCEHEADER_H
#include "types.h"
struct Node75;
/**
 * @behavior Section zero of the resource selected by an actor's resource key. Holds a 30 byte prefix and the particle scale as a float in its high sixteen bits.
 */
typedef struct ActorResourceHeader {
    u8 headerPrefix[30];
    u16 particleScale; /* Float encoded in its high sixteen bits. */
} ActorResourceHeader;
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"

/**
 * @behavior Variable stride record of model section 5. Holds the parent bone, render flags and event mask read by Gastate.
 */
typedef struct ModelBoneRecord {
    u8 reserved0[0x64];
    s8 parent;
    u8 flags;
    u8 reserved66[6];
    u32 eventMask;
} ModelBoneRecord;
/**
 * @behavior Bone twist state used by the impact twist solver. Holds the ancestor count, the ancestor bone chain at 0x14 and the solver state.
 */
typedef struct ActorBoneTwistState {
    u8 reserved0[0x12];
    s8 count;
    u8 reserved13;
    s8 ancestorBones[32];
    s8 state;
} ActorBoneTwistState;

struct ResourceLookupPointerView;
/**
 * @behavior View of a resource lookup entry. Exposes the pointer to the resolved value at offset 0xC.
 */
struct ResourceLookupPointerView {
    u32 pad0[3];
    void **value;
};


struct BodyGobjinstApplyBoneTwistImpulse;
typedef struct BodyGobjinstApplyBoneTwistImpulse BodyGobjinstApplyBoneTwistImpulse;



struct LevelActor;




struct Node75;

extern const float g_maskedModelViewEffectScale;



struct ObjectList;
typedef struct ObjectList ObjectList;


struct Camera;
typedef struct Camera Camera;

struct BodyGobjinstApplyBoneTwistImpulse;
/**
 * @behavior View of a body object used when applying a bone twist impulse. Exposes the velocity vector at offset 0x30.
 */
struct BodyGobjinstApplyBoneTwistImpulse {
    char pad0[0x30];
    CVector3 velocity;
};



struct ActorMatrixPackFlagsView;
/**
 * @behavior View of an actor exposing the matrix pack flag word at offset 0x17C.
 */
struct ActorMatrixPackFlagsView {
    char pad0[0x17C];
    s32 matrixPackFlags;
};

struct ObjectList;
/**
 * @behavior Counted list of objects. Holds a pointer to the object storage and the number of entries.
 */
struct ObjectList {
    char pad0[4];
    char *objects;
    s32 count;
};

struct ActorEffectFlagsView;
/**
 * @behavior View of an actor exposing the effect flag word at offset 0x2E0.
 */
struct ActorEffectFlagsView {
    char pad0[0x2E0];
    unsigned int effectFlags;
};


struct Scratch;
/**
 * @behavior Scratch buffer for matrix and vector math. Holds four float quads, a position with padding and a 64 byte matrix.
 */
struct Scratch {
    f32 first[4];
    f32 second[4];
    f32 in[4];
    f32 out[4];
    CVector3 position;
    f32 positionPadding;
    char matrix[64];
};

struct BoneTwistSourceView;
/**
 * @behavior View of the source of a bone twist. Exposes the remaining charges, the owner index and the world position.
 */
struct BoneTwistSourceView {
    char pad0[0x12];
    s8 charges;
    char pad13;
    s8 owner;
    char pad15[3];
    CVector3 position;
};


struct Scratch;
typedef struct Scratch Scratch;


struct ActorMatrixPackFlagsView;
typedef struct ActorMatrixPackFlagsView ActorMatrixPackFlagsView;

struct Camera;
/**
 * @behavior Minimal camera view. Exposes the matrices value at offset 0x8 and the style value at offset 0x10.
 */
struct Camera {
    char pad0[8];
    s32 matrices;
    char pad1[4];
    s32 style;
};


struct BoneTwistSourceView;
typedef struct BoneTwistSourceView BoneTwistSourceView;


extern const float g_actorDefaultOffsetValue;

extern const float g_affinePackUnsignedThresholdPairs[6][2];


struct ActorAnimationResourceView;
typedef struct ActorAnimationResourceView ActorAnimationResourceView;

struct ActorAnimationResourceView;
/**
 * @behavior View of an actor for animation playback. Exposes position, resource and flags, the animation time and the owner pointer.
 */
struct ActorAnimationResourceView {
    char pad0[0x8];
    CVector3 position;
    char pad14[0xC4 - 0x14];
    s32 resource;
    char padC8[8];
    s32 resourceFlags;
    char padD4[0x100 - 0xD4];
    s32 flags;
    f32 animationTime;
    char pad108[0x1D8 - 0x108];
    char * owner;
};

struct ResourceLookupPointerView;
typedef struct ResourceLookupPointerView ResourceLookupPointerView;



struct AnimInfo;
typedef struct AnimInfo AnimInfo;










struct AnimInfo;
/**
 * @behavior Animation data of a model. Holds bone index pairs, initial orientations, rotation and translation frame streams and the frame blend factor.
 */
struct AnimInfo {
    char * boneIndexPairs;
    char pad0[0x4 - 0x0 - sizeof(char*)];
    char * initialOrientations;
    void *translationFrames; /* 0x8 */
    void * rotationFrames;
    char padC[0x10 - 0xC - sizeof(void*)];
    s32 rotationFirst;
    char pad10[0x14 - 0x10 - sizeof(s32)];
    s32 rotationNext;
    s32 translationFirst; /* 0x18 */
    s32 translationNext; /* 0x1C */
    f32 frameBlend;
};



struct ActorEffectFlagsView;
typedef struct ActorEffectFlagsView ActorEffectFlagsView;

struct Shared_CollisionActor;



extern void Gobjinst_EuropeNoOperation(void);
extern void Gobjinst_EuropeAlternateNoOperation(void);
extern void Gobjinst_EuropeExtendedNoOperation(void);
extern void Gobjinst_EuropeExtendedAlternateNoOperation(void);
/**
 * @behavior Section five of an actor frame resource. Holds the render mode byte at offset 0x6E.
 */
struct ActorFrameMetadata {
    u8 reserved0[0x6E];
    u8 renderMode; /* 0x6E */
};

extern void Graphu64_MultiplyMatrices(f32 *, f32 *, f32 *);
extern void Geometry_DrawResourceModel(s32, s32, void *, s32, void *, s32, s32);

extern CVector3 *Region_GetNodeEdgeCross(CVector3 *out, struct Node75 *node);

extern const char g_unitScaleMultiplierAnimObjectInfoRev1Text[];
extern char g_Geometry_ExpandExtendedModelAddress;
extern const char s_animModelIndexText[];
extern const char s_animatedModelText[];
/**
 * @behavior Initial pose of one bone. Holds a position and rotation components stored as 16 bit values.
 */
typedef struct CROMInitialOrientation_t {
    CVector3 position;
    s16 m_RotX;
    char padC[0xE - 0xC - sizeof(s16)];
    s16 m_RotY;
    char padE[0x10 - 0xE - sizeof(s16)];
    s16 m_RotZ;
    char pad10[0x12 - 0x10 - sizeof(s16)];
    s16 m_RotW;
} CROMInitialOrientation_t;
/**
 * @behavior Animation event entry. Holds the trigger frame, effect id, bone index, local offset and an integer pair of parameters.
 */
typedef struct CROMEventEntry_t {
    u16 frame;
    u16 effect;
    s16 bone;
    s16 pad6;
    CVector3 local;
    struct IntPair params;
} CROMEventEntry;

#endif
