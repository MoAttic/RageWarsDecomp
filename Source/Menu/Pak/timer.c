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

/**
 * Opens the pak dialog of a menu and records that the prompt was accepted when the pak status asked for it.
 * @param menu Profile load menu with its prompt, player and slot.
 */
static __inline__ void pakShow_timerCancelpendingoperation(MenuPakBeginProfileLoad *menu) {
    s32 channel;
    if (g_pakUseScannedChannel) channel = g_introSelectedItem;
    else channel = menu->slot->controllerPort;
    if (Snapshot_CheckStatusPrompt(menu, channel, 1)) {
        g_pakMenuPromptAccepted = 1;
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, menu->prompt, (s32)menu->player, (s32)menu->slot, 0);
    } else {
        Menu_OpenDialog(&g_playerViewRenderContext.dialogOwner, menu->prompt, (s32)menu->player, (s32)menu->slot, 0);
    }
}

/**
 * Chooses the prompt that names a controller port.
 * @param channel Address of the channel. An unknown channel gives the first port.
 * @return The prompt text.
 */
static __inline__ void *pakPrompt_timerCancelpendingoperation(s32 *channel) {
    char *result;
    switch (*channel) {
    case 0:
    default: result = g_pakControllerPortPrompts[0]; break;
    case 1: result = g_pakControllerPortPrompts[1]; break;
    case 2: result = g_pakControllerPortPrompts[2]; break;
    case 3: result = g_pakControllerPortPrompts[3]; break;
    }
    return result;
}

/**
 * Chooses the prompt to show after a pending pak operation is cancelled.
 * @param menu Profile load menu.
 * @return The prompt, or null when no operation was active.
 */
static __inline__ void *menuPrompt_timerCancelpendingoperation(MenuPakBeginProfileLoad *menu) {
    s32 channel;
    void *prompt;
        prompt = 0;
        if (g_pakSaveMenuActiveDe) {
            if (g_pakProfileLoadMode_de) {
                channel = menu->slot->controllerPort;
                prompt = pakPrompt_timerCancelpendingoperation(&channel);
            }
        } else if (g_pakProfileLoadActive) {
            prompt = g_controllerPakNotReadyDialogResource;
            if (g_pakProfileLoadMode_de) prompt = g_pakStatusPromptAlternate;
        }
    return prompt;
}

/* Finds the first available controller slot and caches its index. */


/* Dialog resources are opaque ROM addresses. The list-builder ABI carries
 * player, slot, and optional formatting data as three raw 32-bit words. */
/**
 * Cancels the pak operation that waits for confirmation.
 * @param menuOwner menu owner.
 * @param menu pak menu.
 * @return one when handled.
 * @behavior Acts on the current load stage, backing out of the pending save or load and returning to the dialog that started it.
 */
s32 Timer_CancelPendingOperation(void *menuOwner, MenuPakBeginProfileLoad *menu) {
    s32 channel;
    void *prompt;
    void *owner;
    Player *player;
    PakMenuSlot *slot;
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
        if (!prompt) prompt = menu->prompt;
        if (menu->player) owner = (char *)&((GameplayCamera *)menu->player->camera)->messageList;
        else owner = &g_playerViewRenderContext.dialogOwner;
        Menu_OpenDialog(owner, prompt, (s32)menu->player, (s32)menu->slot, 0);
        return 1;
    default: return 1;
    }
    Menu_OpenDialog(owner, prompt, (s32)player, (s32)slot, 0);
    return 1;
}

/* Picks the first controller channel whose pak is available, probing up to four channels from channel 0;
   stores -1 when none is, and does nothing when a channel is already selected. */
/**
 * Picks a controller port to work with when none is chosen.
 * @behavior Leaves a choice that exists alone. Otherwise it scans the four ports for the first one with a usable pak.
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

/* Returns whether g_introSelectedItem holds anything other than -1. */
/**
 * Tells whether a controller port has been chosen.
 * @return nonzero when a port is chosen.
 * @behavior Reads the stored choice only.
 */
