<!-- cakeunbake:generated, do not edit by hand -->

[Prev](camera.md) | [Up](../../Home.md) | [Next](sky.md)

# gsky

Source: `Source/Camera/gsky.c`

## Data

None.

## Functions

### Gsky_SetPlayerViewInputs

```c
void Gsky_SetPlayerViewInputs(GameplayCamera *camera, s32 bobSuppression, f32 lensFlareInputOne, f32 lensFlareInputTwo, f32 lensFlareInputThree, f32 lensFlareInputFour, f32 floorSampleX, f32 floorSampleY, f32 floorSampleZ, f32 floorHeightOffset, Shared_Quad floorSampleData, s32 floorPolygon, f32 requestedZoomBlend, f32 requestedZoomFov);
```

No docblock yet.

### Gsky_CopyObjectPosition

```c
void *Gsky_CopyObjectPosition(void *destination, void *source);
```

Copy the three-word vector at source offset 0x260.

### Gsky_SetGameplayMode

```c
void Gsky_SetGameplayMode(void *gameplayCamera, s16 requestedMode);
```

No docblock yet.

### Gsky_ResetHeadBob

```c
void Gsky_ResetHeadBob(GameplayCamera *camera);
```

No docblock yet.

### Gsky_HeadBobInitializeNoOp

```c
void Gsky_HeadBobInitializeNoOp(void);
```

No docblock yet.

### Gsky_HeadBobUpdateNoOp

```c
void Gsky_HeadBobUpdateNoOp(void);
```

No docblock yet.

### Gsky_SetDamageEffect

```c
void Gsky_SetDamageEffect(GameplayCamera *racer, signed char effectMode, signed char delay);
```

No docblock yet.

### Gsky_StartFade

```c
void Gsky_StartFade(void *camera, s32 requestedFadeMode, s32 startValue, s32 endValue, s32 stepAmount, s32 redChannel, s32 greenChannel, s32 blueChannel);
```

No docblock yet.

### Gsky_GetMaskedEffectColor

```c
void Gsky_GetMaskedEffectColor(ThreeChannels *threeChannels, s8 *red, s8 *green, s8 *blue);
```

No docblock yet.

### Gsky_ProjectToScreen

```c
void Gsky_ProjectToScreen(s32 view, s32 point, f32 *screenX, f32 *screenY);
```

No docblock yet.

### Gsky_FindScreenMessage

```c
void *Gsky_FindScreenMessage(int messageId);
```

No docblock yet.

### Camera_InitShakeEmitter

```c
static inline void Camera_InitShakeEmitter(ShakeEmitterChannelView *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos);
```

No docblock yet.

### Gsky_StartScaledShake

```c
void Gsky_StartScaledShake(ShakeEmitterChannelView *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos);
```

No docblock yet.

### Gsky_ContainsVisiblePoint

```c
s32 Gsky_ContainsVisiblePoint(s32 cameraAddress, Triple testPoint);
```

No docblock yet.

### Gsky_ResetFadeState

```c
void Gsky_ResetFadeState(void *cameraStorage);
```

Resets every fade parameter of the camera.

### Gsky_ViewportUpdateNoOp

```c
void Gsky_ViewportUpdateNoOp(void);
```

Perform the no-op hook.

### Gsky_StartFadeModeOne

```c
void Gsky_StartFadeModeOne(char *object);
```

Clears the contact value and enables the fade-mode flag.

### Gsky_StartFadeModeTwo

```c
int Gsky_StartFadeModeTwo(void *outputStorage);
```

No docblock yet.

### Gsky_LoadProjectionMatrix

```c
void Gsky_LoadProjectionMatrix(u32 cameraAddress);
```

No docblock yet.

### Gsky_GetDistanceTo

```c
f32 Gsky_GetDistanceTo(void *gameplayCamera, CVector3 *targetPosition);
```

No docblock yet.

### Gsky_DrawPlayerListNoOp

```c
void Gsky_DrawPlayerListNoOp(void *players);
```

No docblock yet.

### Camera_InitShakeNode

```c
static inline void Camera_InitShakeNode(CShake *node, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos);
```

No docblock yet.

### Camera_RecycleOldestMessage

```c
static inline CCameraText *Camera_RecycleOldestMessage(void *owner, void *pool);
```

No docblock yet.

### Camera_PostMessageLines

```c
static inline CCameraText *Camera_PostMessageLines(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target);
```

No docblock yet.

### Gsky_StartEmitter

```c
void Gsky_StartEmitter(char *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos);
```

No docblock yet.

### Gsky_FindNearestCamera

```c
void *Gsky_FindNearestCamera(MenuMatchGlobals *menuMatchGlobals, CVector3 *zero);
```

No docblock yet.

### Gsky_GetMeanViewDistance

```c
f32 Gsky_GetMeanViewDistance(ScreenMessageOwner *viewOwner, void *targetPosition);
```

No docblock yet.

### Gsky_PostFlaggedScreenMessage

```c
void *Gsky_PostFlaggedScreenMessage(struct ScreenMessageOwner *owner, struct GameplayCamera *pool, u8 *text);
```

No docblock yet.

### Gsky_PostScaledScreenMessage

```c
CCameraText *Gsky_PostScaledScreenMessage(void *owner, void *pool, u8 *text, f32 size);
```

No docblock yet.

### Camera_PostTargetedMessageLines

