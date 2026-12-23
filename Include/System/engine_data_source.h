#ifndef SYSTEM_ENGINE_DATA_SOURCE_H
#define SYSTEM_ENGINE_DATA_SOURCE_H

#include "types.h"
#include "Common/memory_stream_buffer.h"
#include "Common/lightdata.h"
#include "Common/runtime_declarations.h"
#include "Common/box_contact.h"
#include "Common/vector.h"
#include "Common/frustum.h"
#include "Common/osviscale.h"

/* Records behind the engine's public per-mode callback views. */
typedef void (*EngineSessionCallback)(void *);
/**
 * Handlers of an engine session.
 * @behavior A session is started, updated and drawn through these three callbacks.
 */
typedef struct EngineSessionHandlers {
    EngineSessionCallback initialize;
    EngineSessionCallback update;
    EngineSessionCallback draw;
} EngineSessionHandlers;

/**
 * Voice scale of one sound.
 * @behavior The engine reads the scale of a sound by its sound id from this record.
 */
typedef struct EngineVoiceScaleEntry {
    f32 soundId;
    f32 scale;
} EngineVoiceScaleEntry;

/**
 * State of the engine scheduler.
 * @behavior The scheduler keeps its task and audio durations, frame timing, task buffer and intro and credits flags in this record.
 */
typedef struct EngineSchedulerState {
    f32 taskDuration;
    f32 audioDuration;
    f32 elapsedFrameDuration;
    f32 frameBuildSeconds;
    f32 tickScale;
    s32 enabled;
    s32 screenImageResourcesEnabled;
    void *taskBuffer;
    s32 taskBufferBytes;
    s32 modeFourFrameCounter;
    s32 frontendScreenInitialized;
    s32 expansionMemoryIntroEnabled;
    s32 introExitPending;
    s32 creditsReturnToFrontend;
    s32 creditsSelectSpawnOnExit;
} EngineSchedulerState;

/**
 * State of the engine render settings.
 * @behavior The render code keeps the display list limit, texture cache resource and palette override flag in this record.
 */
typedef struct EngineRenderState {
    u32 maximumDisplayListBytes;
    u8 leadingStaleBytes[8];
    s32 textureCacheResource;
    s32 texturePaletteOverrideEnabled;
    u8 trailingStaleBytes[8];
} EngineRenderState;

/**
 * State of the texture preview render.
 * @behavior The preview keeps the display list limit, the held buttons, the texture cache resource and the palette override flag in this record.
 */
typedef struct EnginePreviewRenderState {
    u32 maximumDisplayListBytes;
    u8 leadingStaleBytes[8];
    s32 textureVariationBypassEnabled;
    s32 previousTextureHeld;
    s32 nextTextureHeld;
    s32 previousFrameHeld;
    s32 nextFrameHeld;
    s32 previousPageHeld;
    s32 nextPageHeld;
    s32 toggleButtonHeld;
    s32 textureCacheResource;
    s32 texturePaletteOverrideEnabled;
    u8 trailingStaleBytes[8];
} EnginePreviewRenderState;

/**
 * State of the geometry settings.
 * @behavior The render code keeps its mode presets, filter overrides, fog, render modes, menu model fill and primitive color overrides in this record.
 */
typedef struct EngineGeometryState {
    u32 previousModePreset;
    s32 previousCombineMode;
    s32 modeEnabled;
    s32 combineEnabled;
    s32 antialiasingEnabled;
    s32 frontendVideoModeVariantBit;
    s32 textureFilterOverride;
    s32 texturePerspectiveOverride;
    s32 fogEffectEnabled;
    u32 effectGeometryMode;
    u32 opaqueRenderMode;
    u32 translucentRenderMode;
    s32 menuModelFillEnabled;
    f32 menuModelFillColor[5];
    u8 primitiveColorOverride[4];
    u8 primitiveAlphaOverrideEnabled;
    u8 primitiveAlphaOverride;
    u8 alignmentPad[2];
} EngineGeometryState;

/**
 * Carriage return text of the standard output.
 * @behavior The standard output code reads the carriage return string from this record.
 */
typedef struct EngineStdioCarriageReturn {
    u8 leadingStaleBytes[8];
    u8 carriageReturn[2];
    u8 trailingStaleBytes[14];
} EngineStdioCarriageReturn;

/**
 * PakModelDefinition consumed by Menu_DrawMenuModel.
 * @behavior A menu model is drawn from its kind, model, variant, offset, scale and rotation speed.
 */
typedef struct EngineMenuModelDefinition {
    s32 kind, model, variant;
    f32 offset[3], scale[3];
    u8 reserved24[8];
    f32 rotationSpeed;
} EngineMenuModelDefinition;


extern void Defs_ToggleSavedFlag(void);

/* Spawns the effect `effect` for the pair (source, target) at `position`. The final eight bytes are an opaque
 * payload: the function only copies them to its frame and forwards them by value to the per-effect handler. */
extern void Events_DeliverContactEffect(void *source, void *target, s32 effect, s32 delay, CVector3 position, ContactEffectStyle payload);

extern void TextLoad_ResetTextureCache(void);

extern void System_CreateVideoManager(s32 pri);
#endif
