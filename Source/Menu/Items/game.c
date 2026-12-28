#include "Menu/built_menu.h"
#include "Menu/Items/game_and_player_options.h"
#include "Common/game_session.h"
#include "Render/setn64_updatefadetransition.h"
#include "Engine/defs.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Common/pakqueuestate.h"
#include "Menu/Items/Game/game_symbols.h"
#if ((!(defined(VERSION_EU) || defined(VERSION_EU_X))))
#endif
#include "Menu/menu_event_handlers.h"
#include "Control/control.h"
#include "Menu/Items/game.h"

#if defined(VERSION_EU)
#elif defined(VERSION_EU_X)
#endif

#if defined(VERSION_EU)
#elif defined(VERSION_EU_X)
#endif

#if defined(VERSION_EU_X)
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Gives a player settings record the default name of its controller slot in the selected language (EU builds).
 * @param record Record to rename. MUST be valid; its slot byte is read as signed.
 * @behavior Copies eight bytes into record->name from a table indexed by g_gameSettings.language: slot 1 uses
 * g_playerNamePrefixByLanguage, 2 g_localizedPlayerNameSuffixes, 3 g_playerNameSuffixByLanguage, and 0 or any value
 * outside 1 to 7 g_playerPartnerSuffixByLanguage. Slots 4 to 7 keep their name.
 * @hazard g_gameSettings.language is not range checked before indexing the tables.
 */
void Items_CopyDefaultLocalizedPlayerName(Shared_PlayerSettingsRecord *record) {
    s32 i;
    Shared_Game *game;

    switch ((s8)record->slot) {
    default:
    case 0:
        i = 0;
        game = &g_gameSettings;
        do {
            record->name[i] = g_playerPartnerSuffixByLanguage[game->language][i];
            i++;
        } while (i < 8);
        break;
    case 1:
        i = 0;
        game = &g_gameSettings;
        do {
            record->name[i] = g_playerNamePrefixByLanguage[game->language][i];
            i++;
        } while (i < 8);
        break;
    case 2:
        i = 0;
        game = &g_gameSettings;
        do {
            record->name[i] = g_localizedPlayerNameSuffixes[game->language][i];
            i++;
        } while (i < 8);
        break;
    case 3:
        i = 0;
        game = &g_gameSettings;
        do {
            record->name[i] = g_playerNameSuffixByLanguage[game->language][i];
            i++;
        } while (i < 8);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    }
}
#endif

#if defined(VERSION_US_REV1)
unsigned int g_gameItemsLayoutWords[3] = {
    0x00000014, 0x00000019, 0x00000005,
};
#endif

#if defined(VERSION_US)
/**
 * Stored word and status text of the US menu items.
 * @behavior The layout MUST keep the text right after the word.
 */
struct {
    /** Leading data word. @behavior MUST precede the text. */
    unsigned int words0[1];
    /** Status text. @behavior MUST keep its eight bytes. */
    char text1[8];
} g_menuItemStatusTextStorage = {
    {
        0x00001452, 0x41585F50, 0x555F5354,
    },
    "AX_PU_ST",
};
#endif

#if defined(VERSION_DE)
char g_itemsConstantWords[12] =
    "d\000\000\000 %3d\000\000\000";
#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1)
#if defined(VERSION_US_REV1)
const float g_Player_DrawPulsingMenuSpriteConstantWords_us_rev1[1] = {
    0.5f,
};
#endif
#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1)

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char s_ammoCountFormat[8] =
    " %03d\000\000\000";
#endif
#endif

#if defined(VERSION_US)

#endif

#if defined(VERSION_US_REV1)

#endif

#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
#if defined(VERSION_US_REV1)
const float g_Player_DrawPulsingMenuSpriteConstantWords_us_rev1[1] = {
    0.5f,
};
#endif
#endif

#if !(defined(VERSION_US) || defined(VERSION_US_REV1))

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char s_ammoCountFormat[8] =
    " %03d\000\000\000";
#endif
#endif

#if defined(VERSION_DE)
/**
 * Restores the whole game options record to its factory values.
 * @param options Game settings record to reset. MUST be valid.
 * @behavior Sets stereo, volumes (music 128, sfx 250, speech 255), opacity 128, gamma 0, difficulty 16, cheatFlags
 * 0x04000000, cheatEnabledFlags all ones, blood 0, debug, split preference and resolution 0, match limits 10,
 * friendly fire and crosshairs on, speed scale 1.0, all ten multiplayer weapons on, training levels 0 with 3 laps,
 * and all eight multiplayer and the single player options (active). Ends with a single player session of one
 * player.
 * @note This definition is the German build one.
 */
