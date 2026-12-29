#include "Ai/cteamselect.h"
#include "Menu/built_menu.h"
#include "Menu/Pak/Snapshot/snapshot_checkeuropeansaveavailability_symbols.h"
#include "Menu/pak_profile_prompt_views.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Control/control.h"
#include "Resmgr/resmgr_string_memory.h"
#if ((defined(VERSION_EU)))
#endif
#if ((defined(VERSION_EU)))
#endif
#include "Menu/Pak/snapshot_payload.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/Cinema/cinema.h"
#include "Common/resourcelockstate.h"
#include "Common/cache_allocateresource.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#include "Common/pak_save_text.h"
#endif
#include "Menu/pak_load.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif
#include "Common/packed_callback_symbols.h"
#include "Common/pakqueuestate.h"
#include "Engine/defs.h"
#include "Menu/Items/Scene/scene_updatependingobjects.h"
#include "Menu/Pak/note.h"
#include "Common/game_session.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif
#include "Menu/Pak/timer.h"
#include "Menu/menu.h"
#include "Pickup/pickup_cancollect.h"
#include "Menu/Pak/profile_preview_and_line_text.h"
#include "Menu/menu_event_handlers.h"
#include "Cache/cache_allocateresourceat.h"
#include "Menu/Pak/snapshot.h"

/**
 * Reopens the menu's own prompt dialog for stages that need no special cancel path, after checking the pak on the
 * menu's channel.
 * @param menu Pak menu whose prompt, player and slot are used. MUST be non-null with a valid slot unless a scanned
 * channel is in use.
 * @behavior Calls Snapshot_CheckStatusPrompt in quiet mode on the scanned channel (when g_pakUseScannedChannel is
 * set) or the slot's port, which probes the pak and may open a pak dialog. A nonzero result sets
 * g_pakMenuPromptAccepted. In both cases menu->extraArgument is then opened on the shared dialog owner of
 * g_playerViewRenderContext.
 */
static __inline__ void pakShow_timerCancelpendingoperation(MenuBuildState *menu) {
    s32 channel;
    if (g_pakUseScannedChannel) channel = g_introSelectedItem;
    else channel = menu->input->port;
    if (Snapshot_CheckStatusPrompt(menu, channel, 1)) {
        g_pakMenuPromptAccepted = 1;
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, menu->extraArgument, menu->player, menu->input, 0);
    } else {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, menu->extraArgument, menu->player, menu->input, 0);
    }
}

/**
 * Selects the prompt text that names a controller port.
 * @param channel Address of the port number, read only. MUST be non-null.
 * @return g_pakControllerPortPrompts entry 1, 2 or 3 for that port, otherwise entry 0.
 * @behavior Reads the port and the prompt table only.
 */
