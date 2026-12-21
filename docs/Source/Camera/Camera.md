<!-- cakeunbake:generated, do not edit by hand -->

[Prev](CacheAllocresourceblock) | [Up](Home) | [Next](CollisionSweepViews)

# Camera

Source: `Source/Camera/camera.c`

## Data

### struct TransformWorld

```c
struct TransformWorld
```

No docblock yet.

## Functions

### Camera_SampleShakeAxis

```c
static inline f32 Camera_SampleShakeAxis(CShakeAxis *wave, f32 *angleScale);
```

No docblock yet.

### Camera_AccumulateDistanceScaledShake

```c
void Camera_AccumulateDistanceScaledShake(CShake *shake, CVector3 position, CVector3 *out);
```

No docblock yet.

### Camera_AdvanceOverlayFade

```c
void Camera_AdvanceOverlayFade(Overlay *overlay);
```

No docblock yet.

### Camera_FindPlayerOwningView

```c
static inline SharedPlayer *Camera_FindPlayerOwningView(View *entity);
```

No docblock yet.

### Camera_DrawViewportOverlays

```c
void Camera_DrawViewportOverlays(View *entity);
```

No docblock yet.

### Camera_AnimateViewColorsAndLight

```c
void Camera_AnimateViewColorsAndLight(View *actor);
```

No docblock yet.

### Camera_BlendEnvironmentColors

```c
void Camera_BlendEnvironmentColors(View *self);
```

No docblock yet.

### Camera_BuildShakenViewTransform

```c
void Camera_BuildShakenViewTransform(void *cameraTransform);
```

No docblock yet.

### Camera_UpdateFrustumBounds

```c
void Camera_UpdateFrustumBounds(GameplayCamera *camera);
```

No docblock yet.

### Camera_UpdateViewProjectionAndEffects

```c
void Camera_UpdateViewProjectionAndEffects(GameplayCamera *camera);
```

No docblock yet.

### Camera_UnpackColor

```c
static inline void Camera_UnpackColor(u32 color, u8 *red, u8 *green, u8 *blue);
```

No docblock yet.

### Camera_SetupViewportAndFog

```c
void Camera_SetupViewportAndFog(GameplayCamera *view);
```

No docblock yet.

### Camera_DrawWorldViewLayers

```c
void Camera_DrawWorldViewLayers(char *view, char *world);
```

No docblock yet.

### Camera_ApproachValue

```c
static inline f32 Camera_ApproachValue(f32 value, f32 target, f32 step);
```

No docblock yet.

### Camera_EaseViewportRectangle

```c
void Camera_EaseViewportRectangle(GameplayCamera *camera, f32 a, f32 b, f32 c, f32 d);
```

No docblock yet.

### Camera_UpdateViewportLayoutAndBounds

```c
void Camera_UpdateViewportLayoutAndBounds(ScreenMessageOwner *state);
```

No docblock yet.

### Camera_DrawActiveViews

```c
void Camera_DrawActiveViews(ScreenMessageOwner *race, s32 world);
```

No docblock yet.

### Camera_DrawViewportBorder

```c
void Camera_DrawViewportBorder(GameplayCamera *racer);
```

No docblock yet.

### Camera_RecycleOldestMessage

```c
static inline CCameraText *Camera_RecycleOldestMessage(struct ScreenMessageOwner *owner, struct GameplayCamera *pool);
```

No docblock yet.

### Camera_PostMessageLines

```c
static inline CCameraText *Camera_PostMessageLines(struct ScreenMessageOwner *owner, struct GameplayCamera *pool, u8 *text, s32 kind, f32 size, s32 target);
```

No docblock yet.

### Camera_PostScreenMessage

```c
CCameraText *Camera_PostScreenMessage(struct ScreenMessageOwner *owner, struct GameplayCamera *pool, u8 *text);
```

No docblock yet.

### Camera_UpdateScreenMessages

```c
void Camera_UpdateScreenMessages(struct ScreenMessageOwner *owner, struct GameplayCamera *pool);
```

No docblock yet.

### Camera_DrawAndAdvanceMessages

```c
void Camera_DrawAndAdvanceMessages(ScreenMessageOwner *race, GameplayCamera *racer);
```

No docblock yet.

---

## Related

- Uses: [Defs](Defs), [EngineSession](EngineSession), [Gregion](Gregion), [Obj](Obj), [PlayerSequenceState](PlayerSequenceState), [PlayeraiFindtransientplayer](PlayeraiFindtransientplayer), [TriggerAndFloatValueOperations](TriggerAndFloatValueOperations), [WeaponMarkerAndProfileViews](WeaponMarkerAndProfileViews)
- Used By: none
- Related Blobs: none