void Items_ResetGameOptions(COptions *options) {
    s32 i;
    options->stereo = 1;
    options->musicVolume = 128;
    options->sfxVolume = 250;
    options->speechVolume = 0xFF;
    options->realOpacity = 128;
    options->opacity = options->realOpacity;
    options->lightingGamma = 0;
    options->difficulty = 16;
    options->cheatFlags = 0;
    options->cheatEnabledFlags = 0;
    options->cheatFlags = 0x04000000;
    options->cheatEnabledFlags = 0x04000000;
#if defined(VERSION_DE)
    options->blood = 0;
#else
    options->blood = 1;
#endif
    options->debug = 0;
    options->cheatEnabledFlags = 0xFFFFFFFF;
    options->twoPlayerScreenPref = 0;
    options->resolution = 0;
    options->blTimedGame = 10;
    options->blFragLimit = 10;
    options->blFlagLimit = 10;
    options->blTagLimit = 10;
    options->blFriendlyFire = 1;
    options->blLevel = 0;
    options->blLevelTextureSet = 0;
    options->blCrosshairs = 1;
    options->multiplayerSpeedScaler = 1.0f;
    for (i = 0; i < 10; i++) {
        options->multiWeapon[i] = 1;
    }
    options->singleTrainingLevel = 0;
    options->singleTrainingNoOfLaps = 3;
    options->multiTrainingLevel = 0;
    options->multiTrainingNoOfLaps = 3;
    for (i = 0; i < 8; i++) {
        PlayerOptions_Reset(&options->multiPlayerOptions[i], i);
    }
    PlayerOptions_Reset(&options->singlePlayerOptions, 0);
    options->singlePlayerOptions.active = 1;
    options->multiPlayer = 0;
    options->maxPlayers = 1;
    options->overallGameType = 0;
}
#endif

#if !(defined(VERSION_DE))
/**
 * Restores the whole game options record to its factory values.
 * @param options Game settings record to reset. MUST be valid.
 * @behavior Sets stereo, volumes (music 128, sfx 250, speech 255), opacity 128, gamma 0, difficulty 16, cheatFlags
 * 0x04000000, cheatEnabledFlags all ones, blood 1, debug, split preference and resolution 0, match limits 10,
 * friendly fire and crosshairs on, speed scale 1.0, all ten multiplayer weapons on, training levels 0 with 3 laps,
 * and all eight multiplayer and the single player options (active). Ends with a single player session of one
 * player.
 * @note This definition is used by every build except the German one.
 */
void Items_ResetGameOptions(COptions *options) {
    s32 i;
    options->stereo = 1;
    options->musicVolume = 128;
    options->sfxVolume = 250;
    options->speechVolume = 0xFF;
    options->realOpacity = 128;
    options->opacity = options->realOpacity;
    options->lightingGamma = 0;
    options->difficulty = 16;
    options->cheatFlags = 0;
    options->cheatEnabledFlags = 0;
    options->cheatFlags = 0x04000000;
    options->cheatEnabledFlags = 0x04000000;
#if defined(VERSION_DE)
    options->blood = 0;
#else
    options->blood = 1;
#endif
    options->debug = 0;
    options->cheatEnabledFlags = 0xFFFFFFFF;
    options->twoPlayerScreenPref = 0;
    options->resolution = 0;
    options->blTimedGame = 10;
    options->blFragLimit = 10;
    options->blFlagLimit = 10;
    options->blTagLimit = 10;
    options->blFriendlyFire = 1;
    options->blLevel = 0;
    options->blLevelTextureSet = 0;
    options->blCrosshairs = 1;
    options->multiplayerSpeedScaler = 1.0f;
    for (i = 0; i < 10; i++) {
        options->multiWeapon[i] = 1;
    }
    options->singleTrainingLevel = 0;
    options->singleTrainingNoOfLaps = 3;
    options->multiTrainingLevel = 0;
    options->multiTrainingNoOfLaps = 3;
    for (i = 0; i < 8; i++) {
        PlayerOptions_Reset(&options->multiPlayerOptions[i], i);
    }
    PlayerOptions_Reset(&options->singlePlayerOptions, 0);
    options->singlePlayerOptions.active = 1;
    options->multiPlayer = 0;
    options->maxPlayers = 1;
    options->overallGameType = 0;
}
#endif

