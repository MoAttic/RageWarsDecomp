#ifndef SMP_SMP_FLICKER_H
#define SMP_SMP_FLICKER_H
#include "types.h"
struct FlickerUpdateState;
struct FlickerRestoreView;
struct MenuResourceWidget;
extern void SmpFlicker_StartFlicker(struct FlickerUpdateState *object, s32 count);
#include "Common/animation.h"
#endif
