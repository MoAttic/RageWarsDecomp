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

Pointer hazard: The scratch allocations are not checked for failure.

Solves for the second derivatives of a natural cubic spline through the samples (xs[i], ys[i]).

Behavior:

- For n equal to 1 it only writes out[0] = 0. Otherwise it allocates three scratch arrays of n words with Cache_AllocateMemory, solves the tridiagonal system, writes out and frees the arrays.

Parameters:

- `n`: number of samples; sizes the scratch arrays and out.
- `ys`: n values at the samples.
- `xs`: n sample positions, expected in increasing order; a zero spacing is tolerated as noted below.
- `out`: receives n second derivatives; the first and last are 0.

Note: A zero interval width, or a zero xs[i+1] - xs[i-1], is replaced by 1 to avoid division by zero, and then every entry of out is left 0, which makes the spline piecewise linear.

### Track_BuildWeightedSpline

```c
void Track_BuildWeightedSpline(s32 count, CVector3 *points, f32 *weights, Spline *spline);
```

Original bug: The early return for count equal to 1 leaks the three temporary allocations.

Builds a spline over 3D control points, parameterised by cumulative chord length and addressed by a per-point weight.

Behavior:

- Stores each point and weight, sets each node's s to the summed distance from the first point, and solves second derivatives of x, y and z over s and of s over the weight. Allocates three temporary arrays with Cache_AllocateMemory and frees them.

Parameters:

- `count`: number of control points.
- `points`: count control positions.
- `weights`: count weights, one per point; Track_EvaluateCameraSpline searches them, so they SHOULD increase.
- `spline`: receives a header (nodeSize 36, count) and count nodes; the caller MUST supply 8 + 36 * count bytes.

Note: With count equal to 1 only the point, the second derivatives and w are written (all zero but the point); the node's s is left unset.

### packAppend_trackLoadtracksequence

```c
static inline char *packAppend_trackLoadtracksequence(Pack *pack,const void *source,s32 size);
```

Appends a section to an output pack through Polytrak2_AppendOutputPackSection.

Behavior:

- Records the end offset of the section in the pack and copies source into it when source is not null.

Parameters:

- `pack`: pack initialised with Polytrak2_InitializeOutputPack that still has a free section.
- `source`: bytes to copy into the section, or null to reserve it without writing.
- `size`: section size in bytes.

Returns: address of the new section inside the pack.

### splineRecordSize_trackLoadtracksequence

```c
static inline s32 splineRecordSize_trackLoadtracksequence(s32 left,s32 right);
```

Computes the size of one clip record: two splines of 36 byte nodes plus 48 bytes of pack and spline headers.

Behavior:

- Pure computation.

Parameters:

- `left`: node count of the eye spline.
- `right`: node count of the target spline.

Returns: (left + right) * 36 + 48, in bytes.

### minTime_trackLoadtracksequence

```c
static inline void minTime_trackLoadtracksequence(f32 *dest,f32 *src);
```

Lowers a time to another one when the other is earlier.

Behavior:

- Writes *src to *dest only when *dest is greater than *src.

Parameters:

- `dest`: time that may be lowered.
- `src`: time compared against dest.

### maxTime_trackLoadtracksequence

```c
static inline void maxTime_trackLoadtracksequence(f32 *dest,f32 *src);
```

Raises a time to another one when the other is later.

Behavior:

- Writes *src to *dest only when *dest is less than *src.

Parameters:

- `dest`: time that may be raised.
- `src`: time compared against dest.

### setTimes_trackLoadtracksequence

```c
static inline void setTimes_trackLoadtracksequence(f32 *a,f32 *b,f32 *c,f32 *t);
```

Copies one time into three destinations.

Behavior:

- Writes *t to a, b and c in that order.

Parameters:

- `a`: first destination.
- `b`: second destination.
- `c`: third destination.
- `t`: source time, read again for each store.

### Track_BuildTrackResourceSplines

```c
void Track_BuildTrackResourceSplines(s32 requestOwner, struct CacheResourceNode **handle);
```

Load callback that turns a raw track resource into one holding ready-to-evaluate camera splines.

Behavior:

- Unpacks the resource if it is compressed, then allocates a new block holding a four section pack: one record per clip (eye spline, target spline, 8 bytes of hold flags) followed by copies of source sections 1, 2 and 3. Installs it with Cache_ReplaceResourceBlock.

Parameters:

- `requestOwner`: not used.
- `handle`: resource handle of the track; its block is replaced by the built one.

Note: If unpacking or the allocation fails the function returns early and the handle is not given a built block; no status is reported.

### Track_LoadTrackSequence

```c
s32 Track_LoadTrackSequence(s32 index);
```

Pointer hazard: The directory resource is dereferenced without a null check.

Loads the track of a cinema directory entry and resets the cinema sequence state to play it.

Behavior:

- Releases any active sequence, requests the track resource (built by Track_BuildTrackResourceSplines) and copies the directory entry into g_cinemaSequenceState. Sets start, end and clip times from the clip durations and cue times, sets the reference position and yaw, and applies or clears the pending state and its callbacks.