static __inline__ struct MenuBuildDefinition *pakPrompt_timerCancelpendingoperation(s32 *channel) {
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
 * Selects the replacement prompt that matches the active save or load mode when an operation is cancelled.
 * @param menu Pak menu. Its slot MUST be valid in profile save mode.
 * @return In save mode, the port prompt for the slot's port when g_pakProfileLoadMode_de is set, else null. In load
 * mode, g_pakStatusPromptAlternate when g_pakProfileLoadMode_de is set, else g_controllerPakNotReadyDialogResource.
 * Null when neither mode is active.
 * @behavior Reads the mode flags only.
 */
static __inline__ void *menuPrompt_timerCancelpendingoperation(MenuBuildState *menu) {
    s32 channel;
    struct MenuBuildDefinition *prompt;
        prompt = 0;
        if (g_pakSaveMenuActiveDe) {
            if (g_pakProfileLoadMode_de) {
                channel = menu->input->port;
                prompt = pakPrompt_timerCancelpendingoperation(&channel);
            }
        } else if (g_pakProfileLoadActive) {
            prompt = g_controllerPakNotReadyDialogResource;
            if (g_pakProfileLoadMode_de) prompt = g_pakStatusPromptAlternate;
        }
    return prompt;
}

/* Dialog resources are opaque ROM addresses. The list-builder ABI carries
 * player, slot, and optional formatting data as three raw 32-bit words. */
/**
 * Backs out of a pending pak action and returns the player to the dialog that fits the current load stage.
 * @param menuOwner Not used.
 * @param menu Pak menu holding the prompt, player and slot. MUST be non-null.
 * @return Always 1.
 * @behavior Stages 0, 3 and 4 of g_frontendResourceLoadStage check the pak and reopen menu->extraArgument on the shared
 * owner. Stages 1 and 2 set g_pakMenuPromptAccepted and clear g_pakCancelStateWord; with a scanned channel they
 * only set g_pakRecheckRequested, otherwise they open the mode prompt (or menu->extraArgument) in the player's camera
 * message list, or the shared owner when there is no player. Any other stage does nothing.
 * @note The dialog call after the switch is unreachable: every case returns. Its locals are never assigned.
 */
s32 Timer_CancelPendingOperation(void *menuOwner, MenuBuildState *menu) {
    s32 channel;
    void *prompt;
    void *owner;
    Player *player;
    ControllerProfile *slot;
    switch (g_frontendResourceLoadStage) {
    case 4: pakShow_timerCancelpendingoperation(menu); return 1;
    case 3: pakShow_timerCancelpendingoperation(menu); return 1;
    case 0: pakShow_timerCancelpendingoperation(menu); return 1;
    case 1:
    case 2:
        g_pakMenuPromptAccepted = 1;
        g_pakCancelStateWord = 0;
        if (g_pakUseScannedChannel) {
            g_pakRecheckRequested = 1;
            return 1;
        }
        prompt = menuPrompt_timerCancelpendingoperation(menu);
        if (!prompt) prompt = menu->extraArgument;
        if (menu->player) owner = (char *)&((GameplayCamera *)menu->player->camera)->messageList;
        else owner = &g_playerViewRenderContext.dialogOwner;
        Menu_OpenDialog(owner, prompt, menu->player, menu->input, 0);
        return 1;
    default: return 1;
    }
    Menu_OpenDialog(owner, prompt, player, slot, 0);
    return 1;
}

/**
 * Chooses the controller port with a usable Controller Pak when none has been chosen yet.
 * @behavior Does nothing unless g_introSelectedItem is -1. Otherwise probes ports 0 to 3 in order with
 * Note_ProbeStatus (which updates each probed port's cached pak state) and stores in g_introSelectedItem the first
 * port whose Note_GetStatus is not -2, or -1 when all four report -2.
 */
void Timer_SelectAvailableChannel(void) {
    s32 channel;
    s32 attempts;
    s32 unavailable;
    if (g_introSelectedItem == -1) {
        channel = 0;
        attempts = 0;
    unavailable = -2;
        do {
            Note_ProbeStatus(channel);
            if (Note_GetStatus(channel) != unavailable) {
                break;
            }
            channel += 1;
            if (channel >= 4) {
                channel = 0;
            }
            attempts += 1;
        } while (attempts < 4);
        if (attempts == 4) {
            channel = -1;
        }
        g_introSelectedItem = channel;
    }
}

/**
 * Tells whether a controller port has been chosen for the pak menus.
 * @return 1 when g_introSelectedItem is not -1, otherwise 0.
 * @behavior Reads g_introSelectedItem only.
 */
s32 Timer_HasSelectedChannel(void) {
    return g_introSelectedItem != -1;
}

/**
 * Withdraws the pending player message so the pak menus no longer show it.
 * @behavior Sets g_pakPlayerMessagePending to 0.
 */
void Timer_ClearTimerFlag(void) {
    g_pakPlayerMessagePending = 0;
}

#if defined(VERSION_US)
const unsigned int k_TimerCancelpendingoperationEncodedWords[1] = {
    0x00000000,
};
#endif

#if defined(VERSION_EU)
const unsigned int k_timerCancelPendingOperationPad[1] = {
    0x00000000,
};
#endif

#if defined(VERSION_DE) || defined(VERSION_US)
#if defined(VERSION_DE)
unsigned int k_InitialZeroWords[1] = {
    0x00000000,
};
#endif
#endif

#if !(defined(VERSION_DE) || defined(VERSION_EU))
/* Keep the original state dispatch and shared exit ordering. */
/**
 * Sets the cancel entry's label to match the current load stage.
 * @param field Menu entry whose text is set. MUST be non-null.
 * @return Always 0.
 * @behavior Sets field->text to s_nodeAlternateFieldText for stages 1 and 2 of g_frontendResourceLoadStage and to
 * s_nodeDefaultFieldText for every other value.
 */
s32 Frontend_SelectPakActionLabel(struct MenuBuildEntry *field) {
    u32 state = g_frontendResourceLoadStage;

    if (state >= 5) {
        goto state_other;
    }
    switch (state) {
        case 0: goto state_other;
        case 1: goto state_alternate;
        case 2: goto state_alternate;
        case 3: goto state_three;
        case 4: goto state_four;
    }
state_other:
    field->text = s_nodeDefaultFieldText;
    goto done;
state_three:
    field->text = s_nodeDefaultFieldText;
    goto done;
state_four:
    field->text = s_nodeDefaultFieldText;
    goto done;
state_alternate:
    field->text = s_nodeAlternateFieldText;
done:
    return 0;
}
#endif
#if defined(VERSION_EU_X)
unsigned int k_FrontendCreateprofileresetscreeneuropeanEncodedWords[1] = {
    0x0043D414,
};
#endif
#if defined(VERSION_EU)
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Tells whether a company code and game code pair identifies this game's notes in the selected language.
 * @param code Company code string.
 * @param name Game code string.
 * @return 1 when name is 4 characters, code is 2 and both equal the language's entries, otherwise 0.
 * @behavior Compares against g_pakLegacySnapshotGameNames and g_pakCompanyCodes indexed by the language in
 * g_gameSettings. Reads only.
 */
s32 Timer_MatchesGameIdentity(char *code, char *name) {
    Shared_Game *settings;
    if (XPlus_StringLength(name) == 4 && XPlus_StringLength(code) == 2) {
        settings = &g_gameSettings;
        if (XPlus_CompareStrings(name, g_pakLegacySnapshotGameNames[settings->language]) == 0 &&
            XPlus_CompareStrings(code, g_pakCompanyCodes[settings->language]) == 0) {
            return 1;
        }
    }
    return 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
/**
 * Tells whether a company code and game code pair identifies this game's notes.
 * @param code Company code string.
 * @param name Game code string.
 * @return 1 when name is 4 characters, code is 2 and both equal the fixed identity, otherwise 0.
 * @behavior Compares against g_pakLegacySnapshotGameNameFixed and g_pakCompanyCodeFixed. Reads only.
 */
s32 Timer_MatchesGameIdentity(char *code, char *name) {
    if (XPlus_StringLength(name) == 4 && XPlus_StringLength(code) == 2 &&
        XPlus_CompareStrings(name, g_pakLegacySnapshotGameNameFixed) == 0 && XPlus_CompareStrings(code, g_pakCompanyCodeFixed) == 0) {
        return 1;
    }
    return 0;
}
#endif

/**
 * Converts a save block size in 256 byte pages to bytes, with zero standing for the full game snapshot.
 * @param block Page count, or 0 for the snapshot.
 * @return The byte count carried in a pointer-typed value: g_worldSnapshotNoteBytes + sizeof(SaveSnapshot) for 0,
 * otherwise block * 256. It is not an address.
 * @behavior Reads g_worldSnapshotNoteBytes when block is 0. No writes.
 */
char *Timer_GetSaveBlockByteCount(s32 block) {
    if (block == 0) {
        return g_worldSnapshotNoteBytes + sizeof(SaveSnapshot);
    }
    return (char *) (block << 8);
}

/**
 * Stores the checksum word that closes a saved snapshot, after its note data.
 * @param offset Address of the snapshot, passed as an integer.
 * @param value Checksum word to store.
 * @behavior Writes value at offset + g_worldSnapshotNoteBytes + offsetof(SaveSnapshot, name).
 * @hazard No range or null check. The address MUST be word aligned and lie inside a buffer of at least the full
 * snapshot size.
 */
void Timer_SetSaveTrailerValue(s32 offset, s32 value) {
    ((SaveSnapshotTrailer *)(g_worldSnapshotNoteBytes + offset + offsetof(SaveSnapshot, name)))->checksum = value;
}

/**
 * Reads the checksum word at the end of a block that records its own byte length.
 * @param block Block whose first word is its total length in bytes.
 * @return The last word of the block, at byte offset length - 4.
 * @behavior Reads the length word and the trailer word only.
 * @hazard The stored length is trusted. A corrupt or unaligned value reads outside the block.
 */
s32 Timer_GetSaveTrailerValue(s32 *block) {
    return ((s32 *) (block[0] + (s32) block))[-1];
}

/**
 * Replaces a save buffer with a freshly zeroed one of the requested size.
 * @param handle Holds the resource handle. Any block already held is released first, and the new one is stored
 * here.
 * @param data Receives the address of the block's data.
 * @param units Size in 256 byte pages, or 0 for the full snapshot size (g_worldSnapshotNoteBytes +
 * sizeof(SaveSnapshot)).
 * @behavior When *handle is set, compacts the resource cache and releases it. Allocates a new cache resource,
 * writes *handle and *data, and fills the data with zeros.
 * @hazard The allocation result is not checked for null before use.
 */
void Timer_AllocateSaveBlock(void ***handle, void **data, s32 units) {
    struct CacheResourceNode *block;
    void *first;

    if (*handle != 0) {
        Cache_DrainAndCompactResources(0);
        Cache_ReleaseResource(0, *handle);
    }
    if (units != 0) {
        units <<= 8;
    } else {
        units = (s32)(g_worldSnapshotNoteBytes + sizeof(SaveSnapshot));
    }
    block = Cache_AllocateResource(0, units, 51, g_pakSingleSaveBlockName);
    *handle = (void **)block;
    first = block->data;
    *data = first;
    XPlus_FillMemory(first, 0, units);
}

/**
 * Frees the save snapshot and loaded note buffers used by the pak menus.
 * @behavior Releases g_pakSnapshotResourceHandle and g_pakLoadedNoteResourceHandle when set, compacting the cache
 * first if either is. Clears both handles, g_pakSaveSnapshot and g_controllerPakSnapshotPayload.
 */
void Timer_ReleaseSaveBlocks(void) {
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
}

/**
 * Stages a player's saved profile settings in the controller record that a pak save writes.
 * @param owner Player whose settings are captured. owner and owner->profile MUST be valid.
 * @behavior Copies the flag byte, the four halfwords and the eight name bytes into g_pakControllerRecord and zeroes
 * its bytes 9 to 11. The record's checksum is not updated.
 */
void Timer_CapturePlayerProfile(struct Player *owner) {
    PlayerSettings *settings = owner->profile;
    s32 i;

    g_pakControllerRecord.flag = settings->character;
    g_pakControllerRecord.values[0] = settings->totalSuicide;
    g_pakControllerRecord.values[1] = settings->totalDeaths;
    g_pakControllerRecord.values[2] = settings->score;
    g_pakControllerRecord.values[3] = settings->resultScore;
    g_pakControllerRecord.clearedBytes[0] = 0;
    g_pakControllerRecord.clearedBytes[1] = 0;
    g_pakControllerRecord.clearedBytes[2] = 0;
    for (i = 0; i < 8; i++) {
        g_pakControllerRecord.bytes[i] = settings->name[i];
    }
}

/**
 * Applies the profile settings held in the staged controller record to a player.
 * @param owner Player whose settings are overwritten. owner and owner->profile MUST be valid.
 * @behavior Copies the flag byte, four halfwords and eight name bytes from g_pakControllerRecord into
 * owner->settings. No checksum is verified here.
 */
void Pak_ApplyStagedPlayerProfile(struct Player *owner) {
    PlayerSettings *settings = owner->profile;
    s32 i;

    settings->character = g_pakControllerRecord.flag;
    settings->totalSuicide = g_pakControllerRecord.values[0];
    settings->totalDeaths = g_pakControllerRecord.values[1];
    settings->score = g_pakControllerRecord.values[2];
    settings->resultScore = g_pakControllerRecord.values[3];
    for (i = 0; i < 8; i++) {
        settings->name[i] = g_pakControllerRecord.bytes[i];
    }
}

/**
 * Restores the game session from the loaded snapshot while keeping the current video resolution.
 * @param player Player whose state block is overwritten. MUST be non-null.
 * @behavior Copies the snapshot's player block into the player's state and its world block over g_gameSettings,
 * sets the four game time counters from the snapshot view words, mirrors world word 1 into
 * g_persistedOptionUnlockFlags, restores resolution from g_frontendSavedVideoModeIndex, and copies the saved note
 * bytes into g_worldSnapshotNoteData.
 * @hazard g_controllerPakSnapshotPayload MUST be loaded and verified. The note byte count is taken from
 * g_world.noteCount, not from the snapshot.
 */
void Pak_RestoreSavedSession(Player *player) {
    Shared_World *world = &g_world;
    s32 i;
    u8 *from, *to;
    u8 saved = g_frontendSavedVideoModeIndex[0];
    *(Copy70 *)&player->state = g_controllerPakSnapshotPayload->save.player;
    *(Copy584 *)&g_gameSettings = g_controllerPakSnapshotPayload->save.world;
    g_gameSettings.counters.m_GameTimeFifteenth = g_controllerPakSnapshotPayload->save.view[0];
    g_gameSettings.counters.m_GameTimeSeconds = g_controllerPakSnapshotPayload->save.view[1];
    g_gameSettings.counters.m_GameTimeMinutes = g_controllerPakSnapshotPayload->save.view[2];
    g_gameSettings.counters.m_GameTimeHours = g_controllerPakSnapshotPayload->save.view[3];
    g_persistedOptionUnlockFlags[0] = ((Copy584 *)&g_gameSettings)->words[1];
    g_gameSettings.resolution = saved;
    from = g_controllerPakSnapshotPayload->save.name;
    to = g_worldSnapshotNoteData;
    for (i = 0; i < world->noteCount; i++) *to++ = *from++;
}

/**
 * Gives the controller port that a pak menu works with.
 * @param record Pak menu. record->input MUST be valid unless a scanned channel is in use.
 * @return g_introSelectedItem (possibly -1) while g_pakUseScannedChannel is set, otherwise the controller port of
 * the menu's owner.
 * @behavior Reads only.
 */
s32 Pak_GetMenuChannel(struct MenuBuildState *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->input->port;
}

/**
 * Gives the controller port used by the menu pak change check.
 * @param record Pak menu. record->input MUST be valid unless a scanned channel is in use.
 * @return g_introSelectedItem (possibly -1) while g_pakUseScannedChannel is set, otherwise the owner's controller
 * port.
 * @behavior Reads only.
 */
static inline s32 Pak_GetMenuChannel_timerCheckmenupakchange(struct MenuBuildState *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->input->port;
}

/**
 * Watches the menu's controller port for a swapped pak and raises the matching status dialog.
 * @param record Pak menu.
 * @return g_pakMenuPromptAccepted: 0 while nothing has been raised, nonzero once a prompt is accepted.
 * @behavior Does nothing further once the flag is set or when the channel is -1. When Control_PeekPakChange reports
 * a change, runs Snapshot_CheckStatusPrompt (which probes the pak, consumes the change and may open a dialog) and
 * sets g_pakMenuPromptAccepted on a nonzero result.
 */
s32 Timer_CheckMenuPakChange(struct MenuBuildState *record) {
    if (g_pakMenuPromptAccepted == 0) {
        if (Pak_GetMenuChannel_timerCheckmenupakchange(record) != -1) {
            if (Control_PeekPakChange(Pak_GetMenuChannel_timerCheckmenupakchange(record)) != 0) {
                if (Snapshot_CheckStatusPrompt(record, Pak_GetMenuChannel_timerCheckmenupakchange(record), 0) != 0) {
                    g_pakMenuPromptAccepted = 1;
                }
            }
        }
    }
    return g_pakMenuPromptAccepted;
}

/**
 * Gives the controller port used by the changed channel check.
 * @param record Pak menu. record->input MUST be valid unless a scanned channel is in use.
 * @return g_introSelectedItem (possibly -1) while g_pakUseScannedChannel is set, otherwise the owner's controller
 * port.
 * @behavior Reads only.
 */
static inline s32 Pak_GetMenuChannel_timerGetprompttext(struct MenuBuildState *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->input->port;
}

/**
 * Watches the menu's controller port for a swapped pak; same logic as Timer_CheckMenuPakChange, used by a different
 * menu entry.
 * @param record Pak menu.
 * @return g_pakMenuPromptAccepted: 0 while nothing has been raised, nonzero once a prompt is accepted.
 * @behavior Does nothing further once the flag is set or when the channel is -1. When Control_PeekPakChange reports
 * a change, runs Snapshot_CheckStatusPrompt (which probes the pak, consumes the change and may open a dialog) and
 * sets g_pakMenuPromptAccepted on a nonzero result.
 */
s32 Timer_CheckChangedMenuChannel(struct MenuBuildState *record) {
    if (g_pakMenuPromptAccepted == 0) {
        if (Pak_GetMenuChannel_timerGetprompttext(record) != -1) {
            if (Control_PeekPakChange(Pak_GetMenuChannel_timerGetprompttext(record)) != 0) {
                if (Snapshot_CheckStatusPrompt(record, Pak_GetMenuChannel_timerGetprompttext(record), 0) != 0) {
                    g_pakMenuPromptAccepted = 1;
                }
            }
        }
    }
    return g_pakMenuPromptAccepted;
}

/**
 * Latches a one time request the first time Start is seen on the entry's controller.
 * @param record Menu entry whose extra pointer is the controller profile. MUST be valid.
 * @return g_pakRequestLatched.
 * @behavior When the Start button bit (0x1000) is set and g_pakStartButtonLatched is clear, sets both
 * g_pakRequestLatched and g_pakStartButtonLatched to 1.
 */
s32 Timer_LatchControllerRequest(struct MenuBuildEntry *record) {
    if ((((struct ControllerProfile *)record->extra)->buttons & 0x1000) && g_pakStartButtonLatched == 0) {
        g_pakRequestLatched = 1;
        g_pakStartButtonLatched = 1;
    }
    return g_pakRequestLatched;
}

/**
 * Per frame update of the pak manager: polls input and pak insertion, then decides whether the menu may proceed.
 * @param menu Pak manager menu, passed on to Snapshot_CheckStatusPrompt.
 * @return g_pakMenuPromptAccepted.
 * @behavior While g_pakRequestLatched is clear, commits controller inputs and tracks pak changes; if still clear,
 * sets g_pakRecheckRequested when g_pakUsable is set, clears g_pakScanActive and sets g_pakMenuPromptAccepted. If
 * the accepted flag is still clear and a chosen port reports a pak change whose status check is nonzero, clears
 * g_pakScanActive and sets the flag.
 */
s32 Timer_UpdateManagerStatus(void *menu) {
    if (g_pakRequestLatched == 0) {
        SetN64_CommitSessionInputs(&g_gameSession);
        Control_TrackControllerPakChanges();
        if (g_pakRequestLatched == 0) {
            if (g_pakUsable != 0) {
                g_pakRecheckRequested = 1;
            }
            g_pakScanActive = 0;
            g_pakMenuPromptAccepted = 1;
        }
    }
    if (g_pakMenuPromptAccepted == 0) {
        if ((g_introSelectedItem != -1) && (Control_PeekPakChange(g_introSelectedItem) != 0) && (Snapshot_CheckStatusPrompt(menu, g_introSelectedItem, 0) != 0)) {
            g_pakScanActive = 0;
            g_pakMenuPromptAccepted = 1;
        }
    }
    return g_pakMenuPromptAccepted;
}

/**
 * Reports which controller port a menu entry works on, along with its selection value.
 * @param record Menu entry whose extra pointer is the pak menu slot; used only without a scanned channel.
 * @param out Receives the port. MUST be non-null.
 * @return 0 while g_pakUseScannedChannel is set, otherwise record->selection.
 * @behavior Writes *out with g_introSelectedItem (possibly -1) or the slot's controller port.
 */
s32 Timer_GetChannelAndResult(struct MenuBuildEntry *record, s32 *out) {
    s32 value;
    s32 result;

    if (g_pakUseScannedChannel != 0) {
        value = g_introSelectedItem;
        result = 0;
    } else {
        value = ((struct ControllerProfile *)record->extra)->port;
        result = record->selection;
    }
    *out = value;
    return result;
}

/**
 * Refreshes the cached pak state of the port a pak menu works with.
 * @param record Pak menu. record->input MUST be valid unless a scanned channel is in use.
 * @behavior Calls Note_ProbeStatus on g_introSelectedItem while g_pakUseScannedChannel is set, otherwise on the
 * owner's port.
 * @hazard A scanned channel of -1 is passed through unchecked and indexes before the per port tables.
 */
void Timer_ProbeMenuChannel(struct MenuBuildState *record) {
    s32 value;

    if (g_pakUseScannedChannel != 0) {
        value = g_introSelectedItem;
    } else {
        value = record->input->port;
    }
    Note_ProbeStatus(value);
}

/**
 * Leaves the pak menu: disables the pak of a port and makes the world's stored menu selection current.
 * @param owner Not used.
 * @param object Controller port number (0 to 3) passed in a pointer argument.
 * @behavior Clears the port's pak enabled flag, then calls Scene_SetSelection on g_world with selectionValues[3]
 * and mode 2, which freezes the scene and plays the selection sound unless the value is 999.
 */
void Timer_ReturnToWorldMenu(void *owner, void *object) {
    Control_DisableControllerPak(object);
    Scene_SetSelection(&g_world, g_world.selectionValues[3], 2);
}

/**
 * Searches the cached note table of a port for a note with the given decoded name.
 * @param callerContext Not used.
 * @param rightString Terminated text to match.
 * @param index Controller port, 0 to 3.
 * @param noteIndexOut Receives the first matching slot; MAY be null. Unchanged when nothing matches.
 * @return 1 when a note matches, otherwise 0.
 * @behavior Decodes the first 15 characters of each of the 16 slot names and compares them exactly. Reads cached
 * data only.
 * @hazard The result of Note_GetNoteGameName is ignored. The port MUST be ready, otherwise an uninitialized pointer
 * is decoded.
 */
s32 Timer_FindNoteByGameName(void *callerContext, void *rightString, s32 index, s32 *noteIndexOut) {
    char game_name[16];
    s32 gameRef;
    s32 noteIndex;
    for(noteIndex=0;noteIndex<16;noteIndex++) {
        Note_GetNoteGameName(index,noteIndex,&gameRef);
        Note_DecodeNoteText(gameRef,&game_name,16);
        if(XPlus_CompareStrings(&game_name,rightString)==0) {
            if(noteIndexOut) *noteIndexOut=noteIndex;
            return 1;
        }
    }
    return 0;
}

/**
 * Gives the prompt text that names a controller port.
 * @param promptOwner Not used.
 * @param kind Controller port, 0 to 3.
 * @return g_pakControllerPortPrompts[kind], or entry 0 for any other value.
 * @behavior Reads the prompt table only.
 */
struct MenuBuildDefinition *Timer_GetPromptByKind(int promptOwner, int kind) {
    switch (kind) {
    case 0:
    default:
        return &g_pakControllerPortPrompts[0];
    case 1:
        return &g_pakControllerPortPrompts[1];
    case 2:
        return &g_pakControllerPortPrompts[2];
    case 3:
        return &g_pakControllerPortPrompts[3];
    }
}

/**
 * Gets the controller port whose prompt is shown.
 * @param menu Pak menu. menu->input MUST be valid unless a scanned channel is in use.
 * @param channel Receives g_introSelectedItem while g_pakUseScannedChannel is set, otherwise the owner's port.
 * @behavior Writes *channel only.
 */
static inline void Pak_GetPromptChannel_timerGetprompttext(struct MenuBuildState *menu, s32 *channel) {
    if (g_pakUseScannedChannel != 0) {
        *channel = g_introSelectedItem;
    } else {
        *channel = menu->input->port;
    }
}

/**
 * Selects the prompt text that names a controller port.
 * @param channel Controller port.
 * @return g_pakControllerPortPrompts entry 1, 2 or 3 for that port, otherwise entry 0.
 * @behavior Reads the prompt table only.
 */
static inline struct MenuBuildDefinition *Pak_GetChannelPrompt_timerGetprompttext(s32 channel) {
    struct MenuBuildDefinition *prompt;
    switch (channel) {
    case 0:
    default:
        prompt = &g_pakControllerPortPrompts[0];
        break;
    case 1:
        prompt = &g_pakControllerPortPrompts[1];
        break;
    case 2:
        prompt = &g_pakControllerPortPrompts[2];
        break;
    case 3:
        prompt = &g_pakControllerPortPrompts[3];
        break;
    }
    return prompt;
}

/**
 * Picks the prompt text that belongs to the active pak menu mode.
 * @param menu Pak menu, used only to find the port in profile save mode.
 * @return In save mode, the port prompt when g_pakProfileLoadMode_de is set, else null. In load mode,
 * g_pakStatusPromptAlternate when that flag is set, else g_controllerPakNotReadyDialogResource. Otherwise
 * g_pakDialogPromptScannedChannel with a scanned channel, else null.
 * @behavior Reads the mode flags only; the pak itself is not accessed.
 */
struct MenuBuildDefinition *Timer_GetPromptText(struct MenuBuildState *menu) {
    s32 channel;
    struct MenuBuildDefinition *text;

    text = 0;
    if (g_pakSaveMenuActiveDe != 0) {
        if (g_pakProfileLoadMode_de == 0) {
            return text;
        }
        Pak_GetPromptChannel_timerGetprompttext(menu, &channel);
        text = Pak_GetChannelPrompt_timerGetprompttext(channel);
    } else if (g_pakProfileLoadActive != 0) {
        text = g_controllerPakNotReadyDialogResource;
        if (g_pakProfileLoadMode_de != 0) {
            text = g_pakStatusPromptAlternate;
        }
    } else if (g_pakUseScannedChannel != 0) {
        text = g_pakDialogPromptScannedChannel;
    }
    return text;
}

/**
 * Finds the next controller port with a usable Controller Pak, for cycling through ports.
 * @param currentChannel Port to start after, or -1 to start at port 0.
 * @return The first port whose status is not -2, or -1 when all four report -2. The current port is tried last.
 * @behavior Probes up to four ports with Note_ProbeStatus, wrapping from 3 to 0, which updates their cached pak
 * state. g_introSelectedItem is not changed.
 */
s32 Timer_FindNextAvailableChannel(s32 currentChannel) {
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

/* The EU builds compile a different original body for Timer_UpdateManagerChannelLabel; each version keeps its own. */
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Sets the pak manager's channel label for the current mode, writing the scanned port number into it.
 * @param field Label entry to update.
 * @return Always 0.
 * @behavior In save mode picks the profile or snapshot channel label. Otherwise, with a scanned channel, selects
 * the numbered label and overwrites the last character of its line, editing the string in place, with the port
 * number plus one. Without either, leaves the entry unchanged.
 */
s32 Timer_UpdateManagerChannelLabel(struct MenuBuildEntry *field) {
    char *text;
    s32 value;

    if (g_pakProfileLoadMode_de != 0 && g_pakSaveMenuActiveDe != 0) {
        field->table = g_pakSaveMenuProfileChannelLabels;
    } else if (g_pakProfileLoadMode_de == 0 && g_pakSaveMenuActiveDe != 0) {
        field->table = g_pakSaveMenuSnapshotChannelLabels;
    } else if (g_pakUseScannedChannel != 0) {
        value = g_introSelectedItem;
        field->table = g_pakScannedChannelNumberLabels;
        text = g_pakScannedChannelNumberLabels[0];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 1), g_pakChannelDigitFormat, value + 1);
    }
    return 0;
}

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/**
 * Sets the pak manager's channel label for the current mode, writing the scanned port number into it.
 * @param field Label entry to update.
 * @return Always 0.
 * @behavior In save mode picks the profile or snapshot channel label. Otherwise, with a scanned channel, selects
 * the numbered label and overwrites the last character of its current language string, in place, with the port
 * number plus one. Without either, leaves the entry unchanged.
 */
s32 Timer_UpdateManagerChannelLabel(struct MenuBuildEntry *field) {
    char **table;
    char *text;
    s32 value;

    if (g_pakProfileLoadMode_de != 0) {
        if (g_pakSaveMenuActiveDe != 0) {
            field->table = g_pakSaveMenuProfileChannelLabels;
            goto done;
        }
    } else if (g_pakSaveMenuActiveDe != 0) {
        field->table = g_pakSaveMenuSnapshotChannelLabels;
        goto done;
    }
    if (g_pakUseScannedChannel != 0) {
        do {
            table = g_pakScannedChannelNumberLabelsByLanguage;
        } while (0);
        field->table = table;
        value = g_introSelectedItem;
        text = table[g_languageIndex];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 1), g_pakChannelNumberFormat, value + 1);
    }
