#ifndef COMMON_MATERIAL_TREE_H
#define COMMON_MATERIAL_TREE_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
struct AttachmentEffectBinding;


extern float g_randomDirectionZRangeConstants;
extern float k_randomDirectionZRangeConstantsTail;

extern float g_matrixUnpackHomogeneousScale;



extern void Geometry_SetPrimitiveColorOverride(unsigned char first, unsigned char second, unsigned char third, unsigned char fourth);

extern float g_quaternionOppositeDirectionThreshold;

struct MaterialTreeNode;
typedef struct MaterialTreeNode MaterialTreeNode;

extern float g_quaternionAxisNormalizeScale;



extern float g_quaternionMatrixUnitScale;






extern float g_quaternionInterpolationThresholdConstants;
extern float k_quaternionInterpolationThresholdConstantsTail;

extern float g_matrixAndSlerpUnitConstants[2];

extern void Geometry_SwitchRenderMicrocode(void);




struct AttachmentEffectBinding;

extern unsigned char g_primitiveColorOverrideBlue;

extern float g_quaternionParallelDirectionThreshold;

extern float g_quaternionNormalizeConstants[2];

extern unsigned char g_primitiveColorOverrideEnabled;


struct ModelBoundingBox;
typedef struct ModelBoundingBox ModelBoundingBox;

struct TreeNode;

extern unsigned char g_primitiveColorOverrideGreen;



extern float g_randomDirectionRotationNormalizeConstants[2];

extern void Geometry_ClearMaterialGroups(void);

struct MaterialTreeNode;
/**
 * Node of the material search tree keyed by a material key.
 *
 * @behavior Geometry_FindMaterialNodeOrParent walks the left and right children to find a key.
 */
struct MaterialTreeNode {
    /** Material key. @behavior The walk MUST compare by it. */
    u32 key;
    /** Material of the group. @behavior MUST match the key. */
    struct ResourceSource *source;
    /** First queued instance of the group. @behavior MAY be null. */
    struct GeometryModelInstanceEntry *head;
    /** Last queued instance of the group. @behavior MUST be null when head is null. */
    struct GeometryModelInstanceEntry *tail;
    /** Previous node in list order. @behavior MAY be null at the front. */
    struct MaterialTreeNode *previous;
    /** Next node in list order. @behavior MAY be null at the back. */
    struct MaterialTreeNode *next;
    /** Left child. @behavior Keys under it MUST be smaller. */
    struct MaterialTreeNode *left;
    /** Right child. @behavior Keys under it MUST be larger. */
    struct MaterialTreeNode *right;
};

extern float g_randomDirectionPairNormalizeConstants[2];


struct TreeNode;

extern float g_randomDirectionYRangeConstants;
extern float k_randomDirectionYRangeConstantsTail;

extern void *Geometry_FindMaterialNodeOrParent(struct MaterialTreeNode **root, u32 materialKey);




struct ModelAttachmentEffect;


extern void Geometry_ResetDisplayListState(int *state);




extern void Geometry_LoadRenderMicrocode(void);

struct ModelAttachmentEffect;

extern float g_quaternionSlerpUnitScale;

extern float g_randomDirectionNormalizeScale;

extern void Geometry_RefreshMaterialResources(void **resource);

struct ModelBoundingBox;
/**
 * Axis aligned bounding box of a model.
 *
 * @behavior Keeps the minimum and maximum corner of the model in model space.
 */
struct ModelBoundingBox {
    /** Smallest corner. @behavior Each component MUST NOT exceed the matching max. */
    f32 min[3];
    /** Largest corner. @behavior Each component MUST NOT be below the matching min. */
    f32 max[3];
};

extern unsigned char g_primitiveColorOverrideRed;



extern float g_quaternionIdentityW;


extern float g_inputDirectionNormalizeScale[2];



struct AttachmentTable;

extern float g_quaternionDirectionUnitScale;

extern float g_quaternionInterpolationUnitScale;

struct AttachmentTable;

extern float g_quaternionHalfAngleScale;





/**
 * Reference stored in section zero of a resource entry.
 *
 * @behavior Holds two prefix words ahead of the resource value.
 */
typedef struct ResourceSectionReference {
    /** Two words ahead of the resource. @behavior Readers MUST skip them. */
    s32 prefix[2];
    /** Resource value. @behavior Readers MUST use it as the reference. */
    s32 resource;
} ResourceSectionReference;
#endif
