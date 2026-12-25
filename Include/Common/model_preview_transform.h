#ifndef COMMON_MODEL_PREVIEW_TRANSFORM_H
#define COMMON_MODEL_PREVIEW_TRANSFORM_H
#include "Common/small_records.h"
/**
 * @behavior Initial transform of a model preview with a scale vector, a position vector, a rotation vector, a rotation speed vector and a model id.
 */
struct StateFrontendInitModelPreviewTransform {
    /** Model id the preview was last given. @behavior A value of 0 or less MUST mean no model. */
    s32 modelId; /* +0x00 */
    /** Model scale per axis. @behavior Drawing MUST scale the model by it. */
    Triple first; /* +0x04 */
    /** Placement of the model in camera space. @behavior Drawing MUST transform it by the camera. */
    Triple second; /* +0x10 */
    /** Fixed rotation per axis. @behavior MUST be applied to the model matrix. */
    Triple rotation; /* +0x1C */
    /** Rotation per frame per axis. @behavior MUST drive the spin of the preview. */
    Triple rotationSpeed; /* +0x28 */
    /** Model id index of the preview. @behavior A value of -1 MUST mean no model. */
    s32 modelIndex; /* +0x34 */
};
typedef struct StateFrontendInitModelPreviewTransform StateFrontendInitModelPreviewTransform;
#endif
