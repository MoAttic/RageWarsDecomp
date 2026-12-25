#include "Ai/player_layouts.h"
#include "Common/viewflags.h"
#include "Engine/gregion.h"
#include "Camera/fade_and_color_blend_views.h"
#include "Engine/visdata_decoderegiongrid.h"
#include "Engine/Audio/channel.h"
#include "Common/output.h"
#include "Engine/Cache/list.h"
#include "Weaponshake/weaponshake.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Common/cache_allocateresource.h"
#include "Cache/cache_allocateresourceat.h"
#include "Sched/sky_postscreenmessage.h"
#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Camera/camera_postscreenmessage.h"
#include "Common/resourcelockstate.h"
#include "Common/frontend_clock_state.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Camera/gsky.h"
#include "Common/weapon_marker_and_profile_views.h"

/* Stores its parameters into the camera's view-input fields, then refreshes the camera's ground reference and picks its surface value from the ground under it. */

/**
 * Stores the view inputs in the camera, then refreshes its floor polygon and picks its floor surface type from the ground under it.
 * @param camera Gameplay camera whose view inputs are set.
 * @param bobSuppression Nonzero to suppress head bob.
 * @param lensFlareInputOne First lens flare input.
 * @param lensFlareInputTwo Second lens flare input.
 * @param lensFlareInputThree Third lens flare input.
 * @param lensFlareInputFour Fourth lens flare input.
 * @param floorSampleX Floor sample x position.
 * @param floorSampleY Floor sample y position.
 * @param floorSampleZ Floor sample z position.
 * @param floorHeightOffset Height offset above the floor sample.
 * @param floorSampleData Floor sample quaternion data.
 * @param floorPolygon Floor polygon under the camera.
 * @param requestedZoomBlend Zoom blend amount.
 * @param requestedZoomFov Zoom field of view.
 * @behavior The camera takes its bob, lens flare and floor inputs for the frame, which drive its sway and its lens effects.
 */
void Gsky_SetPlayerViewInputs(GameplayCamera *camera, s32 bobSuppression, f32 lensFlareInputOne, f32 lensFlareInputTwo, f32 lensFlareInputThree, f32 lensFlareInputFour, f32 floorSampleX,
                   f32 floorSampleY, f32 floorSampleZ, f32 floorHeightOffset, Shared_Quad floorSampleData, s32 floorPolygon, f32 requestedZoomBlend,
                   f32 requestedZoomFov) {
    s32 object;
    f32 value;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    camera->bobSuppressed = bobSuppression;
    camera->lensFlareInputOne = lensFlareInputOne;
    camera->lensFlareInputTwo = lensFlareInputTwo;
    camera->lensFlareInputThree = lensFlareInputThree;
    camera->lensFlareInputFour = lensFlareInputFour;
    camera->floorSampleX = floorSampleX;
    camera->floorSampleY = floorSampleY;
    camera->floorSampleZ = floorSampleZ;
    camera->floorHeightOffset = floorHeightOffset;
    camera->floorSampleData = floorSampleData;
    camera->floorPoly = (void *)floorPolygon;
    camera->zoomBlend = requestedZoomBlend;
    camera->zoomFov = requestedZoomFov;
    if (Cinema_IsSequenceInWindow() != 0) {
        camera->floorPoly = (void *)Scene_FindFloorPolygon(&g_world, &camera->floorSampleX);
    }
    object = (s32)camera->floorPoly;
    x = camera->floorSampleX;
    y = camera->floorSampleY;
    z = camera->floorSampleZ;
    w = camera->floorHeightOffset;
    camera->floorSurface = g_defaultCameraSurfaceType;
    if (object != 0 && Cinema_IsSequenceInWindow() == 0) {
        value = ((y + w) - Region_GetPolygonHeight(object, x, z)) * k_cameraInputSurfaceDistanceScale;
        if (value < k_cameraInputSurfaceUpperDistance && k_cameraInputSurfaceLowerDistance < value) {
            camera->floorSurface = ((MenuRules *)(object))->locked;
        }
    }
    if (Cinema_IsSequenceInWindow() != 0) {
        camera->floorSurface = g_defaultCameraSurfaceType;
    }
    if (camera->zoomBlend > 0.0f) {
        camera->floorSurface = g_defaultCameraSurfaceType;
    }
}

/**
 * Copies the camera's first corner vector into the destination.
 * @param destination Vector that receives the copy.
 * @param source Gameplay camera to read.
 * @return The destination pointer.
 * @behavior The destination receives the camera's corner position.
 */
void *Gsky_CopyObjectPosition(void *destination, void *source) {
    GameplayCamera *camera = source;

    CVector3 *out = destination;
    *out =
        camera->corners[0];
    return destination;
}


/**
 * Sets the camera mode, clears its timers and calls the mode's init callback when present.
 * @param gameplayCamera Gameplay camera to change.
 * @param requestedMode Mode index to select.
 * @behavior The camera switches to the requested mode with fresh timers, and the new mode gets its start routine.
 */
void Gsky_SetGameplayMode(void *gameplayCamera, s16 requestedMode) {
    FuncPtr fn;

    ((GameplayCamera *)gameplayCamera)->mode = requestedMode;
    ((GameplayCamera *)gameplayCamera)->elapsed = 0;
    ((GameplayCamera *)gameplayCamera)->state = 0;
    ((GameplayCamera *)gameplayCamera)->stateCounter = 0;
    fn = g_cameraGameplayModeCallbacks[((GameplayCamera *)gameplayCamera)->mode][0];
    if (fn != 0) {
        ((void (*)(void *))fn)(gameplayCamera);
    }
}

/**
 * Resets the camera's head bob phases, amplitudes and rates to their initial values.
 * @param camera Gameplay camera to reset, ignored when null.
 * @behavior The view stops swaying and the head bob starts over from its resting values.
 */
void Gsky_ResetHeadBob(GameplayCamera *camera) {
    if (camera != 0) {
        f32 initialAmplitudeX = k_cameraInitialBobAmplitudeX;
        f32 initialAmplitudeY = k_cameraInitialBobAmplitudeY;
        f32 initialRateX = k_cameraInitialBobRateX;
        f32 initialRateY = k_cameraInitialBobRateY[0];

        camera->bobPhaseX = 0;
        camera->bobPhaseY = 0;
        camera->bobAmplitudeX = initialAmplitudeX;
        camera->bobAmplitudeY = initialAmplitudeY;
        camera->bobRateX = initialRateX;
        camera->bobRateY = initialRateY;
    }
}

/**
 * Empty head bob initialize hook.
 * @behavior Does nothing, so the head bob start has no extra step.
 */
void Gsky_HeadBobInitializeNoOp(void) {
}

/**
 * Empty head bob update hook.
 * @behavior Does nothing, so the head bob update has no extra step.
 */
void Gsky_HeadBobUpdateNoOp(void) {
}

/**
 * Stores the damage effect mode and delay on the camera.
 * @param racer Gameplay camera to change, ignored when null.
 * @param effectMode Damage effect mode.
 * @param delay Damage effect delay.
 * @behavior The screen shows the chosen damage effect after the given delay.
 */
void Gsky_SetDamageEffect(GameplayCamera *racer, signed char effectMode, signed char delay) {
    if (racer != 0) {
        racer->damageEffectMode = effectMode;
        racer->damageEffectDelay = delay;
    }
}

/**
 * Starts a screen fade on the camera with the given mode, range, step and color.
 * @param camera Gameplay camera to fade, ignored when null.
 * @param requestedFadeMode Fade mode.
 * @param startValue Fade start value.
 * @param endValue Fade end value.
 * @param stepAmount Fade step, narrowed to a byte.
 * @param redChannel Fade red channel, narrowed to a byte.
 * @param greenChannel Fade green channel, narrowed to a byte.
 * @param blueChannel Fade blue channel, narrowed to a byte.
 * @behavior The screen fades from the start value to the end value in steps, tinted by the given color.
 */
