#include "Menu/built_menu.h"
extern s32 g_twoPlayerLayoutVerticalText;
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

/* Updates the selected menu option in response to the current input state. */

/* Replaces a field of the second argument's owner settings (or the defaults g_playerPartnerNameFallback) with what Menu_AdjustValue returns for the second argument, that byte, 8, 8, 0xF8 and 0, and returns zero. */
#if defined(VERSION_EU)
/* Points an option field at the holder's owner settings value (or the defaults g_playerPartnerNameFallback) as a signed offset from 128 in steps of eight, using the text g_playerOptionStickHorizontalNormalText for zero and otherwise the text g_playerOptionStickHorizontalStepText formatted with g_playerMenuStepFormatGerman for a positive or g_fmtSpaceDec_Playeroption for a negative step into the last four characters of the field text (the length Menu_CountLineChars reports), returning zero. */
#elif defined(VERSION_EU_X)
#endif

#if defined(VERSION_EU)
/* Replaces a field of the second argument's owner settings (or the defaults g_playerPartnerNameFallback) with what Menu_AdjustValue returns for the second argument, that byte, 8, 8, 0xF8 and 0, and returns zero. */
#elif defined(VERSION_EU_X)
#endif

#if defined(VERSION_EU)
/* Picks the label for each of the eight option rows (ids 2..9): the first text when the row's flag is set, else the second. */
typedef struct { s32 id; u8 pad4[0x10]; char ***text; } OptionRowEu;
#endif
#if defined(VERSION_EU_X)
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/* Fills the record's eight-byte name from the language table the record's slot selects: slots 0 (and any
   slot out of range) to 3 pick the partner suffix, name prefix, localized suffix and name suffix tables; slots 4 to 7 leave the name alone. */
/**
 * Gives a player record the default name of its slot in the selected language.
 * @param record player settings record.
 * @behavior Fills the eight byte name from the language table of the record's slot. Slots 4 to 7 keep their name.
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
struct {
    unsigned int words0[1];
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

#if defined(VERSION_US)
extern const float g_Player_DrawPulsingMenuSpriteConstantWords_us[1];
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

extern const char g_fmtDecPadShort[5];



#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
#if defined(VERSION_US_REV1)
const float g_Player_DrawPulsingMenuSpriteConstantWords_us_rev1[1] = {
    0.5f,
};
#endif
#endif

#if !(defined(VERSION_US) || defined(VERSION_US_REV1))

#if defined(VERSION_US)
extern const float g_Player_DrawPulsingMenuSpriteConstantWords_us[1];
#endif
#endif

#if !(defined(VERSION_US) || defined(VERSION_US_REV1))

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char s_ammoCountFormat[8] =
    " %03d\000\000\000";
#endif
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
extern const char g_fmtSpaceWidePaddedDec[6];
#endif

#if defined(VERSION_DE)
/**
 * Restores the game options to their factory values.
 * @param options options record to reset.
 * @behavior Sets sound levels, opacity, cheat flags, match limits, the multiplayer weapon set and every player's options back to their defaults.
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
 * Restores the game options to their factory values.
 * @param options options record to reset.
 * @behavior Sets sound levels, opacity, cheat flags, match limits, the multiplayer weapon set and every player's options back to their defaults.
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

/* The out-of-line copy of CPlayerOptions_t's reset (PlayerOptions_Reset). */
/**
 * Restores one player's options to their defaults.
 * @param player options of the player.
 * @param controller controller number of the player.
 * @behavior Gives the player the same defaults as a fresh start, tied to the controller.
 */
void Items_ResetPlayerSettings(CPlayerOptions *player, s8 controller) {
    PlayerOptions_Reset(player, controller);
}

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))

/* Copies an eight-byte default name into a player-settings record, choosing the preset by the record's slot:
   slots 1 to 3 use their own tables, slots 4 to 7 leave the record unchanged, and any other slot uses the first table. */
/**
 * Gives a player record the default name of its slot.
 * @param recordBytes player settings record.
 * @behavior Copies one of four preset eight byte names by slot. Slots 4 to 7 keep their name and unknown slots use the first preset.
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

/* Updates the menu item visibility and text for the current configuration. */

/**
 * Clears the screen mode fade cooldown.
 * @behavior Lets the screen mode row start a fade again at once.
 */
void Items_ResetScreenModeFadeCooldown(void) {
    g_controllerPakProbeState = 0.0f;
}

/**
 * Returns the name text of the player that a menu row edits.
 * @param actor row holder.
 * @return the player's name, or the fallback name when the row has no player.
 * @behavior Never returns null, so a row without a player shows the fallback name.
 */
