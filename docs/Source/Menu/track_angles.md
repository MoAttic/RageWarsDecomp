<!-- cakeunbake:generated, do not edit by hand -->

[Prev](track.md) | [Up](../../Home.md) | [Next](unlocklist.md)

# track_angles

Source: `Source/Menu/track_angles.c`

## Data

None.

## Functions

### Menu_ProcessTrackItemEvents

```c
void Menu_ProcessTrackItemEvents(void);
```

Pointer hazard: Event item indices are not range checked.

Fires the track's timed item events that have come due.

Behavior:

- Only while the sequence is active and sequenceAdvanceRequested is set. Each live event whose time has been reached (every live one once the time reaches the end) requests a track for request items (clearing pendingTrackId) or activates the trigger, is marked spent in the resource, and its item is flagged and has its persistent trigger bit cleared.

Note: An event time of -10000 or less counts as spent; fired events are set to -20000 inside the loaded resource.

### TrackStartEye_trackAngles

```c
static inline CVector3 TrackStartEye_trackAngles(void);
```

Gives the first eye point of the first clip of the current track.

Behavior:

- Reads the current track resource only.

Returns: the point at weight 0 of the eye spline, or the zero vector when no sequence is active.

### TrackStartTarget_trackAngles

```c
static inline CVector3 TrackStartTarget_trackAngles(void);
```

Gives the first look-at point of the first clip of the current track.

Behavior:

- Reads the current track resource only.

Returns: the point at weight 0 of the target spline, or (10, 0, 0) when no sequence is active.

### Menu_GetTrackStartAngles

```c
CVector3 Menu_GetTrackStartAngles(void);
```

Gives the view angles that look from the track's starting eye point to its starting target.

Behavior:

- Reads the current track resource only.

Returns: x is the negated vertical angle, y the horizontal angle, z 0; all zero when no sequence is active.

### Track_RequestCameraRefresh

```c
void Track_RequestCameraRefresh(void);
```

Requests that the current cinema sequence end.

Behavior:

- Sets g_cinemaSequenceState->sequenceEndRequested to 1; when the sequence update reaches the clip end without looping it pauses the sequence and clears the request.

### Track_TestEventBit

```c
static inline int Track_TestEventBit(unsigned char *bits, int index);
```

Tests one bit of a byte packed bit array.

Behavior:

- Reads one byte.

Parameters:

- `bits`: bit array.
- `index`: bit number; MUST lie within the array.

Returns: the bit's mask value (1 << (index & 7)) when set, otherwise 0.

### Track_SetEventBit

```c
static inline void Track_SetEventBit(unsigned char *bits, int index);
```

Sets one bit of a byte packed bit array.

Behavior:

- ORs the bit into the byte at index >> 3.

Parameters:

- `bits`: bit array.
- `index`: bit number; MUST lie within the array.

### Menu_TriggerTrackEvent

```c
void Menu_TriggerTrackEvent(int event);
```

Requests the track of an event, letting events 601 to 606 fire only once per player.

Behavior:

- Does nothing unless g_cinemaPlaybackFlag is set. For 601 to 606 with a player present, returns if the player's trackEventBits bit is already set, else sets it. Then calls Track_RequestTrackByKey(event), also for other ids and when there is no player.

Parameters:

- `event`: track request id.

### Menu_GetTrackStartEye

```c
CVector3 Menu_GetTrackStartEye(void);
```

Gives the camera eye position at the start of the current track.

Behavior:

- Reads the current track resource only.

Returns: the point at weight 0 of the first clip's eye spline, or the zero vector when no sequence is active.

### Menu_GetTrackStartTarget

```c
CVector3 Menu_GetTrackStartTarget(void);
```

Gives the camera look-at position at the start of the current track.

Behavior:

- Reads the current track resource only.

Returns: the point at weight 0 of the first clip's target spline, or (g_trackStartTargetFallbackX, 0, 0), x being 10, when no sequence is active.

### Menu_GetTrackDuration

```c
f32 Menu_GetTrackDuration(void);
```

Pointer hazard: A track resource MUST be loaded and every clip MUST have at least one node.

Gives the total length of the current track.

Behavior:

- Reads the current track resource only.

Returns: the sum over all clips of the weight of the last eye spline node, in sequence time units.

### Menu_GetTrackClipCount

```c
s32 Menu_GetTrackClipCount(void);
```

Gives the number of clips in the current track.

Behavior:

- Reads the current track resource, which MUST be loaded.

Returns: the section count of the clip pack (section 0 of the resource).

### Menu_GetTrackClip

```c
void *Menu_GetTrackClip(s32 key);
```

Gives the eye spline of one clip of the current track.

Behavior:

- Reads the current track resource; copies nothing.

Parameters:

- `key`: clip index, 0 to Menu_GetTrackClipCount() - 1; not checked.

Returns: address of the clip's section 0 inside the resource.

### Menu_GetTrackCues

```c
void *Menu_GetTrackCues(void);
```

Gives the color and opacity key section of the current track, whose times are also used as cue times.

Behavior:

- Reads the current track resource; copies nothing.

Returns: address of section 1 of the resource: a count word at offset 4 and 20 byte keys from offset 8.

### CTrackResource_GetRecordPayload

