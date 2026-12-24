#include "../../../Sdk/Include/LIBC.H"
#include "Menu/pak_directory_views.h"
#include "Common/pakqueuestate.h"
#include "Common/cache_allocateresource.h"
#include "Menu/menu.h"
#include "Ui/ui_address_symbols.h"
#include "Engine/defs.h"
#include "Common/resourcelockstate.h"
#include "Menu/Pak/Note/note_readnoteinfo_symbols.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/Cinema/cinema.h"
#include "types.h"
#include "Menu/Pak/note.h"
#include "Engine/cache_allocateresourceat.h"
#include "Menu/Pak/Note/pak_allocaterenderbuffers_symbols.h"
#include "Common/pak_profile_load.h"
#include "Ovlgame/render_buffer_resources.h"
#include "Menu/Pak/note.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Cache/cache_allocateresourceat.h"

/**
 * Gives the file system record of a controller port.
 * @param ch Controller port, 0 to 3, not checked.
 * @return Address of g_controllerPakFileSystems[ch].
 * @behavior Computes an address only.
 */
static inline void *pak27_noteCreateandwritenote(s32 ch) {return &g_controllerPakFileSystems[ch];}


/**
 * Converts an ASCII file name to the pak character codes the file system stores.
 * @param dst Receives n codes.
 * @param src Name to encode, at least n bytes. It is uppercased in place.
 * @param n Number of bytes to convert; no terminator is honoured.
 * @behavior Uppercases each source byte and writes its index in g_controllerPakFilenameAlphabet to dst, or 0 when
 * it is not among the 66 entries.
 */
static inline void Note_EncodeUppercaseFilename_noteCreateandwritenote(u8 *dst, u8 *src, s32 n) {
    s32 i;
    s32 j;

    for (i = 0; i < n; i++) {
        src[i] = XPlus_UppercaseCharacter(src[i]);
        for (j = 0; j < 66; j++) {
            if (src[i] == g_controllerPakFilenameAlphabet[j]) {
                dst[i] = j;
                break;
            }
        }
        if (j == 66) {
            dst[i] = 0;
        }
    }
}

/**
 * Reloads the cached note table and free space of one controller port from its mounted Controller Pak.
 * @param ch Controller port, 0 to 3. The pak MUST have been mounted and the controller lock held.
 * @return The result of the free space query: 0 on success, otherwise the SDK pak error code. Per note errors are
 * not reported.
 * @behavior Reads all 16 file states into g_controllerPakNoteLists[ch], retrying once on an error other than
 * "invalid". Invalid slots get size, codes and the first name and extension bytes zeroed. Stores the free byte
 * count when the query succeeds.
 * @hazard Only the note loop checks for a null g_controllerPakNoteLists; the free space store does not.
 */
s32 Note_RefreshNotes(s32 ch) {
    s32 i;
    s32 result;
    s32 free;

    if (g_controllerPakNoteLists != 0) {
        for (i = 0; i < 16; i++) {
            result = osPfsFileState(&g_controllerPakFileSystems[ch], i, &g_controllerPakNoteLists[ch].notes[i]);
            if (result != 0 && result != 5) {
                result = osPfsFileState(&g_controllerPakFileSystems[ch], i, &g_controllerPakNoteLists[ch].notes[i]);
            }
            if (result == 5) {
                g_controllerPakNoteLists[ch].notes[i].file_size = 0;
                g_controllerPakNoteLists[ch].notes[i].game_code = 0;
                g_controllerPakNoteLists[ch].notes[i].company_code = 0;
                g_controllerPakNoteLists[ch].notes[i].ext_name[0] = 0;
                g_controllerPakNoteLists[ch].notes[i].game_name[0] = 0;
            }
        }
    }
    result = osPfsFreeBlocks(&g_controllerPakFileSystems[ch], &free);
    if (result == 0) {
        g_controllerPakNoteLists[ch].free = free;
    }
    return result;
}

/**
 * Mounts the Controller Pak of a port and records the outcome, reloading its note table on success.
 * @param ch Controller port, 0 to 3. The controller lock MUST be held and the controller status read.
 * @return 1 when the cached status ends as 0 or -4 (damaged ID), otherwise 0, including when no controller answers.
 * @behavior Writes g_controllerPakChannelStatuses[ch]: -2 no controller or no pak, -3 controller or device error,
 * -4 damaged ID, 0 mounted. A successful mount also sets the channel state to 3 and runs Note_RefreshNotes, a
 * refresh failure giving -4. Errors other than no pak are retried up to 4 attempts.
 * @note An SDK result that is not listed leaves the previous cached status in place.
 */
s32 Note_UpdateStatus(s32 ch) {
    s32 tries;
    s32 result;
    void *pfs;
    OSPfs *base;
    if(g_controllerReadStatusBytes[ch*4] != 0) {
        g_controllerPakChannelStatuses[ch]=-2;
        return 0;
    }
    tries=0;
    do {
        pfs=pak27_noteCreateandwritenote(ch);
        result=osPfsInitPak(g_controllerSiMessageQueue,pfs,ch);
        switch(result) {
        case 0: case 2:
            g_controllerPakChannelStatuses[ch]=-5;
            break;
        case 1:
            g_controllerPakChannelStatuses[ch]=-2;
            break;
        case 4: case 11:
            g_controllerPakChannelStatuses[ch]=-3;
            break;
        case 10:
            g_controllerPakChannelStatuses[ch]=-4;
            break;
        }
        if(g_controllerPakChannelStatuses[ch]==-5) {
            goto refresh_ready_notes;
        }
        if(g_controllerPakChannelStatuses[ch]==-2) break;
        tries++;
    } while(tries<4);
    goto status_result;
refresh_ready_notes:
    {
        g_controllerPakChannelStates[ch]=3;
        if(Note_RefreshNotes(ch)!=0) g_controllerPakChannelStatuses[ch]=-4;
        else g_controllerPakChannelStatuses[ch]=0;
    }
status_result:
    return g_controllerPakChannelStatuses[ch]==0 || g_controllerPakChannelStatuses[ch]==-4;
}

