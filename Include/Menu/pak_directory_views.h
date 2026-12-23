#ifndef MENU_PAK_DIRECTORY_VIEWS_H
#define MENU_PAK_DIRECTORY_VIEWS_H
#include "types.h"
#include "Common/note_state.h"
/**
 * Partial view of a pak directory entry with its kind byte at offset 0x11 and its subtype after it.
 * @behavior Tells the pak browser what kind of note a directory entry holds.
 */
struct PakDirectoryEntryKindView {
    char pad[0x11];
    unsigned char kind;
    unsigned char subtype;
};
/**
 * An opaque 0x68 byte pak device record.
 * @behavior Reserves the space of one controller pak device that the pak code passes around as one block.
 */
struct Device {
    s8 pad0[0x68];
};
/**
 * A pak directory with its free note count and its 16 note states.
 * @behavior Lists the notes on a controller pak and how many more fit, which the pak browser reads to show the directory.
 */
struct PakDirectory {
    s32 free;
    NoteState notes[16];
};
#endif
