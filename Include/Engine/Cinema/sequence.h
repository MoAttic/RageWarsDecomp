#ifndef ENGINE_CINEMA_SEQUENCE_H
#define ENGINE_CINEMA_SEQUENCE_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/track_requesttrackbykey.h"
extern void CCinema_ResetSequenceContext(void);
extern void CCinema_EnterSequenceScene(void);
extern s32 CCinema_ProcessPendingTrack(void);
extern void CCinema_UpdateSequence(void);
extern void CCinema_DrawMessages(void);
extern s32 CCinema_RequestTrackWithCallbacks(s32 requestId, ContextCallback requestContextCallback, VoidCallback completionCallback);
#endif
