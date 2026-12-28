#include "Engine/defs.h"
#include "Common/runtime_declarations.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Menu/Pak/profile.h"
#include "Menu/Pak/button.h"

/**
 * Input handler that steps the lighting gamma setting up or down from the controller.
 * @param first Menu entry; not used.
 * @param second Menu whose input is read by Menu_AdjustValue; MUST be valid.
 * @return Always 0.
 * @behavior Updates g_gameSettings.lightingGamma (offset 0x10) in steps of 16, clamped to 0 through 128: left
 * lowers it, right or A raises it.
 */
s32 Pak_AdjustPackedButtonOption(void *first, void *second) {
    struct OptionsPakAdjustPackedButtonOption *options = &g_gameSettings;

    options->value = Menu_AdjustValue(second, options->value, 16, 0, 128, 0);
    return 0;
}

/* The step text ends in a four-character number field that the step code overwrites. */
#define BUTTON_STEP_NUMBER_LENGTH 4

/**
 * Locates the four-character number field at the end of a step label.
 * @param text Start of the label text.
 * @param textLength Length of the label in characters; SHOULD be at least 4.
 * @return text + textLength - 4.
 * @behavior No side effects.
 */
static inline char *Button_StepNumberField_button(u8 *text, s32 textLength) {
    return (char *)text + (textLength - BUTTON_STEP_NUMBER_LENGTH);
}

/**
 * Text callback that shows the lighting gamma setting as a step number, or an off label at step zero.
 * @param item Text entry to point at the label; the step label MUST end in a four-character number field.
 * @return Always 0.
 * @behavior Derives the step as lightingGamma / 16 and adds 2 to the resource activity state. Step 0 selects the
 * zero label. Otherwise it selects the step label and formats the number over the last four characters of that
 * shared text.
 */
s32 Pak_FormatPackedButtonOption(MenuBuildEntry *item) {
    u32 code;
    u8 *text;
    s32 length;
    Shared_Game *game = &g_gameSettings;

    code = (u32)game->lightingGamma >> 4;
    Cache_SetResourceActivityState((u32)Cache_GetResourceActivityState() + 2U);
    if (code == 0) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        item->table = g_packedButtonOptionZeroTextTableEu;
#else
        item->table = &g_packedButtonOptionZeroText;
#endif
    } else {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        item->table = g_packedButtonOptionStepTextTableEu;
        text = item->strings[game->language];
#else
        item->table = &g_packedButtonOptionStepText;
        text = *item->strings;
#endif
        length = Menu_CountLineChars(item);
        Defs_FormatIntegerValue((char *)text + (length - 4), g_playerMenuStepFormatGerman, code);
    }
    return 0;
}