s32 Timer_HasSelectedChannel(void) {
    return g_introSelectedItem != -1;
}

/**
 * Clears the pending player message flag.
 * @behavior Stops the menu from showing the player message that was waiting.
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
 * Chooses the action label for the current load stage.
 * @param field text field to fill.
 * @return zero.
 * @behavior Sets the field to the label of the load stage, and to a fallback label for a stage outside the known ones.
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
 * Tells whether a note belongs to this game.
 * @param code company code of the note.
 * @param name game name of the note.
 * @return one on a match, otherwise zero.
 * @behavior Matches only a four character name and a two character code that equal the game's own for the selected language.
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
 * Tells whether a note belongs to this game.
 * @param code company code of the note.
 * @param name game name of the note.
 * @return one on a match, otherwise zero.
 * @behavior Matches only a four character name and a two character code that equal the fixed game identity.
 */
s32 Timer_MatchesGameIdentity(char *code, char *name) {
    if (XPlus_StringLength(name) == 4 && XPlus_StringLength(code) == 2 &&
        XPlus_CompareStrings(name, g_pakLegacySnapshotGameNameFixed) == 0 && XPlus_CompareStrings(code, g_pakCompanyCodeFixed) == 0) {
        return 1;
    }
    return 0;
}
#endif

/* Releases the two active resources and clears their associated state. */

/* Converts a nonzero Pak page count to bytes (256 per page).
   A zero count uses the fixed snapshot size plus the world note byte count. */
/**
 * Gives the byte size of a save block.
 * @param block block count, or zero for the world snapshot.
 * @return the size in bytes.
 * @behavior Returns the full snapshot size for block zero and the block count times 256 otherwise.
 */
char *Timer_GetSaveBlockByteCount(s32 block) {
    if (block == 0) {
        return g_worldSnapshotNoteBytes + sizeof(SaveSnapshot);
    }
    return (char *) (block << 8);
}

/**
 * Stores the trailer word of the save data.
 * @param offset offset of the trailer in the snapshot.
 * @param value value to store.
 * @behavior Writes one word at the trailer position of the snapshot.
 */
void Timer_SetSaveTrailerValue(s32 offset, s32 value) {
    ((SaveSnapshotTrailer *)(g_worldSnapshotNoteBytes + offset + offsetof(SaveSnapshot, name)))->checksum = value;
}

/**
 * Reads the trailer word of a self sized save block.
 * @param block block whose first word is its byte length.
 * @return the last word of the block.
 * @behavior Reads the word just before the end of the block, using the length stored in the block itself.
 */
s32 Timer_GetSaveTrailerValue(s32 *block) {
    return ((s32 *) (block[0] + (s32) block))[-1];
}

/**
 * Allocates a save block of whole 256 byte units.
 * @param handle receives the resource handle, and any earlier block is freed first.
 * @param data receives the block data.
 * @param units block size in 256 byte units.
 * @behavior Replaces the block behind the handle with a freshly allocated and cleared one.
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
 * Frees the snapshot and loaded note save blocks.
 * @behavior Releases each block that is allocated and clears its handle.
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
 * Copies a player's settings into the staged controller record.
 * @param owner player whose settings are captured.
 * @behavior Stores the flags and values of the player in the staging record that a pak save writes out.
 */
void Timer_CapturePlayerProfile(struct PlayerSavedProfileOwner *owner) {
    struct PakStatusProfile *settings = owner->settings;
    s32 i;

    g_pakControllerRecord.flag = settings->flags;
    g_pakControllerRecord.values[0] = settings->words[0];
    g_pakControllerRecord.values[1] = settings->words[1];
    g_pakControllerRecord.values[2] = settings->words[2];
    g_pakControllerRecord.values[3] = settings->words[3];
    g_pakControllerRecord.reserved[0] = 0;
    g_pakControllerRecord.reserved[1] = 0;
    g_pakControllerRecord.reserved[2] = 0;
    for (i = 0; i < 8; i++) {
        g_pakControllerRecord.bytes[i] = settings->name[i];
    }
}

