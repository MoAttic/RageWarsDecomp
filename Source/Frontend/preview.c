#include "Frontend/frontend_drawmodelpreview.h"
#include "Engine/scene_drawtransitioncoloroverlay.h"
#include "Engine/session.h"
#include "Game/builddirectionmatrix.h"
#include "Gobjinst/gameobject_loadmodel.h"

/* unit FRONTEND_DRAWMODELPREVIEW.CPP */
typedef struct FrontendModelHeader {
    u8 prefix[28];
    u16 definitionIndex;
} FrontendModelHeader;
/**
 * Scans the world's model id table for the given id and binds the first model whose actor definition has the expected character and the preview's kind.
 * @param preview preview that receives the model.
 * @param id model id to look for.
 * @param extra extra value passed to the model loader.
 * @param expected character the actor definition must have.
 * @behavior Binds the preview to the first model in the world whose id, character and kind match. A preview with no match stays unbound.
 */
void Preview_SelectMatchingPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected) {
    ModelPreviewActor *previewState = &preview->sub190;
    Shared_World *scene = &g_world;
    struct SceneModelIdTable *list = scene->modelIds;
    s32 count = list->count;
    u16 *entries = list->entries;
    s32 i;
    s32 found = 0;
    void *modelName;
    void **indexResource;
    void **modelResource;
    void *modelData;
    ActorDefinitionHeader *definition;
    s32 modelSize;

    for (i = 0; i < count && !found; i++) {
        Shared_World *world = &g_world;

        if (entries[i] == id) {
            modelName = SetN64_GetDirectoryEntry(world->indexedDirectory, (void *)world->indexedBank, i);
            indexResource = Cache_RequestResource(0, (u32)modelName, (u32)modelName, 24, 0, 0, 0, "anim object index", 1);
            if (indexResource != 0) {
                modelData = SetN64_LocatePackSection(*indexResource, modelName, 0, &modelSize);
                modelResource = Cache_RequestResource(0, (u32)modelData, (u32)modelData, modelSize, 0, 0, 0, "anim object info", 1);
                if (modelResource != 0) {
                    definition = Scene_GetActorDefinition(world, ((FrontendModelHeader *)SetN64_GetPackSection(*modelResource, 0))->definitionIndex);
                    if (definition->character == expected && definition->kind == preview->actorKind) {
                        previewState->modelIndex = i;
                        previewState->type = id;
                        Gobjinst_LoadModel(previewState, world->indexedDirectory, (void *)world->indexedBank, extra);
                        found = 1;
                    }
                    Cache_UnlockResource(0, (struct CacheResourceNode *)modelResource);
                }
                Cache_UnlockResource(0, (struct CacheResourceNode *)indexResource);
            }
        }
    }
}
#include "Menu/Gfx/rect.h"
void Gobjinst_UpdateActorRootDisplacement(struct Actor36 *actor);

void Gobjinst_RotatePoseMatrixBuffers(void *actorRenderState);

/**
 * Draws a loaded preview model with fog off: sets the projection and render state, poses the actor at its transformed position and angle and draws it.
 * @param self preview to draw.
 * @behavior Draws the loaded preview model at its current position and angle, without fog. An unloaded preview draws nothing.
 */
void Preview_DrawModelPreview(ModelPreview *self) {
    CVector3 local10;
    CVector3 local20;
    MenuModelScreen *view;
    ModelPreviewActor *draw;
    s32 saved;
    view = g_fallbackScreenMessageEmitter;
    draw = &self->sub190;
    if (self->modelLoaded != 0) {
        saved = g_geometryFogEffectEnabled;
        g_geometryFogEffectEnabled = 0;
        {
            Gfx *g = g_displayListCursor++;
            gSPMatrix(g, (u32)((GameplayCamera *)view)->projection[g_lightingBufferIndex], G_MTX_LOAD | G_MTX_PROJECTION);
        }
        local10 = self->facing;
        Graphu64_TransformPoint(&view->camera, &local10, &local20);
        if (Cache_GetResourceActivityState() == 0) {
            Cache_SetResourceActivityState(1);
        }
        Combine_ConfigurePrimitiveRenderFlags(0x33335);
        gDPPipeSync(g_displayListCursor++);
        gDPSetCycleType(g_displayListCursor++, G_CYC_2CYCLE);
        gDPSetTexturePersp(g_displayListCursor++, G_TP_PERSP);
        gDPSetTextureFilter(g_displayListCursor++, G_TF_BILERP);
        Geometry_InitializeModelRenderState();
        draw->position = local20;
        draw->referencePosition = local20;
        Gobjinst_RotatePoseMatrixBuffers(draw);
        draw->position = local20;
        draw->referencePosition = local20;
        if (self->updatePose != 0 || draw->animationPending == 0) {
            Gobjinst_UpdateActorRootDisplacement(draw);
            if (self->pitchDegrees != 0) {
                PitchMatrixLocal(&draw->transform, (f32)self->pitchDegrees * 0.017453294f);
            }
        }
        draw->yaw = self->angleDegrees * 0.017453294f;
        draw->position = local20;
        draw->referencePosition = local20;
        Geometry_BeginModelBatch();
        Gobjinst_DrawVisibleCachedActor(draw, view);
        draw->lightingZero = g_menuModelPreviewLighting;
        draw->lightingOne = g_menuModelPreviewLighting;
        Geometry_FlushModelBatch();
        g_geometryFogEffectEnabled = saved;
    }
}