done:
    return 0;
}

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Sets a pak menu's channel label, showing the owner's port number when no scanned channel is in use.
 * @param field Label entry to update.
 * @param pThis Pak menu; its owner MUST be valid when no scanned channel is in use.
 * @return Always 0.
 * @behavior With a scanned channel, sets the text to g_unlockedLevelResultLabel. Otherwise selects
 * g_pakOwnerChannelLabels, takes the entry for the game's language and overwrites the last character of the line
 * with the port number plus one, editing the string in place.
 */
s32 Timer_UpdateOwnerChannelLabel(struct MenuBuildEntry *field, MenuBuildState *pThis) {
    char *text;
    char **strings;
    s32 value;
    if (g_pakUseScannedChannel != 0) {
        field->table = g_unlockedLevelResultLabel;
    } else {
        value = pThis->input->port;
        strings = g_pakOwnerChannelLabels;
        field->table = strings;
        text = strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 1), g_pakChannelNumberFormat, value + 1);
    }
    return 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Sets a pak menu's channel label, showing the owner's port number when no scanned channel is in use.
 * @param field Label entry to update.
 * @param holder Pak menu; its owner MUST be valid when no scanned channel is in use.
 * @return Always 0.
 * @behavior With a scanned channel, sets the text to g_unlockedLevelResultLabel. Otherwise selects
 * g_pakOwnerChannelLabelFixed and overwrites the last character of the line with the port number plus one, editing
 * the string in place.
 */