void Gsky_StartFade(void *camera, s32 requestedFadeMode, s32 startValue, s32 endValue, s32 stepAmount, s32 redChannel, s32 greenChannel, s32 blueChannel)
{
 do { if (camera != 0) { ((GameplayCamera *)camera)->fadeStep = (s8) stepAmount; ((GameplayCamera *)camera)->fadeMode = requestedFadeMode; ((GameplayCamera *)camera)->fadeStart = startValue; ((GameplayCamera *)camera)->fadeEnd = endValue; ((GameplayCamera *)camera)->fadeState = 0; ((GameplayCamera *)camera)->fadeRed = (s8) redChannel; ((GameplayCamera *)camera)->fadeGreen = (s8) greenChannel; ((GameplayCamera *)camera)->fadeBlue = (s8) blueChannel; ((GameplayCamera *)camera)->fadeCounter = 0; ((GameplayCamera *)camera)->fadeEnabled = 1; } } while (0);
}


/**
 * Reads the camera clear color at display precision.
 * @behavior MUST output black while option flag 0x4000 is set, and otherwise each channel masked to 0xF8.
 * @param threeChannels camera that supplies the color
 * @param red receives red
 * @param green receives green
 * @param blue receives blue
 */
void Gsky_GetMaskedEffectColor(ThreeChannels *threeChannels, s8 *red, s8 *green, s8 *blue) {
    if (g_gameSettings.flags & 0x4000) {
        *red = 0;
        *green = 0;
        *blue = 0;
        return;
    }
    *red = threeChannels->camera.clearColor[0] & 0xF8;
    *green = threeChannels->camera.clearColor[1] & 0xF8;
    *blue = threeChannels->camera.clearColor[2] & 0xF8;
}

/**
 * Projects a world point through the view matrix to screen pixel coordinates.
 * @param view Address of the view holding the projection.
 * @param point World point to project.
 * @param screenX Receives the screen x pixel.
 * @param screenY Receives the screen y pixel.
 * @behavior The caller learns where a world point lands on the screen in pixels.
 */
void Gsky_ProjectToScreen(s32 view, s32 point, f32 *screenX, f32 *screenY) {
    CVector3 value;
    f32 half;

    Graphu64_ProjectPoint(view + 480, point, &value);
    half = (f32)(g_hudReferenceViewportWidth / 2);
    *screenX = value.x * half + half;
    *screenY = value.y * (f32)(-g_hudReferenceViewportHeight / 2) +
            (f32)(g_hudReferenceViewportHeight / 2);
}

/**
 * Finds the player in the transient player list whose camera matches the id.
 * @param messageId Camera address to look up.
 * @return The matching player, or null when none matches.
 * @behavior The caller gets the player whose camera shows the message, or nothing when no player matches.
 */
void *Gsky_FindScreenMessage(int messageId) {
    Player *node = g_transientPlayerList.actorList;
    if (node != 0) {
        do {
            if ((s32)node->camera == messageId) {
                return node;
            }
            node = node->next;
        } while (node != 0);
    }
    return 0;
}

/* Configures an emitter: stores a position vector, a shared value in three channels, a scale, and three rates converted by the constant in k_cameraInitialBobRateY. */


/**
 * Fills an emitter with a position, scale and a shared value for each of its three channels with their rates.
 * @param obj Emitter to fill.
 * @param a First channel rate.
 * @param b Second channel rate.
 * @param c Third channel rate.
 * @param scale Emitter scale.
 * @param value Value stored in all three channels.
 * @param pos Emitter position.
 */
static inline void Camera_InitShakeEmitter(GameplayCamera *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos)
{
    obj->shake.m_vPos = pos;
    obj->shake.m_Radius = scale;
    obj->shake.x.mode = value;
    obj->shake.x.value = a;
    obj->shake.y.mode = value;
    obj->shake.y.value = b;
    obj->shake.z.mode = value;
    obj->shake.z.value = c;
}

/**
 * Configures an emitter with its position, scale, value and three rates converted by the shake rate constant.
 * @param obj Emitter to configure, ignored when null.
 * @param a First channel rate.
 * @param b Second channel rate.
 * @param c Third channel rate.
 * @param scale Emitter scale.
 * @param value Value stored in all three channels.
 * @param pos Emitter position.
 * @behavior A shake emitter starts at a position with three rates and a strength, and the camera shakes as the player nears it.
 */
void Gsky_StartScaledShake(GameplayCamera *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos)
{
    if (obj != 0) {
        f32 k = k_cameraInitialBobRateY[1];
        Camera_InitShakeEmitter(obj, a * k, b * k, c * k, scale, value, pos);
    }
}

/**
 * Tests whether a point lies inside the camera's clip planes.
 * @param cameraAddress Address of the gameplay camera.
 * @param testPoint Point to test.
 * @return Nonzero when the point is visible, otherwise 0.
 * @behavior A nonzero result means the point is inside the camera's view volume.
 */
s32 Gsky_ContainsVisiblePoint(s32 cameraAddress, Triple testPoint) {
    return Visdata_ContainsPoint((char *)&((GameplayCamera *)cameraAddress)->clipPlanes, &testPoint);
}

/**
 * Resets every fade parameter of the camera.
 * @param cameraStorage Gameplay camera whose fade parameters are cleared.
 * @behavior Any running screen fade ends and its settings return to idle.
 */
void Gsky_ResetFadeState(void *cameraStorage) {
    GameplayCamera *state = cameraStorage;
    float value = k_cameraFadeResetValue[0];
    state->fadeParameterMode = 0;
    state->fadeParameterState = 0;
    state->fadeParameterOne = 0;
    state->fadeParameterTwo = 0;
    state->fadeParameterThree = 0;
    state->fadeParameterFour = 0;
    state->fadeScalarOne = value;
    state->fadeScalarTwo = value;
}

/**
 * Empty hook of the viewport update.
 * @behavior Does nothing, so the viewport update has no extra step.
 */
void Gsky_ViewportUpdateNoOp(void) {
}

/**
 * Clears the contact value and sets the fade mode flag to 1.
 * @param object Collision result record to change.
 * @behavior The screen fade starts in its first mode with no contact value.
 */
void Gsky_StartFadeModeOne(char *object) {
    struct CCollisionResults *output = (void *)object;
    output->contactValue = 0;
    output->typeFC = 1;
}

/**
 * Clears the contact value and sets the fade mode flag to 2.
 * @param outputStorage Collision result record to change.
 * @return Always 2.
 * @behavior The screen fade starts in its second mode with no contact value.
 */
int Gsky_StartFadeModeTwo(void *outputStorage) {
    struct CCollisionResults *output = (void *)outputStorage;
    output->contactValue = 0;
    output->typeFC = 2;
    return 2;
}

/**
 * Loads the camera's double buffered HUD projection matrix for the current frame buffer.
 * @param cameraAddress Address of the gameplay camera.
 * @behavior The HUD draws with this camera's projection for the frame being built.
 */
void Gsky_LoadProjectionMatrix(u32 cameraAddress) {
    GameplayCamera *camera = (GameplayCamera *)cameraAddress;
    gSPMatrix(g_displayListCursor++, (u32)&camera->hudProjection[g_lightingBufferIndex], G_MTX_LOAD | G_MTX_PROJECTION);
}

