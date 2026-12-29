#include "Frontend/frontend_drawmodelpreview.h"
#include "Engine/scene_drawtransitioncoloroverlay.h"
#include "Engine/session.h"
#include "Game/builddirectionmatrix.h"
#include "Gobjinst/gameobject_loadmodel.h"

/* unit FRONTEND_DRAWMODELPREVIEW.CPP */
/**
 * Head of a cached model info section, up to its actor definition index.
 * @behavior Preview model matching reads the definition index to compare the model's actor definition.
 */
typedef struct FrontendModelHeader {
    /** Leading bytes of the section, ahead of the definition index. @behavior Preview matching skips them. */
    u8 prefix[28];
    /** Index of the actor definition of the model. @behavior Definition lookup MUST use it. */
    u16 definitionIndex;
} FrontendModelHeader;
/**
 * Binds a preview to the first world model whose id, character and actor kind all match.
 * @behavior Scans the world's model id table, temporarily locking each candidate's cache resources. On the first match stores the model index and id in the preview actor and loads the model; with no match the preview is unchanged.
 * @param preview preview that receives the model.
 * @param id model id to look for.
 * @param extra value forwarded to Gobjinst_LoadModel.
 * @param expected character the actor definition must have.
 */
void Preview_SelectMatchingPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected) {
    LevelActor *previewState = &preview->actor;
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
#include "Common/texture.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Menu/Gfx/combine.h"
/**
 * Draws a preview's actor at its current location and angles.
 * @behavior Does nothing unless a model is loaded. Otherwise appends projection and render-state commands to the display list, poses the actor, applies pitch and yaw and draws it with fog disabled, restoring the fog setting afterwards.
 * @param self preview to draw.
 */
void Preview_DrawModelPreview(ModelPreview *self) {
    CVector3 local10;
    CVector3 local20;
    MenuModelScreen *view;
    LevelActor *draw;
    s32 saved;
    view = g_fallbackScreenMessageEmitter;
    draw = &self->actor;
    if (self->modelLoaded != 0) {
        saved = g_geometryFogEffectEnabled;
        g_geometryFogEffectEnabled = 0;
        {
            Gfx *g = g_displayListCursor++;
            gSPMatrix(g, (u32)&((GameplayCamera *)view)->projection[g_lightingBufferIndex], G_MTX_LOAD | G_MTX_PROJECTION);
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
        draw->position0 = local20;
        draw->referencePosition = local20;
        Gobjinst_RotatePoseMatrixBuffers(draw);
        draw->position0 = local20;
        draw->referencePosition = local20;
        if (self->updatePose != 0 || draw->animationPending == 0) {
            Gobjinst_UpdateActorRootDisplacement(draw);
            if (self->pitchDegrees != 0) {
                PitchMatrixLocal((Matrix *)draw->transform, (f32)self->pitchDegrees * 0.017453294f);
            }
        }
        draw->yaw = self->angleDegrees * 0.017453294f;
        draw->position0 = local20;
        draw->referencePosition = local20;
        Geometry_BeginModelBatch();
        Gobjinst_DrawVisibleCachedActor(draw, view);
        draw->lighting[0] = *(Shared_ParticleLighting *)&g_menuModelPreviewLighting;
        draw->lighting[1] = *(Shared_ParticleLighting *)&g_menuModelPreviewLighting;
        Geometry_FlushModelBatch();
        g_geometryFogEffectEnabled = saved;
    }
}

#include "Ui/XFiles/x_plus.h"
#include "Gobjinst/gobjinst_findnearestbonebounds.h"
/**
 * Creates a menu preview actor from an actor definition and runs its first update.
 * @behavior Loads the preview projection, copies the definition with gameplay fields cleared, scales it for the screen size, initialises and updates the actor, and for actor kind 9 binds the matching model. Without a definition it only marks the preview unloaded.
 * @param self preview to initialise.
 * @param id actor kind used to find the definition.
 * @param modelKind character used to find the definition and model.
 * @param previewModelId model id the actor is created with.
 * @param extra value forwarded to the model loader.
 * @param position per-axis model scale, before the screen size ratio.
 * @param facing location of the model in camera space.
 * @param scale yaw angle in degrees.
 * @param pitchDegrees pitch applied to the pose, in degrees.
 * @return the preview's copy of the actor definition, or 0 when none exists.
 * @note The position, facing and scale names do not match their use, which is scale, location and yaw.
 */
void *Preview_InitModelPreview(ModelPreview *self, s32 id, s32 modelKind, s32 previewModelId, s32 extra, CVector3 position, CVector3 facing,
                       f32 scale, s32 pitchDegrees) {
    CVector3 scales;
    CVector3 local60;
    CVector3 local70;
    CVector3 local80;
    MenuModelScreen *view;
    LevelActor *draw;
    Gfx *g;
    f32 ratio;
    PreviewActorDefinition *source;
    XPlus_FillMemory(&local60, 0, sizeof(local60));
    g = g_displayListCursor++;
    view = g_fallbackScreenMessageEmitter;
    gSPMatrix(g, &view->matrices[g_lightingBufferIndex], G_MTX_LOAD | G_MTX_PROJECTION);
    self->updatePose = 1;
    self->pitchDegrees = pitchDegrees;
    draw = &self->actor;
    source = Scene_FindActorDefinition(&g_world, id, modelKind);
    if (source == 0) {
        self->modelLoaded = 0;
        return 0;
    }
    self->angleDegrees = scale;
    self->actorKind = id;
    self->modelLoaded = 1;
    self->definition = *source;
    self->position = position;
    self->facing = facing;
    self->definition.header.kind = 0;
    self->definition.header.gate = 0;
    self->definition.header.flags = 0;
    self->definition.boundsA = 0;
    self->definition.boundsB = 0;
    self->definition.preset.presetFloat = 10240.0f;
    ratio = view->width / (f32)g_hudReferenceViewportWidth;
    scales.x = self->position.x * ratio;
    scales.z = self->position.z * ratio;
    scales.y = self->position.y * (view->height / (f32)g_hudReferenceViewportHeight);
    draw->scale = scales;
    local70 = self->facing;
    Graphu64_TransformPoint(&view->camera, &local70, &local80);
    Gobjinst_InitializeActor(draw, -1, previewModelId, g_defaultCameraSurfaceType, &self->definition, -1, 0, self->angleDegrees * 0.017453294f, local80, 0,
                     self->position, local60, 0);
    Gobjinst_DispatchActorTypeUpdate(draw);
    if (self->actorKind == 9) {
        Preview_SelectPreviewModel(self, previewModelId, extra, modelKind);
    }
    return &self->definition;
}

/**
 * Stores the preview's scale vector.
 * @behavior Writes the position field, which Preview_InitModelPreview uses as the model scale; drawing does not read it again.
 * @param preview preview to update.
 * @param v vector to store.
 */
void Preview_SetPreviewPosition(ModelPreview *preview, CVector3 v) {
    preview->position = v;
}

/**
 * Moves a preview model to a new camera-space location.
 * @behavior Writes the facing field, which every draw transforms into the actor position.
 * @param preview preview to update.
 * @param v location vector.
 */
void Preview_SetPreviewFacing(ModelPreview *preview, CVector3 v) {
    preview->facing = v;
}

/**
 * Sets the yaw of a preview model.
 * @behavior Writes the angle field without conversion; drawing reads the same bits as a float in degrees.
 * @param preview preview to update.
 * @param angle bit pattern of a 32-bit float angle in degrees.
 */
void Preview_SetPreviewAngle(ModelPreview *preview, s32 angle) {
    preview->angleBits = angle;
}

/**
 * Controls whether a preview reapplies root motion and pitch on every draw.
 * @behavior Writes the pose update flag. With zero the pose is recomputed only while no animation is pending.
 * @param preview preview to update.
 * @param value nonzero to recompute on every draw.
 */
void Preview_SetPreviewTransformUpdate(struct ModelPreview *preview, s32 value) {
    preview->updatePose = value;
}

/**
 * Replaces a preview's model with the world model matching an id and character.
 * @behavior Sets the preview actor type to 0xFFFF, then calls Preview_SelectMatchingPreviewModel; the type stays 0xFFFF when nothing matches.
 * @param preview preview that receives the model.
 * @param id model id to look for.
 * @param extra value forwarded to the model loader.
 * @param expected character the actor definition must have.
 */
void Preview_SelectPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected) {
    preview->actor.type = 0xFFFF;
    Preview_SelectMatchingPreviewModel(preview, id, extra, expected);
}

/* unit PREVIEW.CPP */
#include "Geometry/geometry_drawblendparts.h"
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "Preview/preview.h"
#include "Frontend/model.h"

/* Draws a menu model with screen-scaled translation, animated and fixed rotations, restoring the render-state flag afterward; the unsigned offset-to-pointer cast preserves matrix-address scheduling. */
#if !(defined(VERSION_US_REV1))

#endif
/**
 * Draws a spinning menu model item with its position, rotation and screen-scaled size.
 * @behavior Unless the model is -1, appends render commands, builds the item's matrix for the current frame buffer from frame-driven spin and fixed rotation and queues and flushes the model. Fog is disabled during the draw and then restored.
 * @param item menu model item; rotation is in degrees and speed in degrees per frame.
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
s32 Model_SetPreviewModel(struct StateFrontendInitModelPreviewTransform *record, s32 count);

/**
 * Prepares a menu model item with a scale, a position and a model, without rotation or spin.
 * @behavior Stores both vectors, zeroes rotation and rotation speed, resolves the model with Model_SetPreviewModel and clears the render flags.
 * @param preview item to initialise.
 * @param modelId model identifier; 0 or less selects no model.
 * @param first model scale per axis.
 * @param second model position.
 * @return the resolved model handle, or -1 for no model.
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
    return preview->modelIndex;
}

/**
 * Sets the fixed rotation of a menu model item.
 * @behavior Overwrites the item's rotation vector.
 * @param object menu model item.
 * @param vector rotation per axis, in degrees.
 */
void Frontend_SetPreviewRotation(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector) {
    object->rotation = vector;
}

/**
 * Reads the fixed rotation of a menu model item.
 * @behavior Returns a copy of the rotation vector and changes no state.
 * @param object menu model item.
 * @return the rotation per axis, in degrees.
 */
struct Triple Frontend_GetPreviewRotation(struct StateFrontendInitModelPreviewTransform *object) {
    return object->rotation;
}

/**
 * Sets how fast a menu model item spins.
 * @behavior Overwrites the item's rotation speed vector.
 * @param object menu model item.
 * @param vector spin per axis, in degrees per frame.
 */
void Frontend_SetPreviewRotationSpeed(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector) {
    object->rotationSpeed = vector;
}

/**
 * Reads the spin rate of a menu model item.
 * @behavior Returns a copy of the rotation speed vector and changes no state.
 * @param object menu model item.
 * @return the spin per axis, in degrees per frame.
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
