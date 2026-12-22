#ifndef UI_SMP_SLIDER_H
#define UI_SMP_SLIDER_H
#include "types.h"
struct Scroll;
struct MenuSliderWidget;
extern void SmpSlider_IncrementSliderItem(struct Scroll *scroll);
extern void SmpSlider_DecrementSliderItem(struct Scroll *scroll);
extern s32 SmpSlider_GetSliderItem(s32 *record);
#endif