/**
 * Detects what accessory each of the four controller ports holds and records it.
 * @behavior Under the controller lock, reads controller states and sets g_controllerPakFrontendState to 2. For each
 * port, records whether a Rumble Pak initialises (state 2). Otherwise mounts a Controller Pak with
 * Note_UpdateStatus, giving state 3 on success and 1 on failure.
 */
void Note_ProbeAllChannels(void) {
    s32 channel;
    s32 present;
    PakRecord *record;
    Control_AcquireControllerLock(1);
    Control_ReadControllerStates();
    g_controllerPakFrontendState = 2;
    for (channel = 0; channel < 4; channel++) {
        record = &g_controllerPakChannelRecords[channel];
        if (g_controllerReadStatusBytes[channel * 4] != 0) {
            present = 0;
            record->present = 0;
        } else {
            record->present = osMotorInit(g_controllerSiMessageQueue, record->pak, channel) == 0;
            present = record->present;
        }
        if (present) g_controllerPakChannelStates[channel] = 2;
        else if (Note_UpdateStatus(channel) != 0) g_controllerPakChannelStates[channel] = 3;
        else g_controllerPakChannelStates[channel] = 1;
    }
    Control_ReleasePakLock();
}


/**
 * Creates a new note on a mounted Controller Pak and writes its contents.
 * @param ch Controller port, 0 to 3.
 * @param size Data size in bytes, rounded up to a multiple of 256.
 * @param data Source data; MUST be readable for the rounded size.
 * @param game_name ASCII note name; 16 bytes are read and uppercased in place.
 * @param file_no Receives the file number; valid only on success.
 * @param ext_name ASCII extension; 4 bytes are read and uppercased in place.
 * @param company Two character company code.
 * @param code Four character game code.
 * @return 0 on success, -2 when the port is not ready, -1 when creation or writing fails, otherwise the cached
 * nonzero pak status.
 * @behavior Under the controller lock, allocates the file and writes it, deleting it if the write fails, then
 * remounts the pak with Note_UpdateStatus.
 * @hazard Names shorter than 16 or 4 bytes are still read in full, so the buffers MUST be that large and writable.
 */
s32 Note_CreateAndWriteNote(s32 ch, s32 size, void *data, u8 *game_name, s32 *file_no, u8 *ext_name,
                  u8 *company, u8 *code) {
    s32 result;
    u8 name[16];
    u8 ext[4];
    u16 company_code;
    u32 game_code;
    OSPfs *pfs;
    s32 offset;

    if (g_controllerPakChannelStates[ch] != 3) {
        return -2;
    }
    ((void (*)(s32))Control_AcquireControllerLock)(1);
    Control_ReadControllerStates();
    result = g_controllerPakChannelStatuses[ch];
    g_controllerPakFrontendState = 2;
    if (result == 0) {
        Note_EncodeUppercaseFilename_noteCreateandwritenote(ext, ext_name, 4);
        size = (size + 0xFF) & ~0xFF;
        Libc_CopyBytes(name, game_name, 16);
        Note_EncodeUppercaseFilename_noteCreateandwritenote(name, game_name, 16);
        pfs = &g_controllerPakFileSystems[ch];
        company_code = (company[0] << 8) | company[1];
        game_code = (code[0] << 24) | (code[1] << 16) | (code[2] << 8) | code[3];
        result = osPfsAllocateFile(pfs, company_code, game_code, name, ext, size, file_no);
        if (result != 0) {
            result = -1;
        }
        offset = 0;
        if (result == 0) {
            result = Pfs_ReadWriteFile(pfs, *file_no, 1, offset, size, data);
            if (result != 0) {
                osPfsDeleteFile(pfs, company_code, game_code, name, ext);
                result = -1;
            }
        }
        Note_UpdateStatus(ch);
    }
    Control_ReleasePakLock();
    return result;
}

const char g_pakPakStateNoteName[16] = "Mempak pakstate";

const char g_pakReadScratchNoteName[22] = "Mempak read temp data";

/* The string occupies 23 bytes. Keep its following retained byte in the
 * same object's storage: us 800DB9AF=53, eu-x 800E853F=7c,
 * de 800DCCFF=70, us-rev1 800E0D2F=6c. These are not string characters. */
#if defined(VERSION_EU)
const char s_mempakWriteTempDataText[23] = "Mempak write temp data\000";
#endif
#if defined(VERSION_US)
const char s_mempakWriteTempDataText[24] = "Mempak write temp data\000S";
#endif
#if defined(VERSION_EU_X)
const char s_mempakWriteTempDataText[24] = "Mempak write temp data\000|";
#endif
#if defined(VERSION_DE)
const char s_mempakWriteTempDataText[24] = "Mempak write temp data\000p";
#endif
#if defined(VERSION_US_REV1)
const char g_pakWriteScratchNoteName[24] = "Mempak write temp data\000l";
#endif

const char s_bufferText[9] = "Z-Buffer";

const char g_displayBufferText[15] = "Display Buffer";

const char s_colorAndDepthBuffersText[31] = "color frame buffers + z buffer";

const char g_displayListsText[14] = "display lists";

const char s_fifoText[5] = "fifo";

/* Eleven-byte text and the same object's retained final byte, when present:
 * eu-x 800E859F=38, de 800DCD5F=63, us-rev1 800E0D8F=40. */
#if defined(VERSION_EU_X)
const char g_audioHeapText[12] = "audio heap\0008";
#elif defined(VERSION_DE)
const char g_audioHeapText[12] = "audio heap\000c";
#elif defined(VERSION_US_REV1)
const char g_audioHeapText[12] = "audio heap\000@";
#else
const char g_audioHeapText[11] = "audio heap";
#endif

