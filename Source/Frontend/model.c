#include "Engine/scene_drawopaqueactors.h"
#include "Frontend/model.h"

/* unit MODEL.CPP */
/**
 * Chooses which model a preview record shows.
 * @behavior Stores the model id in the record, then stores the world's index for that id, or -1 when the id is not
 *     positive.
 * @param record preview record to update.
 * @param count model id to show; 0 or less shows none.
 * @return the stored model index, or -1.
 */
s32 Model_SetPreviewModel(struct StateFrontendInitModelPreviewTransform *record, s32 count) {
    record->modelId = count;
    record->modelIndex = -1;
    if (count > 0) {
        record->modelIndex = Scene_FindModelIdIndex(&g_world, count);
    }
    return record->modelIndex;
}

/**
 * Reads the model id a preview record was last given, which callers test for nonzero before drawing it.
 * @behavior Changes nothing.
 * @param record preview record, passed as a word pointer.
 * @return the stored model id; 0 or less means no model.
 */
s32 Model_GetModelRecordCount(s32 *record) {
    return ((struct StateFrontendInitModelPreviewTransform *)record)->modelId;
}

/**
 * Writes the render flags word at offset 0xB8 of a preview record.
 * @behavior Stores value without validating it.
 * @param object preview record.
 * @param value flags word to store.
 */
void Model_SetPreviewRenderFlags(struct MenuModelItem *object, s32 value) {
    object->flags = value;
}

/**
 * Reads where a model preview is placed.
 * @behavior Changes nothing.
 * @param object preview transform.
 * @return a copy of the position vector.
 */
struct Triple Model_GetPreviewPosition(struct StateFrontendInitModelPreviewTransform *object) {
    return object->second;
}

/**
 * Places a model preview.
 * @behavior Overwrites the preview's position vector.
 * @param object preview transform.
 * @param vector new position.
 */
void Model_SetModelPreviewPosition(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector) {
    object->second = vector;
}