/**
 * Computes the distance from the camera position to a target position.
 * @param gameplayCamera Gameplay camera whose position is used.
 * @param targetPosition Position to measure to.
 * @return The distance.
 * @behavior The caller learns how far the camera is from a target position.
 */
f32 Gsky_GetDistanceTo(void *gameplayCamera, CVector3 *targetPosition) {
    CVector3 delta;
    GameplayCamera *camera = gameplayCamera;
    Graphu64_SubtractVectors(&delta, &camera->position, targetPosition);
    return Gu_Sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
}

/**
 * Empty hook that the attract and round timeout draws pass the session players to.
 * @param players Players field of the session, unused.
 * @behavior Does nothing, so the attract and round timeout draws add nothing for the players.
 */
void Gsky_DrawPlayerListNoOp(void *players) {
}

/* Spawns an emitter record: takes the head of the free emitter list into the active emitter list (or reuses the spare record when none is free) and fills its position, scale, shared value and three rates converted by k_cameraFadeResetValue. */


/**
 * Fills a shake node with a position, radius and a shared mode and value for each of its three axes.
 * @param node Shake node to fill.
 * @param a X axis value.
 * @param b Y axis value.
 * @param c Z axis value.
 * @param scale Shake radius.
 * @param value Mode stored on all three axes.
 * @param pos Shake position.
 */
static inline void Camera_InitShakeNode(CShake *node, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos)
{
    node->m_vPos = pos;
    node->m_Radius = scale;
    node->x.mode = value;
    node->x.value = a;
    node->y.mode = value;
    node->y.value = b;
    node->z.mode = value;
    node->z.value = c;
}

/* Posts a text as on-screen messages, one per line: the text (or g_screenMessageSubstitutionReplacement when given g_screenMessageSubstitutionSource) is split
 * at newlines and for each non-empty line the oldest message node of the owner's free message list is recycled
 * (cleared through Gsky_ClearScreenMessage, unlinked, and appended to the active message list of the camera) and set up
 * as a kind 2 message centred horizontally 80 pixels above the bottom of the screen, scaled by the given
 * size. Returns the last message node. */



/**
 * Clears the oldest active message and moves it to the pool's object list.
 * @param owner Screen message owner with the active message list.
 * @param pool Gameplay camera whose object list receives the message.
 * @return The recycled message, or null when none is available.
 */
static inline CCameraText *Camera_RecycleOldestMessage(void *owner, void *pool) {
    CCameraText *oldest;

    oldest = ((struct ScreenMessageOwner *)owner)->activeMessages.head;
    if (oldest != 0) {
        Gsky_ClearScreenMessage(oldest);
        List_RemoveIntrusive(&((struct ScreenMessageOwner *)owner)->activeMessages, oldest);
        List_AppendIntrusive(&((struct GameplayCamera *)pool)->objects, oldest);
    }
    return oldest;
}

/**
 * Splits a text at newlines and posts each non empty line as a message centered 80 pixels above the screen bottom.
 * @param owner Screen message owner that supplies recycled nodes.
 * @param pool Gameplay camera whose object list receives the messages, ignored when null.
 * @param text Message text, replaced by its substitution when matching the source.
 * @param kind Message kind assigned to the new messages.
 * @param size Display time scale in seconds.
 * @param target Target value stored in each message.
 * @return The last message posted, or null when none.
 */
static inline CCameraText *Camera_PostMessageLines(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target) {
    CCameraText *message;
    s32 height;
    u8 *line;
    u8 *p;

    message = 0;
    if (pool == 0) {
        return message;
    }
    if (text == *(u8 **)g_screenMessageSubstitutionSource) {
        text = (u8 *)*g_screenMessageSubstitutionReplacement;
    }
    p = text;
    line = p;
    while (*p != 0) {
        p++;
        if (*p == '\n' || *p == 0) {
            if (line != p) {
                message = Camera_RecycleOldestMessage(owner, pool);
                if (message != 0) {
                    s32 half = g_hudReferenceViewportWidth / 2;
                    message->kind = kind;
                    message->text = line;
                    message->m_nAlpha = 0;
                    message->alpha = 1.0f;
                    message->target = target;
                    message->forceScaledText = 0;
                    message->m_ModeTime = 0;
                    message->postResetWord = 0;
                    message->m_XScale = 1.0f;
                    message->m_YScale = 1.0f;
                    height = g_hudReferenceViewportHeight;
                    message->x = half;
                    message->y = height - 80;
                    message->m_DisplayTime = size * 15.0f;
                }
                line = p + 1;
            }
        }
    }
    return message;
}

/**
 * Spawns a shake emitter from the free list, reusing the oldest active one when none is free, and configures it.
 * @param obj Screen message owner with the free and active effect lists.
 * @param a First channel rate.
 * @param b Second channel rate.
 * @param c Third channel rate.
 * @param scale Emitter radius.
 * @param value Value stored on all three axes.
 * @param pos Emitter position.
 * @behavior A new shake emitter starts, and when all are busy the oldest one is replaced.
 */
void Gsky_StartEmitter(char *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos)
{
    ScreenMessageOwner *state = (void *)obj;
    CShake *node = state->freeEffects.head;
    f32 k;

    if (node != 0) {
        List_RemoveIntrusive(&state->freeEffects, node);
        List_PrependIntrusive(&state->activeEffects, node);
    } else {
        node = state->activeEffects.tail;
    }
    k = k_cameraFadeResetValue[1];
    Camera_InitShakeNode(node, a * k, b * k, c * k, scale, value, pos);
}

/**
 * Finds the camera nearest to a position, falling back to the fallback camera.
 * @param menuMatchGlobals Match globals with the camera list and fallback camera.
 * @param zero Position to measure from, limited to 20000 in length.
 * @return The nearest camera, or the fallback camera when none is found or it is forced.
 * @behavior The caller gets the camera closest to a position, or the fallback camera when none is near.
 */
void *Gsky_FindNearestCamera(MenuMatchGlobals *menuMatchGlobals, CVector3 *zero) {
    CVector3 position;
    GameplayCamera *node;
    void *bestNode;
    f32 bestDist;
    f32 distSq;

    Graphu64_LimitVectorLength(&zero->x, 20000.0f);
    if (menuMatchGlobals->useFallbackCamera != 0) {
        return &menuMatchGlobals->fallbackCamera;
    }
    node = menuMatchGlobals->cameras;
    bestDist = k_screenMessageInitialNearestDistance;
    bestNode = 0;
    if (node != 0) {
        do {
            Graphu64_SubtractVectors(&position, zero, &node->position);
            distSq = (position.x * position.x) +
                     (position.y * position.y) +
                     (position.z * position.z);
            if (distSq < bestDist) {
                bestNode = node;
                bestDist = distSq;
            }
            node = node->next;
        } while (node != 0);
    }
    if (bestNode == 0) {
        return &menuMatchGlobals->fallbackCamera;
    }
    return bestNode;
}

/**
 * Computes the mean distance from the owner's views to a target position.
 * @param viewOwner Screen message owner with the view list.
 * @param targetPosition Position to measure to.
 * @return The mean distance, or 0 when there are no views.
 * @behavior The caller learns the average distance from all of an owner's views to a position, which is used to fade sounds and effects.
 */
f32 Gsky_GetMeanViewDistance(ScreenMessageOwner *viewOwner, void *targetPosition) {
    CVector3 position;
    f32 sum;
    GameplayCamera *node;
    f64 divisor;
    s32 count;

    if (viewOwner->header.views.count == 0) {
        return 0.0f;
    }
    node = viewOwner->header.views.head;
    sum = 0.0f;
    if (node != 0) {
        do {
            Graphu64_SubtractVectors(&position, &((GameplayCamera *)node)->position, targetPosition);
            sum += Gu_Sqrtf(
                (position.x * position.x) +
                (position.y * position.y) +
                (position.z * position.z));
            node = node->next;
        } while (node != 0);
    }
    count = viewOwner->header.views.count;
    divisor = (f64)count;
    if (count < 0) {
        divisor += k_screenMessageScaleDivisorStep;
    }
    return sum / (f32)divisor;
}

