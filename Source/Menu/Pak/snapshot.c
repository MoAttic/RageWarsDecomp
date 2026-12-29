#include "Menu/Pak/Snapshot/snapshot_handlemenuaction_symbols.h"
#include "../../../Sdk/Include/LIBC.H"
#include "Common/packed_callback_symbols.h"
#include "Engine/Cinema/cinema.h"
#include "Common/resourcelockstate.h"
#include "Common/cache_allocateresource.h"
#include "Common/pak_save_text.h"
#include "Common/pak_preview_selection.h"
#include "Menu/pak_load.h"
#include "Menu/menu.h"
#include "types.h"
#include "Menu/Pak/note.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Ui/XFiles/x_plus.h"
#include "Menu/Pak/Snapshot/snapshot_checkstatusprompt_symbols.h"
#include "Menu/Pak/note.h"
#include "Common/game_session.h"
#include "Menu/Pak/snapshot_payload.h"
#include "Engine/defs.h"
#include "Resmgr/resmgr_string_memory.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif
#include "Common/player_message_menu.h"
#include "Menu/pak_profile_prompt_views.h"
struct MenuBuildState;
#include "Ai/Player/player_getammocapacity.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Menu/Pak/profile.h"
#include "Menu/Pak/Snapshot/snapshot_restoresaveblock_symbols.h"
#include "Menu/Pak/Snapshot/snapshot_checkeuropeansaveavailability_symbols.h"
#include "Menu/built_menu.h"
#include "Cache/cache_allocateresourceat.h"
#include "Menu/Pak/snapshot.h"

const char g_pakSingleSaveBlockName[18] = "Single Save Block";

const char g_pakPaddedCountFormat[4] =
    "%3d\000";

#if !(defined(VERSION_US_REV1))
const char k_pakFormatIntBlankText[4] =
    "   \000";
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char g_pakChannelSnapshotDigitFormat[4] =
    "%1d";
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char g_pakTimerPreviewValueFormat[4] =
    "%2d";
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char s_snapshotDottedNumberFormat[14] =
    "%3d.%02d.%02d\000";
#endif

#if defined(VERSION_US_REV1)
const char k_pakFormatIntBlankText[4] =
    "   \000";
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
const char g_pakChannelDigitFormat[4] =
    "%1d\000";
#endif

#if defined(VERSION_DE) || defined(VERSION_US)
const char k_pakFormatIntDecimalText[4] =
    "%2d";
#endif

#if defined(VERSION_US_REV1)
const char k_pakFormatIntDecimalText[4] =
    "%2d";
#endif

#if defined(VERSION_DE) || defined(VERSION_US)
const char s_snapshotDottedNumberFormatCopy[14] =
    "%3d.%02d.%02d";
#endif

#if defined(VERSION_US_REV1)
const char g_pakFormatDottedTriple[14] =
    "%3d.%02d.%02d";
#endif

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
const char g_pakProfileRankScoreFormat[5] =
    "%04d";
#endif

#if defined(VERSION_DE) || defined(VERSION_US)
const char k_GDigitdotformatEncodedBytes[5] =
    "%1d.";
#endif

#if defined(VERSION_US)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_DE)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_US_REV1)
const char g_digitDotFormat[5] =
    "%1d.";
#endif

/* g_worldSnapshotNoteBytes is the noteCount member of the achievements results screen. The tail reads it through that member, which stops the compiler folding
 * its loads across the snapshot header stores; the two head reads are plain scalar loads. */

/* eu-x splits this function one word late (its leading lui sits in the
 * preceding data blob), so that version keeps the split asm. */
/**
 * Captures the current game into a freshly allocated Controller Pak snapshot buffer, ready to be checksummed and
 * written as a note.
 * @param player Player record (a Player *) whose 0x70-byte state block is saved; MUST be valid.
 * @behavior Releases the previous buffer behind g_pakSnapshotResourceHandle (draining the cache first), allocates
 * g_worldSnapshotNoteBytes + 1552 zeroed bytes, and sets g_pakSaveSnapshot and g_pakSnapshotResourceHandle. Fills
 * it with the player state, a copy of g_gameSettings, the four game clock fields, the size, g_world.noteCount and
 * that many bytes of g_worldSnapshotNoteData.
 * @hazard The allocation result is dereferenced without a null check.
 * @note The trailing checksum word is not written here; the caller stores it.
 */
void Snapshot_CreateSaveSnapshot(u8 *player) {
    s32 snapshotSize = g_worldSnapshotNoteBytes + 1552;
    s32 allocationSize;
    struct CacheResourceNode *snapshotHandle;
    SaveSnapshot *snapshot;
    if (g_pakSnapshotResourceHandle != 0) {
        Cache_DrainAndCompactResources(0);
        Cache_ReleaseResource(0, g_pakSnapshotResourceHandle);
    }
    allocationSize = g_worldSnapshotNoteBytes + 1552;
    snapshotHandle = Cache_AllocateResource(0, allocationSize, 51, g_pakSingleSaveBlockName);
    g_pakSaveSnapshot = snapshotHandle->data;
    g_pakSnapshotResourceHandle = snapshotHandle;
    XPlus_FillMemory(g_pakSaveSnapshot, 0, allocationSize);
    g_pakSaveSnapshot->player = *(Copy70 *)(&((Player *)player)->state);
    g_pakSaveSnapshot->world = *(Copy584 *)&g_gameSettings;
    snapshot = g_pakSaveSnapshot;
    snapshot->view[0] = g_playerViewRenderContext.game.counters.m_GameTimeFifteenth;
    snapshot->view[1] = g_playerViewRenderContext.game.counters.m_GameTimeSeconds;
    snapshot->view[2] = g_playerViewRenderContext.game.counters.m_GameTimeMinutes;
    snapshot->view[3] = g_playerViewRenderContext.game.counters.m_GameTimeHours;
    snapshot->size = snapshotSize;
    snapshot->dataSize = g_world.noteCount;
    Libc_CopyBytes(snapshot->name, g_worldSnapshotNoteData, g_world.noteCount);
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define PAK_CODE g_pakLegacySnapshotGameNames[g_languageIndex]
#define PAK_COMPANY g_pakCompanyCodes[g_languageIndex]
#define PAK_TITLE1 g_pakProfileGameNames[getSettings_snapshotCheckstatusprompt()->language]
#define PAK_TITLE2 g_pakSnapshotGameNames[getSettings_snapshotCheckstatusprompt()->language]
#else
#define PAK_CODE g_pakLegacySnapshotGameNameFixed
#define PAK_COMPANY g_pakCompanyCodeFixed
#define PAK_TITLE1 g_pakProfileGameNameFixed
#define PAK_TITLE2 g_pakSnapshotGameNameFixed
#endif

/* Inlined into each title lookup: the loop pass merges the two address loads into one hoisted register,
 * which then outranks the loop-hoisted length constants 4 and 2 (a local pointer loses that race). */
/**
 * Returns the address of the global game settings, used to read the language index when picking localised note
 * names.
 * @return &g_gameSettings.
 * @behavior No side effects.
 */
static __inline__ Shared_Game *getSettings_snapshotCheckstatusprompt(void) {
    return &g_gameSettings;
}

/**
 * Brightens the note rows of the pak browser that hold a save relevant to the current operation and dims all
 * others.
 * @param menu Pak menu; items 3 to 18 MUST be the 16 note rows, and owner MUST be valid when no scanned channel is
 * in use.
 * @behavior Uses g_introSelectedItem in scan mode, else the owner's port. Sets flag 0x01000000 on a row whose slot
 * holds a note that passes g_pakNoteTitleSelector and clears it otherwise. Selector 1 requires the profile note
 * name and 2 the snapshot note name, both with this game's game and company codes. Any other value accepts every
 * existing note. Empty or unreadable slots are cleared.
 */
void Snapshot_MarkSaveNotes(MenuBuildState *menu) {
    s32 ch;
    s32 i;
    s32 other;
    s32 result;
    s32 match;
    char ext[8];
    char company[8];
    char code[8];
    char name[16];
    s32 exists;
    s32 size;

    if (g_pakUseScannedChannel != 0) {
        ch = g_introSelectedItem;
    } else {
        ch = menu->input->port;
    }
    for (i = 0; i < 16; i++) {
        result = Note_ReadNoteInfo(ch, i, &exists, name, ext, &size, company, code);
        other = 1;
        if (result == 0 && exists != 0) {
            switch (g_pakNoteTitleSelector) {
                case 1:
                    if (XPlus_StringLength(code) == 4 && XPlus_StringLength(company) == 2 &&
                        XPlus_CompareStrings(code, PAK_CODE) == 0 && XPlus_CompareStrings(company, PAK_COMPANY) == 0) {
                        match = 1;
                    } else {
                        match = 0;
                    }
                    if (XPlus_CompareStrings(name, PAK_TITLE1) == 0 && match != 0) {
                        other = 0;
                    }
                    break;
                case 2:
                    if (XPlus_StringLength(code) == 4 && XPlus_StringLength(company) == 2 &&
                        XPlus_CompareStrings(code, PAK_CODE) == 0 && XPlus_CompareStrings(company, PAK_COMPANY) == 0) {
                        match = 1;
                    } else {
                        match = 0;
                    }
                    if (XPlus_CompareStrings(name, PAK_TITLE2) == 0 && match != 0) {
                        other = 0;
                    }
                    break;
                case 0:
                default:
                    other = 0;
                    break;
            }
        }
        if (other) {
            menu->entries[i + 3].flags &= ~0x1000000;
        } else {
            menu->entries[i + 3].flags |= 0x1000000;
        }
    }
}

/**
 * Picks the dialog definition that names a controller port.
 * @param channel Address of the port number, 0 to 3; any other value selects the first port's entry. MUST be valid.
 * @return The g_pakControllerPortPrompts entry for the port.
 * @behavior No side effects.
 */
static __inline__ struct MenuBuildDefinition *pakPrompt_snapshotCheckstatusprompt(s32 *channel) {
    struct MenuBuildDefinition *result;
    switch (*channel) {
    case 0:
    default: result = &g_pakControllerPortPrompts[0]; break;
    case 1: result = &g_pakControllerPortPrompts[1]; break;
    case 2: result = &g_pakControllerPortPrompts[2]; break;
    case 3: result = &g_pakControllerPortPrompts[3]; break;
    }
    return result;
}

/**
 * Verifies that the pak on a port can be used for the current pak operation and raises the matching problem dialog
 * when it cannot.
 * @param menu Pak menu that supplies the player and controller for any dialog; MUST be valid.
 * @param channel Controller port, 0 to 3.
 * @param quiet Nonzero suppresses the dialog for a port without a Rumble Pak; the Rumble Pak and pak-changed
 * dialogs are still shown.
 * @return 0 when the flow has no follow-up prompt or the pak is healthy; -1 when the pak was swapped; otherwise the
 * pak status (-2 means no mounted pak). With quiet set and no Rumble Pak, the result is -2 or 0.
 * @behavior Always probes the port. A follow-up prompt is chosen from the save, load and scan flags; without one
 * nothing else happens. Otherwise it consumes the port's pak-change flag, may open a dialog on
 * g_playerViewRenderContext.dialogOwner, and sets g_pakMenuPromptAccepted for the Rumble Pak and problem dialogs.
 * @note A snapshot save (g_pakSaveMenuActiveDe set, g_pakProfileLoadMode_de clear) has no follow-up prompt, so this
 * returns 0 there.
 */
s32 Snapshot_CheckStatusPrompt(MenuBuildState *menu, s32 channel, s32 quiet)
{
    s32 result, busy, slot;
    struct MenuBuildDefinition *prompt, *sel;
    struct MenuBuildDefinition *message;
    Note_ProbeStatus(channel);
    result = Note_GetStatus(channel);
    sel = 0;
    if (g_pakSaveMenuActiveDe) {
        if (g_pakProfileLoadMode_de) {
            if (g_pakUseScannedChannel) slot = g_introSelectedItem;
            else slot = menu->input->port;
            sel = pakPrompt_snapshotCheckstatusprompt(&slot);
        }
    } else if (g_pakProfileLoadActive) {
        sel = g_controllerPakNotReadyDialogResource;
        if (g_pakProfileLoadMode_de) sel = g_pakStatusPromptAlternate;
    } else if (g_pakUseScannedChannel) sel = g_pakDialogPromptScannedChannel;
    prompt = sel;
    if (!prompt) return 0;
    busy = Control_TakePakChange(channel);
    if ((result == 0 || busy != 0) && result != -2) {
        if (busy) {
            Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakChangeBusyDialog, menu->player, menu->input, prompt);
            return -1;
        }
        return result;
    }
    if (Note_IsChannelReady(channel)) {
        g_pakMenuPromptAccepted = 1;
        if (g_pakUseScannedChannel) message = g_pakScannedChannelReadyMessage;
        else {
            if (g_pakSaveMenuActiveDe) message = g_pakDialogDamagedPak;
            else message = g_pakChannelReadyMessage_SnapshotCheckstatusprompt;
        }
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, message, menu->player, menu->input, prompt);
    } else if (!quiet) {
        g_pakMenuPromptAccepted = 1;
        if (Note_NeedsIdRepair(channel))
            Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakDialogIdRepair_SnapshotCheckeuropeansaveavailability, menu->player, menu->input, prompt);
        else Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakChannelNotReadyDialog_SnapshotCheckstatusprompt, menu->player, menu->input, prompt);
    } else if (result != -2) result = 0;
    return result;
}

