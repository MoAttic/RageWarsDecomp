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

Computes the second derivatives of a natural cubic spline.

Behavior:

- Solves the tridiagonal system with scratch arrays that it frees before it returns. A degenerate interval is replaced by one so the solve never divides by zero.

Parameters:

- `n`: number of points.
- `ys`: values at the points.
- `xs`: positions of the points.
- `out`: receives the second derivatives.

### Track_BuildWeightedSpline

```c
void Track_BuildWeightedSpline(s32 count, CVector3 *points, f32 *weights, Spline *spline);
```

Builds a spline through weighted points.

Behavior:

- Spaces the points by the distance between them and solves the second derivatives of each axis separately.

Parameters:

- `count`: number of points.
- `points`: control points.
- `weights`: weight of each point.
- `spline`: receives the spline.

### packAppend_trackLoadtracksequence

```c
static inline char *packAppend_trackLoadtracksequence(Pack *pack,const void *source,s32 size);
```

Appends a section to a resource pack.

Parameters:

- `pack`: Pack to extend.
- `source`: Bytes to copy, or null to only reserve the section.
- `size`: Size of the section.

Returns: Address of the section.

### splineRecordSize_trackLoadtracksequence

```c
static inline s32 splineRecordSize_trackLoadtracksequence(s32 left,s32 right);
```

Computes the size of a spline record with two sets of nine word nodes and its 48 byte header.

Parameters:

- `left`: Nodes of the first set.
- `right`: Nodes of the second set.

Returns: Size in bytes.

### minTime_trackLoadtracksequence

```c
static inline void minTime_trackLoadtracksequence(f32 *dest,f32 *src);
```

Lowers a time to another one when that is earlier.

Parameters:

- `dest`: Time to lower.
- `src`: Time to compare.

### maxTime_trackLoadtracksequence

```c
static inline void maxTime_trackLoadtracksequence(f32 *dest,f32 *src);
```

Raises a time to another one when that is later.

Parameters:

- `dest`: Time to raise.
- `src`: Time to compare.

### setTimes_trackLoadtracksequence

```c
static inline void setTimes_trackLoadtracksequence(f32 *a,f32 *b,f32 *c,f32 *t);
```

Stores one time in three places.

Parameters:

- `a`: First time.
- `b`: Second time.
- `c`: Third time.
- `t`: Time to copy.

### Track_BuildTrackResourceSplines

```c
void Track_BuildTrackResourceSplines(s32 requestOwner, struct CacheResourceNode **handle);
```

Builds the camera splines of a track resource.

Behavior:

- Allocates one resource and fills it with the eye and target splines of every clip in the track.

Parameters:

- `requestOwner`: owner of the request.
- `handle`: receives the resource that holds the built splines.

### Track_LoadTrackSequence

```c
s32 Track_LoadTrackSequence(s32 index);
```

Loads a track sequence.

Behavior:

- Loads the sequence resources and cues into the world and leaves the sequence ready to play.

Parameters:

- `index`: sequence index.

Returns: nonzero when the sequence loads.

### Track_EvaluateCameraSpline

```c
CVector3 Track_EvaluateCameraSpline(SplineNode *nodes, s32 count, f32 w);
```

Evaluates a camera spline at one position.

Behavior:

- Finds the span that holds the position and blends its two nodes with the cubic spline formula.

Parameters:

- `nodes`: spline nodes.
- `count`: number of nodes.
- `w`: position along the spline.

Returns: the point on the spline.

### Track_EvaluateTrackColor

```c
CVector3 Track_EvaluateTrackColor(f32 t);
```

Evaluates the track color at a time.

Behavior:

- Blends the two color keys around the time and holds the first or last key outside the range.

Parameters:

- `t`: time in the track.

Returns: the color at that time.

### Track_DrawLetterboxBorder

```c
void Track_DrawLetterboxBorder(s32 inset);
```

Draws the border of the letterbox.

Behavior:

- Draws four bars around the screen so the inner area keeps the cinema aspect.

Parameters:

- `inset`: border thickness in pixels.

### Track_DrawLetterboxBands

```c
void Track_DrawLetterboxBands(void);
```

Draws the letterbox bands of a cinema sequence.

Behavior:

- Sizes the top and bottom bands from the sequence aspect ratio and fades them in and out around the start and end of the sequence.