```c
static inline CCameraText *Camera_PostTargetedMessageLines(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target);
```

No docblock yet.

### Gsky_PostTargetedScreenMessage

```c
CCameraText *Gsky_PostTargetedScreenMessage(void *owner, void *pool, u8 *text, s32 target, f32 size);
```

No docblock yet.

### Gsky_ActivateMessagePool

```c
void Gsky_ActivateMessagePool(struct ScreenMessageOwner *owner, struct GameplayCamera *pool);
```

No docblock yet.

### Gsky_ActivateAllMessagePools

```c
void Gsky_ActivateAllMessagePools(s32 messageOwner);
```

No docblock yet.

### Gsky_InitializeMessageEntryPool

```c
void Gsky_InitializeMessageEntryPool(int viewAddress);
```

Initializes the screen message entry pool held in the scene effects of the gameplay camera at the given address.

### Gsky_RecycleFirstScreenMessage

```c
void *Gsky_RecycleFirstScreenMessage(void *screenMessageOwner, struct GameplayCamera *screenMessagePool);
```

No docblock yet.

### Gsky_ActivateScreenMessage

```c
void Gsky_ActivateScreenMessage(s32 destinationOwner, s32 sourcePool, s32 messageNode);
```

No docblock yet.

### Gsky_ClearScreenMessage

```c
void Gsky_ClearScreenMessage(void *screenMessage);
```

No docblock yet.

### Gsky_InitializeShakeChannel

```c
void Gsky_InitializeShakeChannel(void *channelStorage);
```

Clears the level and the three state words of a shake channel.

### Gsky_SetShakeChannel

```c
void Gsky_SetShakeChannel(struct Channel *channel, float inputLevel, int waveMode);
```

Stores the float argument scaled by k_screenMessageWaveLevelScale as the channel's level and the int argument as its mode.

### Gsky_SampleShakeWave

```c
f32 Gsky_SampleShakeWave(struct Wave *wave);
```

No docblock yet.

### Gsky_InitializeShakeRecord

```c
void Gsky_InitializeShakeRecord(void *channelRecord);
```

Zero the object's vector fields and reset the scale field to the default.

### Gsky_SetShakeRecord

```c
void Gsky_SetShakeRecord(struct CameraShakeRecordView *record, f32 first, f32 second, f32 third, f32 value, s32 mode, Triple triple);
```

No docblock yet.

### Gsky_UpdateShakeRecord

```c
s32 Gsky_UpdateShakeRecord(s32 waveRecord);
```

No docblock yet.

### Gsky_GetFloorSurfaceShake

```c
void Gsky_GetFloorSurfaceShake(void *gameplayCamera, CVector3 *out);
```

No docblock yet.

### Gsky_FloorSurfaceNoOp

```c
void Gsky_FloorSurfaceNoOp(void);
```

Preserve the empty hook.

### Gsky_DrawViewportEffectNoOp

```c
void Gsky_DrawViewportEffectNoOp(struct GameplayCamera *camera, s32 effect);
```

No docblock yet.

### Gsky_UpdateFloorSurface

```c
void Gsky_UpdateFloorSurface(void *gameplayCamera);
```

No docblock yet.

### Gsky_AllocateMessageBuffer

```c
void Gsky_AllocateMessageBuffer(void *messageBuffer, s32 count);
```

No docblock yet.

### Gsky_AllocateScreenMessageStorage

```c
void Gsky_AllocateScreenMessageStorage(void *screenMessageOwner, int count);
```

No docblock yet.

### Gsky_ReleaseScreenMessageRendering

```c
void Gsky_ReleaseScreenMessageRendering(struct ScreenMessageOwner *owner);
```

No docblock yet.

### Gsky_ReleaseMessageBuffer

```c
void Gsky_ReleaseMessageBuffer(void *bufferOwner);
```

No docblock yet.

### Gsky_StepValueTowardTarget

```c
f32 Gsky_StepValueTowardTarget(s32 stepContext, f32 value, f32 target, f32 step);
```

No docblock yet.

### Camera_RecycleOldestScreenMessage

```c
static inline CCameraText *Camera_RecycleOldestScreenMessage(void *owner, void *pool);
```

No docblock yet.

### Sky_PostScreenMessage

```c
CCameraText *Sky_PostScreenMessage(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target);
```

No docblock yet.

### Sky_InitializeLensFlareState

```c
void Sky_InitializeLensFlareState(LensFlareEffectState *effectState);
```

No docblock yet.

### Sky_DrawLensFlare

```c
void Sky_DrawLensFlare(ClipView *actor, f32 x, f32 y, f32 intensity, s32 special, s32 flareFlags);
```

No docblock yet.

### ProjectToScreen

```c
static inline void ProjectToScreen(ClipView *view, CVector3 *point, f32 *screenX, f32 *screenY);
```

No docblock yet.

### Gsky_DrawObjectFlares

```c
void Gsky_DrawObjectFlares(ClipView *view);
```

No docblock yet.

---

## Related

- Uses: [fade_and_color_blend_views](../../Include/Camera/fade_and_color_blend_views.md), [output](../../Include/Common/output.md), [sky_postscreenmessage](../../Include/Sched/sky_postscreenmessage.md), [channel](../Engine/Audio/channel.md), [gregion](../Engine/gregion.md)
- Used By: none
- Related Blobs: none