s32 g_controllerPakFilenameLeadingZeroWords[3] = {
    0, 0, 0,
};
u8 g_controllerPakFilenameAlphabet[] = {
    0x00, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x20, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x38, 0x39, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56,
    0x57, 0x58, 0x59, 0x5A, 0x21, 0x22, 0x23, 0x27, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x3A, 0x3D, 0x3F, 0x40,
#if defined(VERSION_DE)
    0x00, 0x6D,
#endif
#if defined(VERSION_EU)
    0x00, 0x20,
#endif
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
    0x00, 0x12,
#endif
#if defined(VERSION_US)
    0x00, 0x5F,
#endif
};
/* bytes live in the preceding array */
s32 g_controllerPakFilenameAlphabetCountWord[1] = {
    2,
};
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
s32 g_controllerPakFilenameAlphabetLimitWords[3] = {
    11264, 512, 1,
};
#endif
#if defined(VERSION_EU)
s32 k_gControllerpakfilenamealphabetFragment[3] = {
    11264, 512, 2865184,
};
#endif
#if defined(VERSION_DE) || defined(VERSION_US)
s32 k_GControllerpakfilenamealphabetEncodedWords[3] = {
    11264, 512, 0,
};
#endif
s32 g_controllerPakFilenameAlphabetTrailingWords[8] = {
    0, 0, 0, 0, 0, 0,
    -1, 0,
};

/**
 * Decodes pak character codes into a trimmed, terminated string.
 * @param src Pak codes, n bytes.
 * @param dst Receives n bytes of text.
 * @param n Buffer size including the terminator; MUST be at least 1.
 * @behavior Clears dst, maps codes below 66 through g_controllerPakFilenameAlphabet and others to '~', turns zero
 * codes before the first nonzero one into spaces, trims trailing spaces and nulls and forces dst[n - 1] to 0.
 */
static inline void Pak_DecodeNoteName_noteReadnoteinfo(u8 *src, u8 *dst, s32 n) {
    s32 i;
    u8 *p;
    s32 started;

    for (i = n - 1, p = dst + i; i >= 0; i--) {
        *p-- = 0;
    }
    started = 0;
    for (i = 0; i < n; i++) {
        if (src[i] < 66) {
            if (src[i] == 0 && !started) {
                dst[i] = ' ';
            } else {
                dst[i] = g_controllerPakFilenameAlphabet[src[i]];
                started = 1;
            }
        } else {
            dst[i] = '~';
        }
    }
    for (i = n - 1; i >= 0; i--) {
        if (dst[i] != ' ' && dst[i] != 0) {
            break;
        }
        dst[i] = 0;
    }
    dst[n - 1] = 0;
}

/**
 * Reads the start of a note into a caller buffer by way of a temporary page sized block.
 * @param ch Controller port, 0 to 3.
 * @param file_no Note file number, 0 to 15.
 * @param dst Receives size bytes.
 * @param size Bytes wanted; the pak read is rounded up to a multiple of 256.
 * @return 0 on success, -2 when the port is not ready, -1 when the read fails, otherwise the cached nonzero pak
 * status.
 * @behavior May set the resource activity state to 1, allocates a scratch resource, reads under the controller
 * lock, then compacts the cache and releases the block.
 * @hazard The scratch allocation is dereferenced before it is checked for null.
 */
static inline s32 Note_ReadFileIntoBuffer_noteReadnoteinfo(s32 ch, s32 file_no, void *dst, s32 size) {
    s32 result;
    s32 blocks;
    struct CacheResourceNode *handle;
    void *buf;

    blocks = (size + 0xFF) & ~0xFF;
    if (g_controllerPakChannelStates[ch] != 3) {
        return -2;
    }
    if (Cache_GetResourceActivityState() == 0) {
        Cache_SetResourceActivityState(1);
    }
    handle = Cache_AllocateResource(0, blocks, 35, g_pakReadScratchNoteName);
    buf = handle->data;
    ((void (*)(s32))Control_AcquireControllerLock)(1);
    Control_ReadControllerStates();
    result = g_controllerPakChannelStatuses[ch];
    g_controllerPakFrontendState = 2;
    if (result == 0) {
        if ((result = Pfs_ReadWriteFile(&g_controllerPakFileSystems[ch], file_no, 0, 0, blocks, buf)) != 0) {
            result = -1;
        }
        if (result == 0) {
            Libc_CopyBytes(dst, buf, size);
        }
    }
    Control_ReleasePakLock();
    Cache_DrainAndCompactResources(0);
    if (handle != 0) {
        Cache_ReleaseResource(0, handle);
    }
    return result;
}

/**
 * Returns the descriptive fields of one note from the cached note table.
 * @param ch Controller port, 0 to 3.
 * @param index Note slot, 0 to 15, not checked.
 * @param exists Receives 1 when the slot holds a note, else 0.
 * @param name Receives the decoded game name. MUST hold at least 17 bytes.
 * @param ext Receives the decoded extension, at most 3 characters. MUST hold 4 bytes.
 * @param size Receives the size in 256 byte pages.
 * @param company Receives the 2 byte company code and terminator (3 bytes).
 * @param code Receives the 4 byte game code and terminator (5 bytes).
 * @return 0, or -2 when the port is not ready.
 * @behavior Reads cached data only. For an empty slot only *exists is written.
 * @bug The name decode writes 17 bytes. Callers in this codebase that pass a 16 byte buffer, including
 * Note_FindFreeNoteExtension, are overrun by one zero byte.
 */
s32 Note_ReadNoteInfo(s32 ch, s32 index, s32 *exists, u8 *name, u8 *ext, s32 *size, u8 *company,
                  u8 *code) {
    if (g_controllerPakChannelStates[ch] != 3) {
        return -2;
    }
    if (g_controllerPakNoteLists[ch].notes[index].file_size == 0) {
        *exists = 0;
    } else {
        *exists = 1;
    *size = g_controllerPakNoteLists[ch].notes[index].file_size >> 8;
    Libc_CopyBytes(company, &g_controllerPakNoteLists[ch].notes[index].company_code, 2);
    Libc_CopyBytes(code, &g_controllerPakNoteLists[ch].notes[index].game_code, 4);
    Pak_DecodeNoteName_noteReadnoteinfo(g_controllerPakNoteLists[ch].notes[index].game_name, name, 17);
    Pak_DecodeNoteName_noteReadnoteinfo(g_controllerPakNoteLists[ch].notes[index].ext_name, ext, 4);
    code[4] = 0;
    company[2] = 0;
    }
    return 0;
}

