<!-- cakeunbake:generated, do not edit by hand -->

[Prev](track.md) | [Up](../../Home.md) | [Next](unlocklist.md)

# track_angles

Source: `Include/Menu/track_angles.h`, `Source/Menu/track_angles.c`

## Data

### struct TrackAngleKindView

```c
struct TrackAngleKindView
```

No docblock yet.

## Functions

### Menu_ProcessTrackItemEvents

```c
void Menu_ProcessTrackItemEvents(void);
```

No docblock yet.

### TrackStartEye_trackAngles

```c
static inline CVector3 TrackStartEye_trackAngles(void);
```

No docblock yet.

### TrackStartTarget_trackAngles

```c
static inline CVector3 TrackStartTarget_trackAngles(void);
```

No docblock yet.

### Menu_GetTrackStartAngles

```c
CVector3 Menu_GetTrackStartAngles(void);
```

No docblock yet.

### Track_RequestCameraRefresh

```c
void Track_RequestCameraRefresh(void);
```

No docblock yet.

### Track_TestEventBit

```c
static inline int Track_TestEventBit(unsigned char *bits, int index);
```

No docblock yet.

### Track_SetEventBit

```c
static inline void Track_SetEventBit(unsigned char *bits, int index);
```

No docblock yet.

### Menu_TriggerTrackEvent

```c
void Menu_TriggerTrackEvent(int event);
```

No docblock yet.

### Menu_GetTrackStartEye

```c
CVector3 Menu_GetTrackStartEye(void);
```

No docblock yet.

### Menu_GetTrackStartTarget

```c
CVector3 Menu_GetTrackStartTarget(void);
```

No docblock yet.

### Menu_GetTrackDuration

```c
f32 Menu_GetTrackDuration(void);
```

No docblock yet.

### Menu_GetTrackClipCount

```c
s32 Menu_GetTrackClipCount(void);
```

No docblock yet.

### Menu_GetTrackClip

```c
void *Menu_GetTrackClip(s32 key);
```

No docblock yet.

### Menu_GetTrackCues

```c
void *Menu_GetTrackCues(void);
```

No docblock yet.

### CTrackResource_GetRecordPayload

```c
void *CTrackResource_GetRecordPayload(void *value);
```

Advance a byte pointer by eight bytes.

### Menu_TestBit

```c
u32 Menu_TestBit(u8 *actor, s32 index);
```

Return the selected bit from a packed byte array.

### Menu_AssignBit

```c
void Menu_AssignBit(u8 *actor, s32 n, s32 set);
```

No docblock yet.

### Menu_GetTrackSplineStorageSize

```c
s32 Menu_GetTrackSplineStorageSize(void *object);
```

No docblock yet.

### Menu_GetCinemaSequenceCount

```c
s32 Menu_GetCinemaSequenceCount(void);
```

No docblock yet.

### Menu_RequestTrackBundle

```c
int Menu_RequestTrackBundle(void);
```

No docblock yet.

### Menu_BlendCubic

```c
f32 Menu_BlendCubic(f32 from, f32 to, f32 t);
```

No docblock yet.

### Menu_BlendLinear

```c
f32 Menu_BlendLinear(f32 from, f32 to, f32 weight);
```

No docblock yet.

### Menu_GetPackEntry

```c
void *Menu_GetPackEntry(s32 key);
```

No docblock yet.

### Menu_GetTrackEyeHoldFlag

```c
s32 Menu_GetTrackEyeHoldFlag(s32 key);
```

No docblock yet.

### Menu_GetTrackTargetHoldFlag

```c
s32 Menu_GetTrackTargetHoldFlag(s32 key);
```

No docblock yet.

### Menu_GetTrackTargetClip

```c
void *Menu_GetTrackTargetClip(s32 key);
```

No docblock yet.

### CTrackResource_AccessResourceSection

```c
void CTrackResource_AccessResourceSection(void);
```

No docblock yet.

### Menu_IsTrackRequestItem

```c
int Menu_IsTrackRequestItem(PakDirectoryEntryKindView *rec);
```

No docblock yet.

---

## Related

- Uses: [menu_item_views](../../Include/Menu/menu_item_views.md), [pak_directory_views](../../Include/Menu/pak_directory_views.md), [teammenu](../../Include/Menu/teammenu.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [types](../../Include/types.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
