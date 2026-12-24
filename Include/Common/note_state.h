#ifndef COMMON_NOTE_STATE_H
#define COMMON_NOTE_STATE_H
extern int g_controllerPakChannelStates[];
extern int g_controllerPakChannelStatuses[];
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"

struct SceneFrameItemReference;
/**
 * A 32 byte scene frame item reference.
 * @behavior Queues MUST move it as a whole.
 */
struct SceneFrameItemReference {
    /** Raw bytes of the reference. @behavior MUST be copied unchanged. */
    char data[32];
};

struct CMenuItem_t;

struct NoteState;
/**
 * Controller Pak directory fields of one note.
 * @behavior A note with a zero size MUST be treated as empty.
 */
struct NoteState {
    /** Size of the note in bytes. @behavior MUST be zero for an empty slot. */
    u32 file_size;
    /** Game code of the owner. @behavior MUST be passed back when the note is deleted. */
    u32 game_code;
    /** Company code of the owner. @behavior MUST be passed back when the note is deleted. */
    u16 company_code;
    /** Extension name in font codes. @behavior MUST be decoded before display. */
    char ext_name[4];
    /** Note name in font codes. @behavior MUST be decoded before display. */
    char game_name[16];
};

extern unsigned char * g_pakCompanyCodeFixed;
extern char *g_pakLegacySnapshotGameNameFixed; /* Controller Pak game code "NRWE" */

struct SceneFrameItemReference;

struct PakDirectory;

struct CMenuItem_t;

struct NoteState;
typedef struct NoteState NoteState;

struct PakDirectory;

#include "Menu/Pak/note.h"
#endif