/* Copies the saved controller settings block g_pakControllerRecord into the profile settings of an owner:
   the four halfwords, the flag byte and the eight name bytes. */
/**
 * Applies the staged controller record to a player.
 * @param owner player whose settings are replaced.
 * @behavior Copies the flags and values of the staging record, loaded from a pak, into the player's settings.
 */
void Pak_ApplyStagedPlayerProfile(struct PlayerSavedProfileOwner *owner) {
    struct PakStatusProfile *settings = owner->settings;
    s32 i;

    settings->flags = g_pakControllerRecord.flag;
    settings->words[0] = g_pakControllerRecord.values[0];
    settings->words[1] = g_pakControllerRecord.values[1];
    settings->words[2] = g_pakControllerRecord.values[2];
    settings->words[3] = g_pakControllerRecord.values[3];
    for (i = 0; i < 8; i++) {
        settings->name[i] = g_pakControllerRecord.bytes[i];
    }
}

/**
 * Restores a saved game session from the loaded snapshot.
 * @param player player to restore.
 * @behavior Copies the saved player and world records into the live ones and keeps the current video mode.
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

/* Returns g_introSelectedItem when g_pakUseScannedChannel is set, otherwise the pak menu's channel from the record's owner object. */
/**
 * Gives the controller port that a pak menu works with.
 * @param record pak menu.
 * @return the scanned port when a scan picked one, otherwise the menu's own port.
 * @behavior Prefers the scanned port over the owner's port.
 */
s32 Pak_GetMenuChannel(struct Shared_PakMenu *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->owner->controllerPort;
}

/* Latches g_pakMenuPromptAccepted to one when the record's team value (g_introSelectedItem when g_pakUseScannedChannel is set, otherwise the pak menu's channel from the record's owner object) is not -1 and both Control_PeekPakChange_Pak and Snapshot_CheckStatusPrompt accept it, then returns g_pakMenuPromptAccepted. */
/**
 * Chooses the channel a pak menu works on.
 * @param record Pak menu.
 * @return The scanned channel while one is in use, otherwise the port of the menu's owner.
 */
static inline s32 Pak_GetMenuChannel_timerCheckmenupakchange(struct Shared_PakMenu *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->owner->controllerPort;
}

/**
 * Checks whether the pak of the menu changed.
 * @param record pak menu.
 * @return zero.
 * @behavior Does nothing once the prompt is accepted. Otherwise it raises the status prompt when the pak of the menu channel was swapped.
 */
