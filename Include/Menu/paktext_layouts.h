#ifndef MENU_PAKTEXT_LAYOUTS_H
#define MENU_PAKTEXT_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_DE))
typedef struct { char pad0[0x14]; char **text; } RightAlignedNameLabelView;
typedef struct { char pad0[0x14]; char **text; } NoteTypeLabelView;
#endif
#if (defined(VERSION_EU) || defined(VERSION_EU_X))
typedef struct { u8 pad0[0x14]; char **text; } PakRangeTextEu;
#endif
#endif