/**
 * Restores one player's options to their defaults (out-of-line copy of PlayerOptions_Reset).
 * @param player Options record to reset. MUST be valid.
 * @param controller Controller index stored in the record; it also selects the default name (0 to 3 have their
 * own).
 * @behavior Sets active 0, horizAnalog 134, vertAnalog 132, controlSide 0, controlType 0, lookSpring 1, autoAim 0,
 * controller, and zeroes character, weaponSelect, handicap, characterSkin, isBoss and talsetPosse, then sets the
 * default name.
 */
void Items_ResetPlayerSettings(CPlayerOptions *player, s8 controller) {
    PlayerOptions_Reset(player, controller);
}

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))

/**
 * Gives a player settings record the default name of its controller slot (non-EU builds).
 * @param recordBytes Shared_PlayerSettingsRecord to rename, passed as bytes. MUST be valid; its slot byte is read
 * as signed.
 * @behavior Copies the eight bytes of g_defaultPlayerNames[slot] into the record name for slots 1 to 3, and
 * g_defaultPlayerNames[0] for slot 0 or any value outside 1 to 7. Slots 4 to 7 keep their name.
 */
void Items_SetDefaultPlayerName(u8 *recordBytes) {
    Shared_PlayerSettingsRecord *record = (Shared_PlayerSettingsRecord *)recordBytes;
    s32 i;

    switch ((s8)record->slot) {
    case 0:
    default:
        for (i = 0; i < 8; i++) {
            record->name[i] = g_defaultPlayerNames[0][i];
        }
        return;
    case 1:
        for (i = 0; i < 8; i++) {
            record->name[i] = g_defaultPlayerNames[1][i];
        }
        return;
    case 2:
        for (i = 0; i < 8; i++) {
            record->name[i] = g_defaultPlayerNames[2][i];
        }
        return;
    case 3:
        for (i = 0; i < 8; i++) {
            record->name[i] = g_defaultPlayerNames[3][i];
        }
        return;
    case 4:
    case 5:
    case 6:
    case 7:
        return;
    }
}
#endif

/**
 * Ends the screen mode cooldown so that the screen mode row can act again at once.
 * @behavior Sets g_controllerPakProbeState, the cooldown timer of that row, to 0.
 */
void Items_ResetScreenModeFadeCooldown(void) {
    g_controllerPakProbeState = 0.0f;
}

/**
 * Returns the name text of the player whose options a menu row edits.
 * @param actor Menu state holding the player pointer at offset 0x1C. MUST be valid; the player and its options MAY
 * be null.
 * @return The text of the player's options record, or the text of g_playerPartnerNameFallback when there is no
 * player or no record. Never null.
 * @behavior Reads only.
 */
char *Items_GetPlayerSettingsText(MenuBuildState *actor) {
    char *name = g_playerPartnerNameFallback.text;

    if (actor->player != 0 && actor->player->options != 0) {
        name = actor->player->options->text;
    }
    return name;
}

/**
 * Steps the scene mask setting through the values 8, 16 and 32 from controller input.
 * @return Always 0.
 * @behavior Reads g_combinedControllerProfile. Left steps g_gameSettings.sceneMask backwards, then right or the A
 * button steps it forwards, both wrapping; if both occur in one call both steps apply. Any other mask value is left
 * unchanged.
 */
s32 Items_CycleSceneMask(void) {
 if(Control_IsLeftPressed(&g_combinedControllerProfile)) {
 switch(g_gameSettings.sceneMask) {
 case 8: g_gameSettings.sceneMask=32; break;
 case 16: g_gameSettings.sceneMask=8; break;
 case 32: g_gameSettings.sceneMask=16; break;
 }
 }
 if(Control_IsRightPressed(&g_combinedControllerProfile) || Control_IsAButtonPressed(&g_combinedControllerProfile)) {
 switch(g_gameSettings.sceneMask) {
 case 8: g_gameSettings.sceneMask=16; break;
 case 16: g_gameSettings.sceneMask=32; break;
 case 32: g_gameSettings.sceneMask=8; break;
 }
 }
 return 0;
}