char *Items_GetPlayerSettingsText(struct PlayerSettingsTextHolder *actor) {
    char *name = g_playerPartnerNameFallback.text;

    if (actor->owner != 0 && actor->owner->options != 0) {
        name = actor->owner->options->text;
    }
    return name;
}

/**
 * Cycles the scene mask setting with the d-pad.
 * @return zero.
 * @behavior Moves between the values 8, 16 and 32. Left steps back, and right or the A button steps forward, wrapping at both ends.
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

/* Sets bit 24 of the item's flags when g_gameSessionMode is 8 (clears it otherwise) and points the item at the text table for the configuration g_gameOptions (8, 0x10 or 0x20); returns 0. */
/**
 * Refreshes the scene mask row of the options menu.
 * @param item row to refresh.
 * @return zero.
 * @behavior Makes the row selectable only in session mode 8 and shows the label table of the current mask value.
 */
s32 Items_SelectSceneMaskText(SceneMaskLabelItem *item) {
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
 * Steps the control type of the player that a row edits.
 * @param first menu entry, not used.
 * @param holder row holder.
 * @return zero.
 * @behavior Toggles between the expert and arcade control types, and edits the fallback settings when the row has no player.
 */
s32 Items_AdjustPlayerOptionControlType(void *first, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    settings->option7B = Menu_AdjustValue(holder, settings->option7B, 1, 0, 1, 1);
    return 0;
}

/**
 * Shows the control type label of the player that a row edits.
 * @param field text field to fill.
 * @param holder row holder.
 * @return zero.
 * @behavior Sets the field to the expert or arcade label that matches the player's control type.
 */
s32 Items_SelectPlayerOptionControlTypeText(struct Field *field, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    switch (settings->option7B) {
    case 0:
        field->text = &g_playerOptionControlTypeExpertText;
        break;
    case 1:
        field->text = &g_playerOptionControlTypeArcadeText;
        break;
    }
    return 0;
}

/**
 * Steps the control side of the player that a row edits.
 * @param first menu entry, not used.
 * @param holder row holder.
 * @return zero.
 * @behavior Toggles between the left and right control side, and edits the fallback settings when the row has no player.
 */
s32 Items_AdjustPlayerOptionControlSide(void *first, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    settings->option7C = Menu_AdjustValue(holder, settings->option7C, 1, 0, 1, 1);
    return 0;
}

/**
 * Shows the control side label of the player that a row edits.
 * @param field text field to fill.
 * @param holder row holder.
 * @return zero.
 * @behavior Sets the field to the left or right label that matches the player's control side.
 */
s32 Items_SelectPlayerOptionControlSideText(struct MenuBuildEntry *field, struct PlayerSettingsTextHolder *holder) {
    s32 result = 0;
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    if (settings->option7C != 0) {
        if (settings->option7C == 1) {
            field->text = g_playerOptionControlSideLeftText;
        }
    } else {
        field->text = g_playerOptionControlSideRightText;
    }
    return result;
}

/**
 * Steps the look spring setting of the player that a row edits.
 * @param first menu entry, not used.
 * @param holder row holder.
 * @return zero.
 * @behavior Toggles look spring on or off, and edits the fallback settings when the row has no player.
 */
s32 Items_AdjustPlayerOptionLookSpring(void *first, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    settings->option7D = Menu_AdjustValue(holder, settings->option7D, 1, 0, 1, 1);
    return 0;
}

/**
 * Shows the look spring label of the player that a row edits.
 * @param field text field to fill.
 * @param holder row holder.
 * @return zero.
 * @behavior Sets the field to the on or off label that matches the player's look spring setting.
 */
s32 Items_SelectPlayerOptionLookSpringText(struct Field *field, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    switch (settings->option7D) {
    case 0:
        field->text = &g_playerOptionLookSpringOffText;
        break;
    case 1:
        field->text = &g_playerOptionLookSpringOnText;
        break;
    }
    return 0;
}

/**
 * Steps the auto aim setting of the player that a row edits.
 * @param first menu entry, not used.
 * @param holder row holder.
 * @return zero.
 * @behavior Toggles auto aim on or off, and edits the fallback settings when the row has no player.
 */
s32 Items_AdjustPlayerOptionAutoAim(void *first, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    settings->option7E = Menu_AdjustValue(holder, settings->option7E, 1, 0, 1, 1);
    return 0;
}

/**
 * Shows the auto aim label of the player that a row edits.
 * @param field text field to fill.
 * @param holder row holder.
 * @return zero.
 * @behavior Sets the field to the on or off label that matches the player's auto aim setting.
 */
s32 Items_SelectPlayerOptionAutoAimText(struct Field *field, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    switch (settings->option7E) {
    case 0:
        field->text = &g_playerOptionAutoAimOffText;
        break;
    case 1:
        field->text = &g_playerOptionAutoAimOnText;
        break;
    }
    return 0;
}

/**
 * Steps the blood color setting.
 * @param first menu entry, not used.
 * @param second row that carries the step request.
 * @return zero.
 * @behavior Moves the blood mode through off, red and green.
 */
s32 Items_AdjustBloodColor(void *first, void *second) {
    u8 *option = &g_gameSettings.bloodMode;

    *option = Menu_AdjustValue(second, *option, 1, 0, 2, 1);
    return 0;
}

/**
 * Shows the blood color label.
 * @param field text field to fill.
 * @return zero.
 * @behavior Sets the field to the off, red or green label of the current blood mode.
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
 * Steps the two player split screen preference.
 * @param first menu entry, not used.
 * @param second row that carries the step request.
 * @return zero.
 * @behavior Switches between the horizontal and vertical split.
 */
s32 Items_AdjustSplitScreenPreference(void *first, void *second) {
    u8 *option = &g_gameSettings.twoPlayerScreenPreference;

    *option = Menu_AdjustValue(second, *option, 1, 0, 1, 1);
    return 0;
}

/**
 * Refreshes the split screen preference row.
 * @param textRow row to refresh.
 * @return zero.
 * @behavior Hides the row in the one mode that cannot split and otherwise shows the horizontal or vertical label of the preference.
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
 * Shows the packed game option value as text, in the selected language.
 * @param field text field to fill.
 * @return zero.
 * @behavior Shows a zero label, an opaque label for the maximum, or the number formatted into the end of the label text.
 */
s32 Items_FormatPackedGameOption(LayeredText *field) {
    char *text;
    s32 value = g_gameSettings.packedOptions >> 4;

    if (value == 0) {
        field->text = g_packedGameOptionZeroText;
    } else if (value == 16) {
        field->text = g_opacityOpaqueText;
    } else {
        field->text = &g_packedGameOptionValueText;
        text = field->text[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_fmtDecPadShort, value);
    }
    return 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
/* Shows g_packedGameOptionZeroText in a field when the top twelve bits of g_gamePackedOptions are zero, g_opacityOpaqueText when they are sixteen, and otherwise points the field at g_packedGameOptionValueText and formats their value into it with g_fmtDecPadShort_ItemsFormatpackedgameoption into the last two characters of the field text (the length Menu_CountLineChars reports), returning zero. */
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Shows the packed game option value as text.
 * @param field text field to fill.
 * @return zero.
 * @behavior Shows a zero label, an opaque label for the maximum, or the number formatted into the end of the label text.
 */
s32 Items_FormatPackedGameOption(LayeredText *field) {
    char *text;
    s32 value = g_gameSettings.packedOptions >> 4;

    if (value == 0) {
        field->text = g_packedGameOptionZeroText;
    } else if (value == 16) {
        field->text = g_opacityOpaqueText;
    } else {
        field->text = &g_packedGameOptionValueText;
        text = field->text[0];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_fmtDecPadShort, value);
    }
    return 0;
}

#endif
#endif

/**
 * Steps the packed game option value.
 * @param first menu entry, not used.
 * @param second row that carries the step request.
 * @return zero.
 * @behavior Moves the value in steps of 16 within 0 to 256 without wrapping, and caps the stored sprite mode at 255.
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
 * Steps the horizontal stick sensitivity of the player that a row edits.
 * @param first menu entry, not used.
 * @param holder row holder.
 * @return zero.
 * @behavior Moves the value in steps of 8 between 8 and 248 without wrapping.
 */
s32 Items_AdjustPlayerOptionStickHorizontal(void *first, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    settings->option79 = Menu_AdjustValue(holder, settings->option79, 8, 8, 248, 0);
    return 0;
}

/**
 * Shows the horizontal stick sensitivity of the player that a row edits.
 * @param field text field to fill.
 * @param holder row holder.
 * @return zero.
 * @behavior Formats the sensitivity as a step number into the field text.
 */
s32 Items_FormatPlayerOptionStickHorizontalStep(struct Field *field, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;
    s32 step;
    char *text;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    step = (settings->option79 - 128) / 8;
    if (step == 0) {
        field->text = &g_playerOptionStickHorizontalNormalText;
    } else if (step > 0) {
#if defined(VERSION_EU)
        field->text = g_playerOptionStickHorizontalStepText_eu;
#elif defined(VERSION_EU_X)
        field->text = &g_playerOptionStickHorizontalStepText_eu_x;
#else
        field->text = &g_playerOptionStickHorizontalStepText;
#endif
        text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
field->text[g_gameSettings.language]
#else
*field->text
#endif
;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuStepFormatGerman, step);
    } else {
#if defined(VERSION_EU)
        field->text = g_playerOptionStickHorizontalStepText_eu;
#elif defined(VERSION_EU_X)
        field->text = &g_playerOptionStickHorizontalStepText_eu_x;
#else
        field->text = &g_playerOptionStickHorizontalStepText;
#endif
        text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
field->text[g_gameSettings.language]
#else
*field->text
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
 * Steps the vertical stick sensitivity of the player that a row edits.
 * @param first menu entry, not used.
 * @param holder row holder.
 * @return zero.
 * @behavior Moves the value in steps of 8 between 8 and 248 without wrapping.
 */
s32 Items_AdjustPlayerOptionStickVertical(void *first, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    settings->option7A = Menu_AdjustValue(holder, settings->option7A, 8, 8, 248, 0);
    return 0;
}

/**
 * Shows the vertical stick sensitivity of the player that a row edits.
 * @param field text field to fill.
 * @param holder row holder.
 * @return zero.
 * @behavior Formats the sensitivity as a step number into the field text.
 */
s32 Items_FormatPlayerOptionStickVerticalStep(struct Field *field, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;
    s32 step;
    char *text;

    if (holder->owner != 0 && holder->owner->options != 0) {
        settings = holder->owner->options;
    }
    step = (settings->option7A - 128) / 8;
    if (step == 0) {
        field->text = &g_playerOptionStickVerticalNormalText;
    } else if (step > 0) {
#if defined(VERSION_EU)
        field->text = g_playerOptionStickVerticalStepText_eu;
#elif defined(VERSION_EU_X)
        field->text = &g_playerOptionStickVerticalStepText_eu_x;
#else
        field->text = &g_playerOptionStickVerticalStepText;
#endif
        text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
field->text[g_gameSettings.language]
#else
*field->text
#endif
;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_playerMenuStepFormatGerman, step);
    } else {
#if defined(VERSION_EU)
        field->text = g_playerOptionStickVerticalStepText_eu;
#elif defined(VERSION_EU_X)
        field->text = &g_playerOptionStickVerticalStepText_eu_x;
#else
        field->text = &g_playerOptionStickVerticalStepText;
#endif
        text =
#if defined(VERSION_EU) || defined(VERSION_EU_X)
field->text[g_gameSettings.language]
#else
*field->text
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
 * Shows the weapon select style label of a player.
 * @param field text field to fill.
 * @param holder row holder.
 * @return zero.
 * @behavior Sets the field to the quick or normal weapon select label that matches the player's setting.
 */
s32 Items_SelectQuickWeaponSelectText(struct MenuBuildEntry *field, struct PlayerSettingsTextHolder *holder) {
    s32 result = 0;
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0) {
        settings = holder->owner->options;
    }
    if (settings->flag82 == 1) {
        field->text = g_weaponSelectQuickText;
    } else {
        field->text = g_weaponSelectNormalText;
    }
    return result;
}

/**
 * Flips the quick weapon select setting of a player.
 * @param entry menu entry, not used.
 * @param holder row holder.
 * @return zero.
 * @behavior Switches between quick and normal weapon select.
 */
s32 Items_ToggleQuickWeaponSelect(void *entry, struct PlayerSettingsTextHolder *holder) {
    struct PlayerOptions *settings = &g_playerPartnerNameFallback;

    if (holder->owner != 0) {
        settings = holder->owner->options;
    }
    if (settings->flag82 == 1) {
        settings->flag82 = 0;
    } else {
        settings->flag82 = 1;
    }
    return 0;
}

/**
 * Refreshes the screen mode row each frame.
 * @param record row to refresh.
 * @return zero.
 * @behavior Counts the fade cooldown down to zero, makes the row selectable only when the console has expanded memory, and shows the palette of the current screen mode.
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
 * Starts a screen mode change with a fade.
 * @return zero.
 * @behavior Does nothing while the cooldown runs. Otherwise it starts the fade, remembers the current video mode and starts the cooldown.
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
/* Resets the game-over timer to 120.0f and clears bit 26 of the flags in the record in menuContext. */
/**
 * Restarts the game over countdown.
 * @param menuContext menu state whose second entry is updated.
 * @behavior Sets the game over timer to 120 and clears the pending flag bit on the second menu entry.
 */
void Items_ResetGameOverTimer(MenuBuildState *menuContext) {
    g_gameSettings.counters.m_GameOverTimer = 120.0f;
    menuContext->entries[1].flags &= 0xFBFFFFFF;
}
#endif