s32 Timer_CheckMenuPakChange(struct Shared_PakMenu *record) {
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

/* Latches g_pakMenuPromptAccepted to one when the record's team value is not -1 and both Control_PeekPakChange_Pak and Snapshot_CheckStatusPrompt accept it, then returns g_pakMenuPromptAccepted. */
/**
 * Chooses the channel a pak menu works on.
 * @param record Pak menu.
 * @return The scanned channel while one is in use, otherwise the port of the menu's owner.
 */
static inline s32 Pak_GetMenuChannel_timerGetprompttext(struct Shared_PakMenu *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->owner->controllerPort;
}

/* Latches g_pakRequestLatched and g_pakStartButtonLatched to one the first time bit 12 of a field of the
   object at 0x20 of a record is seen set, and returns g_pakRequestLatched. */

/* Finds the next available controller slot with wraparound. */

/**
 * Checks whether the pak of the menu channel changed.
 * @param record pak menu.
 * @return zero.
 * @behavior Does nothing once the prompt is accepted. Otherwise it raises the status prompt when the pak of the menu channel was swapped.
 */
s32 Timer_CheckChangedMenuChannel(struct Shared_PakMenu *record) {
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
 * Latches a controller request from the start button.
 * @param record request view.
 * @return nonzero once a request is latched.
 * @behavior Latches on the first press of the start button and stays latched until it is cleared.
 */
s32 Timer_LatchControllerRequest(struct MenuBuildEntry *record) {
    if ((((struct ControllerProfile *)record->extra)->buttons & 0x1000) && g_pakStartButtonLatched == 0) {
        g_pakRequestLatched = 1;
        g_pakStartButtonLatched = 1;
    }
    return g_pakRequestLatched;
}

/**
 * Updates the pak manager status each frame.
 * @param menu pak manager menu.
 * @return nonzero once a request is latched.
 * @behavior Commits the session inputs and tracks pak changes while no request is latched, and asks for a recheck when the pak is usable.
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
 * Gives the working channel and its status.
 * @param record channel view.
 * @param out receives the channel.
 * @return the status of the channel.
 * @behavior Uses the scanned port when a scan picked one and the menu's port otherwise.
 */
s32 Timer_GetChannelAndResult(struct MenuBuildEntry *record, s32 *out) {
    s32 value;
    s32 result;

    if (g_pakUseScannedChannel != 0) {
        value = g_introSelectedItem;
        result = 0;
    } else {
        value = ((struct PakMenuSlot *)record->extra)->controllerPort;
        result = record->selection;
    }
    *out = value;
    return result;
}

/**
 * Probes the pak of the menu channel.
 * @param record pak menu.
 * @behavior Probes the scanned port when a scan picked one and the menu's own port otherwise.
 */
void Timer_ProbeMenuChannel(struct Shared_PakMenu *record) {
    s32 value;

    if (g_pakUseScannedChannel != 0) {
        value = g_introSelectedItem;
    } else {
        value = record->owner->controllerPort;
    }
    Note_ProbeStatus(value);
}

/**
 * Returns from the pak menu to the world menu.
 * @param owner menu owner, not used.
 * @param object controller whose pak is switched off.
 * @behavior Turns off the controller pak and selects the world menu entry.
 */
void Timer_ReturnToWorldMenu(void *owner, void *object) {
    Control_DisableControllerPak(object);
    Scene_SetSelection(&g_world, g_world.selectionValues[3], 2);
}

/**
 * Looks for a note by its game name.
 * @param callerContext caller context, not used.
 * @param rightString name to match.
 * @param index controller port.
 * @param noteIndexOut receives the slot of the match.
 * @return zero when found, otherwise nonzero.
 * @behavior Decodes the name of each of the 16 slots and stops at the first match.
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
 * Gives the prompt text of a prompt kind.
 * @param promptOwner prompt owner, not used.
 * @param kind prompt kind.
 * @return the prompt text, or the first prompt for an unknown kind.
 * @behavior Maps each kind to its own text.
 */
char *Timer_GetPromptByKind(int promptOwner, int kind) {
    switch (kind) {
    case 0:
    default:
        return g_pakControllerPortPrompts[0];
    case 1:
        return g_pakControllerPortPrompts[1];
    case 2:
        return g_pakControllerPortPrompts[2];
    case 3:
        return g_pakControllerPortPrompts[3];
    }
}

/**
 * Chooses the channel whose prompt is shown: the scanned channel while one is in use, otherwise the port of the
 * menu's owner.
 * @param menu Pak menu.
 * @param channel Receives the channel.
 */
static inline void Pak_GetPromptChannel_timerGetprompttext(struct Shared_PakMenu *menu, s32 *channel) {
    if (g_pakUseScannedChannel != 0) {
        *channel = g_introSelectedItem;
    } else {
        *channel = menu->owner->controllerPort;
    }
}

/**
 * Chooses the prompt that names a controller port.
 * @param channel Controller channel. An unknown channel gives the first port.
 * @return The prompt text.
 */
static inline char *Pak_GetChannelPrompt_timerGetprompttext(s32 channel) {
    char *prompt;
    switch (channel) {
    case 0:
    default:
        prompt = g_pakControllerPortPrompts[0];
        break;
    case 1:
        prompt = g_pakControllerPortPrompts[1];
        break;
    case 2:
        prompt = g_pakControllerPortPrompts[2];
        break;
    case 3:
        prompt = g_pakControllerPortPrompts[3];
        break;
    }
    return prompt;
}

/**
 * Gives the prompt text for the current pak menu mode.
 * @param menu pak menu.
 * @return the prompt text.
 * @behavior Picks the text from the save or load mode and the state of the pak on the menu channel.
 */
char *Timer_GetPromptText(struct Shared_PakMenu *menu) {
    s32 channel;
    char *text;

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
 * Finds the next controller port that has a usable pak.
 * @param currentChannel port to start after, or -1 to start at the first.
 * @return the next usable port.
 * @behavior Wraps from port 3 to port 0 and tries each port at most once.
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
 * Refreshes the channel label of the pak manager.
 * @param field text field to fill.
 * @return zero.
 * @behavior Picks the profile or snapshot label of the current save or load mode and writes the channel number into it.
 */
s32 Timer_UpdateManagerChannelLabel(struct Field *field) {
    char *text;
    s32 value;

    if (g_pakProfileLoadMode_de != 0 && g_pakSaveMenuActiveDe != 0) {
        field->text = g_pakSaveMenuProfileChannelLabels;
    } else if (g_pakProfileLoadMode_de == 0 && g_pakSaveMenuActiveDe != 0) {
        field->text = g_pakSaveMenuSnapshotChannelLabels;
    } else if (g_pakUseScannedChannel != 0) {
        value = g_introSelectedItem;
        field->text = g_pakScannedChannelNumberLabels;
        text = g_pakScannedChannelNumberLabels[0];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 1), g_pakChannelDigitFormat, value + 1);
    }
    return 0;
}

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Points an option field at its text: when g_pakSaveMenuActiveDe is set, g_pakSaveMenuProfileChannelLabels if g_pakProfileLoadMode_de is set and g_pakSaveMenuSnapshotChannelLabels if not; otherwise, when g_pakUseScannedChannel is set, the table g_pakScannedChannelNumberLabelsByLanguage, formatting its entry for the byte g_languageIndex_TimerGetprompttext with g_pakChannelNumberFormat and g_introSelectedItem plus one from one byte before the length Menu_CountLineChars reports; returns zero. */
/**
 * Refreshes the channel label of the pak manager in the selected language.
 * @param field text field to fill.
 * @return zero.
 * @behavior Picks the profile or snapshot label of the current save or load mode and writes the channel number into it.
 */
s32 Timer_UpdateManagerChannelLabel(struct Field *field) {
    char **table;
    char *text;
    s32 value;

    if (g_pakProfileLoadMode_de != 0) {
        if (g_pakSaveMenuActiveDe != 0) {
            field->text = g_pakSaveMenuProfileChannelLabels;
            goto done;
        }
    } else if (g_pakSaveMenuActiveDe != 0) {
        field->text = g_pakSaveMenuSnapshotChannelLabels;
        goto done;
    }
    if (g_pakUseScannedChannel != 0) {
        do {
            table = g_pakScannedChannelNumberLabelsByLanguage;
        } while (0);
        field->text = table;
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
 * Refreshes the owner channel label.
 * @param field text field to fill.
 * @param pThis pak menu.
 * @return zero.
 * @behavior Shows the unlocked level label when a scan picked the channel and the label of the menu's own port otherwise.
 */
s32 Timer_UpdateOwnerChannelLabel(struct Field *field, Shared_PakMenu *pThis) {
    char *text;
    char **strings;
    s32 value;
    if (g_pakUseScannedChannel != 0) {
        field->text = g_unlockedLevelResultLabel;
    } else {
        value = pThis->owner->controllerPort;
        strings = g_pakOwnerChannelLabels;
        field->text = strings;
        text = strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 1), g_pakChannelNumberFormat, value + 1);
    }
    return 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
/* Uses the fixed option text while the mode flag is set. Otherwise formats
 * one more than the holder's signed option byte into the editable text,
 * one byte before the length returned by the item text helper. */
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Refreshes the owner channel label.
 * @param field text field to fill.
 * @param holder pak menu.
 * @return zero.
 * @behavior Shows the unlocked level label when a scan picked the channel and the label of the menu's own port otherwise.
 */
s32 Timer_UpdateOwnerChannelLabel(LayeredText *field, struct Shared_PakMenu *holder) {
    char *text;
    char **strings;
    s32 value;
    if (g_pakUseScannedChannel != 0) {
        field->text = g_unlockedLevelResultLabel;
    } else {
        value = holder->owner->controllerPort;
        strings = (char **)g_pakOwnerChannelLabelFixed;
        field->text = strings;
        text = *strings;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 1),
                        g_pakChannelDigitFormat, value + 1);
    }
    return 0;
}

