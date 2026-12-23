#include "Engine/scene_drawopaqueactors.h"

/* unit MODEL.CPP */
/**
 * Stores a model count in the record and looks up the model handle for it, or -1 when the count is not positive.
 * @param record preview model record.
 * @param count model identifier to show.
 * @return the handle stored in the record.
 * @behavior Selects the preview model for a count and returns its handle. A count that is not positive yields -1.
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
 * @behavior Returns how many models the preview record holds.
 */
s32 Model_GetModelRecordCount(s32 *record) {
    return ((struct RecordFrontendSetPreviewModel *)record)->count;
}

/**
 * Stores the preview render flags of a model object.
 * @param object model object.
 * @param value render flags to store.
 * @behavior Sets the flags that control how the preview model is drawn.
 */
void Model_SetPreviewRenderFlags(struct ObjectB8 *object, s32 value) {
    object->value = value;
}

/**
 * Reads the preview position vector of a model object.
 * @param object model object.
 * @return the position vector by value.
 * @behavior Returns where the preview model is placed.
 */
struct Triple Model_GetPreviewPosition(struct StateFrontendInitModelPreviewTransform *object) {
    return object->second;
}

/**
 * Stores the preview position vector of a model object.
 * @param object model object.
 * @param vector position vector to store.
 * @behavior Moves the preview model to the given position.
 */
void Model_SetModelPreviewPosition(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector) {
    object->second = vector;
}
