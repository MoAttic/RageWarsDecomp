#ifndef MENU_FLOATCONVERT_H
#define MENU_FLOATCONVERT_H
#include "types.h"
extern unsigned short Menu_GetFloatHighWord(float value);
extern f32 Menu_ExpandFloatHighWord(s32 value);
/* Decodes a float stored as its high 16 bits. */
#define RW_BITS_TO_FLOAT Menu_ExpandFloatHighWord
#endif