/**
 * Menu entry point for saving the player's profile to the Controller Pak in the player's own port.
 * @param menu Pak menu; player, its profile and slot MUST be valid.
 * @behavior Sets the pak mode globals for a profile save. With g_pakPlayerMessagePending set it only opens the port
 * prompt. Otherwise it probes the port: a healthy pak gets the profile copied into g_pakControllerRecord and the
 * preview globals, checksummed, and the notes marked; a Rumble Pak, a damaged ID area or any other failure opens
 * the matching dialog and sets g_pakMenuPromptAccepted.
 */
void Snapshot_BeginProfileSave(MenuBuildState *menu) {
    Player *owner = menu->player;
    Player *player;
    PlayerSettings *profile;
    s32 channel;
    struct MenuBuildDefinition *prompt;
    s32 i;

    g_pakSaveMenuActiveDe = 1;
    g_pakNoteSelectProbesNote = 1;
    g_pakProfileLoadActive = 0;
    g_pakProfileLoadMode_de = 1;
    g_pakNoteTitleSelector = 0;
    g_pakMenuPromptAccepted = 0;
    g_pakUseScannedChannel = 0;
    channel = menu->input->port;
    player = owner;
    prompt = pakPrompt_snapshotCheckstatusprompt(&channel);
    if (g_pakPlayerMessagePending) {
        g_pakMenuPromptAccepted = 1;
        Menu_OpenDialog((char *)&((GameplayCamera *)menu->player->camera)->messageList, prompt, player, player->controllerProfile, 0);
        return;
    }
    if (g_pakUseScannedChannel) {
        Note_ProbeStatus(g_introSelectedItem);
    } else {
        Note_ProbeStatus(menu->input->port);
    }
    if (!Note_GetStatus(channel)) {
        profile = player->profile;
        g_controllerPakPreviewProfileFlags[0] = profile->character;
        g_pakControllerRecord.values[0] = profile->totalSuicide;
        g_pakProfileSavedFirstWord[0] = profile->totalDeaths;
        g_pakProfileSavedSecondWord[0] = profile->score;
        g_pakProfileSavedThirdWord[0] = profile->resultScore;
        g_controllerPakPreviewProfilePadAfterFlags = 0;
        g_controllerPakPreviewProfilePadMiddle = 0;
        g_controllerPakPreviewProfilePadBeforeName = 0;
        for (i = 0; i < 8; i++) {
            g_controllerPakPreviewProfileName[i] = profile->name[i];
        }
        g_pakControllerRecord.checksum = Note_Crc32(&g_pakControllerRecord, 20, 4);
        Snapshot_MarkSaveNotes(menu);
        return;
    }
    g_pakMenuPromptAccepted = 1;
    if (Note_IsChannelReady(channel)) {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakDialogDamagedPak, player, player->controllerProfile, prompt);
    } else if (Note_NeedsIdRepair(channel)) {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakDialogIdRepair_SnapshotCheckeuropeansaveavailability, player, player->controllerProfile, g_playerMenuDialogRomResource);
    } else {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakChannelNotReadyDialog_SnapshotCheckstatusprompt, player, player->controllerProfile, prompt);
    }
}
#undef PAK_CODE
#undef PAK_COMPANY
#undef PAK_TITLE1
#undef PAK_TITLE2

/**
 * Menu entry point for loading a player profile from the Controller Pak in the player's own port.
 * @param menu Pak menu; items[20], player and slot MUST be valid.
 * @behavior Sets the pak mode globals for a profile load and dims items[20]. With g_pakPlayerMessagePending set it
 * opens the pending status dialog. Otherwise it probes the port and either marks the profile notes or opens the
 * Rumble Pak, ID repair or not-ready dialog and sets g_pakMenuPromptAccepted.
 */
void Snapshot_BeginProfileLoad(MenuBuildState *menu) {
    s32 ch;

    g_pakSaveMenuActiveDe = 0;
    g_pakNoteSelectProbesNote = 0;
    g_pakProfileLoadActive = 1;
    g_pakProfileLoadMode_de = 1;
    g_pakNoteTitleSelector = 1;
    g_pakMenuPromptAccepted = 0;
    g_pakUseScannedChannel = 0;
    menu->entries[20].flags &= ~0x01000000;
    ch = menu->input->port;
    if (g_pakPlayerMessagePending != 0) {
        g_pakMenuPromptAccepted = 1;
        Menu_OpenDialog(MESSAGE_LIST_OF(menu->player->camera), g_pakStatusPromptAlternate, menu->player, menu->input, 0);
        return;
    }
    Note_ProbeStatus(ch);
    if (Note_GetStatus(ch) == 0) {
        Snapshot_MarkSaveNotes(menu);
        return;
    }
    g_pakMenuPromptAccepted = 1;
    if (Note_IsChannelReady(ch) != 0) {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakChannelReadyMessage_SnapshotCheckstatusprompt, menu->player, menu->input, g_pakStatusPromptAlternate);
    } else if (Note_NeedsIdRepair(ch) != 0) {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakDialogIdRepair_SnapshotCheckeuropeansaveavailability, menu->player, menu->input, g_pakProfileActionDialogResource);
    } else {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakChannelNotReadyDialog_SnapshotCheckstatusprompt, menu->player, menu->input, g_pakStatusPromptAlternate);
    }
}

/**
 * Tests whether any of the sixteen note slots of a pak has a given game name.
 * @param name Decoded game name to look for.
 * @param channel Controller port, 0 to 3; SHOULD have a mounted pak.
 * @return 1 when a slot's name matches, otherwise 0.
 * @behavior Decodes each slot name from the cached note table. Company and game codes are not checked.
 * @hazard When the channel is not mounted Note_GetNoteGameName leaves the name pointer unset, and it is decoded
 * anyway.
 */