/**
 * Deletes the note in one slot of a mounted Controller Pak.
 * @param ch Controller port, 0 to 3.
 * @param index Note slot, 0 to 15, not checked.
 * @return 0 on success, -2 when the port is not ready, -1 when the delete fails, otherwise the cached nonzero pak
 * status.
 * @behavior Under the controller lock, deletes the file identified by the cached codes, name and extension of the
 * slot, then remounts the pak and reloads the table.
 */
s32 Note_DeleteNote(s32 ch, s32 index) {

    s32 result;

    if (g_controllerPakChannelStates[ch] != 3) {
        return -2;
    }
    ((void (*)(s32))Control_AcquireControllerLock)(1);
    Control_ReadControllerStates();
    result = g_controllerPakChannelStatuses[ch];
    g_controllerPakFrontendState = 2;
    if (result == 0) {
        result = osPfsDeleteFile(&g_controllerPakFileSystems[ch], g_controllerPakNoteLists[ch].notes[index].company_code,
                               g_controllerPakNoteLists[ch].notes[index].game_code,
                               g_controllerPakNoteLists[ch].notes[index].game_name,
                               g_controllerPakNoteLists[ch].notes[index].ext_name);
        if (result != 0) {
            result = -1;
        }
        Note_UpdateStatus(ch);
    }
    Control_ReleasePakLock();
    return result;
}

/**
 * Writes data as a new note under this game's company code and verifies it by reading it back.
 * @param ch Controller port, 0 to 3.
 * @param size Data size in bytes.
 * @param data Data to save; MUST be readable up to size rounded up to 256.
 * @param name ASCII note name, 16 bytes, uppercased in place.
 * @param ext ASCII extension, 4 bytes, uppercased in place.
 * @param code Four character game code.
 * @return -2 when the port is not ready, otherwise the last result of Note_CreateAndWriteNote.
 * @behavior Allocates a temporary buffer and makes up to 4 attempts: create and write, read back, compare the first
 * size bytes, and delete the note on a mismatch. Releases the buffer. The pak's note table is refreshed by each
 * write and delete.
 * @bug A verify failure is not reported: if every attempt mismatches, or the delete fails, the return value is
 * still 0.
 * @hazard The buffer allocation is not checked for null.
 */
s32 Note_SaveNote(s32 ch, s32 size, void *data, u8 *name, u8 *ext, u8 *code) {
    s32 result;
    s32 file_no;
    struct CacheResourceNode *handle;
    void *buf;
    s32 blocks;
    s32 tries;

    blocks = (size + 0xFF) & ~0xFF;
    if (g_controllerPakChannelStates[ch] != 3) {
        return -2;
    }
    handle = Cache_AllocateResource(0, blocks, 35, g_pakWriteScratchNoteName);
    buf = handle->data;
    for (tries = 0; tries < 4; tries++) {
        result = Note_CreateAndWriteNote(ch, size, data, name, &file_no, ext, RW_LOCALIZED_TEXT(g_pakCompanyCodeFixed, g_pakCompanyCodes, g_pakCompanyCodes, g_languageIndex), code);
        if (result != 0) {
            break;
        }
        if (Note_ReadFileIntoBuffer_noteReadnoteinfo(ch, file_no, buf, blocks) == 0 && Defs_CompareMemory(buf, data, size) == 0) {
            break;
        }
        if (Note_DeleteNote(ch, file_no) != 0) {
            break;
        }
    }
    Cache_DrainAndCompactResources(0);
    if (handle != 0) {
        Cache_ReleaseResource(0, handle);
    }
    return result;
}

/**
 * Points at the encoded game name of a note in the cached table.
 * @param channel Controller port, 0 to 3.
 * @param note Note slot, 0 to 15, not checked.
 * @param gameName Receives the address of the name; unchanged when the port is not ready.
 * @return 0, or -2 when the port is not ready.
 * @behavior Reads cached data only.
 */
static inline s32 Pak_PeekNoteGameName_noteReadnoteinfo(s32 channel, s32 note, u8 **gameName) {
    if (g_controllerPakChannelStates[channel] != 3) {
        return -2;
    }
    *gameName = g_controllerPakNoteLists[channel].notes[note].game_name;
    return 0;
}

/**
 * Searches the cached note table of a port for a note with the given decoded name.
 * @param name Terminated text to match.
 * @param channel Controller port, 0 to 3.
 * @param noteIndex Receives the first matching slot; MAY be null. Unchanged when nothing matches.
 * @return 1 when a note matches, otherwise 0.
 * @behavior Decodes the first 15 characters of each of the 16 slot names and compares them exactly.
 * @hazard The port MUST be ready: the lookup error is ignored and an uninitialized pointer would be decoded.
 */