/**
 * Refreshes the label and availability of the scene mask row.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when g_gameSession.mode is 8 and clears it otherwise (without it the cursor
 * skips the row and it is drawn dimmed). Points item->table at g_sceneMaskLabelTables[0], [1] or [2] for a
 * sceneMask of 8, 16 or 32; other values leave the table unchanged.
 */
s32 Items_SelectSceneMaskText(MenuBuildEntry *item) {
    if (g_gameSession.mode == 8) {
        item->flags |= 0x01000000;
    } else {
        item->flags &= ~0x01000000;
    }
    switch (g_gameSettings.sceneMask) {
    case 8:
        item->table = g_sceneMaskLabelTables[0];
        break;
    case 16:
        item->table = g_sceneMaskLabelTables[1];
        break;
    case 32:
        item->table = g_sceneMaskLabelTables[2];
        break;
    }
    return 0;
}

/**
 * Toggles the control type setting of the player that a menu row edits, from controller input.
 * @param first Menu entry; not used.
 * @param holder Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Left, right or A moves controlType between 0 and 1 with wrap. The record is the player's options, or
 * g_playerPartnerNameFallback when there is no player or record.
 */
s32 Items_AdjustPlayerOptionControlType(void *first, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    settings->controlType = Menu_AdjustValue(holder, settings->controlType, 1, 0, 1, 1);
    return 0;
}

/**
 * Shows the current control type setting of the player that a menu row edits.
 * @param field Row whose text pointer is set. MUST be valid.
 * @param holder Menu state holding the player (offset 0x1C). MUST be valid.
 * @return Always 0.
 * @behavior Reads controlType from the player's options, or from g_playerPartnerNameFallback when there is no player
 * or record, and shows g_playerOptionControlTypeExpertText for 0 or g_playerOptionControlTypeArcadeText for 1.
 * Other values leave the text unchanged.
 */
s32 Items_SelectPlayerOptionControlTypeText(struct MenuBuildEntry *field, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    switch (settings->controlType) {
    case 0:
        field->table = &g_playerOptionControlTypeExpertText;
        break;
    case 1:
        field->table = &g_playerOptionControlTypeArcadeText;
        break;
    }
    return 0;
}

/**
 * Toggles the control side setting of the player that a menu row edits, from controller input.
 * @param first Menu entry; not used.
 * @param holder Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Left, right or A moves controlSide between 0 and 1 with wrap. The record is the player's options, or
 * g_playerPartnerNameFallback when there is no player or record.
 */
s32 Items_AdjustPlayerOptionControlSide(void *first, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    settings->controlSide = Menu_AdjustValue(holder, settings->controlSide, 1, 0, 1, 1);
    return 0;
}

/**
 * Shows the current control side setting of the player that a menu row edits.
 * @param field Row whose text pointer is set. MUST be valid.
 * @param holder Menu state holding the player (offset 0x1C). MUST be valid.
 * @return Always 0.
 * @behavior Reads controlSide from the player's options, or from g_playerPartnerNameFallback when there is no player
 * or record, and shows g_playerOptionControlSideRightText for 0 or g_playerOptionControlSideLeftText for 1. Other
 * values leave the text unchanged.
 */
s32 Items_SelectPlayerOptionControlSideText(struct MenuBuildEntry *field, MenuBuildState *holder) {
    s32 result = 0;
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    if (settings->controlSide != 0) {
        if (settings->controlSide == 1) {
            field->text = g_playerOptionControlSideLeftText;
        }
    } else {
        field->text = g_playerOptionControlSideRightText;
    }
    return result;
}

/**
 * Toggles the look spring setting of the player that a menu row edits, from controller input.
 * @param first Menu entry; not used.
 * @param holder Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Left, right or A moves lookSpring between 0 and 1 with wrap. The record is the player's options, or
 * g_playerPartnerNameFallback when there is no player or record.
 */
s32 Items_AdjustPlayerOptionLookSpring(void *first, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    settings->lookSpring = Menu_AdjustValue(holder, settings->lookSpring, 1, 0, 1, 1);
    return 0;
}