#include "Ui/XFiles/x_plus.h"
#include "Gobjinst/gobjinst_findnearestbonebounds.h"
/**
 * Starts a menu model preview: spawns its actor from the definition, keeps a copy of the record, scales and places it for the screen and runs its first update.
 * @param self preview to initialize.
 * @param id actor kind to look up.
 * @param modelKind model kind used for the lookup.
 * @param previewModelId model id the actor is created with.
 * @param extra extra value passed to the model selection.
 * @param position preview position.
 * @param facing preview facing vector.
 * @param scale angle value stored as the preview angle, in degrees.
 * @param pitchDegrees pitch applied to the pose, in degrees.
 * @return the stored copy of the actor definition, or 0 when no definition exists.
 * @behavior Creates a model preview for a menu screen. The model is scaled and placed for the screen and shows its first frame at once.
 */
void *Preview_InitModelPreview(ModelPreview *self, s32 id, s32 modelKind, s32 previewModelId, s32 extra, CVector3 position, CVector3 facing,
                       f32 scale, s32 pitchDegrees) {
    CVector3 scales;
    CVector3 local60;
    CVector3 local70;
    CVector3 local80;
    MenuModelScreen *view;
    ModelPreviewActor *draw;
    Gfx *g;
    f32 ratio;
    PreviewActorDefinition *source;
    XPlus_FillMemory(&local60, 0, sizeof(local60));
    g = g_displayListCursor++;
    view = g_fallbackScreenMessageEmitter;
    gSPMatrix(g, &view->matrices[g_lightingBufferIndex], G_MTX_LOAD | G_MTX_PROJECTION);
    self->updatePose = 1;
    self->pitchDegrees = pitchDegrees;
    draw = &self->sub190;
    source = Scene_FindActorDefinition(&g_world, id, modelKind);
    if (source == 0) {
        self->modelLoaded = 0;
        return 0;
    }
    self->angleDegrees = scale;
    self->actorKind = id;
    self->modelLoaded = 1;
    self->copy4 = *source;
    self->position = position;
    self->facing = facing;
    self->copy4.kind = 0;
    self->copy4.gate = 0;
    self->copy4.flags = 0;
    self->copy4.boundsA = 0;
    self->copy4.boundsB = 0;
    self->copy4.presetFloat = 10240.0f;
    ratio = view->width / (f32)g_hudReferenceViewportWidth;
    scales.x = self->position.x * ratio;
    scales.z = self->position.z * ratio;
    scales.y = self->position.y * (view->height / (f32)g_hudReferenceViewportHeight);
    draw->scale = scales;
    local70 = self->facing;
    Graphu64_TransformPoint(&view->camera, &local70, &local80);
    Gobjinst_InitializeActor(draw, -1, previewModelId, g_defaultCameraSurfaceType, &self->copy4, -1, 0, self->angleDegrees * 0.017453294f, local80, 0,
                     self->position, local60, 0);
    Gobjinst_DispatchActorTypeUpdate(draw);
    if (self->actorKind == 9) {
        Preview_SelectPreviewModel(self, previewModelId, extra, modelKind);
    }
    return &self->copy4;
}

/**
 * Copies a vector into the preview's position.
 * @param preview preview to update.
 * @param v position vector.
 * @behavior Moves the preview to the given position.
 */
void Preview_SetPreviewPosition(ModelPreview *preview, CVector3 v) {
    preview->position = v;
}

/**
 * Copies a vector into the preview's facing.
 * @param preview preview to update.
 * @param v facing vector.
 * @behavior Turns the preview to face the given direction.
 */
void Preview_SetPreviewFacing(ModelPreview *preview, CVector3 v) {
    preview->facing = v;
}

/**
 * Stores the preview's angle.
 * @param preview preview to update.
 * @param angle angle value.
 * @behavior Sets the angle the preview model is posed at.
 */
