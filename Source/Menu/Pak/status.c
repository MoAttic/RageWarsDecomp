#include "Menu/teammenu.h"
#include "Menu/Pak/status.h"
#if ((!defined(VERSION_DE)))
#endif
#if ((!defined(VERSION_DE)))
#include "Menu/menu_createmenufromparameters.h"
#endif
#if ((!defined(VERSION_DE)))
#endif
#if ((!defined(VERSION_DE)))
#include "Menu/Pak/profile.h"
#endif

#if defined(VERSION_EU)
const float k_floatUnsignedBiasPair[2] = {
    2147483648.0f, 2147483648.0f,
};
#endif

#if !defined(VERSION_DE)
/**
 * Text callback that shows the previewed profile name right aligned in an eight-character field.
 * @param item Status field; its line MUST hold at least 8 characters.
 * @return Always 0.
 * @behavior Points item->text at the default name when g_pakUseDefaultPreviewLabels is set. Otherwise it points it
 * at the preview text, blanks the last 8 characters of the line and writes g_controllerPakPreviewName there without
 * its trailing spaces.
 * @note An all blank name makes the trimming loop read one byte before the name.
 */
s32 Status_FormatRightAlignedPreviewName(struct MenuBuildEntry *item) {
    s8 *outputCursor;
    s8 *unusedTextCursor;
    s32 nameLength;
    s32 clearIndex;
    s32 space;
    s32 copyIndex;
    s8 *clearCursor;
    u8 *nameTail;
    u8 *unusedNameCursor;
    u8 nameCharacter;
    nameLength = 8;
    if (g_pakUseDefaultPreviewLabels != 0) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        item->table = g_pakDefaultPreviewNameTexts_eu;
#else
        item->table = &g_pakDefaultPreviewNameText;
#endif
    } else {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        item->table = g_pakPreviewNameTexts_eu;
#else
        item->table = &g_pakPreviewNameText;
#endif
        nameTail = &g_controllerPakPreviewNameLastCharacter;
        while (*nameTail-- == 32 && nameLength != 0) nameLength--;
        outputCursor = RW_LOCALIZED_TEXT(*item->strings, item->strings, item->strings, g_languageIndex);
        outputCursor = outputCursor + (Menu_CountLineChars(item) - 8);
        space = 32;
        clearIndex = 7;
        clearCursor = outputCursor + 7;
        do {
            *clearCursor = space;
            clearIndex -= 1;
            clearCursor -= 1;
        } while (clearIndex >= 0);
        outputCursor = outputCursor + (8 - nameLength);
        copyIndex = 0;
        if (nameLength > 0) {
            do {
                nameCharacter = g_controllerPakPreviewName[copyIndex];
                copyIndex += 1;
                *outputCursor = nameCharacter;
                outputCursor += 1;
            } while (copyIndex < nameLength);
        }
    }
    return 0;
}
#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1)
/* g_pakPreviewNoteType is read through a struct view so the compiler keeps the load behind the preceding store. */
typedef struct { s8 value; } PakModeByte;
/**
 * Text callback that shows the label of the previewed character type on the status screen.
 * @param item Status field; the template line MUST hold at least 11 characters.
 * @return Always 0.
 * @behavior Uses the default label when g_pakUseDefaultPreviewLabels is set. Otherwise it selects the template and
 * overwrites its last 11 characters according to g_pakPreviewNoteType: 2 Campaigner, 3 Fireborn, 5 Adon, 14 Telset,
 * and the default text for any other value.
 */
s32 Status_UpdateStatusText(struct MenuBuildEntry *item) {
    char *src;
    char *dst;
    s32 i;
    if (g_pakUseDefaultPreviewLabels != 0) {
        item->table = &g_pakDefaultPreviewTypeLabel;
    } else {
        item->table = &g_pakStatusLabelTemplate;
        i = ((PakModeByte *)&g_pakPreviewNoteType)->value;
        switch (i) {
        case 0:
        case 1:
        case 4:
        default:
            src = g_pakDefaultStatusText;
            break;
        case 5:
            src = g_pakStatusAdonText;
            break;
        case 3:
            src = g_pakStatusFirebornText;
            break;
        case 2:
            src = g_pakStatusCampaignerText;
            break;
        case 14:
            src = g_pakStatusTelsetText;
            break;
        }
        dst = *item->strings;
        dst += Menu_CountLineChars(item) - 11;
        for (i = 0; i < 11; i++) {
            *dst++ = *src++;
        }
    }
    return 0;
}
#endif