#endif
#endif

/* Selects a menu field's label table from the connection mode and the option index. */
/**
 * Refreshes the label of the chosen operation.
 * @param field text field to fill.
 * @param optionPtr chosen option.
 * @return zero.
 * @behavior Picks the label of the load or save operation that matches the chosen option.
 */
s32 Timer_UpdateOperationChoiceLabel(struct Field *field, s16 *optionPtr) {
    s32 option;
    u32 rel;

    option = *optionPtr;
    rel = option - 3;
    if (g_pakProfileLoadActive != 0) {
        if (g_pakProfileLoadMode_de != 0) {
            field->text = g_pakProfileLoadProfileChoiceLabels;
        } else {
            field->text = g_pakProfileLoadSnapshotChoiceLabels;
        }
        goto done;
    }
    if (g_pakSaveMenuActiveDe != 0) {
        if (rel < 16) {
            field->text = g_pakSaveMenuNoteSlotChoiceLabels;
            return 0;
        }
        if (option == 21) {
            field->text = g_unlockedLevelResultLabel;
        } else if (g_pakProfileLoadMode_de != 0) {
            field->text = g_pakSaveMenuProfileChoiceLabels;
        } else {
            field->text = g_pakSaveMenuSnapshotChoiceLabels;
        }
        goto done;
    }
    if (g_pakUseScannedChannel != 0) {
        field->text = g_pakScannedChannelChoiceLabels;
    }
done:
    return 0;
}

