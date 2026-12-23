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
 * @behavior Node of a model tree with a model id, flags and three child branch pointers, shared by all model tree consumers.
 */
struct ModelTreeNode {
    u16 modelId; /* 0x00 */
    u16 flags; /* 0x02 */
    u8 padding004[0xC];
    struct ModelTreeNode *branches[3]; /* 0x10 */
};

extern f32 Region_SetMatchingVertexHeights(u16 *modelTree, f32 height, u16 nodeId);

#endif
#endif
