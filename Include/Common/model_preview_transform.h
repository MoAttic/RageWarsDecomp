#ifndef COMMON_MODEL_PREVIEW_TRANSFORM_H
#define COMMON_MODEL_PREVIEW_TRANSFORM_H
#include "Common/small_records.h"
/**
 * @behavior Initial transform of a model preview with a scale vector, a position vector, a rotation vector, a rotation speed vector and a model id.
 */
struct StateFrontendInitModelPreviewTransform {
    s32 unused;
    Triple first;
    Triple second;
    Triple rotation;
    Triple rotationSpeed;
    s32 modelId;
};
typedef struct StateFrontendInitModelPreviewTransform StateFrontendInitModelPreviewTransform;
#endif