/**
 * Sets the heading of the pak manager.
 * @param record menu entry to update.
 * @return zero.
 * @behavior Uses the scanned channel heading when a scan picked the channel and leaves the entry unchanged otherwise.
 */
s32 Timer_SetManagerHeading(struct MenuBuildEntry *record) {
    if (g_pakUseScannedChannel != 0) {
        record->resource = (s32)(g_pakScannedChannelManagerHeading);
    }
    return 0;
}

/**
 * Turns on the alternate pak prompt.
 * @behavior Makes the alternate prompt labels and dialog the ones in use.
 */
void Timer_EnableAlternatePrompt(void) {
    g_pakAlternateOptionEnabled = 1;
}

/**
 * Turns off the alternate pak prompt.
 * @behavior Makes the normal prompt labels and dialog the ones in use.
 */
void Timer_DisableAlternatePrompt(void) {
    g_pakAlternateOptionEnabled = 0;
}

/**
 * Chooses the prompt label that matches the alternate prompt state.
 * @param field text field to fill.
 * @return zero.
 * @behavior Shows the note label slots while the alternate prompt is on and the default label otherwise.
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
 * Chooses the difficulty label of the previewed save.
 * @param out menu entry to update.
 * @return zero.
 * @behavior Maps the depth value of the preview to its difficulty label, and to the easy label for an unknown depth.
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
 * Writes the page count of the previewed save into a field.
 * @param field text field to fill.
 * @return zero.
 * @behavior Formats the preview size in 256 byte pages into the field text.
 */
s32 Timer_FormatPreviewPageCount(struct Field *field) {
    s32 value = g_controllerPakSnapshotPayload->preview.value >> 8;
    char *text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->text[g_languageIndex];
#else
        *field->text;
#endif

    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 3), g_pakPaddedCountFormat, value);
    return 0;
}

/* Formats a field of the structure g_controllerPakSnapshotPayload points to into a field's text
   (the current menu language's text in the EU builds) with the format string, two bytes before
   the length Menu_CountLineChars reports, and returns zero. */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define PREVIEW_VALUE_FORMAT g_pakTimerPreviewValueFormat
#else
#define PREVIEW_VALUE_FORMAT g_pakPreviewValueFormat
#endif