Parameters:

- `index`: entry number in the cinema directory, also used (plus one) as the section of the world's track bundle; it is not range checked.

Returns: 1 on success; 0 when the world has no track lookup or bundle, or the track request fails.

Note: The mode is forced to 0 for request ids 10 to 80 and 400 to 403 of a pending load, and for id 159. A non-pending load with id below 3 keeps the previous id as the request id.

### Track_EvaluateCameraSpline

```c
CVector3 Track_EvaluateCameraSpline(SplineNode *nodes, s32 count, f32 w);
```

Evaluates a spline built by Track_BuildWeightedSpline at a weight, easing the travel speed between nodes.

Behavior:

- Blends the arc length across the weight segment with a cubic whose end slopes are limited by the neighbouring segment lengths (zero at both ends of the spline), then interpolates x, y and z in the matching arc length segment with the stored second derivatives. Reads only.

Parameters:

- `nodes`: spline nodes with increasing w and s.
- `count`: number of nodes.
- `w`: weight (track time within a clip) to evaluate at.

Returns: the point: the zero vector when count is 0, the first point when count is 1 or w is not above the first weight, the last point when w reaches the last weight, otherwise the interpolated point.

### Track_EvaluateTrackColor

```c
CVector3 Track_EvaluateTrackColor(f32 t);
```

Evaluates the color keys (section 1 of the current track resource) at a time.

Behavior:

- Reads g_cinemaSequenceState->resource, which MUST hold a loaded track; changes nothing.

Parameters:

- `t`: time in sequence time units.

Returns: the color as x, y, z; zero when there are no keys, the first or last key's color outside their range, otherwise a linear blend of the two surrounding keys.

### Track_DrawLetterboxBorder

```c
void Track_DrawLetterboxBorder(s32 inset);
```

Draws the outline around the visible area between the letterbox bands.

Behavior:

- Invalidates the geometry material keys and appends display list commands: four 2 pixel strips in 1-cycle mode with primitive color and alpha 0, then four black 1 pixel lines in fill mode (color 0x10001).

Parameters:

- `inset`: height in pixels of each band; the outlined area starts at this row and is the viewport height minus twice this tall.

Note: The first four strips use primitive alpha 0 with a translucent render mode, so they do not change the picture. The display list is left in fill cycle mode.

### Track_DrawLetterboxBands

```c
void Track_DrawLetterboxBands(void);
```

Draws the black top and bottom letterbox bands of the current sequence and their outline.

Behavior:

- Sizes each band to half the difference between the viewport height and viewport width divided by the sequence aspect ratio. Before the start and after the end of the sequence the height shrinks to zero over 0.3 time units. Appends both fill rectangles to the display list and calls Track_DrawLetterboxBorder.

### toUnsigned_trackDrawtrackoverlay

```c
static inline u32 toUnsigned_trackDrawtrackoverlay(f32 v,f32 limit);
```

Converts a float to an unsigned word with the signed-conversion idiom.

Behavior:

- Pure computation.

Parameters:

- `v`: value to convert.
- `limit`: the constant 2^31.

Returns: v truncated to a word; for v at or above limit, the truncation of v - limit with the top bit set.

### unsignedWidth_trackDrawtrackoverlay

```c
static inline f32 unsignedWidth_trackDrawtrackoverlay(u32 v);
```

Converts the unsigned overlay left coordinate to a float.

Behavior:

- Converts as signed and, when the top bit is set, adds g_trackOverlayWidthUnsignedBias. Reads that constant only.

Parameters:

- `v`: value treated as an unsigned word.

Returns: v as a float.

### unsignedHeight_trackDrawtrackoverlay

```c
static inline f32 unsignedHeight_trackDrawtrackoverlay(u32 v);
```

Converts the unsigned overlay top coordinate to a float.

Behavior:

- Converts as signed and, when the top bit is set, adds g_trackOverlayHeightUnsignedBias. Reads that constant only.

Parameters:

- `v`: value treated as an unsigned word.

Returns: v as a float.

### Track_DrawTrackOverlay

```c
void Track_DrawTrackOverlay(ScreenRectangle *rectangle);
```

Tints a view with the track's color and opacity at the current time, then draws the letterbox if enabled.

Behavior:

- While a sequence is active, evaluates color and opacity, and while a fade is requested scales the color by the fade (floored at 0) and adds one minus the fade to the opacity; draws through SetN64_DrawColorRectangle, which skips zero alpha. Calls Track_DrawLetterboxBands when g_cinemaLetterboxEnabled is set, active or not.

Parameters:

- `rectangle`: view whose width and height fields hold the left and top edge and whose x and y fields hold the extent added to them.

### Track_RequestTrackByIds

```c
void Track_RequestTrackByIds(struct SharedTrackObject *owner, TrackRequestIds *obj);
```

Pointer hazard: The directory resource is dereferenced without a null check.

Queues the cinema directory entry that matches the two ids of a trigger.

