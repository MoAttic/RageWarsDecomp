#include "Menu/menu_event_handlers.h"
#include "Common/pak_preview_selection.h"
#include "Common/packed_callback_symbols.h"
#include "Menu/pak_load.h"
#include "Menu/Pak/profile.h"
#include "Engine/defs.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Snapshot/snapshot_checkstatusprompt.h"
#include "Menu/Pak/Profile/profile_symbols.h"
#include "Menu/menu_address_symbols.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif

/**
 * Returns the controller channel that the pak menu currently operates on.
 * @param record Pak menu. When no scanned channel is in use, record and record->owner MUST be valid.
 * @return g_introSelectedItem when g_pakUseScannedChannel is nonzero, otherwise record->owner->controllerPort.
 * @behavior Reads g_pakUseScannedChannel and g_introSelectedItem; changes nothing.
 */
static inline s32 Pak_GetMenuChannel_profile(struct Shared_PakMenu *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->owner->controllerPort;
}

/**
 * Writes the rank score of the profile into the last four characters of the preview row text.
 * @param field Layered text of the row. Its current line MUST hold at least four writable characters; the EU builds
 * use the text of g_languageIndex.
 * @return Always 0.
 * @behavior EU and EU-X builds format g_pakProfileRankScore with g_pakProfileValueFormat; other builds format
 * g_pakLoadedProfile.values[2] with g_pakProfileRankScoreFormat. The text buffer is modified in place.
 * @hazard The line length is not checked. A line shorter than four characters makes the write start before the
 * buffer.
 */
s32 Pak_FormatPreviewFourDigitValue(LayeredText *field) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    s32 value = g_pakProfileRankScore;
    char *text = field->text[g_languageIndex];

    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_pakProfileValueFormat, value);
#else
    s32 value = g_pakLoadedProfile.values[2];
    char *text = *field->text;

    Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_pakProfileRankScoreFormat, value);
#endif
    return 0;
}

/**
 * Picks the label of the profile action row from the profile load state.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to g_pakAlternateActionLabel when g_pakProfileLoaded is nonzero, else to
 * g_pakDefaultPreviewActionLabel when g_pakUseDefaultPreviewLabels is nonzero, else to g_pakActionLabel.
 */
s32 Pak_UpdateProfileActionLabel(struct MenuBuildEntry *field) {
    if (g_pakProfileLoaded != 0) {
        field->text = g_pakAlternateActionLabel;
    } else if (g_pakUseDefaultPreviewLabels != 0) {
        field->text = g_pakDefaultPreviewActionLabel;
    } else {
        field->text = g_pakActionLabel;
    }
    return 0;
}

/**
 * Opens the confirmation dialog of the profile action row.
 * @param entry Menu entry that was activated; not used.
 * @param item Menu holding the player index, the input profile and, in extraArgument, the MenuBuildDefinition used
 * while no profile is loaded. MUST be valid.
 * @return Always 1.
 * @behavior Opens a dialog on g_matchEndingTeamWheelClose for item->player and item->input:
 * g_pakProfileActionDialogResource when g_pakProfileLoaded is nonzero, otherwise the definition in
 * item->extraArgument. The result of Menu_OpenDialog is ignored.
 */
