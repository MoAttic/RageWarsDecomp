#ifndef COMMON_MODEL_PREVIEW_TRANSFORM_H
#define COMMON_MODEL_PREVIEW_TRANSFORM_H
#include "Common/small_records.h"
/**
 * @behavior Model preview view exposing the rotation speed vector at offset 0x28.
 */
struct ModelPreviewRotationSpeedView {
    char pad[0x28];
    struct Triple vector;
};
/**
 * @behavior Model preview view exposing the position vector at offset 0x10.
 */
struct ModelPreviewPositionView {
    char pad[0x10];
    struct Triple vector;
};
/**
 * @behavior Initial transform of a model preview with two vectors, rotation and rotation speed stored as float bit words, and a model id.
 */
struct StateFrontendInitModelPreviewTransform {
    s32 unused;
    Triple first;
    Triple second;
    s32 rotationXBits;
    s32 rotationYBits;
    s32 rotationZBits;
    s32 rotationSpeedXBits;
    s32 rotationSpeedYBits;
    s32 rotationSpeedZBits;
    s32 modelId;
};
/**
 * @behavior Model preview view exposing the rotation vector at offset 0x1C.
 */
struct PreviewRotationView {
    char pad0[0x1C];
    Triple rotation;
};
typedef struct PreviewRotationView PreviewRotationView;
typedef struct StateFrontendInitModelPreviewTransform StateFrontendInitModelPreviewTransform;
#endif
