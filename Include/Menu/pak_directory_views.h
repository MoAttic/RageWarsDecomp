#ifndef MENU_PAK_DIRECTORY_VIEWS_H
#define MENU_PAK_DIRECTORY_VIEWS_H
#include "types.h"
#include "Common/note_state.h"
typedef struct PakDirectory PakDirectory;
/**
 * A pak directory with its free note count and its 16 note states.
 * @behavior Lists the notes on a controller pak and how many more fit, which the pak browser reads to show the directory.
 */
struct PakDirectory {
    s32 free;
    NoteState notes[16];
};
#endif