void Preview_SetPreviewAngle(PreviewAngleView *preview, s32 angle) {
    preview->angle = angle;
}

/**
 * Stores the transform update flag of a preview object.
 * @param object preview object.
 * @param value flag value, zero stops pose updates.
 * @behavior Sets whether the preview recomputes its transform on the next update.
 */
void Preview_SetPreviewTransformUpdate(struct Object49C *object, s32 value) {
    object->value = value;
}

/**
 * Clears the preview model type, then selects the matching preview model.
 * @param preview preview that receives the model.
 * @param id model id to look for.
 * @param extra extra value passed to the model loader.
 * @param expected character the actor definition must have.
 * @behavior Replaces the preview's model with the world model that matches the id, character and kind.
 */
void Preview_SelectPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected) {
    preview->sub190.type = 0xFFFF;
    Preview_SelectMatchingPreviewModel(preview, id, extra, expected);
}

/* unit PREVIEW.CPP */
#include "Geometry/geometry_drawblendparts.h"
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "Preview/preview.h"

/* Draws a menu model with screen-scaled translation, animated and fixed rotations, restoring the render-state flag afterward; the unsigned offset-to-pointer cast preserves matrix-address scheduling. */
#if !(defined(VERSION_US_REV1))

#endif
/**
 * Draws a menu model item with fog off: builds its matrix from position, speed-driven and fixed rotation and screen-scaled size, then queues and flushes the model.
 * @param item menu model item to draw.
 * @behavior Draws a menu model item at its position, rotation and screen scaled size, without fog.
 */
void Preview_DrawMenuModelItem(MenuModelItem *item) {
 Matrix matrix;
 CVector3 position, transformed, scale;
 s32 model;
 s32 saved;
 f32 time, ratio;
 saved=g_geometryFogEffectEnabled; g_geometryFogEffectEnabled=0;
 if (item->model != -1) {
  Combine_ConfigurePrimitiveRenderFlags(0x33335);
  gDPPipeSync(g_displayListCursor++);
  gDPSetCycleType(g_displayListCursor++, G_CYC_2CYCLE);
  gDPSetTexturePersp(g_displayListCursor++, G_TP_PERSP);
  gDPSetTextureFilter(g_displayListCursor++, G_TF_BILERP);
  Geometry_InitializeModelRenderState();
  {Gfx *g=g_displayListCursor++; char *address=(char *)(u32)(g_lightingBufferIndex<<6); address += ((char *)&((GameplayCamera *)0)->projection - (char *)0); address+=(u32)g_fallbackScreenMessageEmitter; gSPMatrix(g, (u32)address, G_MTX_LOAD | G_MTX_PROJECTION);}
  position=item->position;
  Graphu64_TransformPoint(&g_fallbackScreenMessageEmitter[0].camera,&position,&transformed);
  Graphu64_BuildTranslationMatrix(&matrix, transformed.x, transformed.y, transformed.z);
  time=N64Eng_GetFrameCounter();
  if(item->speed.x!=0.0f)PitchMatrixLocal(&matrix,time*item->speed.x*g_menuModelPreviewPitchSpeedScale);
#if defined(VERSION_DE)
  if(item->speed.y!=0.0f)YawMatrixLocal(&matrix,time*item->speed.y*(0.01745329424738884f));
#elif defined(VERSION_EU)
  if(item->speed.y!=0.0f)YawMatrixLocal(&matrix,time*item->speed.y*(0.01745329424738884f));
#elif defined(VERSION_EU_X)
  if(item->speed.y!=0.0f)YawMatrixLocal(&matrix,time*item->speed.y*(0.01745329424738884f));
#elif defined(VERSION_US)
  if(item->speed.y!=0.0f)YawMatrixLocal(&matrix,time*item->speed.y*(0.01745329424738884f));
#elif defined(VERSION_US_REV1)
  if(item->speed.y!=0.0f)YawMatrixLocal(&matrix,time*item->speed.y*g_menuModelPreviewYawSpeedScale);
#endif
  if(item->speed.z!=0.0f)RollMatrixLocal(&matrix,time*item->speed.z*g_menuModelPreviewRollAndRotationScales[0]);
  if(item->rotation.x!=0.0f)PitchMatrixLocal(&matrix,item->rotation.x*g_menuModelPreviewRollAndRotationScales[1]);
  if(item->rotation.y!=0.0f)YawMatrixLocal(&matrix,item->rotation.y*g_menuModelPreviewRollAndRotationScales[2]);
  if(item->rotation.z!=0.0f)RollMatrixLocal(&matrix,item->rotation.z*g_menuModelPreviewRollAndRotationScales[3]);
  ratio=g_fallbackScreenMessageEmitter[0].width/(f32)g_hudReferenceViewportWidth;
  scale.x=item->scale.x*ratio;
  scale.z=item->scale.z*ratio;
  scale.y=item->scale.y*(g_fallbackScreenMessageEmitter[0].height/(f32)*(&g_hudReferenceViewportWidth+1));
  ScaleMatrixLocal(&matrix,scale.x,scale.y,scale.z);SwapMatrixUpForward(&matrix);
  Graphu64_ConvertMatrixToFixed(&matrix,&item->matrices[g_lightingBufferIndex]);
  model=Scene_GetIndexedModelResource(&g_world,item->model);Geometry_BeginModelBatch();
  Geometry_QueueDirectModel(model,&item->matrices[g_lightingBufferIndex],&g_defaultParticleLighting,0,item->flags);
  Geometry_FlushModelBatch();
 }
 g_geometryFogEffectEnabled=saved;
}