int Pak_OpenProfileActionPrompt(int entry, MenuBuildState *item) {
    if (g_pakProfileLoaded != 0) {
        Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakProfileActionDialogResource, item->player, (s32)item->input, 0);
    } else {
        Menu_OpenDialog(&g_matchEndingTeamWheelClose, (struct MenuBuildDefinition *)item->extraArgument, item->player, (s32)item->input, 0);
    }
    return 1;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 0.
 * @behavior Stores 0 in g_controllerPakPromptKind; the label functions of this file then show the default prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindZero(void) {
    g_controllerPakPromptKind = 0;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 1.
 * @behavior Stores 1 in g_controllerPakPromptKind; the label functions of this file then show the kind 1 prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindOne(void) {
    g_controllerPakPromptKind = 1;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 2.
 * @behavior Stores 2 in g_controllerPakPromptKind; the label functions of this file then show the kind 2 prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindTwo(void) {
    g_controllerPakPromptKind = 2;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 3.
 * @behavior Stores 3 in g_controllerPakPromptKind; the label functions of this file then show the kind 3 prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindThree(void) {
    g_controllerPakPromptKind = 3;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 4.
 * @behavior Stores 4 in g_controllerPakPromptKind; the label functions of this file then show the kind 4 prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindFour(void) {
    g_controllerPakPromptKind = 4;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 5.
 * @behavior Stores 5 in g_controllerPakPromptKind; the label functions of this file then show the kind 5 prompt
 * lines under g_promptActionHeadingText.
 */
void Pak_SelectPromptKindFive(void) {
    g_controllerPakPromptKind = 5;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 6.
 * @behavior Stores 6 in g_controllerPakPromptKind; the label functions of this file then show the kind 6 prompt
 * lines under g_promptActionHeadingText.
 */
void Pak_SelectPromptKindSix(void) {
    g_controllerPakPromptKind = 6;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 7.
 * @behavior Stores 7 in g_controllerPakPromptKind; the label functions of this file then show the kind 7 prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindSeven(void) {
    g_controllerPakPromptKind = 7;
}

/**
 * Sets up the controller pak dialog for prompt kind 8, with its eighth row unable to take input.
 * @param record Menu state of the dialog. MUST have at least eight entries.
 * @behavior Clears flag 0x04000000 and sets flag 8 on entries[7] (flag 8 makes the menu ignore input on that
 * entry), stores 8 in g_controllerPakPromptKind, and calls Control_ClearMenuControlFlag.
 */
void Pak_SelectPromptKindEight(MenuBuildState *record) {
    record->entries[7].flags &= ~0x04000000;
    g_controllerPakPromptKind = 8;
    record->entries[7].flags |= 8;
    Control_ClearMenuControlFlag();
}

/**
 * Configures the pak dialog for the profile prompt (kind 9) without a pending save.
 * @behavior Stores 9 in g_controllerPakPromptKind and 0 in g_pakProfileSavePending.
 */
void Pak_SelectProfilePrompt(void) {
    g_controllerPakPromptKind = 9;
    g_pakProfileSavePending = 0;
}

/**
 * Configures the pak dialog for the profile prompt (kind 9) while a profile save is waiting.
 * @behavior Stores 9 in g_controllerPakPromptKind and 1 in g_pakProfileSavePending.
 */
void Pak_SelectProfilePromptWithSavePending(void) {
    g_controllerPakPromptKind = 9;
    g_pakProfileSavePending = 1;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 10.
 * @behavior Stores 10 in g_controllerPakPromptKind; the label functions of this file then show the kind 10 prompt
 * lines under g_promptActionHeadingText.
 */
void Pak_SelectPromptKindTen(void) {
    g_controllerPakPromptKind = 10;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 11.
 * @behavior Stores 11 in g_controllerPakPromptKind; the label functions of this file then show the kind 11 prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindEleven(void) {
    g_controllerPakPromptKind = 11;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 12.
 * @behavior Stores 12 in g_controllerPakPromptKind; the label functions of this file then show the kind 12 prompt
 * lines under g_promptActionHeadingText.
 */
void Pak_SelectPromptKindTwelve(void) {
    g_controllerPakPromptKind = 12;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 13.
 * @behavior Stores 13 in g_controllerPakPromptKind; the label functions of this file then show the kind 13 prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindThirteen(void) {
    g_controllerPakPromptKind = 13;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 14.
 * @behavior Stores 14 in g_controllerPakPromptKind; the label functions of this file then show the kind 14 prompt
 * lines under g_promptActionHeadingDefault.
 */
void Pak_SelectPromptKindFourteen(void) {
    g_controllerPakPromptKind = 14;
}

/**
 * Configures the controller pak dialog to show the message of prompt kind 15.
 * @behavior Stores 15 in g_controllerPakPromptKind; the label functions of this file then show the kind 15 prompt
 * lines under g_promptActionHeadingText.
 */
void Pak_SelectPromptKindFifteen(void) {
    g_controllerPakPromptKind = 15;
}

/**
 * Points the heading row of the pak dialog at the heading of the active prompt kind.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to g_promptActionHeadingText when g_controllerPakPromptKind is 5, 6, 9, 10, 12 or 15,
 * and to g_promptActionHeadingDefault for every other value.
 */
s32 Pak_SelectPromptActionHeading(struct MenuBuildEntry *field) {
    u32 state = g_controllerPakPromptKind;

    switch (state) {
        case 0:
        default:
            field->text = g_promptActionHeadingDefault;
            break;
        case 5:
        case 6:
        case 9:
        case 10:
        case 12:
        case 15:
            field->text = g_promptActionHeadingText;
            break;
    }
    return 0;
}

/**
 * Points a dialog row at the first message line of the active pak prompt kind.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to line 0 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to
 * 15). Kind 0 and values above 15 use the default row.
 */
s32 Pak_SelectPromptTextGroupOne(struct MenuBuildEntry *field) {
    u32 state = g_controllerPakPromptKind;

    switch (state) {
        case 0:
        default:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_DEFAULT][0];
            break;
        case 1:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND1][0];
            break;
        case 2:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND2][0];
            break;
        case 3:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND3][0];
            break;
        case 4:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND4][0];
            break;
        case 5:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND5][0];
            break;
        case 6:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND6][0];
            break;
        case 7:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND7][0];
            break;
        case 8:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND8][0];
            break;
        case 9:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND9][0];
            break;
        case 10:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND10][0];
            break;
        case 11:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND11][0];
            break;
        case 12:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND12][0];
            break;
        case 13:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND13][0];
            break;
        case 14:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND14][0];
            break;
        case 15:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND15][0];
            break;
    }
    return 0;
}