/**
 * Writes a preview value of the previewed save into a field.
 * @param field text field to fill.
 * @return zero.
 * @behavior Formats the preview value into the field text in the selected language.
 */
s32 Timer_FormatPreviewValue(struct Field *field) {
    s32 value = g_controllerPakSnapshotPayload->previewText.value;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    char *text = field->text[g_languageIndex];
#else
    char *text = *field->text;
#endif

    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), PREVIEW_VALUE_FORMAT, value);
    return 0;
}
#undef PREVIEW_VALUE_FORMAT

/* Stores 1 in g_pakProfileLoaded and 0 in g_pakUseDefaultPreviewLabels. */
/**
 * Classifies the active actor kind for the preview.
 * @return the classification of the active actor kind.
 * @behavior Reads the active actor kind and changes nothing.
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

/* Formats the three position floats of the pak preview g_controllerPakSnapshotPayload points to,
   truncated to integers, into a field's text with the format g_pakFormatDottedTriple_TimerFormatpreviewdottedtriple, into the last nine characters of the field text (the
   length Menu_CountLineChars reports). Returns zero. */
/**
 * Writes a three part preview value into a field.
 * @param field text field to fill.
 * @return zero.
 * @behavior Formats the x, y and z values of the preview as one dotted number into the field text.
 */
s32 Timer_FormatPreviewDottedTriple(struct Field *field) {
    s32 x = g_controllerPakSnapshotPayload->preview.x;
    s32 y = g_controllerPakSnapshotPayload->preview.y;
    s32 z = g_controllerPakSnapshotPayload->preview.z;
    char *text =

#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->text[g_languageIndex];
#else
        *field->text;
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Defs_FormatThreeIntegers(text + (Menu_CountLineChars(field) - 9), g_pakDottedTripleFormat, z, y, x);
#else
    Defs_FormatThreeIntegers(text + (Menu_CountLineChars(field) - 9), g_pakFormatDottedTriple, z, y, x);
#endif
    return 0;
}

/**
 * Chooses the action label that matches the alternate prompt state.
 * @param field text field to fill.
 * @return zero.
 * @behavior Shows the alternate action label while the alternate prompt is on and the normal one otherwise.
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
 * Opens the prompt of the selected row.
 * @param owner menu owner, not used.
 * @param record selected row.
 * @return one.
 * @behavior Opens the ready dialog while the alternate prompt is on and the row's own dialog otherwise.
 */
s32 Timer_OpenSelectedPrompt(void *owner, struct MenuBuildState *record) {
    do {
        if (g_pakAlternateOptionEnabled != 0) {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_controllerPakReadyDialogResource, record->player, (s32)record->input, 0);
        } else {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, (struct MenuBuildDefinition *)record->extraArgument, record->player, (s32)record->input, 0);
        }
    } while (0);
    return 1;
}

/**
 * Turns on the loaded profile preview.
 * @behavior Marks a profile as loaded and shows its own labels instead of the defaults.
 */
void Timer_EnableProfilePreview(void) {
    g_pakProfileLoaded = 1;
    g_pakUseDefaultPreviewLabels = 0;
}

/**
 * Turns off the loaded profile preview.
 * @behavior Marks no profile as loaded and stops showing the default labels.
 */
void Timer_ClearProfilePreview(void) {
    g_pakProfileLoaded = 0;
    g_pakUseDefaultPreviewLabels = 0;
}

/**
 * Disables the preview rows and shows the default labels.
 * @param record preview selection rows.
 * @behavior Makes both target rows not selectable and marks no profile as loaded.
 */
void Timer_DisablePreviewSelection(struct MenuBuildState *record) {
    record->entries[4].flags &= ~0x01800000;
    g_pakProfileLoaded = 0;
    g_pakUseDefaultPreviewLabels = 1;
    record->entries[5].flags &= ~0x01800000;
}

/**
 * Chooses the kind label of the preview.
 * @param field text field to fill.
 * @return zero.
 * @behavior Shows the profile label once a profile is loaded, the default label while defaults show, and the selected label otherwise.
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