#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_US)
char k_PreviewEncodedBytes[8] =
    "equR\000\000I\001";
#endif

#if defined(VERSION_EU_X)
unsigned int k_previewAlignMaskAndLimit[2] = {
    0xFFFFFFF8, 0x00000017,
};
#endif

#if defined(VERSION_EU)
unsigned int k_previewInstructionWords[2] = {
    0x02098024, 0x2251FFFA,
};
#endif

#if defined(VERSION_DE)
unsigned int k_previewPointerPair[2] = {
    0x00439D80, 0x00439D88,
};
#endif

/* Initializes the six object parameters and clears its transient state. */
s32 Model_SetPreviewModel(struct RecordFrontendSetPreviewModel *record, s32 count);

/**
 * Sets the two vectors of a model preview, clears its rotation and rotation speed and sets its model.
 * @param preview preview to initialize.
 * @param modelId model identifier to show.
 * @param first first vector, the scale.
 * @param second second vector, the position.
 * @return the model handle the preview ends up with.
 * @behavior Prepares a model preview with the two given vectors and the chosen model. The preview starts without rotation.
 */
s32 Frontend_InitModelPreviewTransform(StateFrontendInitModelPreviewTransform *preview, s32 modelId, Triple first, Triple second) {
    preview->second = second;
    preview->first = first;
    preview->rotation.x = 0;
    preview->rotation.y = 0;
    preview->rotation.z = 0;
    preview->rotationSpeed.x = 0;
    preview->rotationSpeed.y = 0;
    preview->rotationSpeed.z = 0;
    Model_SetPreviewModel(preview, modelId);
    Model_SetPreviewRenderFlags(preview, 0);
    return preview->modelId;
}

/**
 * Stores the rotation vector of a preview object.
 * @param object preview object.
 * @param vector rotation vector.
 * @behavior Sets the rotation the preview object is posed at.
 */
void Frontend_SetPreviewRotation(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector) {
    object->rotation = vector;
}

/**
 * Reads the rotation vector of a preview object.
 * @param object preview object.
 * @return the rotation vector by value.
 * @behavior Returns the rotation the preview object is posed at.
 */
struct Triple Frontend_GetPreviewRotation(struct StateFrontendInitModelPreviewTransform *object) {
    return object->rotation;
}

/**
 * Stores the rotation speed vector of a preview object.
 * @param object preview object.
 * @param vector rotation speed vector.
 * @behavior Sets how fast the preview object turns on each axis.
 */
void Frontend_SetPreviewRotationSpeed(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector) {
    object->rotationSpeed = vector;
}

/**
 * Reads the rotation speed vector of a preview object.
 * @param object preview object.
 * @return the rotation speed vector by value.
 * @behavior Returns how fast the preview object turns on each axis.
 */
struct Triple Frontend_GetPreviewRotationSpeed(struct StateFrontendInitModelPreviewTransform *object) {
    return object->rotationSpeed;
}

#if defined(VERSION_US_REV1)

#endif

/* unit MENU_MODEL_PREVIEW_ANGLE_AND_UNIT_SCALE.CPP */
#if defined(VERSION_US_REV1)
float g_menuModelPreviewAngleAndUnitScale[2] = {
    0.017453294f, 1.0f,
};
#endif

/* Retained data for this translation unit. */
#if !(defined(VERSION_US_REV1))
const float g_menuModelPreviewAngleScale[1] = {
    0.017453294f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float k_PreviewEncodedWords[4] = {
    0.017453294f, 0.017453294f, 0.017453294f, 0.017453294f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_menuModelPreviewDegreesToRadians[6] = {
    0.017453294f, 0.017453294f, 0.017453294f, 0.017453294f, 0.017453294f, 0.017453294f,
};
#endif