/**
 * Shows the current look spring setting of the player that a menu row edits.
 * @param field Row whose text pointer is set. MUST be valid.
 * @param holder Menu state holding the player (offset 0x1C). MUST be valid.
 * @return Always 0.
 * @behavior Reads lookSpring from the player's options, or from g_playerPartnerNameFallback when there is no player
 * or record, and shows g_playerOptionLookSpringOffText for 0 or g_playerOptionLookSpringOnText for 1. Other values
 * leave the text unchanged.
 */
s32 Items_SelectPlayerOptionLookSpringText(struct MenuBuildEntry *field, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    switch (settings->lookSpring) {
    case 0:
        field->table = &g_playerOptionLookSpringOffText;
        break;
    case 1:
        field->table = &g_playerOptionLookSpringOnText;
        break;
    }
    return 0;
}

/**
 * Toggles the auto aim setting of the player that a menu row edits, from controller input.
 * @param first Menu entry; not used.
 * @param holder Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Left, right or A moves autoAim between 0 and 1 with wrap. The record is the player's options, or
 * g_playerPartnerNameFallback when there is no player or record.
 */
s32 Items_AdjustPlayerOptionAutoAim(void *first, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    settings->autoAim = Menu_AdjustValue(holder, settings->autoAim, 1, 0, 1, 1);
    return 0;
}

/**
 * Shows the current auto aim setting of the player that a menu row edits.
 * @param field Row whose text pointer is set. MUST be valid.
 * @param holder Menu state holding the player (offset 0x1C). MUST be valid.
 * @return Always 0.
 * @behavior Reads autoAim from the player's options, or from g_playerPartnerNameFallback when there is no player
 * or record, and shows g_playerOptionAutoAimOffText for 0 or g_playerOptionAutoAimOnText for 1. Other values leave
 * the text unchanged.
 */
s32 Items_SelectPlayerOptionAutoAimText(struct MenuBuildEntry *field, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    switch (settings->autoAim) {
    case 0:
        field->table = &g_playerOptionAutoAimOffText;
        break;
    case 1:
        field->table = &g_playerOptionAutoAimOnText;
        break;
    }
    return 0;
}

/**
 * Steps the blood color setting from controller input.
 * @param first Menu entry; not used.
 * @param second Menu state that carries the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Moves g_gameSettings.bloodMode through 0 (off), 1 (red) and 2 (green) with wrap: left steps down, right
 * or A steps up.
 */
s32 Items_AdjustBloodColor(void *first, void *second) {
    u8 *option = &g_gameSettings.bloodMode;

    *option = Menu_AdjustValue(second, *option, 1, 0, 2, 1);
    return 0;
}

/**
 * Shows the label of the current blood color setting.
 * @param field Row whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to g_bloodColorOffText, g_bloodColorRedText or g_bloodColorGreenText for a bloodMode
 * of 0, 1 or 2; other values leave it unchanged.
 */
s32 Items_SelectBloodColorText(struct MenuBuildEntry *field) {
    switch (g_gameSettings.bloodMode) {
    case 0:
        field->text = g_bloodColorOffText;
        break;
    case 1:
        field->text = g_bloodColorRedText;
        break;
    case 2:
        field->text = g_bloodColorGreenText;
        break;
    default:
        return 0;
    }
    return 0;
}

/**
 * Toggles the two player split screen orientation from controller input.
 * @param first Menu entry; not used.
 * @param second Menu state that carries the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Left, right or A moves g_gameSettings.twoPlayerScreenPreference between 0 (horizontal) and 1 (vertical)
 * with wrap.
 */
s32 Items_AdjustSplitScreenPreference(void *first, void *second) {
    u8 *option = &g_gameSettings.twoPlayerScreenPreference;

    *option = Menu_AdjustValue(second, *option, 1, 0, 1, 1);
    return 0;
}

/**
 * Refreshes the label and availability of the split screen preference row.
 * @param textRow Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Clears row flag 0x01000000 (row skipped by the cursor and drawn dimmed) when the session is in mode 13
 * and g_gameSettings.local is 0, and sets it otherwise. Shows the horizontal label for preference 0 and the
 * vertical label for 1.
 */
