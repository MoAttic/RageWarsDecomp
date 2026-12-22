#ifndef COMMON_MENU_INITIALIZEOPTIONSSCENE_H
#define COMMON_MENU_INITIALIZEOPTIONSSCENE_H
#include "types.h"
#include "Common/level_actor.h"






struct ScreenMenuFinishTabOptionsTransition;
struct ScreenMenuFinishTabOptionsTransition {
    char pad0[0x1C];
    s32 choice;
    char pad20[0x60 - 0x20];
    s32 mode;
    s32 arena;
};

struct LevelActor;
#include "Menu/optionscene.h"
#endif
