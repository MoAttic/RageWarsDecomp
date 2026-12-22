#ifndef FRONTEND_PAKPROFILE_FRONTEND_DISPATCHPAKPROFILEEVENT_H
#define FRONTEND_PAKPROFILE_FRONTEND_DISPATCHPAKPROFILEEVENT_H
extern s32 Frontend_DestroyPakProfileScreen(void);
extern int Frontend_ResetNameRepeatOnEvent(int element, int eventId, unsigned int message, int arg);
extern s32 Frontend_ReturnProfileEventZero(void);

extern s32 Frontend_HandlePakProfileInput(s32 a,s32 b,u32 event,s32 key);
#endif
