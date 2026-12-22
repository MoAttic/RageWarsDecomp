#ifndef CONTROL_CONTROL_CYCLEACTORSNAPSHOTMODE_H
#define CONTROL_CONTROL_CYCLEACTORSNAPSHOTMODE_H
#include "Common/packed_callback_symbols.h"
#include "Common/snapshot_actor.h"
struct SampledEffectCurveState;
struct ControllerProfile;
extern void Control_SetControllerMode(s32 a);
extern s32 Control_GetSnapshotActorId(void);
extern void Control_InitializeCurvePlayer(unsigned int *record, unsigned int value);
extern float Control_SampleEffectCurve(struct SampledEffectCurveState *p);
extern int Control_IsNavDown(struct ControllerProfile *controllerProfile);
extern int Control_IsNavUp(struct ControllerProfile *controllerProfile);
#endif
