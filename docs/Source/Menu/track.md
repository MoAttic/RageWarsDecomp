<!-- cakeunbake:generated, do not edit by hand -->

[Prev](title.md) | [Up](../../Home.md) | [Next](track_angles.md)

# track

Source: `Source/Menu/track.c`

## Data

None.

## Functions

### Track_SolveSplineSecondDerivatives

```c
void Track_SolveSplineSecondDerivatives(s32 n, f32 *ys, f32 *xs, f32 *out);
```

No docblock yet.

### Track_BuildWeightedSpline

```c
void Track_BuildWeightedSpline(s32 count, CVector3 *points, f32 *weights, Spline *spline);
```

No docblock yet.

### packAppend_trackLoadtracksequence

```c
static inline char *packAppend_trackLoadtracksequence(Pack *pack,const void *source,s32 size);
```

No docblock yet.

### splineRecordSize_trackLoadtracksequence

```c
static inline s32 splineRecordSize_trackLoadtracksequence(s32 left,s32 right);
```

No docblock yet.

### minTime_trackLoadtracksequence

```c
static inline void minTime_trackLoadtracksequence(f32 *dest,f32 *src);
```

No docblock yet.

### maxTime_trackLoadtracksequence

```c
static inline void maxTime_trackLoadtracksequence(f32 *dest,f32 *src);
```

No docblock yet.

### setTimes_trackLoadtracksequence

```c
static inline void setTimes_trackLoadtracksequence(f32 *a,f32 *b,f32 *c,f32 *t);
```

No docblock yet.

### Track_BuildTrackResourceSplines

```c
void Track_BuildTrackResourceSplines(s32 requestOwner, struct CacheResourceNode **handle);
```

No docblock yet.

### Track_LoadTrackSequence

```c
s32 Track_LoadTrackSequence(s32 index);
```

No docblock yet.

### Track_EvaluateCameraSpline

```c
CVector3 Track_EvaluateCameraSpline(SplineNode *nodes, s32 count, f32 w);
```

No docblock yet.

### Track_EvaluateTrackColor

```c
CVector3 Track_EvaluateTrackColor(f32 t);
```

No docblock yet.

### Track_DrawLetterboxBorder

```c
void Track_DrawLetterboxBorder(s32 inset);
```

No docblock yet.

### Track_DrawLetterboxBands

```c
void Track_DrawLetterboxBands(void);
```

No docblock yet.

### toUnsigned_trackDrawtrackoverlay

```c
static inline u32 toUnsigned_trackDrawtrackoverlay(f32 v,f32 limit);
```

No docblock yet.

### unsignedWidth_trackDrawtrackoverlay

```c
static inline f32 unsignedWidth_trackDrawtrackoverlay(u32 v);
```

No docblock yet.

### unsignedHeight_trackDrawtrackoverlay

```c
static inline f32 unsignedHeight_trackDrawtrackoverlay(u32 v);
```

No docblock yet.

### Track_DrawTrackOverlay

```c
void Track_DrawTrackOverlay(ScreenRectangle *rectangle);
```

No docblock yet.

### Track_RequestTrackByIds

```c
void Track_RequestTrackByIds(struct SharedTrackObject *owner, TrackRequestIds *obj);
```

No docblock yet.

### Track_RequestTrackByKey

```c
s32 Track_RequestTrackByKey(s32 key);
```

No docblock yet.

### Track_RequestTrackByName

```c
void Track_RequestTrackByName(char *name);
```

No docblock yet.

### Track_HasNoTrackRequestItems

```c
s32 Track_HasNoTrackRequestItems(void);
```

No docblock yet.

### Track_GetTrackEyePosition

```c
CVector3 Track_GetTrackEyePosition(f32 t);
```

No docblock yet.

### Track_GetTrackTargetPosition

```c
CVector3 Track_GetTrackTargetPosition(f32 t);
```

No docblock yet.

### Track_EvaluateTrackOpacity

```c
f32 Track_EvaluateTrackOpacity(f32 t);
```

No docblock yet.

### Track_EvaluateTrackScalar

```c
f32 Track_EvaluateTrackScalar(f32 t);
```

No docblock yet.

### Track_UpdateTrackCamera

```c
void Track_UpdateTrackCamera(SharedTrackCamera *camera);
```

No docblock yet.

---

## Related

- Uses: [output](../../Include/Common/output.md), [texture_request](../../Include/Common/texture_request.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [Include/Menu/menu](../../Include/Menu/menu.md), [teammenu](../../Include/Menu/teammenu.md), [track_tables](../../Include/Menu/track_tables.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
