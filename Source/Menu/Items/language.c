#include "Common/measured_storage.h"
#include "Menu/Items/language.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#include "Menu/Pak/menu_createmenufromtemplate.h"
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Steps the language setting from the language menu row.
 * @param first menu entry, not used.
 * @param second row that carries the step request.
 * @return zero.
 * @behavior Changes the stored language by the requested step and keeps it within the four languages.
 */
s32 Items_AdjustLanguage(void *first, void *second) {
    Shared_Game *game = &g_gameSettings;
    game->language = Menu_AdjustValue(second, game->language, 1, 0, 3, 1);
    return 0;
}
#endif

#if defined(VERSION_EU)
/* opaque address transport */
/**
 * Binds the alternate language text table to a menu value field.
 * @param field value field to bind.
 * @return zero.
 * @behavior Points the field at the alternate language menu text table.
 */
s32 CItemValue_BindItemValueField(struct ItemValueBindingView *field) {
    field->value = &g_languageMenuAlternateTextTable; /* types.abi.opaque_pointer: field carries an address only */
    return 0;
}
#endif

#if defined(VERSION_EU_X)
            /* size 0x0 */

 /* opaque address transport */
/**
 * Binds the language menu text table to a menu value field.
 * @param field value field to bind.
 * @return zero.
 * @behavior Points the field at the language menu text table.
 */
s32 Items_SetLanguageTextTable(struct ItemValueBindingView *field) {
    field->value = &g_languageMenuTextTable; /* types.abi.opaque_pointer: field carries an address only */
    return 0;
}
#endif