static inline s32 Pak_HasNamedNote_snapshotCheckeuropeansaveavailability(char *name, s32 channel) {
    u8 text[16];
    char *note;
    s32 index;
    for (index = 0; index < 16; index++) {
        Note_GetNoteGameName(channel, index, &note);
        Note_DecodeNoteText(note, text, 16);
        if (XPlus_CompareStrings(text, name) == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * Rates the pak on a channel as a target for the availability scan: whether it can be used at once, or should be
 * remembered as the fallback.
 * @param menu Pak menu; not used.
 * @param ch Controller port to rate, 0 to 3.
 * @param bestCh Receives ch when this pak holds a game note or becomes the fallback.
 * @param bestScore In and out score; a note match stores 123, a fallback stores the pages a snapshot needs.
 * @return 1 when the pak holds a profile or snapshot note, or reads cleanly with a free slot and enough pages; 0
 * when it is full or a read fails.
 * @behavior Updates the two outputs only as described above and never opens a dialog.
 * @note The free space and free note queries use g_introSelectedItem, not ch; the caller in this unit passes that
 * same value.
 * @note Every full pak needs the same page count, so with a starting score of -1 only the first full pak becomes
 * the fallback.
 */
s32 Snapshot_EvaluateSaveChannel(void *menu, s32 ch, s32 *bestCh, s32 *bestScore) {
    s32 freeSpace;
    s32 noteCount;
    s32 found0;
    s32 found1;
    s32 result;
    s32 need;
    char *wanted;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    wanted = g_pakProfileGameNames[g_languageIndex];
#else
    wanted = g_pakProfileGameNameFixed;
#endif
    found0 = Pak_HasNamedNote_snapshotCheckeuropeansaveavailability(wanted, ch);
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    wanted = g_pakSnapshotGameNames[g_languageIndex];
#else
    wanted = g_pakSnapshotGameNameFixed;
#endif
    found1 = Pak_HasNamedNote_snapshotCheckeuropeansaveavailability(wanted, ch);
    if (found0 || found1) {
        *bestCh = ch;
        *bestScore = 123;
        return 1;
    }
    result = Note_GetFreePages(g_introSelectedItem, &freeSpace);
    if (result == 0) {
        result = Note_CountFreeNotes(g_introSelectedItem, &noteCount);
        if (result == 0) {
            need = Note_BytesToPakPages(g_worldSnapshotNoteBytes + 1552);
            if (noteCount == 0 || freeSpace < need) {
                if (*bestScore < need) {
                    *bestScore = need;
                    *bestCh = ch;
                }
                return 0;
            }
        }
    }
    return result == 0;
}

#if defined(VERSION_EU)
#define Snapshot_CheckControllerPak Snapshot_CheckEuropeanSaveAvailability
#endif
#if defined(VERSION_EU_X)
#define Snapshot_CheckControllerPak Snapshot_CheckLocalizedSaveAvailability
#endif
/* Per-version dialog scripts opened by Snapshot_CheckControllerPak. */
#if defined(VERSION_DE)
#define PAK_DIALOG_NO_CONTROLLER g_pakSnapshotNoControllerPromptDe
#define PAK_DIALOG_NO_PAK g_pakSnapshotNoPakPromptDe
#define PAK_DIALOG_LOW_SPACE g_pakSnapshotLowSpacePromptDe
#define PAK_DIALOG_FULL g_pakSnapshotCapacityPromptDe
#elif defined(VERSION_US)
#define PAK_DIALOG_NO_CONTROLLER g_pakSnapshotNoControllerPromptUs
#define PAK_DIALOG_NO_PAK g_pakSnapshotNoPakPromptUs
#define PAK_DIALOG_LOW_SPACE g_pakSnapshotLowSpacePromptUs
#define PAK_DIALOG_FULL g_pakSnapshotCapacityPromptUsRevision
#elif defined(VERSION_EU)
#define PAK_DIALOG_NO_CONTROLLER g_pakSnapshotNoControllerPromptEu
#define PAK_DIALOG_NO_PAK g_pakSnapshotNoPakPromptEu
#define PAK_DIALOG_LOW_SPACE g_pakSnapshotLowSpacePromptEu
#define PAK_DIALOG_FULL g_pakSnapshotCapacityPromptEu
#elif defined(VERSION_EU_X)
#define PAK_DIALOG_NO_CONTROLLER g_pakSnapshotNoControllerPromptEuX
#define PAK_DIALOG_NO_PAK g_pakSnapshotNoPakPromptEuX
#define PAK_DIALOG_LOW_SPACE g_pakSnapshotLowSpacePromptEuX
#define PAK_DIALOG_FULL g_pakSnapshotCapacityPromptEu
#else
#define PAK_DIALOG_NO_CONTROLLER g_pakSnapshotNoControllerPromptUsRevision
#define PAK_DIALOG_NO_PAK g_pakSnapshotNoPakPromptUsRevision
#define PAK_DIALOG_LOW_SPACE g_pakSnapshotLowSpacePromptUsRevision
#define PAK_DIALOG_FULL g_pakSnapshotCapacityPromptEuX
#endif
/* The game's two Controller Pak note names (PAL: per language). */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define PAK_NOTE_NAME_1 g_pakProfileGameNames[g_languageIndex]
#define PAK_NOTE_NAME_2 g_pakSnapshotGameNames[g_languageIndex]
#else
#define PAK_NOTE_NAME_1 g_pakProfileGameNameFixed
#define PAK_NOTE_NAME_2 g_pakSnapshotGameNameFixed
#endif
/**
 * Finds the next port, in cyclic order, that has a mounted pak.
 * @param currentChannel Port to start after, or -1 to start at port 0.
 * @return The first port whose status is not -2, or -1 when all four report -2.
 * @behavior Probes each port it examines, up to four.
 */
static inline s32 Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability(s32 currentChannel) {
    s32 channel = 0;
    s32 attempts;
    if (currentChannel != -1) {
        channel = currentChannel + 1;
        if (channel >= 4) {
            channel = 0;
        }
    }
    attempts = 0;
    do {
        Note_ProbeStatus(channel);
        if (Note_GetStatus(channel) != -2) {
            break;
        }
        channel++;
        if (channel >= 4) {
            channel = 0;
        }
        attempts++;
    } while (attempts < 4);
    if (attempts == 4) {
        channel = -1;
    }
    return channel;
}

/**
 * Runs the Controller Pak availability check: chooses a pak that already holds a game save or has room for one, and
 * warns the player otherwise.
 * @param menu Pak menu; player and slot MUST be valid.
 * @behavior Sets the scan mode globals and may change g_introSelectedItem. With no controller or no pak it opens
 * that dialog and clears g_pakUsable. A Start press or probe request only re-probes the current port; otherwise all
 * ports are rated. Without a game note, too few pages or no free slot opens a warning. Marks the notes if no prompt
 * was raised, then clears g_pakScanActive and latches Start.
 * @note Any error from the page or note count queries opens the ID repair dialog, whatever the error was.
 */
void Snapshot_CheckControllerPak(MenuBuildState *menu) {
    s32 firstChannel;
    s32 freeChannel;
    s32 freeBytes;
    s32 freeNotes;
    s32 error;
    s32 retries;
    s32 status;
    s32 hasNote1;
    s32 hasNote2;
    u32 minBytes;
    u32 maxBytes;

    g_pakSaveMenuActiveDe = 0;
    g_pakNoteSelectProbesNote = 1;
    g_pakProfileLoadActive = 0;
    g_pakProfileLoadMode_de = 0;
    g_pakNoteTitleSelector = 0;
    g_pakMenuPromptAccepted = 0;
    g_pakUseScannedChannel = 1;
    if (Control_AnyControllerConnected() == 0) {
        g_pakMenuPromptAccepted = 1;
        g_pakUsable = 0;
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, PAK_DIALOG_NO_CONTROLLER, menu->player, menu->input, 0);
        g_pakStartButtonLatched = 1;
        g_pakScanActive = 0;
        return;
    }
    if (g_introSelectedItem == -1) {
        g_introSelectedItem = Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability(-1);
        if (g_introSelectedItem == -1) {
            g_pakMenuPromptAccepted = 1;
            g_pakUsable = 0;
            Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, PAK_DIALOG_NO_PAK, menu->player, menu->input, 0);
            g_pakScanActive = 0;
            g_pakStartButtonLatched = 1;
            return;
        }
    }
    error = Note_NeedsIdRepair(g_introSelectedItem);
    if (error == 0) {
        SetN64_CommitSessionInputs((intptr_t) &g_gameSession);
        if ((menu->input->buttons & 0x1000) && (g_pakStartButtonLatched == 0)) {
            g_pakRequestLatched = 1;
            g_pakStartButtonLatched = 1;
        }
        g_pakStartButtonLatched = 1;
        if ((g_pakProbeRequested != 0) || (g_pakRequestLatched != 0)) {
            Note_ProbeStatus(g_introSelectedItem);
            if (Note_GetStatus(g_introSelectedItem) == -2) {
                g_pakMenuPromptAccepted = 1;
                g_pakUsable = 0;
                Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, PAK_DIALOG_NO_PAK, menu->player, menu->input, 0);
                g_pakScanActive = 0;
                g_pakStartButtonLatched = 1;
                return;
            }
            goto finish_availability;
        }
        status = 0;
        retries = 0;
        freeChannel = -1;
        firstChannel = g_introSelectedItem;
        do {
            if (g_introSelectedItem != -1) {
                status = Snapshot_EvaluateSaveChannel(menu, g_introSelectedItem, &firstChannel, &freeChannel);
                if (status != 0) {
                    break;
                }
            }
            g_introSelectedItem = Pak_ScanNextChannel_snapshotCheckeuropeansaveavailability(g_introSelectedItem);
        } while (++retries < 4);
        if (status == 0) {
            g_introSelectedItem = firstChannel;
            Note_ProbeStatus(firstChannel);
            if (Note_GetStatus(g_introSelectedItem) == -2) {
                g_pakMenuPromptAccepted = 1;
                g_pakUsable = 0;
                Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, PAK_DIALOG_NO_PAK, menu->player, menu->input, 0);
                g_pakScanActive = 0;
                g_pakStartButtonLatched = 1;
                return;
            }
        }
        hasNote1 = Pak_HasNamedNote_snapshotCheckeuropeansaveavailability(PAK_NOTE_NAME_1, g_introSelectedItem);
        hasNote2 = Pak_HasNamedNote_snapshotCheckeuropeansaveavailability(PAK_NOTE_NAME_2, g_introSelectedItem);
        if ((hasNote1 == 0) && (hasNote2 == 0)) {
            error = Note_GetFreePages(g_introSelectedItem, &freeBytes);
            if (error == 0) {
                error = Note_CountFreeNotes(g_introSelectedItem, &freeNotes);
                if (error == 0) {
                    maxBytes = Note_BytesToPakPages(g_worldSnapshotNoteBytes + sizeof(SaveSnapshot));
                    minBytes = Note_BytesToPakPages(24U);
                    if (freeNotes != 0) {
                        if (freeBytes >= (s32)minBytes && freeBytes < (s32)maxBytes) {
                            g_pakMenuPromptAccepted = 1;
                            g_pakRequestLatched = 1;
                            Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, PAK_DIALOG_LOW_SPACE, menu->player, menu->input, g_pakDialogPromptScannedChannel);
                        } else if (freeBytes < (s32)minBytes) {
                            g_pakMenuPromptAccepted = 1;
                            g_pakRequestLatched = 1;
                            Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, PAK_DIALOG_FULL, menu->player, menu->input, g_pakDialogPromptScannedChannel);
                        }
                    } else {
                        g_pakMenuPromptAccepted = 1;
                        g_pakRequestLatched = 1;
                        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, PAK_DIALOG_FULL, menu->player, menu->input, g_pakDialogPromptScannedChannel);
                    }
                }
            }
        } else {
            goto finish_availability;
        }
    }
    if (error != 0) {
        g_pakMenuPromptAccepted = 1;
        g_pakRequestLatched = 1;
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakDialogIdRepair_SnapshotCheckeuropeansaveavailability, menu->player, menu->input, g_pakDialogPromptScannedChannel);
    }
    finish_availability:

    if (g_pakMenuPromptAccepted == 0) {
        Snapshot_MarkSaveNotes(menu);
    }
    g_pakScanActive = 0;
    g_pakStartButtonLatched = 1;

}

