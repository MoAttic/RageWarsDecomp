#ifndef SMP_SMP_FLICKER_H
#define SMP_SMP_FLICKER_H
#include "types.h"
struct FlickerStartView;
struct FlickerActivityView;
struct FlickerRestoreView;
struct MenuResourceWidget;
extern void SmpFlicker_StartFlicker(struct FlickerStartView *object, s32 count);
#include "Common/animation.h"
#endif
