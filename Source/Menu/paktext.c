#include "Fx/fx_address_symbols.h"
#include "Menu/Paktext/menu_formatnotetypelabel_symbols.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#include "Menu/menu_createmenufromparameters.h"
#endif
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#include "Menu/Pak/profile.h"
#include "Menu/menu_event_handlers.h"
#endif
#include "Menu/built_menu.h"
#include "types.h"
#include "Menu/built_menu.h"
#include "Menu/paktext.h"

#if defined(VERSION_DE)
/* Shows the eight-character name g_pakDisplayNameBytes in the field 0xC bytes into the text (right aligned, blank padded after trimming trailing blanks), or points the text at g_pakDefaultPreviewNameLabel when g_pakUseDefaultPreviewLabels is set; returns zero. */
/**
 * Points a label at the previewed note name, writing it right aligned into the preview name buffer.
 * @param labelWidget Label whose table field receives the string pointer; MUST NOT be null.
 * @return 0.
 * @behavior With g_pakUseDefaultPreviewLabels set it points the label at g_pakDefaultPreviewNameLabel. Otherwise it
 * points it at g_pakPreviewNameLabelBuffer, trims trailing spaces from the 8 byte g_pakDisplayNameBytes, blanks 8
 * characters at offset 0xC of the buffered string and copies the name so it ends at the last of them.
 * @note For an all-space name the trimming loop reads one byte before the name buffer.
 */
s32 Menu_FormatRightAlignedName(struct MenuBuildEntry *labelWidget) {
    u8 *last;
    char *dst;
    char *fill;
    s32 n;
    s32 i;
    s32 blank;
    n = 8;
    if (g_pakUseDefaultPreviewLabels != 0) {
        labelWidget->table = (char **)g_pakDefaultPreviewNameLabel;
    } else {
        last = g_pakDisplayNameLastByte;
        labelWidget->table = (char **)g_pakPreviewNameLabelBuffer;
        if (*last == 32) {
            last--;
            for (;;) {
                if (n != 0) {
                    n--;
                    if (*last-- == 32) {
                        continue;
                    }
                }
                break;
            }
        }
        dst = (char *)*(char **)labelWidget->table;
        dst += 0xC;
        blank = 32;
        fill = dst + 7;
        for (i = 7; i >= 0; i--) {
            *fill-- = blank;
        }
        dst = &dst[8 - n];
        for (i = 0; i < n; i++) {
            *dst++ = g_pakDisplayNameBytes[i];
        }
    }
    return 0;
}
#endif

/* g_pakPreviewNoteType is read through a struct view so the compiler keeps the load behind the preceding store. */
typedef struct { s8 value; } PakModeByte;

#if defined(VERSION_DE)
/* Copies the 14-byte label chosen by g_pakPreviewNoteType (default g_pakNoteTypeDefaultLabel) into the label's text after its fixed prefix, or points the text at g_pakDefaultPreviewTypeLabel when g_pakUseDefaultPreviewLabels is set; returns zero. */
/**
 * Points a label at the note type text of the previewed Controller Pak note.
 * @param labelWidget Label whose table field receives the string pointer; MUST NOT be null.
 * @return 0.
 * @behavior With g_pakUseDefaultPreviewLabels set it points the label at g_pakDefaultPreviewTypeLabel. Otherwise it
 * points it at g_pakPreviewTypeLabelBuffer and overwrites 14 characters from offset 6 of the string with the label
 * for g_pakPreviewNoteType: 5 Adon, 3 Fireborn, 2 Campaigner, 14 Telset, anything else the default.
 */
s32 Menu_FormatNoteTypeLabel(struct MenuBuildEntry *labelWidget) {
    char *src;
    char *dst;
    s32 i;
    if (g_pakUseDefaultPreviewLabels != 0) {
        labelWidget->table = (char **)&g_pakDefaultPreviewTypeLabel;
    } else {
        labelWidget->table = (char **)g_pakPreviewTypeLabelBuffer;
        switch (((PakModeByte *)&g_pakPreviewNoteType)->value) {
        case 0:
        case 1:
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        default:
            src = g_pakNoteTypeDefaultLabel;
            break;
        case 5:
            src = g_pakNoteTypeAdonLabel;
            break;
        case 3:
            src = g_pakNoteTypeFirebornLabel;
            break;
        case 2:
            src = g_pakNoteTypeCampaignerLabel;
            break;
        case 14:
            src = *(char **)g_pakNoteTypeTelsetLabelText;
            break;
        }
        dst = (char *)*(char **)labelWidget->table;
        dst += 6;
        for (i = 0; i < 14; i++) {
            *dst++ = *src++;
        }
    }
    return 0;
}
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Pak status line: picks the 11-character status text for the state g_pakPreviewNoteType in the current language and copies it into
   the entry's line; with g_pakUseDefaultPreviewLabels set it only selects the heading table. */
/**
 * Writes the previewed note type status into the status line of the current language.
 * @param entry Text field whose string table is set; MUST NOT be null.
 * @return 0.
 * @behavior With g_pakUseDefaultPreviewLabels set it points the field at g_localizedPakStatusHeading. Otherwise it
 * points it at g_localizedPakStatusLines and overwrites the last 11 characters of the current language line with
 * the text for g_pakPreviewNoteType (5, 3, 2, 14, or the default).
 * @hazard The line MUST hold at least 11 characters, or the copy starts before it.
 */
