#ifndef MENU_PAK_SAVE_SNAPSHOT_H
#define MENU_PAK_SAVE_SNAPSHOT_H
#include "types.h"
#include "Snapshot/snapshot_checkstatusprompt.h"
struct SaveSnapshot;
/**
 * The 0x70 byte player block of a snapshot, and the notes on how the snapshot is laid out.
 * The Controller Pak game snapshot Snapshot_CreateSaveSnapshot fills: a header, the 0x70-byte player block,
 * the 0x584-byte world copy and a 4-byte name. g_worldSnapshotNoteBytes bytes of note data follow it, so a saved
 * snapshot note is g_worldSnapshotNoteBytes + sizeof(SaveSnapshot) bytes (Snapshot_SaveSnapshotAndClose, Snapshot_CheckControllerPak).
 * @behavior Holds the saved game state of a snapshot, its sizes, view, player block, world copy and name, which the pak menus write to and read from a note.
 */
typedef struct Copy70 { s32 words[28]; } Copy70;
/**
 * The 0x584 byte world block of a snapshot.
 * @behavior Holds the world state copied into a saved snapshot.
 */
typedef struct Copy584 { s32 words[353]; } Copy584;
/**
 * The Controller Pak game snapshot, a header, the player block, the world copy and a name.
 * @behavior Holds one saved game state that Snapshot_CreateSaveSnapshot fills and the note browser restores.
 */
typedef struct SaveSnapshot {
    s32 size;
    s32 dataSize;
    f32 view[4];
    Copy70 player;
    Copy584 world;
    u8 name[4];
} SaveSnapshot;
/**
 * The checksum word that follows a snapshot and its note data.
 * @behavior Holds the checksum the pak menus store after the note bytes of a saved snapshot.
 */
typedef struct SaveSnapshotTrailer {
    s32 checksum;
} SaveSnapshotTrailer;
/* The snapshot being saved;Snapshot_SaveSnapshotAndClose and the pak menu exits clear it. */
extern struct SaveSnapshot *g_pakSaveSnapshot;
#endif
