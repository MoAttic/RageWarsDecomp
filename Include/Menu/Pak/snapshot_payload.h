#ifndef MENU_PAK_SNAPSHOT_PAYLOAD_H
#define MENU_PAK_SNAPSHOT_PAYLOAD_H
#include "types.h"
#include "Menu/Pak/save_snapshot.h"
#include "Menu/pak_preview_views.h"

/**
 * A snapshot payload starts with its total length, the last word of which is the checksum, then the number of note bytes saved.
 * @behavior A reader MUST verify both before using the payload.
 */
typedef struct PakSnapshotHeader {
    /** Total payload length. @behavior MUST end with the stored checksum. */
    s32 length;
    /** Number of note bytes saved. @behavior MUST match the current game. */
    s32 noteBytes;
} PakSnapshotHeader;

/**
 * A saved snapshot up to its respawn health, printed beside a preview.
 * @behavior The pak menu MUST show the value as a number.
 */
struct PreviewTextValue {
    /** Snapshot size. @behavior MUST cover the saved block. */
    s32 size;
    /** Note data size. @behavior MUST match the current game. */
    s32 dataSize;
    /** Saved play time. @behavior MUST be restored with the game. */
    f32 view[4];
    /** Saved player state. @behavior MUST be restored with the player. */
    s32 state;
    /** Saved player health. @behavior MUST be restored with the player. */
    s32 health;
    /** Saved health fraction. @behavior MUST be restored with the health. */
    u16 healthFraction;
    /** Saved respawn health. @behavior The menu MUST print it. */
    s16 value;
};

/**
 * The block the Controller Pak menus work on, read as bytes, header, snapshot or preview.
 * @behavior Readers MUST choose the view that matches what was loaded.
 */
typedef union ControllerPakPayload {
    /** Raw payload bytes. @behavior Checksums MUST be computed over them. */
    u8 bytes[1];
    /** Length header view. @behavior MUST be checked first. */
    PakSnapshotHeader header;
    /** Saved game view. @behavior MUST be restored only after verification. */
    SaveSnapshot save;
    /** Preview view. @behavior Menu labels MUST read it without changing it. */
    struct PakPreview preview;
    /** Preview number view. @behavior Text formatters MUST read it without changing it. */
    struct PreviewTextValue previewText;
} ControllerPakPayload;

/* The payload being read or restored; cleared when the note browser closes or a save ends. */
extern ControllerPakPayload *g_controllerPakSnapshotPayload;
#endif
