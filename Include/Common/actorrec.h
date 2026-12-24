#ifndef COMMON_ACTORREC_H
#define COMMON_ACTORREC_H
#include "Menu/widget_records.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/brain.h"
struct Player;
struct ActorRec;
typedef struct ActorRec ActorRec;

extern const float g_pointCentroidUnitScale;

struct ObjNavComputeScaledPointCentroid;
/**
 * The brain as the detour centroid step sees it.
 * @behavior The step MUST average the candidate directions into the aim point.
 */
struct ObjNavComputeScaledPointCentroid {
    /** The brain. @behavior Its candidate count MUST NOT exceed ten. */
    Brain brain;
};

extern float g_ballisticInverseDistanceScale;

struct SelectionNavAppendDirectionalRouteStage;
/**
 * The brain as the detour scoring and splicing steps see it.
 * @behavior Scoring MUST finish before a leg is spliced into the route.
 */
struct SelectionNavAppendDirectionalRouteStage {
    /** The brain. @behavior Its chosen detour node MUST be valid. */
    Brain brain;
};


struct ActorRec;
/**
 * The brain as the ballistic pitch solver sees it.
 * @behavior The solver MUST keep its state here between calls.
 */
struct ActorRec {
    /** The brain. @behavior Its player MUST be non null while solving. */
    Brain brain;
};


struct SelectionNavAppendDirectionalRouteStage;
typedef struct SelectionNavAppendDirectionalRouteStage SelectionNavAppendDirectionalRouteStage;

extern float g_ballisticAccelerationScale;

struct WeightSource;

struct Brain;

extern float g_teamMarkerSeekRandomRange;

extern float g_ballisticArcSampleRate;

struct ObjNavFindSpecialLinkedCandidate;
/**
 * The brain as the detour node search sees it.
 * @behavior The search MUST test the four queued nodes in order.
 */
struct ObjNavFindSpecialLinkedCandidate {
    /** The brain. @behavior Its route queue MUST hold the nodes to test. */
    Brain brain;
};

struct Brain;

struct ObjNavFindSpecialLinkedCandidate;
typedef struct ObjNavFindSpecialLinkedCandidate ObjNavFindSpecialLinkedCandidate;

struct ObjNavComputeScaledPointCentroid;
typedef struct ObjNavComputeScaledPointCentroid ObjNavComputeScaledPointCentroid;

extern float g_teamMarkerAggressionScale;

struct WeightSource;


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