/**
 * Posts a screen message and marks it to use scaled text.
 * @param owner Screen message owner that supplies recycled nodes.
 * @param pool Gameplay camera whose object list receives the message.
 * @param text Message text to post.
 * @return The posted message, or null when none.
 * @behavior A message appears on screen and is drawn with scaled text.
 */
void *Gsky_PostFlaggedScreenMessage(struct ScreenMessageOwner *owner, struct GameplayCamera *pool, u8 *text) {
    struct CCameraText_t *message = Camera_PostScreenMessage(owner, pool, text);
    if (message != 0) {
        message->forceScaledText = 1;
    }
    return message;
}

/**
 * Posts a kind 2 screen message with the given size.
 * @param owner Screen message owner that supplies recycled nodes.
 * @param pool Gameplay camera whose object list receives the messages.
 * @param text Message text to post.
 * @param size Display time scale in seconds.
 * @return The last message posted, or null when none.
 * @behavior A message appears on screen at the requested text size.
 */
CCameraText *Gsky_PostScaledScreenMessage(void *owner, void *pool, u8 *text, f32 size) {
    return Camera_PostMessageLines(owner, pool, text, 2, size, -1);
}

/* Posts a text as on-screen messages for a target: the target's messages still in the pool's message list
 * are unlinked and returned to the owner's free message list, then the text (or g_screenMessageSubstitutionReplacement when given g_screenMessageSubstitutionSource)
 * is split at newlines and for each non-empty line the oldest message node of the owner's list is recycled
 * and set up as a kind 2 message for the target, centred horizontally 80 pixels above the bottom of the
 * screen and scaled by the given size. Returns the last message node. */




/**
 * Splits a text at newlines and posts each non empty line as a message for the target, centered 80 pixels above the screen bottom.
 * @param owner Screen message owner that supplies recycled nodes.
 * @param pool Gameplay camera whose object list receives the messages, ignored when null.
 * @param text Message text, replaced by its substitution when matching the source.
 * @param kind Message kind assigned to the new messages.
 * @param size Display time scale in seconds.
 * @param target Target value stored in each message.
 * @return The last message posted, or null when none.
 */
static inline CCameraText *Camera_PostTargetedMessageLines(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target) {
    CCameraText *message;
    s32 height;
    u8 *line;
    u8 *p;

    message = 0;
    if (pool == 0) {
        return message;
    }
    if (text == *(u8 **)g_screenMessageSubstitutionSource) {
        text = (u8 *)*g_screenMessageSubstitutionReplacement;
    }
    p = text;
    line = p;
    while (*p != 0) {
        p++;
        if (*p == '\n' || *p == 0) {
            if (line != p) {
                message = Camera_RecycleOldestMessage(owner, pool);
                if (message != 0) {
                    message->kind = kind;
                    message->text = line;
                    message->m_nAlpha = 0;
                    message->alpha = 1.0f;
                    message->target = target;
                    message->forceScaledText = 0;
                    message->m_ModeTime = 0;
                    message->postResetWord = 0;
                    message->m_XScale = 1.0f;
                    message->m_YScale = 1.0f;
                    height = g_hudReferenceViewportHeight;
                    message->x = g_hudReferenceViewportWidth / 2;
                    message->y = height - 80;
                    message->m_DisplayTime = size * 15.0f;
                }
                line = p + 1;
            }
        }
    }
    return message;
}

/**
 * Returns the target's pending messages to the owner, then posts the text as new kind 2 messages for the target.
 * @param owner Screen message owner that takes back and supplies message nodes.
 * @param pool Gameplay camera whose object list is searched and filled.
 * @param text Message text to post.
 * @param target Target whose old messages are retired.
 * @param size Display time scale in seconds.
 * @return The last message posted, or null when none or no pool.
 * @behavior A new message replaces the target's earlier ones and appears on the target's screen at the requested size.
 */
CCameraText *Gsky_PostTargetedScreenMessage(void *owner, void *pool, u8 *text, s32 target, f32 size) {
    CCameraText *pending;
    CCameraText *next;

    if (pool == 0) {
        return 0;
    }
    for (pending = ((struct GameplayCamera *)pool)->objects.head; pending != 0; pending = next) {
        next = pending->next;
        if (pending->target == target) {
            List_RemoveIntrusive(&((struct GameplayCamera *)pool)->objects, pending);
            List_PrependIntrusive(&((struct ScreenMessageOwner *)owner)->activeMessages, pending);
        }
    }
    pending = Camera_PostTargetedMessageLines(owner, pool, text, 2, size, target);
    return pending;
}

/**
 * Moves every message of the pool to the owner's active list, from the tail so that order is preserved.
 * @param owner Screen message owner whose active list receives the messages.
 * @param pool Gameplay camera whose object list is emptied, ignored when null.
 * @behavior Waiting messages of a pool go on screen in their original order.
 */
void Gsky_ActivateMessagePool(struct ScreenMessageOwner *owner, struct GameplayCamera *pool) {
    CCameraText *message;
    CCameraText *nextMessage;
    void *activeList;

    if (pool != 0) {
        message = pool->objects.tail;
        activeList = &pool->objects;
        if (message != 0) {
            do {
                nextMessage = message->prev;
                List_RemoveIntrusive(activeList, message);
                List_PrependIntrusive(&owner->activeMessages, message);
                message = nextMessage;
                activeList = &pool->objects;
            } while (message != 0);
        }
    }
}

/**
 * Moves the messages of the owner's embedded pool and of every camera in the camera list to the owner's active list.
 * @param messageOwner Address of the screen message owner.
 * @behavior Waiting messages of every camera go on screen together.
 */
void Gsky_ActivateAllMessagePools(s32 messageOwner) {
    CCameraText *next;
    CCameraText *nextPooledMessage;
    CCameraText *embeddedMessage;
    CCameraText *pooledMessage;
    void *embeddedPool;
    void *poolCursor;

    embeddedPool = (void *)(messageOwner + 64);
    if (embeddedPool != 0) {
        embeddedMessage = ((struct GameplayCamera *)embeddedPool)->objects.tail;
        if (embeddedMessage != 0) {
            do {
                next = embeddedMessage->prev;
                List_RemoveIntrusive(&((struct GameplayCamera *)embeddedPool)->objects, embeddedMessage);
                List_PrependIntrusive(&((struct ScreenMessageOwner *)messageOwner)->activeMessages, embeddedMessage);
                embeddedMessage = next;
            } while (embeddedMessage != 0);
        }
    }

    poolCursor = g_gameplayCameraList.camera;
    if (poolCursor != 0) {
        do {
            pooledMessage = ((struct GameplayCamera *)poolCursor)->objects.tail;
            if (pooledMessage != 0) {
                do {
                    nextPooledMessage = pooledMessage->prev;
                    List_RemoveIntrusive(&((struct GameplayCamera *)poolCursor)->objects, pooledMessage);
                    List_PrependIntrusive(&((struct ScreenMessageOwner *)messageOwner)->activeMessages, pooledMessage);
                    pooledMessage = nextPooledMessage;
                } while (pooledMessage != 0);
            }
            poolCursor = ((struct GameplayCamera *)poolCursor)->next;
        } while (poolCursor != 0);
    }
}

