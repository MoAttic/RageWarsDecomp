#include "Engine/session.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/Cache/list.h"
#include "Camera/camera.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Gsky/sky.h"
#include "Gsky/sky_drawlensflare.h"
#include "Gsky/sky_posttargetedscreenmessage.h"
#include "Common/resourcelockstate.h"
#include "Common/cache_allocateresource.h"
#include "Engine/Cinema/cinema.h"
#include "Pools/pools.h"
#include "Cache/cache_allocateresourceat.h"

void Gsky_ResetFadeState(void *);                            /* extern */
void Menu_InitMenuMessageList(void *);                    /* extern */

/**
 * Resets a gameplay camera to its neutral starting state.
 * @param camera Camera to reset. MUST be valid.
 * @behavior Resets lens flare, fade, matrices, orientation, shake, clear color, fog, field of view, mode 0, both
 * viewports, message list, object list and scene effect pool. Also sets the global g_cameraFramingTransitionTimer
 * to 0. View size comes from the HUD reference viewport globals.
 * @note Both the horizontal and vertical viewport scale and translation are computed from the reference width; the
 * height is not used for them.
 */
void Pools_InitializeGameplayCamera(GameplayCamera *camera) {
    f32 unitValue;
    f32 zero;
    s16 viewportExtent;
    s32 viewportIndex;
    Floats *orientationValues;
    CShake *transformDefaults;
    Floats *firstEffectDefaults;
    Floats *secondEffectDefaults;
    Floats *thirdEffectDefaults;

    Sky_InitializeLensFlareState(((void *)&((GameplayCamera *)camera)->bobSuppressed));
    Graphu64_IdentityMatrix(((GameplayCamera *)camera)->viewOrient);
    Graphu64_IdentityMatrix(((GameplayCamera *)camera)->viewProjection);
    zero = 0.0f;
    unitValue = 1.0f;
    orientationValues = ((void *)&((GameplayCamera *)camera)->orientation);
    orientationValues->floatAt8 = zero;
    orientationValues->floatAt4 = zero;
    camera->orientation.x = zero;
    camera->orientation.w = unitValue;
    Graphu64_IdentityMatrix(((GameplayCamera *)camera)->inverseViewOrient);
    camera->viewWidth = (f32) g_hudReferenceViewportWidth;
    camera->viewHeight = (f32) g_hudReferenceViewportHeight;
    camera->lastEnvironmentKey = -1;
    camera->viewLeft = zero;
    camera->viewTop = zero;
    camera->clearColor[0] = 0;
    camera->previousClearColor[0] = 0;
    camera->clearColor[1] = 0;
    camera->previousClearColor[1] = 0;
    camera->clearColor[2] = 0;
    camera->previousClearColor[2] = 0;
    camera->clearColor[3] = 0;
    camera->previousClearColor[3] = 0;
    camera->environmentBlend = unitValue;
    camera->fogNear = 995;
    camera->previousFogNear = 995;
    camera->damageEffectMode = 0;
    camera->dirty = 0;
    camera->pixelXScale = unitValue;
    camera->pixelYScale = unitValue;
    camera->farPlane = (f32) 1024.0f;
    camera->previousFarPlane = (f32) 1024.0f;
    camera->verticalFieldOfView = (f32) 47.5f;
    camera->previousVerticalFieldOfView = (f32) 47.5f;
    Gsky_ResetFadeState(camera);
    transformDefaults = &camera->shake;
    camera->shakeHorizontal = zero;
    camera->shakeVertical = zero;
    transformDefaults->m_vPos.x = zero;
    transformDefaults->m_vPos.y = zero;
    transformDefaults->m_vPos.z = zero;
    transformDefaults->m_Radius = unitValue;
    firstEffectDefaults = ((void *)&((GameplayCamera *)camera)->shake.x);
    firstEffectDefaults->floatAt4 = zero;
    firstEffectDefaults->floatAt8 = zero;
    firstEffectDefaults->floatAtC = zero;
    firstEffectDefaults->floatAt10 = zero;
    secondEffectDefaults = ((void *)&((GameplayCamera *)camera)->shake.y);
    secondEffectDefaults->floatAt4 = zero;
    secondEffectDefaults->floatAt8 = zero;
    secondEffectDefaults->floatAtC = zero;
    secondEffectDefaults->floatAt10 = zero;
    thirdEffectDefaults = ((void *)&((GameplayCamera *)camera)->shake.z);
    thirdEffectDefaults->floatAt4 = zero;
    thirdEffectDefaults->floatAt8 = zero;
    thirdEffectDefaults->floatAtC = zero;
    thirdEffectDefaults->floatAt10 = zero;
    Gsky_SetGameplayMode(camera, 0);
    viewportExtent = g_hudReferenceViewportWidth * 2;
    for (viewportIndex = 0; viewportIndex < 2; viewportIndex++) {
        ((GameplayCamera *)camera)->viewports[viewportIndex].vp.vscale[0] = viewportExtent;
        ((GameplayCamera *)camera)->viewports[viewportIndex].vp.vscale[1] = viewportExtent;
        ((GameplayCamera *)camera)->viewports[viewportIndex].vp.vscale[2] = 1023;
        ((GameplayCamera *)camera)->viewports[viewportIndex].vp.vscale[3] = 0;
        ((GameplayCamera *)camera)->viewports[viewportIndex].vp.vtrans[0] = viewportExtent;
        ((GameplayCamera *)camera)->viewports[viewportIndex].vp.vtrans[1] = viewportExtent;
        ((GameplayCamera *)camera)->viewports[viewportIndex].vp.vtrans[2] = 0;
        ((GameplayCamera *)camera)->viewports[viewportIndex].vp.vtrans[3] = 0;
    }
    Menu_InitMenuMessageList(((void *)&((GameplayCamera *)camera)->messageList));
    Graphu64_IdentityMatrix(((GameplayCamera *)camera)->faceScreen);
    Graphu64_IdentityMatrix(((GameplayCamera *)camera)->faceScreenUpright);
    camera->fadeEnabled = 0;
    camera->monochrome = 0;
    camera->kickStep = 50;
    camera->effectArgument = 0;
    g_cameraFramingTransitionTimer = 0;
    List_InitializeIntrusive(&((GameplayCamera *)camera)->objects, 0, 4);
    Gsky_InitializeMessageEntryPool(camera);
}