s32 Items_SelectSplitScreenPreferenceText(MenuBuildEntry *textRow) {
    s32 unusedResult;

    if ((SetN64_IsModeThirteen() != 0) && (g_gameSettings.local == 0)) {
        textRow->flags = textRow->flags & 0xFEFFFFFF;
    } else {
        textRow->flags = textRow->flags | 0x01000000;
    }
    switch (g_gameSettings.twoPlayerScreenPreference) {                           /* irregular */
    case 0:
        textRow->resource = (s32)(&g_gameOptionSplitScreenLayoutHorizontalText);
        break;
    case 1:
        textRow->resource = (s32)(&g_twoPlayerLayoutVerticalText);
        break;
    }
    return 0;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Shows the packed game option as a label or as a number from 1 to 15 (EU builds).
 * @param field Layered text of the row. MUST be valid.
 * @return Always 0.
 * @behavior value = g_gameSettings.packedOptions >> 4. 0 shows g_packedGameOptionZeroText, 16 shows
 * g_opacityOpaqueText, anything else selects g_packedGameOptionValueText and formats the number over the last two
 * characters of its line for g_gameSettings.language.
 * @note The number is written into the shared label text in place.
 */
s32 Items_FormatPackedGameOption(MenuBuildEntry *field) {
    char *text;
    s32 value = g_gameSettings.packedOptions >> 4;

    if (value == 0) {
        field->table = g_packedGameOptionZeroText;
    } else if (value == 16) {
        field->table = g_opacityOpaqueText;
    } else {
        field->table = &g_packedGameOptionValueText;
        text = field->strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_fmtDecPadShort, value);
    }
    return 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Shows the packed game option as a label or as a number from 1 to 15 (non-EU builds).
 * @param field Layered text of the row. MUST be valid.
 * @return Always 0.
 * @behavior value = g_gameSettings.packedOptions >> 4. 0 shows g_packedGameOptionZeroText, 16 shows
 * g_opacityOpaqueText, anything else selects g_packedGameOptionValueText and formats the number over the last two
 * characters of its line.
 * @note The number is written into the shared label text in place.
 */
s32 Items_FormatPackedGameOption(MenuBuildEntry *field) {
    char *text;
    s32 value = g_gameSettings.packedOptions >> 4;

    if (value == 0) {
        field->table = g_packedGameOptionZeroText;
    } else if (value == 16) {
        field->table = g_opacityOpaqueText;
    } else {
        field->table = &g_packedGameOptionValueText;
        text = field->strings[0];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_fmtDecPadShort, value);
    }
    return 0;
}

#endif
#endif

/**
 * Steps the 0 to 256 packed game option (packedOptions) from controller input and mirrors it into the byte that
 * follows it.
 * @param first Menu entry; not used.
 * @param second Menu state that carries the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Moves g_gamePackedOptions.value by 16 within 0 to 256 without wrap, then stores min(value, 255) in
 * g_gamePackedOptions.spriteMode (the byte after packedOptions, hudFade in g_gameSettings).
 */
s32 Items_AdjustPackedGameOption(void *first, void *second) {
    PackedGameOptions *option = &g_gamePackedOptions;
    u8 limited;

    option->value = Menu_AdjustValue(second, option->value, 16, 0, 256, 0);
    limited = 0xFF;
    if (option->value < 0xFF) {
        limited = option->bytes.low;
    }
    option->spriteMode = limited;
    return 0;
}

/**
 * Steps the horizontal stick sensitivity of the player that a menu row edits.
 * @param first Menu entry; not used.
 * @param holder Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Moves horizAnalog by 8 within 8 to 248 without wrap, in the player's options or in
 * g_playerPartnerNameFallback when there is no player or record.
 */
s32 Items_AdjustPlayerOptionStickHorizontal(void *first, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    settings->horizAnalog = Menu_AdjustValue(holder, settings->horizAnalog, 8, 8, 248, 0);
    return 0;
}

/**
 * Shows the horizontal stick sensitivity of a player as a signed step from the middle value 128.
 * @param field Row whose text is set. MUST be valid.
 * @param holder Menu state holding the player (offset 0x1C). MUST be valid.
 * @return Always 0.
 * @behavior Computes step = (horizAnalog - 128) / 8, truncated toward zero, from the player's options or
 * g_playerPartnerNameFallback. Step 0 shows g_playerOptionStickHorizontalNormalText; otherwise the step text is
 * selected and the number is formatted over the last four characters of its line (current language in EU builds).
 * @note The formatted number is written into the shared label text in place. Values 121 to 135 all show the normal
 * label.
 */