```c
void *CTrackResource_GetRecordPayload(void *value);
```

Skips the 8 byte header of a track record.

Behavior:

- Address arithmetic only.

Parameters:

- `value`: address of the record.

Returns: value plus 8 bytes.

### Menu_TestBit

```c
u32 Menu_TestBit(u8 *actor, s32 index);
```

Tests one bit of a byte packed bit array.

Behavior:

- Reads one byte.

Parameters:

- `actor`: bit array.
- `index`: bit number; MUST lie within the array.

Returns: the bit's mask value (1 << (index & 7)) when set, otherwise 0; not normalised to 1.

### Menu_AssignBit

```c
void Menu_AssignBit(u8 *actor, s32 n, s32 set);
```

Sets or clears one bit of a byte packed bit array.

Behavior:

- Modifies only that bit of the byte at n >> 3.

Parameters:

- `actor`: bit array.
- `n`: bit number; MUST lie within the array.
- `set`: nonzero sets the bit, zero clears it.

### Menu_GetTrackSplineStorageSize

```c
s32 Menu_GetTrackSplineStorageSize(void *object);
```

Computes the bytes needed for the built record of one raw clip.

Behavior:

- Reads the two counts only.

Parameters:

- `object`: raw clip pack whose sections 0 and 2 are the eye and target point sources.

Returns: (eye count + target count) * 36 + 48.

### Menu_GetCinemaSequenceCount

```c
s32 Menu_GetCinemaSequenceCount(void);
```

Gives the number of entries in the cinema directory.

Behavior:

- Reads g_trackResourceDirectory only.

Returns: the directory's first word minus 1, which leaves out the header entry.

### Menu_RequestTrackBundle

```c
int Menu_RequestTrackBundle(void);
```

Requests section 0 of the world's track bundle from the resource cache.

Behavior:

- Locates the section using the world's trackBundle and trackLookup and requests it under the cinema directory label.

Returns: the resource handle from Cache_RequestResource, as an int, or 0 when the located address is 0.

### Menu_BlendCubic

```c
f32 Menu_BlendCubic(f32 from, f32 to, f32 t);
```

Computes the curvature term of a cubic spline between two second derivative values.

Behavior:

- Pure computation using k_MenuBlendUnitConstants[0] as the unit.

Parameters:

- `from`: value weighted by the distance from the end, u = 1 - t.
- `to`: value weighted by t.
- `t`: position in the segment, 0 to 1.

Returns: from * (u^3 - u) + to * (t^3 - t); 0 at both ends.

### Menu_BlendLinear

```c
f32 Menu_BlendLinear(f32 from, f32 to, f32 weight);
```

Blends two values linearly.

Behavior:

- Pure computation.

Parameters:

- `from`: value at weight 0.
- `to`: value at weight 1.
- `weight`: blend position, normally 0 to 1; not clamped.

Returns: from * (k_MenuBlendUnitConstants[1] - weight) + to * weight.

### Menu_GetPackEntry

```c
void *Menu_GetPackEntry(s32 key);
```

Gives the whole record of one clip of the current track.

Behavior:

- Reads the current track resource; copies nothing.

Parameters:

- `key`: clip index, 0 to Menu_GetTrackClipCount() - 1; not checked.

Returns: address of the clip pack (eye spline, target spline, hold flags).

### Menu_GetTrackEyeHoldFlag

```c
s32 Menu_GetTrackEyeHoldFlag(s32 key);
```

Gives the eye hold flag of a clip.

Behavior:

- Reads the current track resource only.

Parameters:

- `key`: clip index; not checked.

Returns: the first word of the clip's section 2; nonzero keeps the eye at the clip start.

### Menu_GetTrackTargetHoldFlag

```c
s32 Menu_GetTrackTargetHoldFlag(s32 key);
```

Gives the target hold flag of a clip.

Behavior:

- Reads the current track resource only.

Parameters:

- `key`: clip index; not checked.

Returns: the second word of the clip's section 2; nonzero keeps the target at the clip start.

### Menu_GetTrackTargetClip

```c
void *Menu_GetTrackTargetClip(s32 key);
```

Gives the target spline of one clip of the current track.

Behavior:

- Reads the current track resource; copies nothing.

Parameters:

- `key`: clip index; not checked.

Returns: address of the clip's section 1 inside the resource.

### CTrackResource_AccessResourceSection

```c
void CTrackResource_AccessResourceSection(void);
```

Looks up the scalar key section of the current track and discards the result.

Behavior:

- Calls SetN64_GetPackSection on section 3 of the current track resource; changes nothing.

### Menu_IsTrackRequestItem

```c
int Menu_IsTrackRequestItem(CMenuItem *rec);
```

Tells whether a menu item record is one that requests a track.

Behavior:

- Reads the record only.

Parameters:

- `rec`: item record; field g is its kind and field b its subkind.

Returns: 1 for kind 1 with subkind 5, kind 9 with 4, or kind 10 with 3; otherwise 0.

---

## Related

- Uses: [listheader](../../Include/Common/listheader.md), [menu_item_views](../../Include/Menu/menu_item_views.md), [pak_directory_views](../../Include/Menu/pak_directory_views.md), [teammenu](../../Include/Menu/teammenu.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