s32 Timer_UpdateOwnerChannelLabel(MenuBuildEntry *field, struct MenuBuildState *holder) {
    char *text;
    char **strings;
    s32 value;
    if (g_pakUseScannedChannel != 0) {
        field->table = g_unlockedLevelResultLabel;
    } else {
        value = holder->input->port;
        strings = (char **)g_pakOwnerChannelLabelFixed;
        field->table = strings;
        text = *strings;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 1),
                        g_pakChannelDigitFormat, value + 1);
    }
    return 0;
}

#endif
#endif

/**
 * Sets the choice label that fits the pak operation mode and the selected option.
 * @param field Menu entry whose text is set.
 * @param optionPtr Selected option number. MUST be non-null.
 * @return Always 0.
 * @behavior In load mode picks the profile or snapshot load label. In save mode, options 3 to 18 give the note slot
 * label, 21 gives g_unlockedLevelResultLabel, others the profile or snapshot save label. Otherwise a scanned
 * channel gives the scanned label, and without one the text is left unchanged.
 */
s32 Timer_UpdateOperationChoiceLabel(struct MenuBuildEntry *field, s16 *optionPtr) {
    s32 option;
    u32 rel;

    option = *optionPtr;
    rel = option - 3;
    if (g_pakProfileLoadActive != 0) {
        if (g_pakProfileLoadMode_de != 0) {
            field->table = g_pakProfileLoadProfileChoiceLabels;
        } else {
            field->table = g_pakProfileLoadSnapshotChoiceLabels;
        }
        goto done;
    }
    if (g_pakSaveMenuActiveDe != 0) {
        if (rel < 16) {
            field->table = g_pakSaveMenuNoteSlotChoiceLabels;
            return 0;
        }
        if (option == 21) {
            field->table = g_unlockedLevelResultLabel;
        } else if (g_pakProfileLoadMode_de != 0) {
            field->table = g_pakSaveMenuProfileChoiceLabels;
        } else {
            field->table = g_pakSaveMenuSnapshotChoiceLabels;
        }
        goto done;
    }
    if (g_pakUseScannedChannel != 0) {
        field->table = g_pakScannedChannelChoiceLabels;
    }
done:
    return 0;
}

