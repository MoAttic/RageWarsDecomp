#ifndef UI_TSMOS_SCREENS_SCENARIOSETUPSCREEN_LAYOUTS_H
#define UI_TSMOS_SCREENS_SCENARIOSETUPSCREEN_LAYOUTS_H
#include "types.h"

typedef struct PreviewScreen {
    char pad0[0x20];
    char view[0xE0 - 0x20];
    void *window;
    char padE4[0x32C - 0xE4];
    s32 model;
} PreviewScreen;
#endif