/**
 * Initializes the screen message entry pool held in the scene effects of the gameplay camera.
 * @param viewAddress Address of the gameplay camera.
 * @behavior A camera starts with a full pool of free message entries.
 */
void Gsky_InitializeMessageEntryPool(int viewAddress) {
    Pool_InitEntryPool((char *)&((GameplayCamera *)viewAddress)->sceneEffects);
}

/**
 * Clears the first active message of the owner and moves it to the pool's object list.
 * @param screenMessageOwner Screen message owner with the active message list.
 * @param screenMessagePool Gameplay camera whose object list receives the message.
 * @return The recycled message, or null when none.
 * @behavior The oldest message on screen is cleared and its entry is free for a new message.
 */
void *Gsky_RecycleFirstScreenMessage(void *screenMessageOwner, struct GameplayCamera *screenMessagePool) {
    struct ScreenMessageOwner *owner = screenMessageOwner;
    struct GameplayCamera *pool = screenMessagePool;
    CCameraText *message;

    message = owner->activeMessages.head;
    if (message != 0) {
        Gsky_ClearScreenMessage(message);
        List_RemoveIntrusive(&owner->activeMessages, message);
        List_AppendIntrusive(&pool->objects, message);
    }
    return message;
}

/**
 * Moves a message node from a camera's object list to the owner's active list.
 * @param destinationOwner Address of the screen message owner.
 * @param sourcePool Address of the gameplay camera holding the message.
 * @param messageNode Message node to move.
 * @behavior One waiting message goes on screen.
 */
void Gsky_ActivateScreenMessage(s32 destinationOwner, s32 sourcePool, s32 messageNode) {
    List_RemoveIntrusive(&((GameplayCamera *)sourcePool)->objects, messageNode);
    List_PrependIntrusive(&((ScreenMessageOwner *)destinationOwner)->activeMessages, messageNode);
}

/**
 * Clears a message's kind and target so that it is retired.
 * @param screenMessage Message to clear.
 * @behavior The message disappears from the screen.
 */
void Gsky_ClearScreenMessage(void *screenMessage) {
    struct CCameraText_t *message = screenMessage;
    message->kind = 0;
    message->target = 0;
}

/**
 * Clears the level and the three state words of a shake channel.
 * @param channelStorage Shake channel to clear.
 * @behavior A shake channel starts quiet, with no level and no wave state.
 */
void Gsky_InitializeShakeChannel(void *channelStorage) {
    struct Channel *channel = channelStorage;
    channel->level = 0.0f;
    channel->state[0] = 0;
    channel->state[1] = 0;
    channel->state[2] = 0;
}

/**
 * Stores the scaled level and the wave mode of a shake channel.
 * @param channel Shake channel to change.
 * @param inputLevel Level before scaling.
 * @param waveMode Wave mode to store.
 * @behavior A shake channel takes its strength and wave kind from the caller.
 */
void Gsky_SetShakeChannel(struct Channel *channel, float inputLevel, int waveMode) {
    channel->level = inputLevel * (k_screenMessageWaveLevelScale);
    channel->mode = waveMode;
}

/**
 * Evaluates a wave: a scaled sine of its phase for kind 1, a random value within the amplitude for kind 0, otherwise zero.
 * @param wave Wave with the kind, phase and amplitude.
 * @return The sampled value.
 * @behavior The caller gets the wave's value for this frame, smooth for a sine wave, random for a noise wave and zero otherwise.
 */
f32 Gsky_SampleShakeWave(struct Wave *wave) {
    switch (wave->kind) {
    case 1:
        return Gu_Sinf(wave->phase * k_screenMessageWavePhaseScale) * wave->amplitude;
    case 0:
        return Graphu64_RandomBetween(-wave->amplitude, wave->amplitude);
    }
    return 0.0f;
}

/**
 * Zeroes a shake record's vector and its three channels and resets its value to the default.
 * @param channelRecord Shake record to initialize.
 * @behavior A shake record starts quiet, with no offset and all three channels idle.
 */
void Gsky_InitializeShakeRecord(void *channelRecord) {
    CShake *o = channelRecord;
    CShakeAxis *channel0;
    CShakeAxis *channel1;
    CShakeAxis *channel2;
    f32 diag;

    diag = k_screenMessageWaveDefault;
    channel0 = &o->x;
    o->m_vPos.x = 0;
    o->m_vPos.y = 0;
    o->m_vPos.z = 0;
    o->m_Radius = diag;
    channel0->value = 0;
    channel0->m_LastShake = 0;
    channel0->m_Amp = 0;
    channel0->m_Angle = 0;
    channel1 = &o->y;
    channel2 = &o->z;
    channel1->value = 0;
    channel1->m_LastShake = 0;
    channel1->m_Amp = 0;
    channel1->m_Angle = 0;
    channel2->value = 0;
    channel2->m_LastShake = 0;
    channel2->m_Amp = 0;
    channel2->m_Angle = 0;
}

/* Configures a shake record: stores the triple and the value, and gives each of its three channels the same
   mode and a level scaled by k_screenMessageChannelLevelScale. */

/**
 * Configures a shake record with its triple and value, and gives its three channels the same mode and a scaled level.
 * @param record Shake record to configure.
 * @param first Level of the first channel.
 * @param second Level of the second channel.
 * @param third Level of the third channel.
 * @param value Record value.
 * @param mode Wave mode of all three channels.
 * @param triple Record triple.
 * @behavior A shake record shakes along three axes with one strength and one wave kind.
 */
void Gsky_SetShakeRecord(CShake *record, f32 first, f32 second, f32 third, f32 value, s32 mode,
                   CVector3 triple) {
    record->m_vPos = triple;
    record->m_Radius = value;
    record->x.mode = mode;
    record->y.mode = mode;
    record->z.mode = mode;
    record->x.value = first * k_screenMessageChannelLevelScale;
    record->y.value = second * k_screenMessageChannelLevelScale;
    record->z.value = third * k_screenMessageChannelLevelScale;
}

/**
 * Updates the three channels of a shake record and reports whether all have finished.
 * @param waveRecord Address of the shake record.
 * @return 1 when all three channels are done, otherwise 0.
 * @behavior The shake advances one frame, and a nonzero result means every channel has finished so the shake can be dropped.
 */
s32 Gsky_UpdateShakeRecord(s32 waveRecord) {
    s32 result;
    u32 secondChannelDone;
    u32 firstChannelDone;
    u32 thirdChannelDone;

    firstChannelDone = Weapon_UpdateShakeAxis(waveRecord + 24);
    secondChannelDone = Weapon_UpdateShakeAxis(waveRecord + 44);
    thirdChannelDone = Weapon_UpdateShakeAxis(waveRecord + 64);
    result = 0;
    if ((firstChannelDone != 0) && (secondChannelDone != 0)) {
        result = thirdChannelDone > 0U;
    }
    return result;
}

/**
 * Eases the horizontal and vertical shake amplitudes toward the floor's shake target and draws a random offset within them.
 * @param gameplayCamera Gameplay camera whose floor polygon and shake state are used.
 * @param out Receives the shake offset, zero when the floor has no record.
 * @behavior The view jitters more on rough floors, and the jitter eases in and out as the floor changes.
 */
