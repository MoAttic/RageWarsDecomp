#include "Engine/scene_drawopaqueactors.h"

/* unit MODEL.CPP */
/**
 * Stores a model count in the record and looks up the model handle for it, or -1 when the count is not positive.
 * @param record preview model record.
 * @param count model identifier to show.
 * @return the handle stored in the record.
 */
s32 Model_SetPreviewModel(struct RecordFrontendSetPreviewModel *record, s32 count) {
    record->count = count;
    record->handle = -1;
    if (count > 0) {
        record->handle = Scene_FindModelIdIndex(&g_world, count);
    }
    return record->handle;
}

/**
 * Reads the model count of a preview record.
 * @param record preview model record.
 * @return the count field.
 */
s32 Model_GetModelRecordCount(s32 *record) {
    return ((struct RecordFrontendSetPreviewModel *)record)->count;
}

/**
 * Stores the preview render flags of a model object.
 * @param object model object.
 * @param value render flags to store.
 */
void Model_SetPreviewRenderFlags(struct ObjectB8 *object, s32 value) {
    object->value = value;
}

/**
 * Reads the preview position vector of a model object.
 * @param object model object.
 * @return the position vector by value.
 */
struct Triple Model_GetPreviewPosition(struct ModelPreviewPositionView *object) {
    return object->vector;
}

/**
 * Stores the preview position vector of a model object.
 * @param object model object.
 * @param vector position vector to store.
 */
void Model_SetModelPreviewPosition(struct ModelPreviewPositionView *object, struct Triple vector) {
    object->vector = vector;
}