/**
 * Selects the port a pak menu works on: the scanned port in scan mode, otherwise the menu owner's.
 * @param menu Pak menu; owner MUST be valid outside scan mode.
 * @param channel Receives the port number.
 * @behavior Writes only *channel.
 */
static __inline__ void pakGetChannel_snapshotCheckeuropeansaveavailability(MenuBuildState *menu, s32 *channel) {
    if (g_pakUseScannedChannel != 0) {
        *channel = g_introSelectedItem;
    } else {
        *channel = menu->input->port;
    }
}
/**
 * Stores a snapshot's checksum word after its note data, overlapping the snapshot's name field onwards.
 * @param offset Address of the snapshot buffer, passed as an integer.
 * @param value Checksum to store.
 * @behavior Writes one word at offset + offsetof(SaveSnapshot, name) + g_worldSnapshotNoteBytes. The buffer MUST be
 * at least g_worldSnapshotNoteBytes + 1552 bytes.
 */
static __inline__ void pakSetChecksum_snapshotCheckeuropeansaveavailability(s32 offset, s32 value) {
    ((SaveSnapshotTrailer *)(g_worldSnapshotNoteBytes + offset + offsetof(SaveSnapshot, name)))->checksum = value;
}
/**
 * Menu entry point for saving a game snapshot to the Controller Pak.
 * @param menu Pak menu; player, owner and slot MUST be valid.
 * @behavior Sets the pak mode globals for a snapshot save. With g_pakPlayerMessagePending set it only marks the
 * prompt accepted. Otherwise it probes the port: a healthy pak gets a new checksummed snapshot (seed 11) and marked
 * notes; a Rumble Pak or damaged ID area opens its dialog. Every failure sets g_pakMenuPromptAccepted.
 * @note Any other failure, including a missing pak, opens no dialog here.
 */
void Snapshot_BeginSnapshotSave(MenuBuildState *menu) {
    Player *owner = menu->player;
    Player *player;
    s32 channel;

    g_pakSaveMenuActiveDe = 1;
    g_pakNoteSelectProbesNote = 1;
    g_pakProfileLoadActive = 0;
    g_pakProfileLoadMode_de = 0;
    g_pakNoteTitleSelector = 0;
    g_pakMenuPromptAccepted = 0;
    g_pakUseScannedChannel = 0;
    pakGetChannel_snapshotCheckeuropeansaveavailability(menu, &channel);
    player = owner;
    if (g_pakPlayerMessagePending) {
        g_pakMenuPromptAccepted = 1;
        return;
    }
    if (g_pakUseScannedChannel) {
        Note_ProbeStatus(g_introSelectedItem);
    } else {
        Note_ProbeStatus(menu->input->port);
    }
    if (!Note_GetStatus(channel)) {
        Snapshot_CreateSaveSnapshot(player);
        pakSetChecksum_snapshotCheckeuropeansaveavailability((s32)g_pakSaveSnapshot, Note_Crc32(g_pakSaveSnapshot, g_worldSnapshotNoteBytes + 1548, 11));
        Snapshot_MarkSaveNotes(menu);
        return;
    }
    g_pakMenuPromptAccepted = 1;
    if (Note_IsChannelReady(channel)) {
        Menu_OpenDialog((char *)&((GameplayCamera *)player->camera)->messageList, g_pakDialogDamagedPak, player, player->controllerProfile, (void *)1);
    } else if (Note_NeedsIdRepair(channel)) {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakDialogIdRepair_SnapshotCheckeuropeansaveavailability, player, player->controllerProfile, g_pakAlternateReadyDialogResource);
    }
}
#undef Snapshot_CheckControllerPak
#undef PAK_DIALOG_NO_CONTROLLER
#undef PAK_DIALOG_NO_PAK
#undef PAK_DIALOG_LOW_SPACE
#undef PAK_DIALOG_FULL
#undef PAK_NOTE_NAME_1
#undef PAK_NOTE_NAME_2

/**
 * Menu entry point for loading a saved game snapshot from the Controller Pak in the player's own port.
 * @param menu Pak menu; items[20], player and slot MUST be valid.
 * @behavior Sets the pak mode globals for a snapshot load. With g_pakPlayerMessagePending set it opens the
 * not-ready dialog. Otherwise it dims items[20], probes the port and either marks the snapshot notes or opens the
 * Rumble Pak, ID repair or not-ready dialog and sets g_pakMenuPromptAccepted.
 */
void Snapshot_BeginBlockLoad(MenuBuildState *menu)
{
  MenuBuildState *activeMenu;
  int statusValue;
  struct MenuBuildDefinition *channelUnavailableDialog;
  s32 ch;
  statusValue = 1;
  g_pakNoteTitleSelector = 2;
  g_pakSaveMenuActiveDe = 0;
  g_pakNoteSelectProbesNote = 0;
  g_pakProfileLoadActive = statusValue;
  g_pakProfileLoadMode_de = 0;
  g_pakMenuPromptAccepted = 0;
  g_pakUseScannedChannel = 0;
  ch = menu->input->port;
  if (g_pakPlayerMessagePending != 0)
  {
    g_pakMenuPromptAccepted = 1;
    Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_controllerPakNotReadyDialogResource, menu->player, menu->input, 0);
    return;
  }
  menu->entries[20].flags &= ~0x01000000;
  Note_ProbeStatus(menu->input->port);
  statusValue = 0;
  if (Note_GetStatus(ch) == statusValue)
  {
    Snapshot_MarkSaveNotes(menu);
    return;
  }
  g_pakMenuPromptAccepted = 1;
  if (Note_IsChannelReady(ch) != statusValue)
  {
    channelUnavailableDialog = g_pakChannelReadyMessage_SnapshotCheckstatusprompt;
    Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, channelUnavailableDialog, menu->player, menu->input, (void *)1);
  }
  else
  {
    activeMenu = menu;
    if (Note_NeedsIdRepair(ch) != 0)
    {
      Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakDialogIdRepair_SnapshotCheckeuropeansaveavailability, activeMenu->player, menu->input, g_controllerPakReadyDialogResource);
    }
    else
    {
      Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakChannelNotReadyDialog_SnapshotCheckstatusprompt, activeMenu->player, activeMenu->input, g_controllerPakNotReadyDialogResource);
    }
  }
}


/**
 * Selects the save port and, outside scan mode, the player that owns the menu.
 * @param menu Pak menu; owner and player MUST be valid outside scan mode.
 * @param channel Receives the port number.
 * @return The menu's player, or null in scan mode.
 * @behavior Writes only *channel.
 */
static inline Player *pakRecordChannel_snapshotSavecontrollerrecord(MenuBuildState *menu, s32 *channel) {
    if (g_pakUseScannedChannel != 0) {
        *channel = g_introSelectedItem;
        return 0;
    }
    *channel = menu->input->port;
    return menu->player;
}

/**
 * Picks the dialog definition that names a controller port.
 * @param channel Port number, 0 to 3; any other value selects the first port's entry.
 * @return The g_pakControllerPortPrompts entry for the port.
 * @behavior No side effects.
 */
static inline struct MenuBuildDefinition *pakRecordChannelLabel_snapshotSavecontrollerrecord(s32 channel) {
    switch (channel) {
    case 0:
    default: return &g_pakControllerPortPrompts[0];
    case 1: return &g_pakControllerPortPrompts[1];
    case 2: return &g_pakControllerPortPrompts[2];
    case 3: return &g_pakControllerPortPrompts[3];
    }
}

/**
 * Writes the profile record to the selected pak as a 24-byte note, then drops the temporary pak buffers.
 * @param owner Menu entry that triggered the save; not used.
 * @param menu Pak menu; dialogData is the follow-up of the no-space dialog.
 * @param unusedEvent Not used.
 * @return 0 when the no-space dialog was opened, otherwise 1.
 * @behavior Saves only when g_pakSaveMenuActiveDe is set, a page and a note slot are free, and a free extension
 * letter is found. A written or failed save opens the success or error dialog. Every return of 1 releases the
 * snapshot and loaded-note buffers and clears their globals.
 * @note A failed free-page query or extension search returns 1 with no dialog and nothing saved.
 */