s32 Items_FormatPlayerOptionStickHorizontalStep(struct MenuBuildEntry *field, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;
    s32 step;
    char *text;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    step = (settings->horizAnalog - 128) / 8;
    if (step == 0) {
        field->table = &g_playerOptionStickHorizontalNormalText;
    } else if (step > 0) {
#if defined(VERSION_EU)
        field->table = g_playerOptionStickHorizontalStepText_eu;
#elif defined(VERSION_EU_X)
        field->table = &g_playerOptionStickHorizontalStepText_eu_x;
#else
        field->table = &g_playerOptionStickHorizontalStepText;
#endif
        text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
field->strings[g_gameSettings.language]
#else
*field->strings
#endif
;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuStepFormatGerman, step);
    } else {
#if defined(VERSION_EU)
        field->table = g_playerOptionStickHorizontalStepText_eu;
#elif defined(VERSION_EU_X)
        field->table = &g_playerOptionStickHorizontalStepText_eu_x;
#else
        field->table = &g_playerOptionStickHorizontalStepText;
#endif
        text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
field->strings[g_gameSettings.language]
#else
*field->strings
#endif
;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuStepFormat, step);
#else
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_fmtSpaceWidePaddedDec, step);
#endif
    }
    return 0;
}

/**
 * Steps the vertical stick sensitivity of the player that a menu row edits.
 * @param first Menu entry; not used.
 * @param holder Menu state holding the player (offset 0x1C) and the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Moves vertAnalog by 8 within 8 to 248 without wrap, in the player's options or in
 * g_playerPartnerNameFallback when there is no player or record.
 */
s32 Items_AdjustPlayerOptionStickVertical(void *first, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    settings->vertAnalog = Menu_AdjustValue(holder, settings->vertAnalog, 8, 8, 248, 0);
    return 0;
}

/**
 * Shows the vertical stick sensitivity of a player as a signed step from the middle value 128.
 * @param field Row whose text is set. MUST be valid.
 * @param holder Menu state holding the player (offset 0x1C). MUST be valid.
 * @return Always 0.
 * @behavior Computes step = (vertAnalog - 128) / 8, truncated toward zero, from the player's options or
 * g_playerPartnerNameFallback. Step 0 shows g_playerOptionStickVerticalNormalText; otherwise the step text is
 * selected and the number is formatted over the last four characters of its line (current language in EU builds).
 * @note The formatted number is written into the shared label text in place. Values 121 to 135 all show the normal
 * label.
 */
s32 Items_FormatPlayerOptionStickVerticalStep(struct MenuBuildEntry *field, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;
    s32 step;
    char *text;

    if (holder->player != 0 && holder->player->options != 0) {
        settings = holder->player->options;
    }
    step = (settings->vertAnalog - 128) / 8;
    if (step == 0) {
        field->table = &g_playerOptionStickVerticalNormalText;
    } else if (step > 0) {
#if defined(VERSION_EU)
        field->table = g_playerOptionStickVerticalStepText_eu;
#elif defined(VERSION_EU_X)
        field->table = &g_playerOptionStickVerticalStepText_eu_x;
#else
        field->table = &g_playerOptionStickVerticalStepText;
#endif
        text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
field->strings[g_gameSettings.language]
#else
*field->strings
#endif
;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuStepFormatGerman, step);
    } else {
#if defined(VERSION_EU)
        field->table = g_playerOptionStickVerticalStepText_eu;
#elif defined(VERSION_EU_X)
        field->table = &g_playerOptionStickVerticalStepText_eu_x;
#else
        field->table = &g_playerOptionStickVerticalStepText;
#endif
        text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
field->strings[g_gameSettings.language]
#else
*field->strings
#endif
;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuStepFormat, step);
#else
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_fmtSpaceWidePaddedDec, step);
#endif
    }
    return 0;
}

/**
 * Shows the weapon select style of the player that a menu row edits.
 * @param field Row whose text pointer is set. MUST be valid.
 * @param holder Menu state holding the player (offset 0x1C). MUST be valid.
 * @return Always 0.
 * @behavior Shows g_weaponSelectQuickText when weaponSelect is 1 and g_weaponSelectNormalText otherwise. Without a
 * player, g_playerPartnerNameFallback is read.
 * @hazard When there is a player, its options pointer is used without a null check.
 */