/**
 * Gives the pak manager its scanned channel heading.
 * @param record Menu entry to update.
 * @return Always 0.
 * @behavior Sets record->resource to g_pakScannedChannelManagerHeading while g_pakUseScannedChannel is set,
 * otherwise changes nothing.
 */
s32 Timer_SetManagerHeading(struct MenuBuildEntry *record) {
    if (g_pakUseScannedChannel != 0) {
        record->resource = (s32)(g_pakScannedChannelManagerHeading);
    }
    return 0;
}

/**
 * Switches the pak screen to its alternate prompt variant.
 * @behavior Sets g_pakAlternateOptionEnabled to 1, which selects the alternate labels and the ready dialog.
 */
void Timer_EnableAlternatePrompt(void) {
    g_pakAlternateOptionEnabled = 1;
}

/**
 * Switches the pak screen back to its normal prompt variant.
 * @behavior Sets g_pakAlternateOptionEnabled to 0.
 */
void Timer_DisableAlternatePrompt(void) {
    g_pakAlternateOptionEnabled = 0;
}

/**
 * Sets the prompt label that matches the alternate prompt state.
 * @param field Menu entry whose text is set.
 * @return Always 0.
 * @behavior Sets field->text to g_pakNoteLabelSlots while g_pakAlternateOptionEnabled is set, otherwise to
 * g_pakAlternatePromptDefaultLabel.
 */