void Gsky_GetFloorSurfaceShake(void *gameplayCamera, CVector3 *out) {
    GameplayCamera *o = gameplayCamera;
    f32 value;
    struct RegionSet *entry;
    f32 targetX;
    f32 targetY;
    f32 scale;

    targetY = 0.0f;
    targetX = targetY;
    entry = Scene_GetModelRecordByIndexPointer(&g_world, (u16 *)o->floorPoly);
    if (entry == 0) {
        out->x = targetY;
        out->y = targetY;
        out->z = targetY;
        return;
    }
    if (entry->flags & 0x10000) {
        targetX = k_floorShakeTargetHorizontal;
        targetY = k_floorShakeTargetVertical;
    }
    value = o->shakeHorizontal + (targetX - o->shakeHorizontal) * k_floorShakeHorizontalBlend.value;
    scale = k_floorShakeHorizontalScale.value;
    o->shakeHorizontal = value;
    o->shakeVertical += (targetY - o->shakeVertical) * k_floorShakeVerticalBlend.value;
    out->x = Graphu64_RandomBetween(-o->shakeHorizontal * scale, o->shakeHorizontal * scale);
    out->y = Graphu64_RandomBetween(0.0f, o->shakeVertical * k_floorShakeVerticalScale.value);
    value = -o->shakeHorizontal * scale;
    out->z = Graphu64_RandomBetween(value, o->shakeHorizontal * scale);
}

/**
 * Empty hook of the floor surface update.
 * @behavior Does nothing, so the floor surface update has no extra step.
 */
void Gsky_FloorSurfaceNoOp(void) {
}

/**
 * Empty hook that the monochrome draw branch calls with the camera and its effect argument.
 * @param camera Gameplay camera, unused.
 * @param effect Effect argument, unused.
 * @behavior Does nothing, so the monochrome draw adds no viewport effect.
 */
void Gsky_DrawViewportEffectNoOp(struct GameplayCamera *camera, s32 effect) {
}

/**
 * Refreshes the camera's floor polygon and sets its floor surface type from the ground under it.
 * @param gameplayCamera Gameplay camera whose floor surface is updated.
 * @behavior The camera knows what kind of ground it stands over, which sets the view jitter.
 */
void Gsky_UpdateFloorSurface(void *gameplayCamera) {
    s32 object;
    GameplayCamera *camera = gameplayCamera;
    f32 value;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    if (Cinema_IsSequenceInWindow() != 0) {
        camera->floorPoly = (Node75 *)Scene_FindFloorPolygon(&g_world, &camera->floorSampleX);
    }
    object = (s32)camera->floorPoly;
    x = camera->floorSampleX;
    y = camera->floorSampleY;
    z = camera->floorSampleZ;
    w = camera->floorHeightOffset;
    camera->floorSurface = g_defaultCameraSurfaceType;
    if (object != 0 && Cinema_IsSequenceInWindow() == 0) {
        value = ((y + w) - Region_GetPolygonHeight(object, x, z)) * k_floorSurfaceDistanceScale;
        if (value < k_floorSurfaceUpperDistance && k_floorSurfaceLowerDistance < value) {
            Node75 *surface = (Node75 *)object;
            camera->floorSurface = surface->surfaceType;
        }
    }
    if (Cinema_IsSequenceInWindow() != 0) {
        camera->floorSurface = g_defaultCameraSurfaceType;
    }
    if (camera->zoomBlend > 0.0f) {
        camera->floorSurface = g_defaultCameraSurfaceType;
    }
}

/**
 * Allocates and clears a message buffer of 3800 bytes per entry.
 * @param messageBuffer Buffer record that receives the allocation.
 * @param count Number of entries to allocate.
 * @behavior Message text gets cleared storage sized for the entry count.
 */
void Gsky_AllocateMessageBuffer(void *messageBuffer, s32 count) {
    MessageBuffer *buffer = messageBuffer;
    struct CacheResourceNode *allocation;
    s32 bytes;
    s32 firstBlock;

    bytes = count * 3800;
    buffer->count = count;
    allocation = Cache_AllocateResource(0, bytes, 35, g_messageBufferAllocationLabel);
    buffer->allocation = (s32 *)allocation;
    firstBlock = (s32)allocation->data;
    buffer->first = firstBlock;
    XPlus_FillMemory(firstBlock, 0, bytes);
}

/**
 * Allocates and clears the owner's screen message storage of 64 bytes per entry.
 * @param screenMessageOwner Screen message owner that receives the storage.
 * @param count Number of entries to allocate.
 * @behavior Message records get cleared storage sized for the entry count.
 */
void Gsky_AllocateScreenMessageStorage(void *screenMessageOwner, int count) {
    struct ScreenMessageOwner *owner = screenMessageOwner;
    struct CacheResourceNode *allocation;
    int bytes;
    int firstBlock;
    bytes = count << 6;
    owner->storage.count = count;
    allocation = Cache_AllocateResource(0, bytes, 35, &g_screenMessageAllocationLabel);
    owner->storage.allocation = (s32 *)allocation;
    firstBlock = (s32)allocation->data;
    owner->storage.first = firstBlock;
    XPlus_FillMemory(firstBlock, 0, bytes);
}

/**
 * Sets the owner's state to 1, resets the listener camera and releases its header allocation.
 * @param owner Screen message owner whose header allocation is released.
 * @behavior Message drawing shuts down and its memory is given back.
 */
void Gsky_ReleaseScreenMessageRendering(struct ScreenMessageOwner *owner) {
    s32 allocation;

    owner->state = 1;
    SoundElement_SetListenerCamera((intptr_t)&owner->self);
    Cache_DrainAndCompactResources(0);
    allocation = owner->header.allocation;
    if (allocation != 0) {
        Cache_ReleaseResource(0, allocation);
        owner->header.allocation = 0;
        owner->header.cameras = 0;
        owner->header.count = 0;
    }
}

/**
 * Releases the owner's message storage allocation and clears its fields.
 * @param bufferOwner Screen message owner whose storage is released.
 * @behavior The owner's message storage is freed and the owner holds no messages.
 */
void Gsky_ReleaseMessageBuffer(void *bufferOwner) {
    s32 allocationHandle;
    Cache_DrainAndCompactResources(0);
    allocationHandle = (s32)(((struct ScreenMessageOwner *) ((s8 *) bufferOwner))->storage.allocation);
    if (allocationHandle != 0) {
        Cache_ReleaseResource(0, allocationHandle);
        (((struct ScreenMessageOwner *) ((s8 *) bufferOwner))->storage.allocation) = 0;
        (((struct ScreenMessageOwner *) ((s8 *) bufferOwner))->storage.first) = 0;
        (((struct ScreenMessageOwner *) ((s8 *) bufferOwner))->storage.count) = 0;
    }
}



/**
 * Steps a value toward its target, snapping on a cut and marking the framing timer when it moves.
 * @param stepContext Step context, unused.
 * @param value Current value.
 * @param target Target value.
 * @param step Maximum change per call.
 * @return The new value.
 * @behavior A camera value moves toward its goal one step per call, or jumps there on a camera cut.
 */
f32 Gsky_StepValueTowardTarget(s32 stepContext, f32 value, f32 target, f32 step) {
    if (Control_IsSnapshotActive() != 0) {
        value = target;
    }
    if (value < target) {
        value += step;
        g_cameraFramingTransitionTimer = k_screenMessageValueIncreaseMarker;
        if (target < value) {
            value = target;
        }
    } else if (target < value) {
        value -= step;
        g_cameraFramingTransitionTimer = k_screenMessageValueDecreaseMarker;
        if (value < target) {
            value = target;
        }
    }
    return value;
}

/* Posts a text as on-screen messages, one per line, with the given kind, target and size: the text (or
 * g_screenMessageSubstitutionReplacement when given g_screenMessageSubstitutionSource) is split at newlines and for each non-empty line the oldest message node
 * of the owner's free message list is recycled (cleared through Gsky_ClearScreenMessage, unlinked, and appended to the active
 * message message list of the camera) and set up as a message centred horizontally 80 pixels above the bottom of the
 * screen, scaled by the given size. Returns the last message node. */