s32 Menu_FormatLocalizedPakStatus(struct MenuBuildEntry *entry) {
    char *src;
    char *dst;
    s32 i;

    if (g_pakUseDefaultPreviewLabels != 0) {
        entry->table = g_localizedPakStatusHeading;
    } else {
        entry->table = g_localizedPakStatusLines;
        i = ((PakModeByte *)&g_pakPreviewNoteType)->value;
        switch (i) {
        case 0:
        case 1:
        case 4:
        default:
            src = g_pakStatusDefaultText[g_languageIndex];
            break;
        case 5:
            src = g_pakStatusAdonTexts[g_languageIndex];
            break;
        case 3:
            src = g_pakStatusFirebornTexts[g_languageIndex];
            break;
        case 2:
            src = g_pakStatusCampaignerTexts[g_languageIndex];
            break;
        case 14:
            src = g_pakStatusTelsetTexts[g_languageIndex];
            break;
        }
        dst = entry->strings[g_languageIndex];
        dst += Menu_CountLineChars(entry) - 11;
        for (i = 0; i < 11; i++) {
            *dst++ = *src++;
        }
    }
    return 0;
}
#endif

#if defined(VERSION_EU)
/* Points a field's text at the pak action label for the frontend resource load stage: stages 1 and 2
   use the alternate label, every other stage uses the default label. Returns zero. */
/**
 * Sets a field's pak action label from the frontend resource load stage.
 * @param field Entry whose text field is set; MUST NOT be null.
 * @return 0.
 * @behavior For g_frontendResourceLoadStage 1 or 2 it stores s_nodeAlternateFieldText, for every other value
 * s_nodeDefaultFieldText.
 */
s32 Menu_SelectEuropeanPakActionLabel(struct MenuBuildEntry *field) {
    u32 state = g_frontendResourceLoadStage;

    if (state >= 5) {
        goto state_other;
    }
    switch (state) {
        case 0: goto state_other;
        case 1: goto case_3;
        case 2: goto case_3;
        case 3: goto case_1;
        case 4: goto case_2;
        }
state_other:
    field->text = s_nodeDefaultFieldText;
    goto done;
case_1:
    field->text = s_nodeDefaultFieldText;
    goto done;
case_2:
    field->text = s_nodeDefaultFieldText;
    goto done;
case_3:
    field->text = s_nodeAlternateFieldText;
done:
    return 0;
}
#endif

#if defined(VERSION_EU)
const unsigned int k_widgetPackedHalfwords[1] = {
    0x00330034,
};
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/* Pak size line: picks the 11-character text for the value range g_pakProfileRankScore falls in (the bands end at 0x32, 0x96, 0x12C, 0x1F4,
   0x320, 0x514, 0x7D0, 0xBB8, 0x1194, 0x1964, 0x270F) in the current language and copies it onto the entry's line. */
/**
 * Writes the text for the band of the loaded profile's rank score into a line of the current language.
 * @param entry Text entry whose table field holds the per-language lines; MUST NOT be null.
 * @return 0.
 * @behavior Picks one of 12 texts for g_pakProfileRankScore, with bands ending below 50, 150, 300, 500, 800, 1300,
 * 2000, 3000, 4500, 6500, 9999 and from 9999, and overwrites the last 11 characters of the current language line. A
 * score of 0x80000000 or more copies nothing.
 * @hazard The line MUST hold at least 11 characters, or the copy starts before it.
 */
s32 Menu_FormatLocalizedPakSizeRange(struct MenuBuildEntry *entry) {
    u32 v = g_pakProfileRankScore;
    char *src = 0;
    char *dst;
    s32 i;

    if (v < 50) src = g_pakRankSizeTexts[0][g_languageIndex];
    else if (v - 50 < 100) src = g_pakRankSizeTexts[1][g_languageIndex];
    else if (v - 150 < 150) src = g_pakRankSizeTexts[2][g_languageIndex];
    else if (v - 300 < 200) src = g_pakRankSizeTexts[3][g_languageIndex];
    else if (v - 500 < 300) src = g_pakRankSizeTexts[4][g_languageIndex];
    else if (v - 800 < 500) src = g_pakRankSizeTexts[5][g_languageIndex];
    else if (v - 1300 < 700) src = g_pakRankSizeTexts[6][g_languageIndex];
    else if (v - 2000 < 1000) src = g_pakRankSizeTexts[7][g_languageIndex];
    else if (v - 3000 < 1500) src = g_pakRankSizeTexts[8][g_languageIndex];
    else if (v - 4500 < 2000) src = g_pakRankSizeTexts[9][g_languageIndex];
    else if (v - 6500 < 3499) src = g_pakRankSizeTexts[10][g_languageIndex];
    else if ((s32)v >= 9999) src = g_pakRankSizeTexts[11][g_languageIndex];
    dst = ((char **)entry->table)[g_languageIndex];
    dst += Menu_CountLineChars(entry) - 11;
    if (src != 0) {
        for (i = 0; i < 11; i++) {
            *dst++ = *src++;
        }
    }
    return 0;
}
#endif
