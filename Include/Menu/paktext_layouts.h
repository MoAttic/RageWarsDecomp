#ifndef MENU_PAKTEXT_LAYOUTS_H
#define MENU_PAKTEXT_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_DE))
/**
 * Partial view of a right aligned name label whose text list sits at offset 0x14.
 * @behavior Gives the German pak screen the strings of a right aligned name label.
 */
typedef struct { char pad0[0x14]; char **text; } RightAlignedNameLabelView;
/**
 * Partial view of a note type label whose text list sits at offset 0x14.
 * @behavior Gives the German pak screen the strings of a note type label.
 */
typedef struct { char pad0[0x14]; char **text; } NoteTypeLabelView;
#endif
#if (defined(VERSION_EU) || defined(VERSION_EU_X))
/**
 * Partial view of a pak range label of the European builds whose text list sits at offset 0x14.
 * @behavior Gives the European pak screens the strings of a range label.
 */
typedef struct { u8 pad0[0x14]; char **text; } PakRangeTextEu;
#endif
#endif