/**
 * Clears the oldest active message and moves it to the pool's object list.
 * @param owner Screen message owner with the active message list.
 * @param pool Gameplay camera whose object list receives the message.
 * @return The recycled message, or null when none is available.
 */
static inline CCameraText *Camera_RecycleOldestScreenMessage(void *owner, void *pool) {
    struct ScreenMessageOwner *messageOwner = owner;
    struct GameplayCamera *messagePool = pool;
    CCameraText *oldest;

    oldest = messageOwner->activeMessages.head;
    if (oldest != 0) {
        Gsky_ClearScreenMessage(oldest);
        List_RemoveIntrusive(&messageOwner->activeMessages, oldest);
        List_AppendIntrusive(&messagePool->objects, oldest);
    }
    return oldest;
}

/**
 * Splits a text at newlines and posts each non empty line as a message with the given kind, target and size.
 * @param owner Screen message owner that supplies recycled nodes.
 * @param pool Gameplay camera whose object list receives the messages, ignored when null.
 * @param text Message text, replaced by its substitution when matching the source.
 * @param kind Message kind assigned to the new messages.
 * @param size Display time scale in seconds.
 * @param target Target value stored in each message.
 * @return The last message posted, or null when none.
 * @behavior Each non empty line of the text becomes its own on screen message of the same kind, target and size.
 */
CCameraText *Sky_PostScreenMessage(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target) {
    CCameraText *message;
    u8 *line;
    u8 *p;
    s32 height;

    message = 0;
    if (pool == 0) {
        return message;
    }
    if (text == *(u8 **)g_screenMessageSubstitutionSource) {
        text = (u8 *)*g_screenMessageSubstitutionReplacement;
    }
    p = text;
    line = p;
    while (*p != 0) {
        p++;
        if (*p == '\n' || *p == 0) {
            if (line != p) {
                message = Camera_RecycleOldestScreenMessage(owner, pool);
                if (message != 0) {
                    message->kind = kind;
                    message->text = line;
                    message->m_nAlpha = 0;
                    message->alpha = 1.0f;
                    message->target = target;
                    message->forceScaledText = 0;
                    message->m_ModeTime = 0;
                    message->postResetWord = 0;
                    message->m_XScale = 1.0f;
                    message->m_YScale = 1.0f;
                    height = g_hudReferenceViewportHeight;
                    message->x = g_hudReferenceViewportWidth / 2;
                    message->y = height - 80;
                    message->m_DisplayTime = size * 15.0f;
                }
                line = p + 1;
            }
        }
    }
    return message;
}

/**
 * Clears the lens flare state and sets its scalar, vector and resource defaults.
 * @param effectState Lens flare state to initialize.
 * @behavior A lens flare starts hidden with default size, position and sprite resources.
 */
void Sky_InitializeLensFlareState(LensFlareEffectState *effectState) {
    f32 zeroValue;
    CVector3 *vectorDefaults;

    effectState->initialScalar.i = 0;
    zeroValue = effectState->initialScalar.f;
    effectState->enabled = 1;
    vectorDefaults = &effectState->v;
    effectState->stateWordOne = 0;
    effectState->stateWordTwo = 0;
    effectState->stateWordThree = 0;
    effectState->stateWordFour = 0;
    effectState->stateWordFive = 0;
    effectState->stateWordSix = 0;
    effectState->stateWordSeven = 0;
    vectorDefaults->z = zeroValue;
    vectorDefaults->y = zeroValue;
    effectState->v.x = zeroValue;
    effectState->scale = 1.0f;
    effectState->stateWordEight = 0;
    effectState->scalarOffset = zeroValue;
    effectState->defaultAngle = 0.174532949924469f;
    effectState->defaultStateValue = ((struct MemoryUsageStats *)&g_defaultCameraSurfaceType)->value;
}

/* 80238670.CPP */
/**
 * Draws a chain of up to seven flare sprites from a screen position toward the screen center, fading with the distance from the edge.
 * @param actor Clip view that supplies the hidden flag.
 * @param x Screen x of the light source.
 * @param y Screen y of the light source.
 * @param intensity Flare intensity from 0 to 1.
 * @param special Nonzero for the bright edge fading flare.
 * @param flareFlags Flare flags, unused.
 * @behavior A line of up to seven flare sprites stretches from a light toward the screen center, and it fades as the light nears the edge.
 */
void Sky_DrawLensFlare(GameplayCamera *actor, f32 x, f32 y, f32 intensity, s32 special, s32 flareFlags) {
    FlareRadii radii = k_lensFlareRadii;
    FlareAlphas alphas = k_lensFlareAlphas;
    FlareColors colors = k_lensFlareColors;
    f32 dx, dy, distance, nx, ny;
    f32 bottom, right, left, top, edge, width, half, alpha;
    Gfx *gfx;
    s32 i;
    if (intensity == 0.0f || actor->monochrome) return;
    dx = g_hudReferenceViewportWidth / 2 - x;
    dy = g_hudReferenceViewportHeight / 2 - y;
    gfx = g_displayListCursor++;
    gDPSetTextureFilter(gfx, G_TF_BILERP);
    distance = Gu_Sqrtf(dx * dx + dy * dy);
    if (!special) {
        edge = distance / Gu_Sqrtf((f32)(g_hudReferenceViewportWidth * g_hudReferenceViewportWidth) * 0.25f + (f32)(g_hudReferenceViewportHeight * g_hudReferenceViewportHeight) * 0.25f);
        if (edge > 1.0f) intensity = 0.0f;
        else intensity *= 1.0f - edge;
    }
    distance *= 0.4f;
    if ((dx < 0.0f ? -dx : dx) > (dy < 0.0f ? -dy : dy)) {
        nx = -1.0f;
        if (dx > 0.0f) nx = 1.0f;
        ny = dy / (dx < 0.0f ? -dx : dx);
    } else {
        nx = dx / (dy < 0.0f ? -dy : dy);
        ny = -1.0f;
        if (dy > 0.0f) ny = 1.0f;
    }
    if (special) {
        half = 35.2f;
        bottom = (f32)g_hudReferenceViewportHeight + half;
        right = (f32)g_hudReferenceViewportWidth + half - x;
        left = x + half;
        top = y + half;
        edge = bottom - y;
        if (!(edge <= right)) edge = right;
        if (!(edge <= top)) edge = top;
        if (!(edge <= left)) edge = left;
        if (!(edge <= half)) edge = half;
        if (edge < 0.0f) intensity = 0.0f;
        else {
            alpha = bottom - y;
            if (!(alpha <= right)) alpha = right;
            if (!(alpha <= top)) alpha = top;
            if (!(alpha <= left)) alpha = left;
            if (!(alpha <= half)) alpha = half;
            intensity *= alpha / half;
        }
        intensity = intensity > 1.0f || !(intensity < 0.0f) ? (intensity > 1.0f ? 1.0f : intensity) : 0.0f;
    }
    for (i = 0; i < 7; i++) {
        x += nx * distance;
        y += ny * distance;
        if (special && i == 0) width = 2.0f;
        else width = radii.value[i] * 0.03125f;
        width *= 0.55f;
        half = width * 16.0f;
        if (!(x > -half && x < g_hudReferenceViewportWidth + half && y > (top = -half) && y < g_hudReferenceViewportHeight + half)) return;
        if (special && i == 0) {
            gDPSetEnvColor(g_displayListCursor++, 255, 255, 255, intensity * 255.0f);
            OnScreen_DrawSpriteResource(600, 0, (s16)(s32)(x - half), (s16)(s32)(y - half), width, width, 1);
        } else {
            gDPSetEnvColor(g_displayListCursor++, colors.value[i * 3], colors.value[i * 3 + 1], colors.value[i * 3 + 2], alphas.value[i] * intensity);
            OnScreen_DrawSpriteResource(601, 0, (s16)(s32)(x - half), (s16)(s32)(y - half), width, width, 1);
        }
    }
}