s32 Note_FindNoteByName(void *name, s32 channel, s32 *noteIndex) {
    u8 decodedName[16];
    u8 *encodedName;
    s32 note;

    for (note = 0; note < 16; note++) {
        Pak_PeekNoteGameName_noteReadnoteinfo(channel, note, &encodedName);
        Pak_DecodeNoteName_noteReadnoteinfo(encodedName, decodedName, 16);
        if (XPlus_CompareStrings(decodedName, name) == 0) {
            if (noteIndex != NULL) {
                *noteIndex = note;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * Creates the buffer that caches the note tables and free space of all four ports.
 * @behavior Allocates a 2064 byte resource, stores it in g_controllerPakProbeResource and its data in
 * g_controllerPakNoteLists, zeroes it and sets g_controllerPakProbeActive.
 * @note A second call without Note_FreeScratchBuffer leaks the first buffer. The allocation is not checked for
 * null.
 */
void Note_AllocateScratchBuffer(void) {
    struct CacheResourceNode *block;
    s32 buffer;

    block = Cache_AllocateResource(0, 2064, 35, &g_pakPakStateNoteName);
    buffer = block->data;
    g_controllerPakProbeResource = (s32 *)block;
    g_controllerPakNoteLists = buffer;
    XPlus_FillMemory((void *)buffer, 0, 2064);
    g_controllerPakProbeActive = 1;
}

/**
 * Releases the note table cache.
 * @behavior Compacts the resource cache. When a buffer exists, releases it and clears its handle and
 * g_controllerPakNoteLists. Always clears g_controllerPakProbeActive, so it is safe without a buffer.
 */
void Note_FreeScratchBuffer(void) {
    Cache_DrainAndCompactResources(0);
    if (g_controllerPakProbeResource) {
        Cache_ReleaseResource(0, g_controllerPakProbeResource);
        g_controllerPakProbeResource = 0;
        g_controllerPakNoteLists = 0;
    }
    g_controllerPakProbeActive = 0;
}

/**
 * Detects what accessory one controller port holds and records the result.
 * @param kind Controller port, 0 to 3, not checked.
 * @behavior Under the controller lock, reads controller states and sets g_controllerPakFrontendState to 2. Sets the
 * port's channel state to 2 when a Rumble Pak initialises, otherwise to 3 when Note_UpdateStatus mounts a
 * Controller Pak (which also reloads its note table), else 1.
 */
void Note_ProbeStatus(s32 kind)
{
    PakRecord *cur;
    s32 ready;

    ((void (*)(s32))Control_AcquireControllerLock)(1);
    Control_ReadControllerStates();
    g_controllerPakFrontendState = 2;

    cur = g_controllerPakChannelRecords + kind;
    if (g_controllerReadStatusBytes[kind * 4] != 0) {
        cur->present = 0;
        ready = 0;
    } else {
        cur->present = osMotorInit(g_controllerSiMessageQueue, cur->pak, kind) == 0;
        ready = cur->present;
    }

    if (ready != 0) {
        g_controllerPakChannelStates[kind] = 2;
    } else if (Note_UpdateStatus(kind) != 0) {
        g_controllerPakChannelStates[kind] = 3;
    } else {
        g_controllerPakChannelStates[kind] = 1;
    }
    Control_ReleasePakLock();
}

/**
 * Gives the cached Controller Pak status of a port.
 * @param index Controller port, 0 to 3, not checked.
 * @return -2 when the channel state is not 3, otherwise the cached status (0 mounted, -2 no pak, -3 device error,
 * -4 damaged ID).
 * @behavior Reads cached state only; the pak is not accessed.
 */
s32 Note_GetStatus(s32 index) {
    if (g_controllerPakChannelStates[index] != 3) {
        return -2;
    }
    return g_controllerPakChannelStatuses[index];
}

/**
 * Tells whether the last probe found a Rumble Pak on a port.
 * @param index Controller port, 0 to 3, not checked.
 * @return 1 when the channel state is 2 (Rumble Pak), otherwise 0.
 * @behavior Reads cached state only.
 * @note A port holding a usable Controller Pak (state 3) returns 0.
 */
s32 Note_IsChannelReady(s32 index) {
    return g_controllerPakChannelStates[index] == 2;
}

/**
 * Reads the start of a note from a mounted Controller Pak into a buffer.
 * @param slot Controller port, 0 to 3.
 * @param noteIndex Note file number, 0 to 15.
 * @param destination Address of the destination, at least length bytes.
 * @param length Bytes wanted; the pak read is rounded up to a multiple of 256.
 * @return 0 on success, -2 when the port is not ready, -1 when the read fails, otherwise the cached nonzero pak
 * status.
 * @behavior May set the resource activity state to 1, reads whole pages into a scratch resource under the
 * controller lock, copies length bytes on success, then compacts the cache and releases the block.
 * @hazard The scratch allocation is dereferenced before it is checked for null.
 */
s32 Note_ReadNoteData(s32 slot, s32 noteIndex, s32 destination, s32 length)
{
  s32 size;
  struct CacheResourceNode *buf;
  s32 zero;
  s32 one;
  s32 addr;
  s32 result;
  size = (length + 0xFF) & (~0xFF);
  one = 1;
  zero = 0;
  if (g_controllerPakChannelStates[slot] != 3)
  {
    return -2;
  }
  if (Cache_GetResourceActivityState() == 0)
  {
    Cache_SetResourceActivityState(one);
  }
  buf = Cache_AllocateResource(0, size, 35, g_pakReadScratchNoteName);
  addr = (s32)buf->data;
  ((void (*)(s32))Control_AcquireControllerLock)(1);
  Control_ReadControllerStates();
  result = g_controllerPakChannelStatuses[slot];
  g_controllerPakFrontendState = 2;
  if (result == 0)
  {
    result = Pfs_ReadWriteFile(&g_controllerPakFileSystems[slot], noteIndex, zero, zero, size, addr);
    if (result != zero)
    {
      result = -1;
    }
    if (result == 0)
    {
      Libc_CopyBytes(destination, addr, length);
    }
  }
  Control_ReleasePakLock();
  Cache_DrainAndCompactResources(zero);
  if (buf != ((void *) 0))
  {
    Cache_ReleaseResource(0, buf);
  }
  return result;
}

/**
 * Counts the unused note slots of a pak.
 * @param ch Controller port, 0 to 3.
 * @param count Receives the number of cached slots with zero size; 0 when the status is not 0. Unchanged on -2.
 * @return -2 when the port is not ready, otherwise the cached pak status.
 * @behavior Reads cached data only.
 */
s32 Note_CountFreeNotes(s32 ch, s32 *count) {
    s32 i;

    if (g_controllerPakChannelStates[ch] != 3) {
        return -2;
    }
    *count = 0;
    if (g_controllerPakChannelStatuses[ch] == 0) {
        for (i = 0; i < 16; i++) {
            if (g_controllerPakNoteLists[ch].notes[i].file_size == 0) {
                (*count)++;
            }
        }
    }
    return g_controllerPakChannelStatuses[ch];
}

/**
 * Reports the free space of a pak in 256 byte pages.
 * @param slot Controller port, 0 to 3.
 * @param score Receives the free page count, or 0 when the status is not 0. Unchanged on -2.
 * @return -2 when the port is not ready, otherwise the cached pak status.
 * @behavior Reads cached data only.
 */
int Note_GetFreePages(int slot, int *score) {
    if (g_controllerPakChannelStates[slot] != 3) {
        return -2;
    }
    if (g_controllerPakChannelStatuses[slot] == 0) {
        *score = g_controllerPakNoteLists[slot].free / 256;
    } else {
        *score = 0;
    }
    return g_controllerPakChannelStatuses[slot];
}

/**
 * Repairs a pak's ID area only when the cached status says it is damaged.
 * @param channel Controller port, 0 to 3.
 * @return -2 when the port is not ready. For status -4, 0 on success or -1 on failure; otherwise the unchanged
 * cached status.
 * @behavior Under the controller lock, reads controller states and sets g_controllerPakFrontendState to 2; for
 * status -4 runs the SDK ID repair and remounts the pak.
 */
s32 Note_RepairIdIfNeeded(s32 channel) {
    s32 channelOffset;
    s32 result;
    channelOffset = channel * 4;
    if (g_controllerPakChannelStates[channel] != 3) {
        return -2;
    }
    ((void (*)(s32))Control_AcquireControllerLock)(1);
    Control_ReadControllerStates();
    result = g_controllerPakChannelStatuses[channel];
    g_controllerPakFrontendState = 2;
    if (result == -4) {
        result = osPfsRepairId(&g_controllerPakFileSystems[channel]);
        if (result != 0) {
            result = -1;
        }
        Note_UpdateStatus(channel);
    }
    Control_ReleasePakLock();
    return result;
}

/**
 * Repairs a pak's ID area regardless of its cached status.
 * @param channel Controller port, 0 to 3.
 * @return 0 on success, -1 on failure, -2 when the port is not ready.
 * @behavior Under the controller lock, sets g_controllerPakFrontendState to 2, runs the SDK ID repair on the pak
 * and remounts it.
 */
s32 Note_RepairId(s32 channel) {
    s32 result;
    if (g_controllerPakChannelStates[channel] != 3) {
        return -2;
    }
    ((void (*)(s32))Control_AcquireControllerLock)(1);
    Control_ReadControllerStates();
    g_controllerPakFrontendState = 2;
    result = osPfsRepairId(&g_controllerPakFileSystems[channel]);
    if (result != 0) {
        result = -1;
    }
    Note_UpdateStatus(channel);
    Control_ReleasePakLock();
    return result;
}

/**
 * Gives the encoded game name of a note slot.
 * @param index Controller port, 0 to 3.
 * @param entry Note slot, 0 to 15, not checked.
 * @param out Receives a pointer to the 16 pak codes (not terminated ASCII); unchanged on -2.
 * @return 0, or -2 when the port is not ready.
 * @behavior Returns a pointer into the cached note table, which the next reload overwrites.
 */
s32 Note_GetNoteGameName(s32 index, s32 entry, char **out) {
    if (g_controllerPakChannelStates[index] != 3) {
        return -2;
    }
    *out = g_controllerPakNoteLists[index].notes[entry].game_name;
    return 0;
}

/**
 * Gives the encoded extension of a note slot.
 * @param index Controller port, 0 to 3.
 * @param entry Note slot, 0 to 15, not checked.
 * @param out Receives a pointer to the 4 pak codes; unchanged on -2.
 * @return 0, or -2 when the port is not ready.
 * @behavior Returns a pointer into the cached note table, which the next reload overwrites.
 */
s32 Note_GetNoteExtension(s32 index, s32 entry, char **out) {
    if (g_controllerPakChannelStates[index] != 3) {
        return -2;
    }
    *out = g_controllerPakNoteLists[index].notes[entry].ext_name;
    return 0;
}

/**
 * Gives the size of a note in 256 byte pages.
 * @param index Controller port, 0 to 3.
 * @param entry Note slot, 0 to 15, not checked.
 * @param out Receives the page count, rounded up; unchanged on -2.
 * @return 0, or -2 when the port is not ready.
 * @behavior Reads cached data only.
 */
s32 Note_GetNotePageCount(s32 index, s32 entry, s32 *out) {
    if (g_controllerPakChannelStates[index] != 3) {
        return -2;
    }
    *out = Note_BytesToPakPages(g_controllerPakNoteLists[index].notes[entry].file_size);
    return 0;
}

/**
 * Picks a single letter extension, A to P, that no note on the pak already starts with.
 * @param ch Controller port, 0 to 3.
 * @param ext Buffer of at least 4 bytes; used as scratch and receives the letter.
 * @return 0 on success, -1 when all 16 letters are taken or a note read fails, -2 when the port is not ready.
 * @behavior Scans the cached extensions of all 16 slots, of any game, then writes the first unused letter followed
 * by three zeros. When all are taken, ext is left holding 'Q'.
 * @note A non letter first character is not filtered; the shift count wraps at 32, so some such characters mark an
 * unrelated letter as used.
 */
s32 Note_FindFreeNoteExtension(s32 ch, u8 *ext) {
    char companyCode[8];
    char gameCode[8];
    char gameName[16];
    s32 exists;
    s32 size;
    s32 used;
    s32 i;

    used = 0;
    if (g_controllerPakChannelStates[ch] != 3) {
        return -2;
    }
    for (i = 0; i < 16; i++) {
        if (Note_ReadNoteInfo(ch, i, &exists, gameName, ext, &size, companyCode, gameCode) != 0) {
            return -1;
        }
        if (exists != 0) {
            used |= 1 << (ext[0] - 'A');
        }
    }
    ext[0] = 'A';
    ext[1] = 0;
    ext[2] = 0;
    ext[3] = 0;
    for (i = 0; i < 16 && (used & (1 << i) & 0xFFFF); i++) {
        ext[0]++;
    }
    if (i >= 16) {
        return -1;
    }
    return 0;
}

/**
 * Tells whether a mounted pak reports a damaged ID area.
 * @param index Controller port, 0 to 3, not checked.
 * @return 1 when the channel state is 3 and the cached status is -4, otherwise 0.
 * @behavior Reads cached state only.
 */
s32 Note_NeedsIdRepair(s32 index) {
    if (g_controllerPakChannelStates[index] != 3) {
        return 0;
    }
    return g_controllerPakChannelStatuses[index] == -4;
}

/**
 * Checks whether a Rumble Pak answers on a controller port.
 * @param channel Controller port, 0 to 3, not checked.
 * @return 1 when motor initialisation succeeds, otherwise 0, including when the port's controller status byte is
 * nonzero.
 * @behavior Stores the result in the port's record in g_controllerPakChannelRecords, initialising its motor handle.
 * The channel state table is not updated.
 * @note Takes no controller lock itself; the caller SHOULD ensure SI access is safe.
 */
s32 Note_ProbeAccessoryPresence(s32 channel) {
    PakRecord *record = &g_controllerPakChannelRecords[channel];
    s32 result;

    if (g_controllerReadStatusBytes[channel * 4] == 0) {
        record->present = osMotorInit(g_controllerSiMessageQueue, record->pak, channel) == 0;
        result = record->present;
    } else {
        record->present = 0;
        result = 0;
    }
    return result;
}

/**
 * Decodes pak character codes into a trimmed, terminated string.
 * @param encodedText Pak codes, characterCount bytes.
 * @param noteText Receives characterCount bytes.
 * @param characterCount Buffer size including the terminator; MUST be at least 1.
 * @behavior Clears the output, maps codes below 66 through g_controllerPakFilenameAlphabet and others to '~', turns
 * zero codes before the first nonzero one into spaces, trims trailing spaces and nulls and forces the last byte to
 * 0.
 */
void Note_DecodeNoteText(const char *encodedText, u8 *noteText, s32 characterCount) {
    s32 i;
    s32 started;

    for (i = 0; i < characterCount; i++) {
        noteText[i] = 0;
    }

    started = 0;
    for (i = started; i < characterCount; i++, encodedText++) {
        if (*(const u8 *)encodedText < 66) {
            if (*(const u8 *)encodedText == 0 && !started) {
                noteText[i] = ' ';
            } else {
                noteText[i] = g_controllerPakFilenameAlphabet[*(const u8 *)encodedText];
                started = 1;
            }
        } else {
            noteText[i] = '~';
        }
    }

    for (i = characterCount - 1; i >= 0; i--) {
        if (noteText[i] != ' ' && noteText[i] != 0) {
            break;
        }
        noteText[i] = 0;
    }
    noteText[characterCount - 1] = 0;
}

/**
 * Converts ASCII text into pak character codes.
 * @param text Text of at least characterCount bytes. It is uppercased in place.
 * @param encodedText Receives characterCount codes.
 * @param characterCount Number of bytes to convert; no terminator is honoured. Values of 0 or less do nothing.
 * @behavior Writes each character's index in the pak alphabet, or 0 when it has none.
 */
void Note_EncodeNoteText(u8 *text, s8 *encodedText, s32 characterCount) {
    s32 i;
    s8 *encodedCursor;
    s32 j;
    u8 *textCursor;
    int alphabetSize;

    i = 0;
    if (characterCount > 0) {
        alphabetSize = 66;
        encodedCursor = encodedText;
        textCursor = text;
        do {
            *textCursor = XPlus_UppercaseCharacter(*textCursor);
            for (j = 0; j < 66; j += 1) {
                if (*textCursor == g_controllerPakFilenameAlphabet[j]) {
                    *encodedCursor = (s8)j;
                    break;
                }
            }
            if (j == alphabetSize) {
                *encodedCursor = 0;
            }
            encodedCursor += 1;
            i += 1;
            textCursor += 1;
        } while (i < characterCount);
    }
}

/**
 * Checks decoded note text for '~', the stand in for characters that cannot be shown.
 * @param text Bytes to scan; MUST be readable for count + 1 bytes.
 * @param count Index of the last byte to scan; MUST NOT be negative.
 * @return 1 when a '~' is found, otherwise 0.
 * @behavior Scans count + 1 bytes without stopping at a terminator.
 */
s32 Note_ContainsInvalidNameByte(u8 *text, s32 count) {
    do {
        if (*text++ == '~') {
            return 1;
        }
    } while (--count != -1);
    return 0;
}

/**
 * Converts a byte count to whole 256 byte pak pages.
 * @param bytes Size in bytes.
 * @return The size rounded up to pages.
 * @behavior Pure computation.
 * @note Sizes within 255 of the 32 bit maximum wrap around.
 */
u32 Note_BytesToPakPages(u32 bytes) {
    return (bytes + 0xFF) >> 8;
}

/**
 * Computes the standard reflected CRC-32 (polynomial 0xEDB88320) used to check saved data.
 * @param data Bytes to checksum.
 * @param byteCount Number of bytes.
 * @param initialCrc Starting value, or the previous result when continuing over consecutive blocks.
 * @return The checksum.
 * @behavior Builds a 256 word table on the stack on every call, then processes the data. No global side effects.
 */
u32 Note_Crc32(const void *data, u32 byteCount, u32 initialCrc) {
    u32 table[256];
    u32 i;
    u32 j;
    u32 value;
    u32 shifted;
    const u8 *cursor = (const u8 *)data;
    const u8 *end;

    for (i = 0; i < 256; i++) {
        value = i;
        for (j = 0; j < 8; j++) {
            shifted = value >> 1;
            if (value & 1) {
                shifted ^= 0xEDB88320U;
            }
            value = shifted;
        }
        table[i] = value;
    }

    end = cursor + byteCount;
    initialCrc = ~initialCrc;
    while (cursor < end) {
        initialCrc = table[(initialCrc ^ *cursor++) & 0xFF] ^ ((initialCrc >> 8) & 0xFFFFFF);
    }
    return ~initialCrc;
}

/**
 * Tells whether the note table cache has been allocated.
 * @return g_controllerPakProbeActive: 1 after allocation, 0 after release.
 * @behavior Reads the flag only.
 */
s32 Note_HasScratchBuffer(void) {
    return g_controllerPakProbeActive;
}

typedef struct CacheResourceNode Handle;
/**
 * Claims and publishes the frame, depth, display list, RSP FIFO and audio buffers, sized by the installed RAM.
 * @param record Render buffer record; its handles MUST be valid or null.
 * @return Always 1.
 * @behavior Releases and clears the record's resources. With 6 MB or more, sets three frame buffers and places them
 * and the Z buffer near the top of RAM; otherwise places the configured count plus a depth buffer below 4 MB.
 * Zeroes them, allocates the other buffers, updates the render, display list, FIFO and audio globals and marks the
 * record ready.
 * @hazard No allocation is checked for null before its data is used.
 */
int Note_AllocateRenderBuffers(struct RenderBufferResources *record) {
    u32 megabyte = 0x100000;
    u32 bufferBytes;
    u32 memoryEnd;
    Handle *zBuffer;
    Handle *frameBuffers;
    Handle *buffers;
    u32 i;
    s32 j;
    s32 k;

    if (record->displayLists != NULL) {
        Cache_ReleaseResource(NULL, record->displayLists);
    }
    if (record->fifo != NULL) {
        Cache_ReleaseResource(NULL, record->fifo);
    }
    if (record->zBuffer != NULL) {
        Cache_ReleaseResource(NULL, record->zBuffer);
    }
    if (record->audioHeap != NULL) {
        Cache_ReleaseResource(NULL, record->audioHeap);
    }
    for (j = 0; j < 3; j++) {
        if (record->frameBuffers[j] != NULL) {
            Cache_ReleaseResource(NULL, record->frameBuffers[j]);
        }
    }
    record->ready = 0;
    record->displayLists = NULL;
    record->fifo = NULL;
    record->zBuffer = NULL;
    record->audioHeap = NULL;
    for (k = 2; k >= 0; k--) {
        record->frameBuffers[k] = NULL;
    }

    if (Defs_GetMemorySize() >= 6 * megabyte) {
        bufferBytes = 345600;
        memoryEnd = Defs_GetMemorySize() | 0x80000000U;
        g_renderFrameBufferCount = 3;
        zBuffer = Cache_AllocateResourceAt(NULL, memoryEnd - megabyte, 345600, s_bufferText);
        frameBuffers = Cache_AllocateResourceAt(NULL, memoryEnd - 2 * megabyte, g_renderFrameBufferCount * bufferBytes,
                                                s_displayBufferText);
        XPlus_FillMemory(frameBuffers->data, 0, 1036800);
        XPlus_FillMemory(zBuffer->data, 0, 345600);
        record->zBuffer = zBuffer;
        record->frameBuffers[0] = frameBuffers;
        g_depthImageBuffer = record->zBuffer->data;
        for (i = 0; i < g_renderFrameBufferCount; i++) {
            g_colorImageBuffers[i] = (u8 *)frameBuffers->data + i * bufferBytes;
        }
    } else {
        bufferBytes = 126144;
        memoryEnd = 0x80400000U; /* Cached address immediately above base N64 RDRAM. */
        buffers = Cache_AllocateResourceAt(NULL, memoryEnd - (g_renderFrameBufferCount + 1) * bufferBytes,
                                           (g_renderFrameBufferCount + 1) * bufferBytes, s_colorFramesAndZBufferText);
        record->frameBuffers[0] = buffers;
        for (i = 0; i < g_renderFrameBufferCount; i++) {
            g_colorImageBuffers[i] = (u8 *)buffers->data + bufferBytes * i;
        }
        g_depthImageBuffer = (u8 *)buffers->data + bufferBytes * i;
    }
    for (i = 0; i < g_renderFrameBufferCount; i++) {
        XPlus_FillMemory(g_colorImageBuffers[i], 0, bufferBytes);
    }
    XPlus_FillMemory(g_depthImageBuffer, 0, bufferBytes);

    record->displayLists = Cache_AllocateResource(0, (g_primaryDisplayListCapacity + g_secondaryDisplayListCapacity) * 2 * sizeof(Gfx), 35, s_displayListsText);
    record->fifo = Cache_AllocateResource(0, 0x8000, 35, s_fifoText);
    record->audioHeap = Cache_AllocateResource(0, 0x22000, 35, s_audioHeapText);
    g_graphicsMicrocodeTextSize = 0x8000;
    g_audioContextHeapBytes = 0x22000;
    g_primaryDisplayListBufferZero = record->displayLists->data;
    g_secondaryDisplayListBufferZero = g_primaryDisplayListBufferZero + g_primaryDisplayListCapacity;
    g_primaryDisplayListBufferAlternate = g_secondaryDisplayListBufferZero + g_secondaryDisplayListCapacity;
    g_secondaryDisplayListBufferAlternate = g_primaryDisplayListBufferAlternate + g_primaryDisplayListCapacity;
    g_graphicsMicrocodeDataSize = record->fifo->data;
    g_audioContextHeapBuffer = (u8 *)record->audioHeap->data;
    for (i = 0; i < g_renderFrameBufferCount; i++) {
    }
    record->ready = 1;
    return 1;
}

/**
 * Resets a render buffer record without releasing anything.
 * @param record Render buffer record.
 * @behavior Clears the ready flag and all resource handles.
 * @note Any resource still held is leaked; use Note_ReleaseRenderBuffers to free them.
 */
void Note_ClearRenderRecord(struct RenderBufferResources *record) {
    s32 i;
    record->ready = 0;
    record->displayLists = 0;
    record->fifo = 0;
    record->zBuffer = 0;
    record->audioHeap = 0;
    for (i = 2; i >= 0; i--) {
        record->frameBuffers[i] = 0;
    }
}
/**
 * Releases every resource held by a render buffer record.
 * @param record Render buffer record; its handles MUST be valid or null.
 * @behavior Releases each non null handle, then clears the handles and the ready flag. Global buffer pointers that
 * referred to them are left unchanged.
 */
void Note_ReleaseRenderBuffers(struct RenderBufferResources *record) {
    s32 j;
    s32 k;

    if (record->displayLists != NULL) {
        Cache_ReleaseResource(NULL, record->displayLists);
    }
    if (record->fifo != NULL) {
        Cache_ReleaseResource(NULL, record->fifo);
    }
    if (record->zBuffer != NULL) {
        Cache_ReleaseResource(NULL, record->zBuffer);
    }
    if (record->audioHeap != NULL) {
        Cache_ReleaseResource(NULL, record->audioHeap);
    }
    for (j = 0; j < 3; j++) {
        if (record->frameBuffers[j] != NULL) {
            Cache_ReleaseResource(NULL, record->frameBuffers[j]);
        }
    }
    record->ready = 0;
    record->displayLists = NULL;
    record->fifo = NULL;
    record->zBuffer = NULL;
    record->audioHeap = NULL;
    for (k = 2; k >= 0; k--) {
        record->frameBuffers[k] = NULL;
    }
}