/**
 * Stops the motion of one camera shake axis.
 * @param axis Axis to clear. MUST be valid.
 * @behavior Zeroes value, m_LastShake, m_Amp and m_Angle.
 */
static inline void resetShakeAxis_pools(CShakeAxis *axis) {
    axis->value = 0;
    axis->m_LastShake = 0;
    axis->m_Amp = 0;
    axis->m_Angle = 0;
}
/**
 * Returns a camera shake to rest at the origin with a given radius.
 * @param entry Shake to reset. MUST be valid.
 * @param value Radius stored in m_Radius.
 * @behavior Zeroes the position and all three axes and stores the radius.
 */
static inline void resetShake_pools(CShake *entry, f32 value) {
    entry->m_vPos.x = 0;
    entry->m_vPos.y = 0;
    entry->m_vPos.z = 0;
    entry->m_Radius = value;
    resetShakeAxis_pools(&entry->x);
    resetShakeAxis_pools(&entry->y);
    resetShakeAxis_pools(&entry->z);
}
/**
 * Rebuilds the cameras, shakes and message entries of a screen message owner for a new view count.
 * @param owner Owner to rebuild; its allocation fields MUST be valid or zero.
 * @param actorCount Number of cameras, 0 or more; values above 4 are reduced to 4.
 * @behavior Resets the embedded camera and lists, puts 8 shakes on the free list, releases old camera and message
 * storage, then allocates zeroed cameras (if any) and 16 message entries of 64 bytes and links them. Sets the audio
 * listener to the first camera, or the embedded one when there are none; state is 0 with cameras and 1 without.
 * @hazard Allocation results are not checked for null. A negative actorCount is not rejected.
 */