/* The lens sources are the effect owner's group list at +0xFC14. */

/**
 * Projects a world point through the view projection to screen pixel coordinates.
 * @param view Clip view holding the view projection.
 * @param point World point to project.
 * @param screenX Receives the screen x pixel.
 * @param screenY Receives the screen y pixel.
 */
static inline void ProjectToScreen(GameplayCamera *view, CVector3 *point, f32 *screenX, f32 *screenY) {
    CVector3 value;
    f32 half;
    Graphu64_ProjectPoint(view->viewProjection, point, &value);
    half = (f32)(g_hudReferenceViewportWidth / 2);
    *screenX = value.x * half + half;
    *screenY = value.y * (f32)(-g_hudReferenceViewportHeight / 2) + (f32)(g_hudReferenceViewportHeight / 2);
}

/**
 * Draws the lens flares of every lit flare source the view can see.
 * @param view Clip view whose index selects the visibility mask.
 * @behavior Every lit light in sight gets its lens flare on the view.
 */
void Gsky_DrawObjectFlares(GameplayCamera *view) {
    Gfx **gfx = &g_displayListCursor;
    Gfx *g;
    Shared_Particle *source;
    f32 x, y;
    s32 mask = 8 << view->index;

    Onscrn_SetupSpriteMode(100);
    Geometry_SetModePreset(26);
    g = *gfx;
    gDPSetTextureFilter(g++, G_TF_BILERP);
    *gfx = g;
    for (source = (Shared_Particle *)((struct EffectSystem *)g_actorParticleEffectSystem)->groups.head; source != 0; source = source->groupNext) {
        if ((source->flags & mask) && (source->desc->flags & 0x80000)) {
            ProjectToScreen(view, &source->inst.pos, &x, &y);
            Sky_DrawLensFlare(view, x, y, source->alpha * (1.0f / 255.0f), 0, 0);
        }
    }
}

#define FLARE_RADII { { 16.0f, 16.0f, 24.0f, 32.0f, 16.0f, 32.0f, 48.0f } }

FlareRadii k_lensFlareRadii = FLARE_RADII;

#if defined(VERSION_EU)
/* The earlier image places the camera and sky literals together. Its last
 * seven floats match the active flare radii. The palette follows in ROM. */
/**
 * Camera and sky constants that the European image stores together.
 * @behavior The values MUST keep their ROM order, with the flare radii last.
 */
struct {
    f32 viewLimits[52]; /* camera view limits */
    f32 distanceAndEmitter[7]; /* distance and emitter values */
    f32 skyTuning[33]; /* sky tuning values */
    FlareRadii radii; /* copy of the lens flare radii */
} g_skyLayerSetupConstants = {
    {
        30.0f, 4.0f, 4.0f, 1.0f, 2.14748365e+09f, 2.0f,
        2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 1.0f, 2.14748365e+09f, 1.0f,
        2.14748365e+09f, 2.14748365e+09f, 2.0f, 2.14748365e+09f, 2.0f, 2.14748365e+09f,
        1.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 1.0f, 2.14748365e+09f,
        1.0f, 2.14748365e+09f, 2.0f, 2.14748365e+09f, 2.14748365e+09f, 1.0f,
        2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 1.0f, 2.14748365e+09f,
        1.0f, 2.14748365e+09f, 2.14748365e+09f, 1.0f, 2.14748365e+09f, 2.14748365e+09f,
        1.0f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 1.0f,
        2.14748365e+09f, 1.0f, 2.14748365e+09f, 2.14748365e+09f,
    },
    {
        3.40282347e+38f, 0.0f, 30.0f, 0.0f, 1.0f, 15.0f,
        1.0f,
    },
    {
        1.0f, 1.0f, 0.810000002f, 9.0f, 1.0f, 1.0f,
        0.0666666701f, 3.14159274f, 2.0f, 255.0f, 1.0f, 3.14159274f,
        2.0f, 255.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        2.0f, 0.800000012f, 18.0f, 0.5f, 0.600000024f, 0.800000012f,
        0.400000006f, 1.57079637f, 255.0f, 1.0f, 3.14159274f, 255.0f,
        255.0f, 3.0f, 9.0f,
    },
    FLARE_RADII,
};

f32 g_skyScrollConstants[24] = {
    4.0f, 4.0f, 1.0f, 1.0f, 0.400000006f, 1.0f,
    -1.0f, 1.0f, -1.0f, 2.20000005f, 32.0f, 2.0f,
    1.0f, 1.0f, 1.0f, 2.0f, 32.0f, 0.550000012f,
    32.0f, 2.0f, 255.0f, 2.14748365e+09f, 2.14748365e+09f, 255.0f,
};
char g_skySourcePathString[56] = "I_OBJECT_DEVC:/Projects/DM/n64/Source/Camera/gsky.cpp";
char g_skyAssertThisText[8] = "pThis";
char g_skyAssertRomLayerText[16] = "pROMSkyLayer";
char g_skyAssertLayerTextureSetText[36] = "pROMSkyLayer->m_nTextureSet != -1";
f32 g_skyDistanceConstants[5] = {
    1.0f, 1.0f, 5120.0f, 1.53600001f, 3.07200003f,
};
char g_skyAssertCameraText[8] = "pCamera";
char g_skyAssertScrollUText[16] = "multU <= 0xFFFF";
char g_skyAssertScrollVText[16] = "multV <= 0xFFFF";
char g_skyAssertFalseText[8] = "FALSE";
f32 g_skyTextureScaleConstants[21] = {
    5120.0f, 768.0f, 0.25f, 0.75f, 0.25f, 0.25f,
    1.0f, 0.5f, 0.5f, 16384.0f, 16384.0f, 2.14748365e+09f,
    2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.0f, 20.4799995f, 20.4799995f,
    2.0f, 1.0f, 1.0f,
};
char g_skyAssertLayerCountText[32] = "nAbove < MAX_ACTIVE_SKY_LAYERS";
#endif

#undef FLARE_RADII

const float k_gskySetShakeChannelLeadDecay[1] = { 0.1f };
const float k_gskySetShakeChannelTailDecay[1] = { 0.1f };

/* Retained data for this translation unit. */

const float k_gskyResetheadbobDataFloatConstantWords[3] = {
    0.09765625f, 11.0f, 5.0f,
};

const float k_gskyResetHeadBobConstants[4] = {
    0.2f, 0.1f, 1.5707965f, 1.308997f,
};

const float k_gskyResetHeadBobDecay[1] = {
    0.1f,
};

const float k_gskyStartEmitterUnit[1] = {
    1.0f,
};

const float k_gskyStartemitterDataFloatConstantWords[1] = {
    0.1f,
};

const float k_GskyFindnearestcameraMaxFiniteFloatWords[1] = {
    3.4028235e+38f,
};

const double k_gskyGetmeanviewdistanceDataFloatConstantWords[1] = {
    4294967296.0,
};

const float k_gskySetShakeChannelDegreeToRadian[1] = {
    0.017453294f,
};

const float k_gskySetShakeChannelUnit[1] = {
    1.0f,
};

const float k_gskyFloatConstantWords[6] = {
    0.5f, 0.25f, 0.2f, 0.017453294f,
    0.1f, 10.24f,
};

const float k_gskyFloatConstantsTail[3] = {
    0.09765625f, 11.0f, 5.0f,
};

const float k_skyPostscreenmessageDataFloatConstantWords[2] = {
    3e+01f, 3e+01f,
};