s32 Snapshot_SaveControllerRecord(s32 owner, struct MenuBuildState *menu, s32 unusedEvent)
{
    Player *player, *selectedPlayer;
    char extension[8];
    s32 channel, freeBytes, slots, required, status = 0;
    s32 insufficient = 1;
    s32 attempted = 0;
    selectedPlayer = pakRecordChannel_snapshotSavecontrollerrecord(menu, &channel);
    player = selectedPlayer;
    if (g_pakSaveMenuActiveDe != 0) {
        required = Note_BytesToPakPages(24);
        status = Note_GetFreePages(channel, &freeBytes);
        if (status == 0) {
            if (required <= freeBytes) {
                status = Note_CountFreeNotes(channel, &slots);
                if (status == 0 && slots != 0) {
                    insufficient = 0;
                    status = Note_FindFreeNoteExtension(channel, extension);
                    if (status == 0) {
                        attempted = 1;
                        status = Note_SaveNote(channel, 24, &g_pakControllerRecord,
                                              RW_PAK_RECORD_TITLE, extension, RW_PAK_GAME_CODE);
                    }
                }
            }
            if (insufficient != 0) {
                Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, rw_pak_no_space_dialog(), player,
                                player->controllerProfile, menu->definition);
                return 0;
            }
        }
    }
    if (g_pakSnapshotResourceHandle != 0 || g_pakLoadedNoteResourceHandle != 0) Cache_DrainAndCompactResources(0);
    if (g_pakSnapshotResourceHandle != 0) Cache_ReleaseResource(0, g_pakSnapshotResourceHandle);
    if (g_pakLoadedNoteResourceHandle != 0) Cache_ReleaseResource(0, g_pakLoadedNoteResourceHandle);
    g_pakSnapshotResourceHandle = 0;
    g_pakLoadedNoteResourceHandle = 0;
    g_pakSaveSnapshot = 0;
    g_controllerPakSnapshotPayload = 0;
    if (!attempted) return 1;
    if (status == 0) {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, rw_pak_save_success_dialog(), player,
                        player->controllerProfile, pakRecordChannelLabel_snapshotSavecontrollerrecord(channel));
    } else {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, rw_pak_save_error_dialog(), player,
                        player->controllerProfile, pakRecordChannelLabel_snapshotSavecontrollerrecord(channel));
    }
    return 1;
}

/* The capacity prompt is per release. */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
/**
 * Supplies the EU and EU X builds dialog shown when a pak lacks room for a snapshot note.
 * @return The capacity dialog definition for this version.
 * @behavior No side effects.
 */
static inline struct MenuBuildDefinition *pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord(void) { return g_pakSnapshotCapacityPromptEu; }
#else
#if defined(VERSION_US_REV1)
/**
 * Supplies the US rev 1 build dialog shown when a pak lacks room for a snapshot note.
 * @return The capacity dialog definition for this version.
 * @behavior No side effects.
 */
static inline struct MenuBuildDefinition *pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord(void) { return g_pakSnapshotCapacityPromptEuX; }
#elif defined(VERSION_US)
/**
 * Supplies the US build dialog shown when a pak lacks room for a snapshot note.
 * @return The capacity dialog definition for this version.
 * @behavior No side effects.
 */
static inline struct MenuBuildDefinition *pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord(void) { return g_pakSnapshotCapacityPromptUsRevision; }
#else
/**
 * Supplies the DE build dialog shown when a pak lacks room for a snapshot note.
 * @return The capacity dialog definition for this version.
 * @behavior No side effects.
 */
static inline struct MenuBuildDefinition *pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord(void) { return g_pakSnapshotCapacityPromptDe; }
#endif
#endif
/**
 * Writes the prepared game snapshot to the selected pak and releases the temporary pak buffers.
 * @param owner Menu entry that triggered the save; not used.
 * @param menu Pak menu; player MUST be valid outside scan mode and dialogData follows the no-space dialog.
 * @param event Not used.
 * @return 0 when the no-space dialog was opened (buffers kept), otherwise 1.
 * @behavior With g_pakSaveMenuActiveDe set, saves g_pakSaveSnapshot when enough pages and a note slot are free and
 * an extension letter is found. Otherwise a capacity shortfall or failed note count opens the dialog. Every return
 * of 1 releases both buffers and clears their globals.
 * @bug The result of Note_SaveNote is ignored and no success or error dialog follows. A failed free-page query or
 * extension search also returns 1 silently.
 */
s32 Snapshot_SaveSnapshotAndClose(void *owner, MenuBuildState *menu, void *event) {
    Player *player, *selectedPlayer;
    char extension[8];
    s32 channel, freePages, freeNotes;
    s32 snapshotBytes, required, status;
    s32 showPrompt = 1;
    selectedPlayer = pakRecordChannel_snapshotSavecontrollerrecord(menu, &channel);
    player = selectedPlayer;
    snapshotBytes = g_worldSnapshotNoteBytes + sizeof(SaveSnapshot);
    if (g_pakSaveMenuActiveDe != 0) {
        required = Note_BytesToPakPages(snapshotBytes);
        status = Note_GetFreePages(channel, &freePages);
        if (status == 0) {
            if (required <= freePages) {
                if (Note_CountFreeNotes(channel, &freeNotes) == 0 && freeNotes != 0) {
                    showPrompt = 0;
                    if (Note_FindFreeNoteExtension(channel, extension) == 0) {
                        Note_SaveNote(channel, snapshotBytes, g_pakSaveSnapshot,
                                     RW_PAK_SNAPSHOT_TITLE, extension, RW_PAK_GAME_CODE);
                    }
                }
            }
            if (showPrompt != 0) {
                Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, pakSnapshotCapacityPrompt_snapshotSavecontrollerrecord(), player,
                                player->controllerProfile, menu->definition);
                return 0;
            }
        }
    }
    if (g_pakSnapshotResourceHandle != 0 || g_pakLoadedNoteResourceHandle != 0) Cache_DrainAndCompactResources(0);
    if (g_pakSnapshotResourceHandle != 0) Cache_ReleaseResource(0, g_pakSnapshotResourceHandle);
    if (g_pakLoadedNoteResourceHandle != 0) Cache_ReleaseResource(0, g_pakLoadedNoteResourceHandle);
    g_pakSnapshotResourceHandle = 0;
    g_pakLoadedNoteResourceHandle = 0;
    g_pakSaveSnapshot = 0;
    g_controllerPakSnapshotPayload = 0;
    return 1;
}

/**
 * Tests whether a note's codes identify it as belonging to this game.
 * @param company Null terminated company code of the note.
 * @param code Null terminated game code of the note.
 * @return 1 when the game code has 4 characters, the company code 2, and both equal this game's codes, otherwise 0.
 * @behavior No side effects.
 */
static __inline__ s32 pakNoteHasGameId_snapshotSelectnote(u8 *company, u8 *code) { if ((XPlus_StringLength(code) == 4) && (XPlus_StringLength(company) == 2) && (XPlus_CompareStrings(code, rw_pak_game_code(&g_playerViewRenderContext.game)) == 0) && (XPlus_CompareStrings(company, rw_pak_company(&g_playerViewRenderContext.game)) == 0)) return 1; return 0; }
#define PAK_SNAPSHOT_CHECKSUM_SEED 11
/**
 * Tests whether a loaded pak payload records the expected total length.
 * @param data Payload beginning with its header; MUST be valid.
 * @param expected Length in bytes.
 * @return 1 when the header length equals expected, otherwise 0.
 * @behavior No side effects.
 */
static __inline__ s32 pakBlockHasSize_snapshotSelectnote(ControllerPakPayload *data, s32 expected) { return data->header.length == expected; }
/**
 * Confirm handler for a note row: loads or validates the chosen note according to the current pak operation and
 * opens the next dialog.
 * @param selection Address of the row's entry id; the note slot is that value minus 3. Read only.
 * @param menu Pak menu; player and slot MUST be valid.
 * @return 1 when a status or note dialog was raised, otherwise 0.
 * @behavior In save and scan flows a profile or snapshot note is read and verified, and any other or unverifiable
 * note is offered for overwrite, its name copied to the dialog text. In load flows only a matching note is read.
 * Reading fills g_pakControllerRecord or a new loaded-note buffer; an empty slot sets menu->selected to 20 and
 * re-marks the notes.
 * @note In save and scan flows a corrupt profile or snapshot falls through to the other-note dialog; the load error
 * dialog appears only in load flows.
 * @hazard A snapshot note smaller than the expected length is read into a smaller buffer, yet the checksum runs
 * over the header's length.
 */
