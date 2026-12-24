#ifndef COMMON_MODEL_TREE_REGION_OPERATIONS_H
#define COMMON_MODEL_TREE_REGION_OPERATIONS_H
#include "Engine/folded_constants.h"
struct ModelTreeNode;
#ifndef COMMON_MODEL_TREE_REGION_OPERATIONS_DECLARATIONS_H
#define COMMON_MODEL_TREE_REGION_OPERATIONS_DECLARATIONS_H
#include "types.h"
#include "Common/sharedplayer.h"
extern void Region_UnmarkMatchingNodes(struct ModelTreeNode *modelTreeNode, u16 nodeId);

extern void Gregion_NoOperation(void);

extern void Region_ClearNodeGroupFlag(struct ModelTreeNode *modelTreeNode);




extern void Region_SetNodeGroupFlag(struct ModelTreeNode *modelTreeNode);

extern float g_lightVolumeSphereDistanceLookup[];

extern float g_regionVerticalPolygonMeanScale;

extern float g_lightVolumeConeLookupScale;




union RegionVertexReference;
typedef union RegionVertexReference RegionVertexReference;




extern float g_lightVolumeUnitIntensity;





union RegionVertexReference;
/**
 * @behavior Reference to a region vertex that is read either as a plain pointer or as a pointer to a model tree node.
 */
union RegionVertexReference {
    void * pointer;
    u16 * modelTreeNode;
};





extern float g_lightVolumeSphereLookupScale;

extern float g_lightVolumePositiveBound;

extern float g_lightVolumeNegativeBound;

extern void Region_ExpandPointBounds(f32 *bounds, s32 pointCount, CVector3 *points);

#include "Engine/light_volume_lookup.h"



extern void Region_MarkMatchingNodes(struct ModelTreeNode *modelTreeNode, u16 nodeId);


/**
 * Node of a model tree with a model id, flags, three corners and three neighbour branches.
 *
 * @behavior Lets the gregion walks mark and reshape every connected node that shares a model id.
 */
struct ModelTreeNode {
    /** Region set of the node. @behavior Matching walks MUST compare it with the wanted model id. */
    u16 modelId; /* 0x00 */
    /** Region flag bits. @behavior Bit 4 MUST mark a node as visited by the group flag walks. */
    u16 flags; /* 0x02 */
    /** Corner vertices of the region triangle. @behavior MUST point at three vertices. */
    CVector3 *corners[3]; /* 0x04 */
    /** Neighbouring nodes. @behavior MAY be null on an edge with no neighbour. */
    struct ModelTreeNode *branches[3]; /* 0x10 */
};

extern f32 Region_SetMatchingVertexHeights(u16 *modelTree, f32 height, u16 nodeId);

#endif
#endif
