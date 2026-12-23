#ifndef COMMON_ACTORREC_H
#define COMMON_ACTORREC_H
#include "Menu/widget_records.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
struct BallisticInstance;
struct Player;
struct ActorRec;
typedef struct ActorRec ActorRec;

extern const float g_pointCentroidUnitScale;

struct ObjNavComputeScaledPointCentroid;
/**
 * @behavior Scratch view for the scaled point centroid computation. Holds up to ten input points, their count and the resulting centroid.
 */
struct ObjNavComputeScaledPointCentroid {
    char pad0[0x38];
    s32 count;
    char pad3C[0x138-0x3C];
    CVector3 points[10];
    CVector3 result;
    char pad1BC[0x1C4-0x1BC];
    s32 infoIndex;
};

extern float g_ballisticInverseDistanceScale;

struct NavigationStage;
/**
 * @behavior One leg of a navigation route. Stores the source node, destination node and the distance between them.
 */
struct NavigationStage {
    s32 to;
    s32 from;
    f32 distance;
};

struct NavigationStage;
typedef struct NavigationStage NavigationStage;

struct SelectionNavAppendDirectionalRouteStage;
/**
 * @behavior Working state for appending a directional route stage. Holds candidate ids and objects, up to ten stages with directions, and the result vector.
 */
struct SelectionNavAppendDirectionalRouteStage {
    char pad0[0xC];
    s32 node;
    char pad10[4];
    s32 ids[4];
    char pad24[0x14];
    s32 objectCount;
    struct Player *objects[33];
    NavigationStage stages[10];
    CVector3 dirs[10];
    CVector3 result;
    s32 stageCount;
    s32 id;
    s32 lastNode;
    s32 failed;
};


/**
 * @behavior Full ballistic instance. Extends the 20 byte instance header with the trajectory mode stored at 0x62E.
 */
typedef struct BallisticInstance {
    InstanceHdr header;
    u8 pad014[0x62E - 0x14];
    s16 trajectoryMode;
} BallisticInstance;

struct ActorRec;
/**
 * @behavior Ballistic aiming record of an actor. Holds the instance pointer, pitch history, destination, trajectory flags and the pitch search bounds.
 */
struct ActorRec {
    struct BallisticInstance *instance;
    u8 pad004[0x248 - 4];
    f32 initialPitch;
    f32 previousPitch;
    f32 pitchDelta;
    f32 previousPitchDelta;
    union {
        struct { f32 destinationX; f32 destinationY; f32 destinationZ; };
        CVector3 destination;
    };
    f32 trajectoryDistance;
    s32 trajectoryInitialized;
    s32 trajectoryMode;
    s32 trajectoryPending;
    s32 trajectoryComplete;
    f32 targetPitch;
    f32 upperPitchBound;
    f32 lowerPitchBound;
    s32 pitchSearchStep;
};


struct SelectionNavAppendDirectionalRouteStage;
typedef struct SelectionNavAppendDirectionalRouteStage SelectionNavAppendDirectionalRouteStage;

extern float g_ballisticAccelerationScale;

struct WeightSource;

struct WeightedAttackSelectionBrainView;
typedef struct WeightedAttackSelectionBrainView WeightedAttackSelectionBrainView;

extern float g_teamMarkerSeekRandomRange;

extern float g_ballisticArcSampleRate;

struct ObjNavFindSpecialLinkedCandidate;
/**
 * @behavior Working state for finding a special linked navigation candidate. Holds four node ids, a hit count, the chosen node and a pending count.
 */
struct ObjNavFindSpecialLinkedCandidate {
    char pad0[0x14];
    int nodes[4];
    char pad24[0x1BC - 0x24];
    int hits;
    int node;
    char pad1C4[4];
    int pending;
};

struct WeightedAttackSelectionBrainView;

struct ObjNavFindSpecialLinkedCandidate;
typedef struct ObjNavFindSpecialLinkedCandidate ObjNavFindSpecialLinkedCandidate;

struct ObjNavComputeScaledPointCentroid;
typedef struct ObjNavComputeScaledPointCentroid ObjNavComputeScaledPointCentroid;

extern float g_teamMarkerAggressionScale;

struct WeightSource;
typedef struct WeightSource WeightSource;


#include "Common/ballisticparams.h"
#include "Common/resident_event_handler.h"
/**
 * @behavior Ballistic resource section returned by SetN64_GetPackSection for selector 1. Holds a tag, a count and the array of resource keys.
 */
typedef struct BallisticResourceKeys {
    s32 tag;
    s32 count;
    u32 keys[1];
} BallisticResourceKeys;
/**
 * @behavior Ballistic resource section returned by SetN64_GetPackSection for selector 2. Holds a tag, a count and the array of particle descriptors.
 */
typedef struct BallisticResourceRecords {
    s32 tag;
    s32 count;
    Shared_ParticleDesc records[1];
} BallisticResourceRecords;

extern s32 *g_ballisticParameterResource;
#endif