s32 Timer_UpdateAlternatePromptLabel(struct MenuBuildEntry *field) {
    if (g_pakAlternateOptionEnabled != 0) {
        field->text = g_pakNoteLabelSlots;
    } else {
        field->text = g_pakAlternatePromptDefaultLabel;
    }
    return 0;
}

/**
 * Shows the difficulty of the save being previewed.
 * @param out Menu entry whose resource is set.
 * @return Always 0.
 * @behavior Reads the preview depth of g_controllerPakSnapshotPayload and sets out->resource to the normal label
 * for 16, the hard text for 32, and the easy label for 8 or any other value.
 * @hazard The snapshot payload MUST be loaded.
 */
int Timer_UpdatePreviewDepthLabel(MenuBuildEntry *out) {
    switch (g_controllerPakSnapshotPayload->preview.depth) {
    case 8:
    default:
        out->resource = (s32)(&g_pakPreviewDifficultyEasyLabel);
        break;
    case 16:
        out->resource = (s32)(&g_pakPreviewDifficultyNormalLabel);
        break;
    case 32:
        out->resource = (s32)(&g_difficultyHardText);
        break;
    }
    return 0;
}

/**
 * Writes the size of the previewed save, in 256 byte pages, into the end of a label.
 * @param field Label whose current language text is edited. The first line MUST be at least 3 characters.
 * @return Always 0.
 * @behavior Formats the preview value shifted right by 8 with g_pakPaddedCountFormat over the last 3 characters of
 * the line, modifying the string in place.
 * @hazard g_controllerPakSnapshotPayload MUST be loaded.
 */