Behavior:

- Does nothing unless g_cinemaPlaybackFlag is set. Searches the directory and, on a match (the last one wins), stores target, targetD8 and resourceDC and sets pendingTrackId to 1 so the sequence update loads it. Unlocks the directory.

Parameters:

- `owner`: object the sequence is tied to; stored as the sequence target and MAY be null.
- `obj`: supplies trackId (matched with the entry's id4) and variantId (matched with id0).

### Track_RequestTrackByKey

```c
s32 Track_RequestTrackByKey(s32 key);
```

Pointer hazard: The directory resource is dereferenced without a null check.

Queues the first cinema directory entry whose id8 equals a key.

Behavior:

- On a match stores requestE0, resourceDC and pendingTrackId, and also targetD8 = entry id0 when entry flag bits 0 and 1 are both clear. Always unlocks the directory and clears the cinema message count.

Parameters:

- `key`: track request id.

Returns: 0 when playback is disabled, otherwise the sequence's targetD8 after the search, which is unchanged if nothing matched.

### Track_RequestTrackByName

```c
void Track_RequestTrackByName(char *name);
```

Pointer hazard: The directory resource is dereferenced without a null check.

Queues the first cinema directory entry with a given name.

Behavior:

- Does nothing unless g_cinemaPlaybackFlag is set. On a match stores requestE0, targetD8, resourceDC and pendingTrackId; an unknown name changes no sequence state. Unlocks the directory.

Parameters:

- `name`: NUL terminated track name.

### Track_HasNoTrackRequestItems

```c
s32 Track_HasNoTrackRequestItems(void);
```

Pointer hazard: Event item indices are not range checked.

Tells whether none of the track's timed item events refers to a track request item.

Behavior:

- Reads section 2 of the current track resource and looks up each event's item in the world's primary (side 0) or alternate record array. Changes nothing.

Returns: 0 when some event's item has kind and subkind 1 and 5, 9 and 4, or 10 and 3; otherwise 1.

### Track_GetTrackEyePosition

```c
CVector3 Track_GetTrackEyePosition(f32 t);
```

Pointer hazard: The track MUST have at least one clip and every clip at least one node.

Gives the camera eye position of the current track at a time.

Behavior:

- Sums clip durations to find the clip; when that clip's first hold flag is set the eye stays at the clip's start. Reads the current track resource only.

Parameters:

- `t`: time from the start of the track.

Returns: the point on the eye spline of the clip that spans t; times before or after the track give its first or last point.

### Track_GetTrackTargetPosition

```c
CVector3 Track_GetTrackTargetPosition(f32 t);
```

Pointer hazard: The track MUST have at least one clip and every clip at least one node.

Gives the camera look-at position of the current track at a time.

Behavior:

- Sums clip durations to find the clip; when that clip's second hold flag is set the target stays at the clip's start. Reads the current track resource only.

Parameters:

- `t`: time from the start of the track.

Returns: the point on the target spline of the clip that spans t; times before or after the track give its first or last point.

### Track_EvaluateTrackOpacity

```c
f32 Track_EvaluateTrackOpacity(f32 t);
```

Evaluates the opacity of the color keys (section 1 of the current track resource) at a time.

Behavior:

- Takes 0 with no keys, holds the first or last key outside their range and blends linearly between, then stretches the value by g_trackSplineRangeScale about the range and clamps it. Changes nothing.

Parameters:

- `t`: time in sequence time units.

Returns: an opacity of at least 0 and at most g_trackSplineOutputBounds[0] (1.0).

### Track_EvaluateTrackScalar

```c
f32 Track_EvaluateTrackScalar(f32 t);
```

Evaluates the scalar keys (section 3 of the current track resource) at a time.

Behavior:

- Reads the current track resource only.

Parameters:

- `t`: time in sequence time units.

Returns: g_trackSplineOutputBounds[1] (47.5) with no keys, the first or last key's value outside their range, otherwise a smoothstep blend of the two surrounding values.

### Track_UpdateTrackCamera

```c
void Track_UpdateTrackCamera(SharedTrackCamera *camera);
```

Drives a camera from the current track's eye and target splines.

Behavior:

- Does nothing outside an active sequence's start to end window. Draws queued cinema messages, scales both spline points by 10.24 and, for relative sequences (flags 1 with a target, or 2), rotates them by the sequence yaw, offsets them by its position and pulls the eye back to any collision between target and eye.

Parameters:

- `camera`: receives position, pitch and, in the distance field, the heading.

Note: The collision test moves the first player's position block temporarily and restores it. The view angles are computed before the eye is corrected.

---

## Related

- Uses: [listheader](../../Include/Common/listheader.md), [output](../../Include/Common/output.md), [texture_request](../../Include/Common/texture_request.md), [track_spline](../../Include/Common/track_spline.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [menu_item_views](../../Include/Menu/menu_item_views.md), [teammenu](../../Include/Menu/teammenu.md), [track_tables](../../Include/Menu/track_tables.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