s32 Snapshot_SelectNote(s32 *selection, MenuBuildState *menu) {
    u8 extension[8];
    u8 company[8];
    u8 code[8];
    u8 name[16];
    s32 exists;
    s32 pages;
    s32 length;
    s32 noteIndex;
    s32 expectedSize;
    s32 status;
    s32 copying;
    s32 current;
    s32 allocationSize;
    u8 *text;
    struct MenuBuildDefinition *messageExtra;
    struct MenuBuildDefinition *dialog;
    s32 result;
    s32 readError;
    s32 blockState;
    s32 profileMatches;
    s32 channel;
    s32 gameNote;
    s32 i;
    struct CacheResourceNode *handle;
    struct CacheResourceNode *handle2;
    ControllerPakPayload *payload;
    ControllerPakPayload *payload2;

    readError = 0;
    noteIndex = *selection - 3;
    expectedSize = g_worldSnapshotNoteBytes + 1552;
    if (g_pakUseScannedChannel != 0) {
        channel = g_introSelectedItem;
    } else {
        channel = menu->input->port;
    }
    if (Snapshot_CheckStatusPrompt(menu, channel, 0) != 0) {
        g_pakMenuPromptAccepted = 1;
        return 1;
    }
    if (g_pakNoteSelectProbesNote != 0) {
        status = Note_ReadNoteInfo(channel, noteIndex, &exists, name, extension, &pages, company, code);
        if ((status == 0) && (exists == 0)) {
            menu->selected = 20;
            Snapshot_MarkSaveNotes(menu);
            return 0;
        }
        gameNote = pakNoteHasGameId_snapshotSelectnote(company,code);
        if (gameNote != 0) {
            Shared_Game *settings = &g_playerViewRenderContext.game;
            profileMatches = XPlus_CompareStrings(name, rw_pak_profile_name(settings)) == 0;
            blockState = XPlus_CompareStrings(name, rw_pak_block_name(settings)) == 0;
        } else {
            profileMatches = 0;
            blockState = 0;
        }
        if ((status == 0) && (exists != 0)) {
            if (profileMatches != 0) {
                if (Note_ReadNoteData(channel, noteIndex, (intptr_t)&g_pakControllerRecord, 24) != 0) {
                    profileMatches = 0;
                    goto profile_failed;
                }
                if (Note_Crc32(&g_pakControllerRecord, 20, 4) != g_pakControllerRecord.checksum) {
                    profileMatches = 0;
                    goto profile_failed;
                }
                *rw_pak_loaded_profile() = g_pakControllerRecord;
                g_controllerPakOverwriteNoteIndex = noteIndex;
                Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, rw_pak_selected_profile_dialog(), menu->player, menu->input, menu->definition);
                return 1;
profile_failed:
                readError = 1;
            }
            if ((blockState != 0) && (readError == 0)) {
                blockState = pages;
                if (g_pakLoadedNoteResourceHandle != 0) {
                    Cache_DrainAndCompactResources(0);
                    Cache_ReleaseResource(0, g_pakLoadedNoteResourceHandle);
                }
                if (blockState != 0) blockState <<= 8;
                else {
                    blockState = g_worldSnapshotNoteBytes + 1552;
                }
                handle = Cache_AllocateResource(0, blockState, 51U, g_pakSingleSaveBlockName);
                payload = (ControllerPakPayload *)handle->data;
                g_pakLoadedNoteResourceHandle = handle;
                g_controllerPakSnapshotPayload = payload;
                XPlus_FillMemory(payload, 0, (u32) blockState);
                if (Note_ReadNoteData(channel, noteIndex, (s32)g_controllerPakSnapshotPayload, pages << 8)==0 &&
                    pakBlockHasSize_snapshotSelectnote(g_controllerPakSnapshotPayload,expectedSize) &&
                    Note_Crc32(g_controllerPakSnapshotPayload->bytes, g_controllerPakSnapshotPayload->header.length - 4, PAK_SNAPSHOT_CHECKSUM_SEED) ==
                        *(s32 *)&g_controllerPakSnapshotPayload->bytes[g_controllerPakSnapshotPayload->header.length - 4] &&
                    g_worldSnapshotNoteBytes == g_controllerPakSnapshotPayload->header.noteBytes) {
                    g_controllerPakOverwriteNoteIndex=noteIndex;
                    Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, rw_pak_selected_block_dialog(), menu->player, menu->input, menu->definition);
                    return 1;
                }
                blockState=0;
                readError=1;
            }
            if (profileMatches == 0) {
                if (blockState == 0) {
                    Shared_Game *settings = &g_playerViewRenderContext.game;
                    current = 0;
                    text = rw_pak_note_text(settings);
                    g_controllerPakOverwriteNoteIndex = noteIndex;
                    if (Note_ContainsInvalidNameByte(name, 16) != 0) {
                        XPlus_CopyString(name, (u8 *)rw_pak_invalid_name(settings));
                    }
                    copying = 1;
                    i = 0;
                    do {
                        if (copying != 0) {
                            current = (name)[i];
                        }
                        if (current == 0) {
                            copying = 0;
                            current = 32;
                        }
                        *text = current;
                        i += 1;
                        text += 1;
                    } while (i < 16);
                    copying = 1;
                    text += 1;
                    i = 0;
                    do {
                        if (copying != 0) {
                            current = (extension)[i];
                        }
                        if (current == 0) {
                            copying = 0;
                            current = 32;
                        }
                        *text = current;
                        i += 1;
                        text += 1;
                    } while (i < 4);
                    Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, rw_pak_other_note_dialog(), menu->player, menu->input, menu->definition);
                        return 1;
                }
            }
            goto finish_select_note;
        }
        goto finish_select_note;

    }
    if (g_pakProfileLoadActive != 0) {
        if ((g_pakProfileLoadMode_de != 0) && (readError == 0)) {
            if (((status=Note_ReadNoteInfo(channel, noteIndex, &exists, name, extension, &pages, company, code)) == 0) && (exists != 0)) {
                Shared_Game *settings = &g_playerViewRenderContext.game;
                if (XPlus_CompareStrings(name,rw_pak_profile_name(settings)) == 0) {
                if (Note_ReadNoteData(channel, noteIndex, (intptr_t)&g_pakControllerRecord, 24)!=0) {
                    readError=1;
                    goto finish_select_note;
                }
                if (Note_Crc32(&g_pakControllerRecord,20,4)!=g_pakControllerRecord.checksum) {
                    readError=1;
                    goto finish_select_note;
                }
                    *rw_pak_loaded_profile() =g_pakControllerRecord;
                    Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, rw_pak_loaded_profile_dialog(), menu->player, menu->input, 0);
                    return 1;
                }
            }
            goto finish_select_note;
        }
        if ((g_pakProfileLoadActive != 0) && (g_pakProfileLoadMode_de == 0)) {
            if (readError != 0) goto show_error;
            {
                if (((status=Note_ReadNoteInfo(channel, noteIndex, &exists, name, extension, &pages, company, code)) == 0) && (exists != 0) && (XPlus_CompareStrings(name, rw_pak_block_name(&g_playerViewRenderContext.game)) == 0)) {
                    allocationSize = pages;
                    if (g_pakLoadedNoteResourceHandle != 0) {
                        Cache_DrainAndCompactResources(0);
                        Cache_ReleaseResource(0, g_pakLoadedNoteResourceHandle);
                    }
                    if (allocationSize != 0) allocationSize <<= 8;
                    else {
                        allocationSize = g_worldSnapshotNoteBytes + 1552;
                    }
                    handle2 = Cache_AllocateResource(0, allocationSize, 51U, g_pakSingleSaveBlockName);
                    payload2 = (ControllerPakPayload *)handle2->data;
                    g_pakLoadedNoteResourceHandle = handle2;
                    g_controllerPakSnapshotPayload = payload2;
                    XPlus_FillMemory(payload2, 0, (u32) allocationSize);
                    if (Note_ReadNoteData(channel, noteIndex, (s32)g_controllerPakSnapshotPayload, pages << 8) == 0) {
                        length = g_controllerPakSnapshotPayload->header.length;
                        if (length == expectedSize && Note_Crc32(g_controllerPakSnapshotPayload->bytes, length - 4, PAK_SNAPSHOT_CHECKSUM_SEED) ==
                        *(s32 *)&g_controllerPakSnapshotPayload->bytes[g_controllerPakSnapshotPayload->header.length - 4] &&
                    g_worldSnapshotNoteBytes == g_controllerPakSnapshotPayload->header.noteBytes) {
                            Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, rw_pak_loaded_block_dialog(), menu->player, menu->input, 0);
                        return 1;
                        }
                    }
                    readError = 1;
                    if ((g_pakSnapshotResourceHandle != 0) || (g_pakLoadedNoteResourceHandle != 0)) {
                        Cache_DrainAndCompactResources(0);
                    }
                    if (g_pakSnapshotResourceHandle != 0) {
                        Cache_ReleaseResource(0, g_pakSnapshotResourceHandle);
                    }
                    if (g_pakLoadedNoteResourceHandle != 0) {
                        Cache_ReleaseResource(0, g_pakLoadedNoteResourceHandle);
                    }
                    g_pakSnapshotResourceHandle = 0;
                    g_pakLoadedNoteResourceHandle = 0;
                    g_pakSaveSnapshot = 0;
                    g_controllerPakSnapshotPayload = 0;
                    goto finish_select_note;
                }
                goto finish_select_note;
            }
            goto show_error;
        }
        goto finish_select_note;
    }
    goto finish_select_note;
finish_select_note:
    result = 0;
    if (readError != 0) {
show_error:
        if (g_pakProfileLoadMode_de != 0) messageExtra = g_pakProfileActionDialogResource;
        else messageExtra = g_controllerPakReadyDialogResource;
        dialog = rw_pak_load_error_dialog();
        g_controllerPakSelectedNoteIndex = noteIndex;
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, dialog, menu->player, menu->input, messageExtra);
        result = 1;
    }
    return result;
}
#undef PAK_SNAPSHOT_CHECKSUM_SEED

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define ENTRY_TEXT(e) ((e)->strings[g_languageIndex])
#define PAK_HEADER_376C g_pakSpaceLabelScannedLocalized_eu
#else
#define ENTRY_TEXT(e) (*(e)->strings)
#define PAK_HEADER_376C (&g_pakSpaceLabelScannedText)
#endif

/* Native resident constant storage; absolute access symbols retain their addresses. */
/**
 * Computes the pak pages needed by a snapshot note, including its 1552-byte fixed part.
 * @param size Note data size in bytes, excluding the fixed part.
 * @return Number of 256-byte pages, rounded up.
 * @behavior No side effects.
 */
static inline int spaceRequired_snapshotHandlemenuaction(int size) {size += 1552; return Note_BytesToPakPages(size);}

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define PAK_OVERWRITE_NOTE_DIALOG g_pakOverwriteNoteDialogResource_eu
#else
#define PAK_OVERWRITE_NOTE_DIALOG g_pakOverwriteNoteDialogResource
#endif

/**
 * Selects the port a pak menu works on: the scanned port in scan mode, otherwise the menu owner's.
 * @param menu Pak menu; owner MUST be valid outside scan mode.
 * @param ch Receives the port number.
 * @behavior Writes only *ch.
 */
static inline void pickChannel_snapshotHandlemenuaction(MenuBuildState *menu, s32 *ch)
{
    if (g_pakUseScannedChannel != 0) {
        *ch = g_introSelectedItem;
    } else {
        *ch = menu->input->port;
    }
}

/**
 * Looks for an existing snapshot note that a new save could overwrite.
 * @param ch Controller port, 0 to 3; SHOULD have a mounted pak.
 * @param found Receives the slot number of the first match; may be null.
 * @return 1 when a slot has the snapshot game name, otherwise 0.
 * @behavior Sets g_controllerPakOverwriteNoteIndex to -1 before searching; *found is written only on a match.
 * @hazard When the channel is not mounted the name pointer is left unset and decoded anyway.
 */