void Pools_ResetActorPools(ScreenMessageOwner *owner, s32 actorCount)
{
    s32 i;
    f32 initialValue;
    struct CacheResourceNode *allocation;
    if (actorCount > 4) actorCount = 4;
    owner->header.lastMode = 0;
    owner->header.layoutTimer = 0;
    owner->self.index = 0;
    Pools_InitializeGameplayCamera(&owner->self);
    owner->header.layoutTimer = 2;
    List_InitializeIntrusive(&owner->freeEffects, 0, 4);
    List_InitializeIntrusive(&owner->activeEffects, 0, 4);
    initialValue = k_menuInitialCounterValue;
    for (i = 0; i < 8; i++) {
        resetShake_pools(&owner->effects[i], initialValue);
        List_AppendIntrusive(&owner->freeEffects, &owner->effects[i]);
    }
    List_InitializeIntrusive(&owner->header.active, 0, 4);
    List_InitializeIntrusive(&owner->header.views, 0, 4);
    List_InitializeIntrusive(&owner->activeMessages, 0, 4);
    owner->state = 1;
    SoundElement_SetListenerCamera(&owner->self);
    Cache_DrainAndCompactResources(0);
    if (owner->header.allocation) {
        Cache_ReleaseResource(0, owner->header.allocation);
        owner->header.allocation = 0; owner->header.cameras = 0; owner->header.count = 0;
    }
    Cache_DrainAndCompactResources(0);
    if (owner->storage.allocation) {
        Cache_ReleaseResource(0, owner->storage.allocation);
        owner->storage.allocation = 0; owner->storage.first = 0; owner->storage.count = 0;
    }
    if (actorCount) {
        owner->header.count = actorCount;
        allocation = Cache_AllocateResource(0, actorCount * 3800, 35, g_camerasText);
        owner->header.allocation = (s32)allocation;
        owner->header.cameras = allocation->data;
        XPlus_FillMemory(owner->header.cameras, 0, actorCount * 3800);
        for (i = 0; i < owner->header.count; i++) {
            owner->header.cameras[i].index = i;
            List_AppendIntrusive(&owner->header.active, &owner->header.cameras[i]);
        }
        SoundElement_SetListenerCamera(owner->header.cameras);
        owner->state = 0;
    }
    owner->storage.count = 16;
    allocation = Cache_AllocateResource(0, 0x400, 35, g_screenMessageAllocationLabel);
    owner->storage.allocation = (s32 *)allocation;
    owner->storage.first = (s32)allocation->data;
    XPlus_FillMemory(owner->storage.first, 0, 0x400);
    for (i = 0; i < owner->storage.count; i++) {
        List_AppendIntrusive(&owner->activeMessages, &((CCameraText *)owner->storage.first)[i]);
    }
}

/**
 * Clears a screen message owner and sets up its embedded camera, leaving it with no cameras or message storage.
 * @param actor Owner to clear. MUST be valid and 4616 bytes long.
 * @behavior Zeroes the owner, initializes its active, view and message lists, sets state 1 and layout timer 2, then
 * initializes and updates the embedded camera.
 * @note Earlier camera and message allocations are not released; the pointers to them are overwritten with 0.
 */
void Pools_ResetPlayers(ScreenMessageOwner *actor) {

    XPlus_FillMemory(actor, 0, 4616);
    List_InitializeIntrusive(&actor->header.active, 0, 4);
    List_InitializeIntrusive(&actor->header.views, 0, 4);
    List_InitializeIntrusive(&actor->activeMessages, 0, 4);
    actor->state = 1;
    actor->header.allocation = 0;
    actor->header.cameras = 0;
    actor->header.count = 0;
    actor->storage.allocation = 0;
    actor->storage.first = 0;
    actor->storage.count = 0;
    actor->header.layoutTimer = 2;
    Pools_InitializeGameplayCamera(&actor->self);
    Camera_UpdateViewProjectionAndEffects(&actor->self);
}

/**
 * Resets the scene effect pool of every camera of a screen message owner.
 * @param group Start of a ScreenMessageOwner viewed as three words: allocation, camera array and camera count. MUST
 * be valid.
 * @behavior Calls Pool_InitEntryPool on the pool of each of the count cameras and then on the pool of the embedded
 * camera.
 */
void Pools_InitGroupPools(Triple *group) {
    int i;

    for (i = 0; i < group->z; i++) {
        Pool_InitEntryPool((char *)(i * 3800 + group->y + 1392));
    }
    Pool_InitEntryPool((char *)&((ScreenMessageOwner *)group)->self.sceneEffects);
}

/**
 * Takes a free camera from the owner: resets it and moves it from the free list to the in-use list.
 * @param owner Owner header; model is the head of the free camera list (offset 0x0C) and recycled the in-use list.
 * MUST be valid.
 * @return The camera taken, or null when the free list is empty.
 * @behavior Calls Pools_InitializeGameplayCamera on the first free camera, removes it from the free list and
 * appends it to the in-use list. Does nothing when the list is empty.
 */
void *Pools_RecycleModel(struct Draw *owner) {
    void *object = owner->model;

    if (object != 0) {
        Pools_InitializeGameplayCamera(object);
        List_RemoveIntrusive(&owner->model, object);
        List_AppendIntrusive(&owner->recycled, object);
    }
    return object;
}

/**
 * Returns a camera from the in-use list of an owner to its free list.
 * @param object Owner header viewed as Draw. MUST be valid.
 * @param value Camera to return. MUST currently be on the list at recycled.
 * @behavior Removes value from the recycled (in-use) list and prepends it to the model (free) list.
 */
void Pools_TransferPoolEntry(char *object, void *value) {
    List_RemoveIntrusive(&((struct Draw *)object)->recycled, value);
    List_PrependIntrusive(&((struct Draw *)object)->model, value);
}
