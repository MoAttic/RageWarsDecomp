#ifndef MENU_TRACK_ANGLES_H
#define MENU_TRACK_ANGLES_H
#include "types.h"
#include "Common/vector4f.h"

extern void Menu_TriggerTrackEvent(int event);

extern void Menu_ProcessTrackItemEvents(void);

extern CVector3 Menu_GetTrackStartEye(void);

extern void *Menu_GetTrackClip(s32);

extern void Track_RequestCameraRefresh(void);

extern CVector3 Menu_GetTrackStartTarget(void);

extern f32 Menu_GetTrackDuration(void);

extern s32 Menu_GetTrackClipCount(void);

extern void *Menu_GetTrackCues(void);

#endif