/**
 * Points a dialog row at the second message line of the active pak prompt kind.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to line 1 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to
 * 15). Kind 0 and values above 15 use the default row.
 */
s32 Pak_SelectPromptTextGroupTwo(struct MenuBuildEntry *field) {
    u32 state = g_controllerPakPromptKind;

    switch (state) {
        case 0:
        default:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_DEFAULT][1];
            break;
        case 1:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND1][1];
            break;
        case 2:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND2][1];
            break;
        case 3:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND3][1];
            break;
        case 4:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND4][1];
            break;
        case 5:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND5][1];
            break;
        case 6:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND6][1];
            break;
        case 7:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND7][1];
            break;
        case 8:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND8][1];
            break;
        case 9:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND9][1];
            break;
        case 10:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND10][1];
            break;
        case 11:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND11][1];
            break;
        case 12:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND12][1];
            break;
        case 13:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND13][1];
            break;
        case 14:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND14][1];
            break;
        case 15:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND15][1];
            break;
    }
    return 0;
}

/**
 * Points a dialog row at the third message line of the active pak prompt kind.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to line 2 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to
 * 15). Kind 0 and values above 15 use the default row.
 */
s32 Pak_SelectPromptTextGroupThree(struct MenuBuildEntry *field) {
    u32 state = g_controllerPakPromptKind;

    switch (state) {
        case 0:
        default:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_DEFAULT][2];
            break;
        case 1:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND1][2];
            break;
        case 2:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND2][2];
            break;
        case 3:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND3][2];
            break;
        case 4:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND4][2];
            break;
        case 5:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND5][2];
            break;
        case 6:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND6][2];
            break;
        case 7:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND7][2];
            break;
        case 8:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND8][2];
            break;
        case 9:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND9][2];
            break;
        case 10:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND10][2];
            break;
        case 11:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND11][2];
            break;
        case 12:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND12][2];
            break;
        case 13:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND13][2];
            break;
        case 14:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND14][2];
            break;
        case 15:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND15][2];
            break;
    }
    return 0;
}

/**
 * Points a dialog row at the fourth message line of the active pak prompt kind.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to line 3 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to
 * 15). Kind 0 and values above 15 use the default row.
 */