s32 Timer_FormatPreviewPageCount(struct MenuBuildEntry *field) {
    s32 value = g_controllerPakSnapshotPayload->preview.value >> 8;
    char *text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->strings[g_languageIndex];
#else
        *field->strings;
#endif

    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 3), g_pakPaddedCountFormat, value);
    return 0;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define PREVIEW_VALUE_FORMAT g_pakTimerPreviewValueFormat
#else
#define PREVIEW_VALUE_FORMAT g_pakPreviewValueFormat
#endif

/**
 * Writes a numeric value of the previewed save into the end of a label.
 * @param field Label whose current language text is edited. The first line MUST be at least 2 characters.
 * @return Always 0.
 * @behavior Formats the payload's previewText value over the last 2 characters of the line, modifying the string in
 * place.
 * @hazard g_controllerPakSnapshotPayload MUST be loaded.
 */
s32 Timer_FormatPreviewValue(struct MenuBuildEntry *field) {
    s32 value = g_controllerPakSnapshotPayload->previewText.value;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    char *text = field->strings[g_languageIndex];
#else
    char *text = *field->strings;
#endif

    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), PREVIEW_VALUE_FORMAT, value);
    return 0;
}
#undef PREVIEW_VALUE_FORMAT

/**
 * Label callback that classifies the previewed save's handle and discards the answer.
 * @return Always 0.
 * @behavior Passes the preview handle to the resource range classifier (the menu code classifier in the German
 * build). The result is ignored and nothing is written.
 * @note The classifier has no side effects, so the call has no observable effect. g_controllerPakSnapshotPayload
 * MUST be loaded.
 */
