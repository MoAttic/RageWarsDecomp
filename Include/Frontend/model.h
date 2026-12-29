#ifndef FRONTEND_MODEL_H
#define FRONTEND_MODEL_H
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuModelItem;
struct StateFrontendInitModelPreviewTransform;
struct Triple;

extern s32 Model_SetPreviewModel(struct StateFrontendInitModelPreviewTransform *record, s32 count);
extern void Model_SetPreviewRenderFlags(struct MenuModelItem *, s32);
extern s32 Model_GetModelRecordCount(s32 *record);
struct Triple Model_GetPreviewPosition(struct StateFrontendInitModelPreviewTransform *object);
void Model_SetModelPreviewPosition(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector);

#endif