s32 Pak_SelectPromptTextGroupFour(struct MenuBuildEntry *field) {
    u32 state = g_controllerPakPromptKind;

    switch (state) {
        case 0:
        default:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_DEFAULT][3];
            break;
        case 1:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND1][3];
            break;
        case 2:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND2][3];
            break;
        case 3:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND3][3];
            break;
        case 4:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND4][3];
            break;
        case 5:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND5][3];
            break;
        case 6:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND6][3];
            break;
        case 7:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND7][3];
            break;
        case 8:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND8][3];
            break;
        case 9:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND9][3];
            break;
        case 10:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND10][3];
            break;
        case 11:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND11][3];
            break;
        case 12:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND12][3];
            break;
        case 13:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND13][3];
            break;
        case 14:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND14][3];
            break;
        case 15:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND15][3];
            break;
    }
    return 0;
}

/**
 * Points a dialog row at the fifth message line of the active pak prompt kind.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to line 4 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to
 * 15). Kind 0 and values above 15 use the default row.
 */
s32 Pak_SelectPromptTextGroupFive(struct MenuBuildEntry *field) {
    u32 state = g_controllerPakPromptKind;

    switch (state) {
        case 0:
        default:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_DEFAULT][4];
            break;
        case 1:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND1][4];
            break;
        case 2:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND2][4];
            break;
        case 3:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND3][4];
            break;
        case 4:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND4][4];
            break;
        case 5:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND5][4];
            break;
        case 6:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND6][4];
            break;
        case 7:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND7][4];
            break;
        case 8:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND8][4];
            break;
        case 9:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND9][4];
            break;
        case 10:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND10][4];
            break;
        case 11:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND11][4];
            break;
        case 12:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND12][4];
            break;
        case 13:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND13][4];
            break;
        case 14:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND14][4];
            break;
        case 15:
            field->text = g_pakPromptLineCells[PAK_PROMPT_ROW_KIND15][4];
            break;
    }
    return 0;
}

/**
 * Points the modal prompt row at the label of the active pak prompt kind.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to g_SelectModalPromptLabelEmptyText when g_controllerPakPromptKind is 8 and to
 * g_SelectModalPromptLabelStateOtherText otherwise.
 */
s32 Pak_SelectModalPromptLabel(struct MenuBuildEntry *field) {
    u32 state = g_controllerPakPromptKind;

    /* Every prompt kind 0-15 is a case, so the ROM's 16-entry jump table selects the label. */
    switch (state) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        default:
            field->text = g_SelectModalPromptLabelStateOtherText;
            break;
        case 8:
            field->text = g_SelectModalPromptLabelEmptyText;
            break;
    }
    return 0;
}

/**
 * Watches for a controller pak change while an operation prompt is open and reports when the prompt was handled.
 * @param record Pak menu. record->owner MUST be valid when g_pakUseScannedChannel is zero.
 * @return g_pakNamePromptAccepted: 1 once a status check has reported a problem, otherwise 0.
 * @behavior While g_pakNamePromptAccepted is 0 and the menu channel is not -1, peeks the channel's pak change
 * state. On a change it calls Snapshot_CheckStatusPrompt (not quiet, so it may open a status dialog) and latches
 * g_pakNamePromptAccepted to 1 if that returns nonzero.
 */
s32 Pak_CheckOperationPakChange(struct Shared_PakMenu *record) {
    if (g_pakNamePromptAccepted == 0) {
        if (Pak_GetMenuChannel_profile(record) != -1) {
            if (Control_PeekPakChange(Pak_GetMenuChannel_profile(record)) != 0) {
                if (Snapshot_CheckStatusPrompt(record, Pak_GetMenuChannel_profile(record), 0) != 0) {
                    g_pakNamePromptAccepted = 1;
                }
            }
        }
    }
    return g_pakNamePromptAccepted;
}

/**
 * Sets up the operation prompt to use its alternate heading and description.
 * @behavior Clears g_pakNamePromptAccepted and sets g_pakAlternateNameSelected to 1.
 */
void Pak_EnableOperationHeading(void) {
    g_pakNamePromptAccepted = 0;
    g_pakAlternateNameSelected = 1;
}

/**
 * Sets up the operation prompt to use its normal heading and description.
 * @behavior Clears g_pakNamePromptAccepted and g_pakAlternateNameSelected.
 */
