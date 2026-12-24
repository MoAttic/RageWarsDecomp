#ifndef MENU_COURSE_H
#define MENU_COURSE_H
#include "types.h"

/** The German course options screen state. */
typedef struct { s32 owner; void *list; void *w8[3]; void *w14; s32 sel; s32 joinedSlotCount; } CourseSelectionState;
extern s32 Menu_CreateGermanCourseOptions(s32 owner);
#endif