s32 Timer_DispatchPreviewHandle(void) {

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Menu_ClassifyResourceRange
#else
Pickup_ClassifyMenuCode
#endif
(g_controllerPakSnapshotPayload->preview.handle);
    return 0;
}

/**
 * Writes the three position values of the previewed save as one dotted number at the end of a label.
 * @param field Label whose current language text is edited. The first line MUST be at least 9 characters.
 * @return Always 0.
 * @behavior Truncates the preview x, y and z to integers and formats them in the order z, y, x over the last 9
 * characters of the line, modifying the string in place.
 * @hazard g_controllerPakSnapshotPayload MUST be loaded.
 */
s32 Timer_FormatPreviewDottedTriple(struct MenuBuildEntry *field) {
    s32 x = g_controllerPakSnapshotPayload->preview.x;
    s32 y = g_controllerPakSnapshotPayload->preview.y;
    s32 z = g_controllerPakSnapshotPayload->preview.z;
    char *text =

#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->strings[g_languageIndex];
#else
        *field->strings;
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Defs_FormatThreeIntegers(text + (Menu_CountLineChars(field) - 9), g_pakDottedTripleFormat, z, y, x);
#else
    Defs_FormatThreeIntegers(text + (Menu_CountLineChars(field) - 9), g_pakFormatDottedTriple, z, y, x);
#endif
    return 0;
}

/**
 * Sets the action label that matches the alternate prompt state.
 * @param field Menu entry whose text is set.
 * @return Always 0.
 * @behavior Sets field->text to g_pakAlternateActionLabel while g_pakAlternateOptionEnabled is set, otherwise to
 * g_pakActionLabel.
 */
s32 Timer_UpdateAlternateActionLabel(struct MenuBuildEntry *field) {
    if (g_pakAlternateOptionEnabled != 0) {
        field->text = g_pakAlternateActionLabel;
    } else {
        field->text = g_pakActionLabel;
    }
    return 0;
}

/**
 * Opens the dialog for the selected row, replaced by the pak ready dialog in the alternate prompt state.
 * @param owner Not used.
 * @param record Selected menu, whose player, input and extraArgument (the row's dialog definition) are used.
 * @return Always 1.
 * @behavior Calls Menu_OpenDialog on g_matchEndingTeamWheelClose with g_controllerPakReadyDialogResource while
 * g_pakAlternateOptionEnabled is set, otherwise with record->extraArgument.
 */
s32 Timer_OpenSelectedPrompt(void *owner, struct MenuBuildState *record) {
    do {
        if (g_pakAlternateOptionEnabled != 0) {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_controllerPakReadyDialogResource, record->player, record->input, 0);
        } else {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, record->extraArgument, record->player, record->input, 0);
        }
    } while (0);
    return 1;
}

/**
 * Marks that a profile has been loaded so the preview shows the profile label.
 * @behavior Sets g_pakProfileLoaded to 1 and clears g_pakUseDefaultPreviewLabels.
 */
void Timer_EnableProfilePreview(void) {
    g_pakProfileLoaded = 1;
    g_pakUseDefaultPreviewLabels = 0;
}

/**
 * Returns the preview to its selected-entry labelling.
 * @behavior Clears both g_pakProfileLoaded and g_pakUseDefaultPreviewLabels.
 */
void Timer_ClearProfilePreview(void) {
    g_pakProfileLoaded = 0;
    g_pakUseDefaultPreviewLabels = 0;
}

/**
 * Disables two preview rows and switches the preview to its default label.
 * @param record Menu holding the rows. Entries 4 and 5 MUST exist.
 * @behavior Clears flag bits 0x01800000 of entries 4 and 5, clears g_pakProfileLoaded and sets
 * g_pakUseDefaultPreviewLabels.
 */
void Timer_DisablePreviewSelection(struct MenuBuildState *record) {
    record->entries[4].flags &= ~0x01800000;
    g_pakProfileLoaded = 0;
    g_pakUseDefaultPreviewLabels = 1;
    record->entries[5].flags &= ~0x01800000;
}

/**
 * Sets the preview's kind label from the profile preview state.
 * @param field Menu entry whose text is set.
 * @return Always 0.
 * @behavior Uses the profile label while g_pakProfileLoaded is set, else the default label while
 * g_pakUseDefaultPreviewLabels is set, else the selected label.
 */
s32 Timer_UpdatePreviewKindLabel(struct MenuBuildEntry *field) {
    if (g_pakProfileLoaded != 0) {
        field->text = g_pakPreviewKindLabelProfile;
    } else if (g_pakUseDefaultPreviewLabels != 0) {
        field->text = g_pakPreviewKindLabelDefault;
    } else {
        field->text = g_pakPreviewKindLabelSelected;
    }
    return 0;
}
