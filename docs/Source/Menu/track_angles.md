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

Fires the timed item events of the track.

Behavior:

- Triggers each item event whose time has passed since the last call, and skips events that are late.

### TrackStartEye_trackAngles

```c
static inline CVector3 TrackStartEye_trackAngles(void);
```

Finds the first point of the current track's camera path, which is pack section 0 of section 0 of the resource.

Returns: The point, or the origin with no track.

### TrackStartTarget_trackAngles

```c
static inline CVector3 TrackStartTarget_trackAngles(void);
```

Finds the first point of the current track's target path, which is pack section 1.

Returns: The point, or 10 units along x with no track.

### Menu_GetTrackStartAngles

```c
CVector3 Menu_GetTrackStartAngles(void);
```

Gives the view angles at the start of the track.

Behavior:

- Derives the angles from the direction between the starting eye and target.

Returns: the angles, or zero angles when no track is active.

### Track_RequestCameraRefresh

```c
void Track_RequestCameraRefresh(void);
```

Asks the cinema sequence to refresh its camera.

Behavior:

- Marks the sequence end as requested so the camera is rebuilt.

### Track_TestEventBit

```c
static inline int Track_TestEventBit(unsigned char *bits, int index);
```

Tests a bit of a byte packed bit array.

Parameters:

- `bits`: Bit array.
- `index`: Bit number.

Returns: Nonzero when the bit is set.

### Track_SetEventBit

```c
static inline void Track_SetEventBit(unsigned char *bits, int index);
```

Sets a bit of a byte packed bit array.

Parameters:

- `bits`: Bit array.
- `index`: Bit number.

### Menu_TriggerTrackEvent

```c
void Menu_TriggerTrackEvent(int event);
```

Plays a one shot track event.

Behavior:

- Plays the event once per actor and ignores later triggers of the same event.

Parameters:

- `event`: event number from 601 to 606.

### Menu_GetTrackStartEye

```c
CVector3 Menu_GetTrackStartEye(void);
```

Gives the camera eye position at the start of the track.

Behavior:

- Reads the first point of the eye spline.

Returns: the eye position, or the origin when no track is active.

### Menu_GetTrackStartTarget

```c
CVector3 Menu_GetTrackStartTarget(void);
```

Gives the camera target position at the start of the track.

Behavior:

- Reads the first point of the target spline.

Returns: the target position, or the origin when no track is active.

### Menu_GetTrackDuration

```c
f32 Menu_GetTrackDuration(void);
```

Gives the total length of the track.

Behavior:

- Adds up the durations of all clips in the track.

Returns: the duration in seconds.

### Menu_GetTrackClipCount

```c
s32 Menu_GetTrackClipCount(void);
```

Gives the number of clips in the track.

Behavior:

- Reads the count from the first section of the track resource.

Returns: the clip count.

### Menu_GetTrackClip

```c
void *Menu_GetTrackClip(s32 key);
```

Gives the first section of a track clip.

Behavior:

- Reads the section from the track resource without copying.

Parameters:

- `key`: clip key.

Returns: the section of the clip.

### Menu_GetTrackCues

```c
void *Menu_GetTrackCues(void);
```

Gives the cue table of the track.

Behavior:

- Reads the section from the track resource without copying.

Returns: the cue section.

### CTrackResource_GetRecordPayload

```c
void *CTrackResource_GetRecordPayload(void *value);
```

Gives the payload of a track record.

Behavior:

- Points eight bytes past the start of the record.

Parameters:

- `value`: track record.

Returns: the payload that follows the record header.

### Menu_TestBit

```c
u32 Menu_TestBit(u8 *actor, s32 index);
```

Reads one bit of a packed bit array.

Behavior:

- Reads the bit without changing the array.

Parameters:

- `actor`: byte array.
- `index`: bit number.

Returns: one when the bit is set, otherwise zero.

### Menu_AssignBit

```c
void Menu_AssignBit(u8 *actor, s32 n, s32 set);
```

Sets or clears one bit of a packed bit array.

Behavior:

- Changes only the named bit.

Parameters:

- `actor`: byte array.
- `n`: bit number.
- `set`: nonzero sets the bit, zero clears it.

### Menu_GetTrackSplineStorageSize

```c
s32 Menu_GetTrackSplineStorageSize(void *object);
```

Gives the memory that the splines of a track need.

Behavior:

- Adds the node storage of the two spline sections to a fixed header.

Parameters:

- `object`: track resource.

Returns: the size in bytes.

### Menu_GetCinemaSequenceCount

```c
s32 Menu_GetCinemaSequenceCount(void);
```

Gives the number of cinema sequences.

Behavior:

- Does not count the directory header entry.

Returns: the count of sequences in the directory.

### Menu_RequestTrackBundle

```c
int Menu_RequestTrackBundle(void);
```

Requests the track bundle of the world.

Behavior:

- Locates the bundle section in the track lookup of the world.

Returns: the size of the bundle, or zero when it cannot be found.

### Menu_BlendCubic

```c
f32 Menu_BlendCubic(f32 from, f32 to, f32 t);
```

Computes the cubic blend term between two values.

Behavior:

- Weights each value by the cube of its distance so the result is smooth at both ends.

Parameters:

- `from`: value at the start.
- `to`: value at the end.
- `t`: position between 0 and 1.

Returns: the blend term of the cubic spline formula.

### Menu_BlendLinear

```c
f32 Menu_BlendLinear(f32 from, f32 to, f32 weight);
```

Blends two values linearly.

Behavior:

- Gives from at weight 0 and to at weight 1.

Parameters:

- `from`: value at weight zero.
- `to`: value at weight one.
- `weight`: position between 0 and 1.

Returns: the blended value.

### Menu_GetPackEntry

```c
void *Menu_GetPackEntry(s32 key);
```

Gives one clip entry of the track resource.

Behavior:

- Reads the entry from the track resource without copying.

Parameters:

- `key`: clip key.

Returns: the entry.

### Menu_GetTrackEyeHoldFlag

```c
s32 Menu_GetTrackEyeHoldFlag(s32 key);
```

Tells whether the eye of a clip holds still.

Behavior:

- Reads the flag from the clip data only.

Parameters:

- `key`: clip key.

Returns: the hold flag of the clip.

### Menu_GetTrackTargetHoldFlag

```c
s32 Menu_GetTrackTargetHoldFlag(s32 key);
```

Tells whether the target of a clip holds still.

Behavior:

- Reads the flag from the clip data only.

Parameters:

- `key`: clip key.

Returns: the hold flag of the clip.

### Menu_GetTrackTargetClip

```c
void *Menu_GetTrackTargetClip(s32 key);
```

Gives the target section of a track clip.

Behavior:

- Reads the section from the track resource without copying.

Parameters:

- `key`: clip key.

Returns: the target section.

### CTrackResource_AccessResourceSection

```c
void CTrackResource_AccessResourceSection(void);
```

Touches the fourth section of the track resource.

Behavior:

- Looks the section up and discards it, and changes nothing.

### Menu_IsTrackRequestItem

```c
int Menu_IsTrackRequestItem(CMenuItem *rec);
```

Tells whether a directory entry is a track request item.

Behavior:

- Expects subtype 5 for kind 1, 4 for kind 9 and 3 for kind 10, and answers zero for every other kind.

Parameters:

- `rec`: directory entry.

Returns: one when the subtype is the one its kind requires, otherwise zero.

---

## Related

- Uses: [menu_item_views](../../Include/Menu/menu_item_views.md), [pak_directory_views](../../Include/Menu/pak_directory_views.md), [teammenu](../../Include/Menu/teammenu.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