void Pak_DisableOperationHeading(void) {
    g_pakNamePromptAccepted = 0;
    g_pakAlternateNameSelected = 0;
}

/**
 * Points the heading row of the operation prompt at the variant chosen when the prompt was set up.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to g_pakAlternateOperationHeadingLabel when g_pakAlternateNameSelected is nonzero and
 * to g_pakOperationHeadingLabel otherwise.
 */
s32 Pak_SelectOperationHeading(struct MenuBuildEntry *field) {
    if (g_pakAlternateNameSelected != 0) {
        field->text = g_pakAlternateOperationHeadingLabel;
    } else {
        field->text = g_pakOperationHeadingLabel;
    }
    return 0;
}

/**
 * Points the description row of the operation prompt at the variant chosen when the prompt was set up.
 * @param field Menu entry whose text pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->text to g_pakAlternateOperationDescriptionLabel when g_pakAlternateNameSelected is nonzero
 * and to g_pakOperationDescriptionLabel otherwise.
 */
s32 Pak_SelectOperationDescription(struct MenuBuildEntry *field) {
    if (g_pakAlternateNameSelected != 0) {
        field->text = g_pakAlternateOperationDescriptionLabel;
    } else {
        field->text = g_pakOperationDescriptionLabel;
    }
    return 0;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Writes the label that names the controller channel of a pak operation (EU builds).
 * @param field Row whose text is set. MUST be valid.
 * @param pThis Pak menu. When g_pakUseScannedChannel is zero, it and its owner MUST be valid.
 * @return Always 0.
 * @behavior The channel is g_introSelectedItem if g_pakUseScannedChannel is set, else the owner's controllerPort.
 * With g_pakAlternateNameSelected set, shows g_pakAlternateChannelLabelTexts; otherwise selects the channel label
 * and writes channel + 1 over the last two characters of its line for g_gameSettings.language.
 * @note The number is written into the shared label text in place.
 */
s32 Pak_FormatOperationChannelLabel(struct Field *field, Shared_PakMenu *pThis) {
    char *text;
    char **strings;
    s32 value;
    if (g_pakUseScannedChannel != 0) {
        value = g_introSelectedItem;
    } else {
        value = pThis->owner->controllerPort;
    }
    if (g_pakAlternateNameSelected != 0) {
        field->text = g_pakAlternateChannelLabelTexts;
    } else {
        strings = g_pakChannelLabelTexts_eu;
        field->text = strings;
        text = strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_pakProfileChannelValueFormat, value + 1);
    }
    return 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Writes the label that names the controller channel of a pak operation (non-EU builds).
 * @param field Row whose text is set. MUST be valid.
 * @param holder Pak menu. When g_pakUseScannedChannel is zero, it and its owner MUST be valid.
 * @return Always 0.
 * @behavior The channel is g_introSelectedItem if g_pakUseScannedChannel is set, else the owner's controllerPort.
 * With g_pakAlternateNameSelected set, shows g_pakAlternateChannelLabelTexts; otherwise selects the channel label
 * and writes channel + 1 over the last two characters of its line.
 * @note The number is written into the shared label text in place.
 */
s32 Pak_FormatOperationChannelLabel(LayeredText *field, struct Shared_PakMenu *holder) {
    char *text;
    s32 value;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    u8 **table;

#else
#endif
    if (g_pakUseScannedChannel != 0) {
        value = g_introSelectedItem;
    } else {
        value = holder->owner->controllerPort;
    }
    if (g_pakAlternateNameSelected != 0) {
        field->text = g_pakAlternateChannelLabelTexts;
    } else {

#if defined(VERSION_EU) || defined(VERSION_EU_X)
        table = ((u8 **)(void *)g_pakChannelLabelTexts_eu);
        field->text = table;
        text = (char *)table[g_languageIndex];
#else
        field->text = ((u8 **)(void *)&g_pakChannelLabelTexts);
        text = ((char **)(void *)&g_pakChannelLabelTexts)[0];
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_pakProfileChannelValueFormat, value + 1);
#else
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_digitDotFormat, value + 1);
#endif
    }
    return 0;
}

#endif
#endif