s32 Items_SelectQuickWeaponSelectText(struct MenuBuildEntry *field, MenuBuildState *holder) {
    s32 result = 0;
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0) {
        settings = holder->player->options;
    }
    if (settings->weaponSelect == 1) {
        field->text = g_weaponSelectQuickText;
    } else {
        field->text = g_weaponSelectNormalText;
    }
    return result;
}

/**
 * Flips the quick weapon select setting of the player that a menu row edits.
 * @param entry Menu entry; not used.
 * @param holder Menu state holding the player (offset 0x1C). MUST be valid.
 * @return Always 0.
 * @behavior Sets weaponSelect to 0 if it is 1 and to 1 otherwise, in the player's options, or in
 * g_playerPartnerNameFallback when there is no player.
 * @hazard When there is a player, its options pointer is used without a null check.
 */
s32 Items_ToggleQuickWeaponSelect(void *entry, MenuBuildState *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->player != 0) {
        settings = holder->player->options;
    }
    if (settings->weaponSelect == 1) {
        settings->weaponSelect = 0;
    } else {
        settings->weaponSelect = 1;
    }
    return 0;
}

/**
 * Per frame update of the screen mode row: runs its cooldown, sets availability and shows the current mode.
 * @param record Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Subtracts g_frameElapsedTime from g_controllerPakProbeState, clamping at 0. Sets row flag 0x01000000
 * when Defs_GetMemorySize is not 0x400000 and clears it on a 4 MB console. Sets the row resource to
 * Frontend_GetScreenModePalette.
 */
s32 Items_UpdateScreenModeMenuItem(struct MenuBuildEntry *record) {
    g_controllerPakProbeState -= g_frameElapsedTime;
    if (g_controllerPakProbeState <= 0.0f) {
        g_controllerPakProbeState = 0.0f;
    }
    if (Defs_GetMemorySize() != 0x400000) {
        record->flags |= 0x1000000;
    } else {
        record->flags &= ~0x1000000;
    }
    record->resource = Frontend_GetScreenModePalette();
    return 0;
}

/**
 * Starts the screen mode confirmation countdown when the screen mode row is activated and its cooldown has expired.
 * @return Always 0.
 * @behavior Does nothing unless g_controllerPakProbeState is exactly 0. Otherwise calls
 * Frontend_StartScreenModeFade, sets the cooldown to 18 and saves g_frontendCurrentVideoModeIndex in
 * g_frontendSavedVideoModeIndex[0].
 */
s32 Items_RequestScreenModeFade(void) {
    if (g_controllerPakProbeState == 0.0f) {
        Frontend_StartScreenModeFade();
        g_controllerPakProbeState = (18.0f);
        g_frontendSavedVideoModeIndex[0] = (u8)g_frontendCurrentVideoModeIndex;
    }
    return 0;
}

/* The US linker scripts select these retained data sections by symbol name. */
#if defined(VERSION_US)
const unsigned char unbakeFill0[] = {0x00, 0x0A, 0x00, 0x04, 0x00, 0x00, 0x00, 0x14};
#endif
#if defined(VERSION_US_REV1)
const unsigned char unbakeFill1[] = {0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x10};
#endif

const char g_ItemsFormatplayeroptionStepBytes[7] = "  %02d";
#if defined(VERSION_US) || defined(VERSION_US_REV1)
#if defined(VERSION_US)
const float g_Player_DrawPulsingMenuSpriteConstantWords_us[1] = {
    0.5f,
};
#endif
#endif

const char g_fmtDecPadShort[5] =
    "%02d\000";
#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
#if defined(VERSION_US)
const float g_Player_DrawPulsingMenuSpriteConstantWords_us[1] = {
    0.5f,
};
#endif
#endif
#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
const char g_fmtSpaceWidePaddedDec[6] =
    " %03d";
#endif

#if defined(VERSION_DE)
/**
 * Restarts the game over countdown (German build).
 * @param menuContext Menu state. MUST have at least two entries.
 * @behavior Sets g_gameSettings.counters.m_GameOverTimer to 120.0 and clears flag 0x04000000 on entries[1].
 */
void Items_ResetGameOverTimer(MenuBuildState *menuContext) {
    g_gameSettings.counters.m_GameOverTimer = 120.0f;
    menuContext->entries[1].flags &= 0xFBFFFFFF;
}
#endif