static inline s32 findNote_snapshotHandlemenuaction(s32 ch, s32 *found)
{
    char name[16];
    s32 state;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    char *game = g_pakSnapshotGameNames[g_languageIndex];
#else
    char *game = g_pakSnapshotGameNameFixed;
#endif
    s32 i;

    g_controllerPakOverwriteNoteIndex = -1;
    for (i = 0; i < 16; i++) {
        Note_GetNoteGameName(ch, i, &state);
        Note_DecodeNoteText(state, name, 16);
        if (XPlus_CompareStrings(name, game) == 0) {
            if (found != 0) {
                *found = i;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * Per-frame text callback for a note row, showing the slot's name, extension and size in pages.
 * @param entry Row text entry; index minus 3 is the note slot and its text MUST have room for the columns written.
 * @param menu Pak notes menu; input MUST be valid outside scan mode.
 * @return Always 0.
 * @behavior Does nothing once g_pakMenuPromptAccepted is set. Otherwise it writes into the entry text from offset
 * 3: 16 name characters and, after one skipped column, 4 extension characters, then the size. Empty or unreadable
 * slots show the placeholder and size 0.
 * @bug The statement meant to skip two columns before the size adds 2 to the character instead, so the number
 * starts right after the extension.
 * @hazard The invalid character check reads 17 bytes of the 16-byte name buffer.
 */
s32 Snapshot_UpdateNoteLabel(MenuBuildEntry *entry, MenuBuildState *menu) {
    u8 name[16];
    u8 ext[8];
    char companyCode[8];
    char gameCode[8];
    s32 exists;
    s32 size;
    s32 ch;
    s32 result;
    s32 more;
    s32 i;
    u8 *dst;
    u8 c;
    s32 index;
    char **placeholder;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Shared_Game *game;
#endif

    c = ' ';
    index = entry->index - 3;
    if (g_pakMenuPromptAccepted != 0) {
        return 0;
    }
    if (g_pakUseScannedChannel != 0) {
        ch = g_introSelectedItem;
    } else {
        ch = menu->input->port;
    }
    result = Note_ReadNoteInfo(ch, index, &exists, name, ext, &size, companyCode, gameCode);
    if (exists != 0 && result == 0) {
        if (Note_ContainsInvalidNameByte(name, 16) != 0) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
            XPlus_CopyString(name, g_pakDefaultNoteNamesLocalized[g_languageIndex]);
#else
            XPlus_CopyString(name, g_pakDefaultNoteNameFixed);
#endif
        }
    } else {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        game = &g_gameSettings;
        XPlus_CopyString(name, g_pakEmptyNoteNamesLocalized_eu[game->language]);
        XPlus_CopyString(ext, g_pakEmptyNoteNamesLocalized_eu[game->language]);
#else
        placeholder = &g_pakEmptyNoteNameFixed;
        XPlus_CopyString(name, *placeholder);
        XPlus_CopyString(ext, *placeholder);
#endif
        size = 0;
    }
    more = 1;
    dst = ENTRY_TEXT(entry);
    dst += 3;
    for (i = 0; i < 16; i++) {
        if (more) {
            c = name[i];
        }
        if (c == 0) {
            more = 0;
            c = ' ';
        }
        *dst++ = c;
    }
    more = 1;
    dst++;
    for (i = 0; i < 4; i++) {
        if (more) {
            c = ext[i];
        }
        if (c == 0) {
            more = 0;
            c = ' ';
        }
        *dst++ = c;
    }
    *dst += 2;
    Defs_FormatIntegerValue(dst, g_pakPaddedCountFormat, size);
    return 0;
}

/**
 * Text callback that shows the chosen pak's free pages and the pages the pending operation needs.
 * @param entry Label entry; its string slot is replaced for the current flow.
 * @param menu Pak save menu; input MUST be valid outside scan mode.
 * @return Always 0.
 * @behavior Selects the label text for save, scan, load or idle. In save, scan and load flows, when the free-page
 * query succeeds, writes three digits of free pages at offset 14 and of required pages at offset 31 into the shared
 * label text. A profile save requires the pages of 24 bytes, all other cases the pages of a snapshot.
 */
s32 Snapshot_UpdateSpaceLabel(MenuBuildEntry *entry, MenuBuildState *menu) {
    Digits digits;
    s32 freeSpace;
    s32 ch;
    s32 need;
    s32 result;
    u8 *text;
    u8 **header;
    char *format;
    Digits *buffer;

    if (g_pakUseScannedChannel != 0) {
        ch = g_introSelectedItem;
    } else {
        ch = menu->input->port;
    }
    digits = k_pakDigitsInitial;
    buffer = &digits;
    if (g_pakSaveMenuActiveDe != 0) {
        entry->strings = &g_pakSpaceLabelText;
        if (Note_GetFreePages(ch, &freeSpace) == 0) {
            if (g_pakProfileLoadMode_de) need=Note_BytesToPakPages(24); else need=spaceRequired_snapshotHandlemenuaction(g_worldSnapshotNoteBytes);
            text = ENTRY_TEXT(entry);
            Defs_FormatIntegerValue(digits.c, g_pakPaddedCountFormat, freeSpace);
            text += 14;
            *text++ = digits.c[0];
            *text++ = digits.c[1];
            *text = digits.c[2];
            Defs_FormatIntegerValue(digits.c, g_pakPaddedCountFormat, need);
            text += 15;
            *text++ = digits.c[0];
            *text = digits.c[1];
            text[1] = digits.c[2];
        }
    } else if (g_pakUseScannedChannel != 0) {
        header = PAK_HEADER_376C;
        goto show_space;
    } else if (g_pakProfileLoadActive != 0) {
        header = &g_pakSpaceLabelText;
    show_space:
        entry->strings = header;
        result = Note_GetFreePages(ch, &freeSpace);
        need = Note_BytesToPakPages(g_worldSnapshotNoteBytes + 1552);
        text = ENTRY_TEXT(entry);
        if (result == 0) {
            text += 14;
            format = g_pakPaddedCountFormat;
            Defs_FormatIntegerValue(buffer->c, format, freeSpace);
            *text++ = digits.c[0];
            *text++ = digits.c[1];
            *text = digits.c[2];
            Defs_FormatIntegerValue(buffer->c, format, need);
            text += 15;
            *text++ = digits.c[0];
            *text = digits.c[1];
            text[1] = digits.c[2];
        }
    } else {
        entry->strings = (u8 **)&g_unlockedLevelResultLabel;
    }
    return 0;
}

/**
 * Confirm handler of the pak menu's action row: saves the profile or snapshot in save flows, or moves to the next
 * pak in scan mode.
 * @param entry Menu entry, forwarded to the save routines, which ignore it.
 * @param menu Pak menu; player and owner MUST be valid for the flows that use them.
 * @param unusedEvent Forwarded to the save routines, which ignore it.
 * @return 1 when a save, dialog or status problem handled the press, otherwise 0.
 * @behavior Checks the pak first. A snapshot save opens the overwrite dialog if a snapshot note exists. In scan
 * mode it advances g_introSelectedItem to the next mounted pak, requests a recheck if none, else checks it and
 * re-marks the notes.
 * @note Outside save and scan flows the initial status check uses port 0, not the menu owner's port.
 */
s32 Snapshot_HandleMenuAction(s32 entry, MenuBuildState *menu, s32 unusedEvent)
{
    s32 ch = 0;
    s32 use;
    s32 next;
    s32 tries;
    s32 hasNote;
    s32 c;

    if (g_pakSaveMenuActiveDe != 0) {
        pickChannel_snapshotHandlemenuaction(menu, &ch);
    }
    if (g_pakUseScannedChannel != 0) {
        use = g_introSelectedItem;
    } else {
        use = ch;
    }
    if (Snapshot_CheckStatusPrompt(menu, use, 0) != 0) {
        g_pakMenuPromptAccepted = 1;
        return 1;
    }
    if (g_pakProfileLoadMode_de != 0) {
        if (g_pakSaveMenuActiveDe != 0) {
            Snapshot_SaveControllerRecord(entry, menu, unusedEvent);
            return 1;
        }
    } else if (g_pakSaveMenuActiveDe != 0) {
        hasNote = findNote_snapshotHandlemenuaction(use, &g_controllerPakOverwriteNoteIndex);
        if (hasNote != 0 && g_controllerPakOverwriteNoteIndex >= 0 && g_controllerPakOverwriteNoteIndex < 16) {
            Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, PAK_OVERWRITE_NOTE_DIALOG, menu->player, menu->input, g_pakAlternateReadyDialogResource);
            return 1;
        }
        Snapshot_SaveSnapshotAndClose((void *)entry, menu, (void *)unusedEvent);
        return 1;
    }
    if (g_pakUseScannedChannel != 0) {
        next = 0;
        if (g_introSelectedItem != -1) {
            next = g_introSelectedItem + 1;
            if (next >= 4) {
                next = 0;
            }
        }
        for (tries = 0; tries < 4; tries++) {
            Note_ProbeStatus(next);
            if (Note_GetStatus(next) != -2) {
                break;
            }
            next++;
            if (next >= 4) {
                next = 0;
            }
        }
        if (tries == 4) {
            next = -1;
        }
        g_introSelectedItem = next;
        if (next == -1) {
            g_pakRecheckRequested = g_pakMenuPromptAccepted = 1;
            return 1;
        }
        if (g_pakUseScannedChannel != 0) {
            c = g_introSelectedItem;
        } else {
            c = menu->input->port;
        }
        ch = c;
        if (Snapshot_CheckStatusPrompt(menu, c, 0) != 0) {
            g_pakMenuPromptAccepted = 1;
            return 1;
        }
        Snapshot_MarkSaveNotes(menu);
    }
    return 0;
}
#undef ENTRY_TEXT
#undef PAK_HEADER_376C
#undef PAK_OVERWRITE_NOTE_DIALOG

/**
 * Selects the port of the note browser: the scanned port in scan mode, otherwise its controller's port.
 * @param menu Note browser context; slot MUST be valid outside scan mode.
 * @param channel Receives the port number.
 * @behavior Writes only *channel.
 */
static inline void getChannel_snapshotClosenotebrowser(MenuBuildState *menu, s32 *channel) {
    if (g_pakUseScannedChannel != 0) {
        *channel = g_introSelectedItem;
    } else {
        *channel = menu->input->port;
    }
}

/**
 * Cancel handler of the note browser: discards the temporary pak buffers and reopens the dialog the flow came from.
 * @param entry Menu entry; not used.
 * @param menu Note browser context; slot MUST be valid.
 * @return 1 when the flow was handled, 0 when no save or load flow is active outside scan mode.
 * @behavior Releases the snapshot and loaded-note buffers and clears their globals and g_pakCancelStateWord. In
 * scan mode it resets the scan flags, marks the pak usable and opens the scan prompt. Otherwise it opens the dialog
 * for the active profile or snapshot flow and sets g_pakMenuPromptAccepted; a snapshot save only sets the flag.
 * @hazard The player found for the controller is dereferenced without a null check.
 */
s32 Snapshot_CloseNoteBrowser(void *entry, MenuBuildState *menu) {
    s32 channel;
    struct MenuBuildDefinition *label;
    s8 port;
    Player *target;
    Player *player;

    if (g_pakSnapshotResourceHandle != 0 || g_pakLoadedNoteResourceHandle != 0) {
        Cache_DrainAndCompactResources(0);
    }
    if (g_pakSnapshotResourceHandle != 0) {
        Cache_ReleaseResource(0, g_pakSnapshotResourceHandle);
    }
    if (g_pakLoadedNoteResourceHandle != 0) {
        Cache_ReleaseResource(0, g_pakLoadedNoteResourceHandle);
    }
    g_pakSnapshotResourceHandle = 0;
    g_pakLoadedNoteResourceHandle = 0;
    g_pakSaveSnapshot = 0;
    g_controllerPakSnapshotPayload = 0;
    g_pakCancelStateWord = 0;
    getChannel_snapshotClosenotebrowser(menu, &channel);
    if (g_pakUseScannedChannel != 0) {
        g_pakRecheckRequested = 0;
        g_pakRequestLatched = 0;
        g_pakUsable = 1;
        g_pakProbeRequested = 0;
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakDialogPromptScannedChannel, 0, menu->input, 0);
        return 1;
    }
    if (g_pakProfileLoadMode_de != 0) {
        if (g_pakProfileLoadActive != 0) {
            g_pakMenuPromptAccepted = 1;
            target = Playerai_FindPlayerByController(&g_playerViewRenderContext, menu->input);
            Menu_OpenDialog(MESSAGE_LIST_OF(target->storage), g_playerMenuDialogTable, target, target->controllerProfile, (void *)channel);
            return 1;
        }
        if (g_pakSaveMenuActiveDe != 0) {
            g_pakMenuPromptAccepted = 1;
            port = menu->input->port;
            player = menu->player;
            channel = port;
            target = player;
            switch (channel) {
            default:
            case 0:
                label = &g_pakControllerPortPrompts[0];
                break;
            case 1:
                label = &g_pakControllerPortPrompts[1];
                break;
            case 2:
                label = &g_pakControllerPortPrompts[2];
                break;
            case 3:
                label = &g_pakControllerPortPrompts[3];
                break;
            }
            Menu_OpenDialog(MESSAGE_LIST_OF(target->storage), label, target, target->controllerProfile, (void *)channel);
            return 1;
        }
    } else {
        target = Playerai_FindPlayerByController(&g_playerViewRenderContext, menu->input);
        if (g_pakProfileLoadActive != 0) {
            g_pakMenuPromptAccepted = 1;
            Menu_OpenDialog(&((Shared_MenuData *)&g_playerViewRenderContext)->dialogOwner, g_controllerPakNotReadyDialogResource, target, target->controllerProfile, (void *)channel);
            return 1;
        }
        if (g_pakSaveMenuActiveDe != 0) {
            g_pakMenuPromptAccepted = 1;
            return 1;
        }
    }
    return 0;
}

/* The ROM stores the clock's seconds/minutes/hours through three separate objects (no shared base
   register, each store ordered after the block load), not through g_gameSettings.counters. */
/**
 * Confirm handler for a selected note: restores the game from the loaded snapshot, or deletes the note chosen for
 * overwrite.
 * @param menuOwner Menu entry; not used.
 * @param menu Prompt context; slot MUST be valid and prompt follows the delete result dialogs.
 * @return Always 1.
 * @behavior Checks the pak first. With g_pakAlternateOptionEnabled set it overwrites the player state,
 * g_gameSettings, the clock, persisted unlock flags and world note data from the payload, keeps the saved video
 * mode index, clears two words of g_gameStateBlock and opens the restore dialog. Otherwise it deletes
 * g_controllerPakOverwriteNoteIndex and reports the result.
 * @hazard Restoring requires a payload already loaded and verified in g_controllerPakSnapshotPayload; it is not
 * checked here.
 */
s32 Snapshot_RestoreSaveBlock(void *menuOwner, MenuBuildState *menu) {
    Player *owner;
    s32 channel;
    Shared_World *world;
    u8 kept;
    u8 *src;
    u8 *dst;
    s32 i;

    if (g_pakUseScannedChannel != 0) {
        channel = g_introSelectedItem;
    } else {
        channel = menu->input->port;
    }
    if (Snapshot_CheckStatusPrompt(menu, channel, 0) != 0) {
        g_pakMenuPromptAccepted = 1;
        return 1;
    }
    if (g_pakAlternateOptionEnabled != 0) {
        owner = Playerai_FindPlayerByController(&g_playerViewRenderContext, menu->input);
        world = &g_world;
        kept = g_frontendSavedVideoModeIndex[0];
        *(Copy70 *)&owner->state = g_controllerPakSnapshotPayload->save.player;
        *(Copy584 *)&g_gameSettings = g_controllerPakSnapshotPayload->save.world;
        g_gameSettings.counters.m_GameTimeFifteenth = g_controllerPakSnapshotPayload->save.view[0];
        g_controllerPakPreviewSeconds[0] = g_controllerPakSnapshotPayload->save.view[1];
        g_controllerPakPreviewMinutes[0] = g_controllerPakSnapshotPayload->save.view[2];
        g_controllerPakPreviewHours[0] = g_controllerPakSnapshotPayload->save.view[3];
        g_persistedOptionUnlockFlags[0] = g_menuOptionAvailabilityFlags;
        g_frontendSavedVideoModeIndex[0] = kept;
        src = g_controllerPakSnapshotPayload->save.name;
        dst = g_worldSnapshotNoteData;
        for (i = 0; i < world->noteCount; i++) {
            *dst++ = *src++;
        }
        /* The pre-fold s32 view stores at +0/+4 and addresses the dialog at 362 * 4. */
        g_gameStateBlock.busy = 0;
        ((s32 *)&g_gameStateBlock)[1] = 0;
        Menu_OpenDialog(((char *)&g_gameStateBlock + 0x5A8), g_pakRestoreBlockPromptText, owner, owner->controllerProfile, 0);
    } else if (Note_DeleteNote(channel, g_controllerPakOverwriteNoteIndex) == 0) {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakNoteDeleteSucceededDialogResource, menu->player, menu->input, menu->extraArgument);
    } else {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, g_pakNoteDeleteFailedDialogResource, menu->player, menu->input, menu->extraArgument);
    }
    return 1;
}