### toUnsigned_trackDrawtrackoverlay

```c
static inline u32 toUnsigned_trackDrawtrackoverlay(f32 v,f32 limit);
```

Converts a float to an unsigned word, setting the top bit for a value a signed word cannot hold.

Parameters:

- `v`: Value to convert.
- `limit`: Two to the 31.

Returns: The unsigned word.

### unsignedWidth_trackDrawtrackoverlay

```c
static inline f32 unsignedWidth_trackDrawtrackoverlay(u32 v);
```

Converts the unsigned overlay width to a float.

Parameters:

- `v`: Width.

Returns: The width as a float.

### unsignedHeight_trackDrawtrackoverlay

```c
static inline f32 unsignedHeight_trackDrawtrackoverlay(u32 v);
```

Converts the unsigned overlay height to a float.

Parameters:

- `v`: Height.

Returns: The height as a float.

### Track_DrawTrackOverlay

```c
void Track_DrawTrackOverlay(ScreenRectangle *rectangle);
```

Draws the color overlay of a cinema sequence.

Behavior:

- Draws nothing unless a sequence is active, and tints the rectangle with the track color and opacity of the current time.

Parameters:

- `rectangle`: screen rectangle to cover.

### Track_RequestTrackByIds

```c
void Track_RequestTrackByIds(struct SharedTrackObject *owner, TrackRequestIds *obj);
```

Requests the resources of a track by their ids.

Behavior:

- Marks each wanted resource as requested so the cache loads it, and skips the ones that are already loaded.

Parameters:

- `owner`: track owner.
- `obj`: ids of the wanted resources.

### Track_RequestTrackByKey

```c
s32 Track_RequestTrackByKey(s32 key);
```

Requests a track by its key.

Behavior:

- Looks the key up in the track table and requests the matching resources.

Parameters:

- `key`: track key.

Returns: the id of the requested track, or zero when no track has the key.

### Track_RequestTrackByName

```c
void Track_RequestTrackByName(char *name);
```

Requests a track by its name.

Behavior:

- Looks the name up in the track table and requests the matching resources. An unknown name requests nothing.

Parameters:

- `name`: track name.

### Track_HasNoTrackRequestItems

```c
s32 Track_HasNoTrackRequestItems(void);
```

Tells whether the track has no request items.

Behavior:

- Scans the directory entries of the track for a request item and answers from the result.

Returns: one when the track holds no request item, otherwise zero.

### Track_GetTrackEyePosition

```c
CVector3 Track_GetTrackEyePosition(f32 t);
```

Gives the camera eye position of the track at a time.

Behavior:

- Picks the clip that holds the time and evaluates its eye spline there.

Parameters:

- `t`: time in the track.

Returns: the eye position.

### Track_GetTrackTargetPosition

```c
CVector3 Track_GetTrackTargetPosition(f32 t);
```

Gives the camera target position of the track at a time.

Behavior:

- Picks the clip that holds the time and evaluates its target spline there.

Parameters:

- `t`: time in the track.

Returns: the target position.

### Track_EvaluateTrackOpacity

```c
f32 Track_EvaluateTrackOpacity(f32 t);
```

Evaluates the track opacity at a time.

Behavior:

- Blends the two opacity keys around the time and holds the first or last key outside the range.

Parameters:

- `t`: time in the track.

Returns: the opacity.

### Track_EvaluateTrackScalar

```c
f32 Track_EvaluateTrackScalar(f32 t);
```

Evaluates the track scalar curve at a time.

Behavior:

- Blends the two keys around the time and holds the first or last key outside the range.

Parameters:

- `t`: time in the track.

Returns: the scalar value.

### Track_UpdateTrackCamera

```c
void Track_UpdateTrackCamera(SharedTrackCamera *camera);
```

Moves the camera along the track.

Behavior:

- Places the camera at the eye position of the current time and aims it at the target position.

Parameters:

- `camera`: camera to update.

---

## Related

- Uses: [output](../../Include/Common/output.md), [texture_request](../../Include/Common/texture_request.md), [track_spline](../../Include/Common/track_spline.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [menu_item_views](../../Include/Menu/menu_item_views.md), [teammenu](../../Include/Menu/teammenu.md), [track_tables](../../Include/Menu/track_tables.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