#if defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Text callback that writes the rank title matching g_pakProfileRankScore into the end of a text line.
 * @param item Text entry whose first line MUST hold at least 11 characters.
 * @return Always 0.
 * @behavior Picks one of 12 titles for scores below 50, 150, 300, 500, 800, 1300, 2000, 3000, 4500, 6500, 9999, or
 * from 9999 up, and overwrites the last 11 characters of the line with it.
 */
s32 Snapshot_UpdateScoreTitle(MenuBuildEntry *item) {
    char *title;
    u8 *dest;
    s32 i;
    s32 score;

    title = 0;
    score = g_pakProfileRankScore;
    if (g_pakProfileRankScore < 50) {
        title = g_pakRankScoreTitles[0];
    } else if (score >= 50 && score < 150) {
        title = g_pakRankScoreTitles[1];
    } else if (score >= 150 && score < 300) {
        title = g_pakRankScoreTitles[2];
    } else if (score >= 300 && score < 500) {
        title = g_pakRankScoreTitles[3];
    } else if (score >= 500 && score < 800) {
        title = g_pakRankScoreTitles[4];
    } else if (score >= 800 && score < 1300) {
        title = g_pakRankScoreTitles[5];
    } else if (score >= 1300 && score < 2000) {
        title = g_pakRankScoreTitles[6];
    } else if (score >= 2000 && score < 3000) {
        title = g_pakRankScoreTitles[7];
    } else if (score >= 3000 && score < 4500) {
        title = g_pakRankScoreTitles[8];
    } else if (score >= 4500 && score < 6500) {
        title = g_pakRankScoreTitles[9];
    } else if (score >= 6500 && score < 9999) {
        title = g_pakRankScoreTitles[10];
    } else if (score >= 9999) {
        title = g_pakRankScoreTitles[11];
    }
    dest = *item->strings;
    dest += Menu_CountLineChars(item) - 11;
    if (title != 0) {
        for (i = 0; i < 11; i++) {
            *dest++ = *title++;
        }
    }
    return 0;
}
#endif

#if defined(VERSION_DE)
/**
 * Text callback that writes the rank text matching the loaded profile's score into a label.
 * @param label Label whose table points at a text with at least 20 writable characters.
 * @return Always 0.
 * @behavior Picks one of 12 texts by the score bands 50, 150, 300, 500, 800, 1300, 2000, 3000, 4500, 6500 and 9999
 * applied to g_pakLoadedProfile.values[2], and copies 12 bytes of it after the first 8 characters.
 */
s32 Snapshot_UpdateThresholdLabel(struct MenuBuildEntry *label) {
    u32 v = g_pakLoadedProfile.values[2];
    char *src = 0;
    char *dst;
    s32 i;
    if (v < 50) src = g_pakRankThresholdTexts[0];
    else if (v >= 50 && v < 150) src = g_pakRankThresholdTexts[1];
    else if (v >= 150 && v < 300) src = g_pakRankThresholdTexts[2];
    else if (v >= 300 && v < 500) src = g_pakRankThresholdTexts[3];
    else if (v >= 500 && v < 800) src = g_pakRankThresholdTexts[4];
    else if (v >= 800 && v < 1300) src = g_pakRankThresholdTexts[5];
    else if (v >= 1300 && v < 2000) src = g_pakRankThresholdTexts[6];
    else if (v >= 2000 && v < 3000) src = g_pakRankThresholdTexts[7];
    else if (v >= 3000 && v < 4500) src = g_pakRankThresholdTexts[8];
    else if (v >= 4500 && v < 6500) src = g_pakRankThresholdTexts[9];
    else if (v >= 6500 && v < 9999) src = g_pakRankThresholdTexts[10];
    else if ((s32)v >= 9999) src = g_pakRankThresholdTexts[11];
    dst = *(char **)label->table;
    dst += 8;
    if (src != 0) {
        i = 0;
        do { *dst++ = *src++; i++; } while (i < 12);
    }
    return 0;
}
#endif
