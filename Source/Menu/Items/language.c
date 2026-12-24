#include "Menu/built_menu.h"
#include "Menu/Items/language.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#include "Menu/Pak/menu_createmenufromtemplate.h"
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Steps the language setting from controller input (EU builds).
 * @param first Menu entry; not used.
 * @param second Menu state that carries the controller input. MUST be valid.
 * @return Always 0.
 * @behavior Moves g_gameSettings.language by one within 0 to 3 with wrap: left steps down, right or A steps up.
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
 * Binds the language menu value row to its text table (EU build).
 * @param field Row whose table pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->table to g_languageMenuAlternateTextTable.
 */
s32 CItemValue_BindItemValueField(struct MenuBuildEntry *field) {
    field->table = &g_languageMenuAlternateTextTable; /* types.abi.opaque_pointer: field carries an address only */
    return 0;
}
#endif

#if defined(VERSION_EU_X)
            /* size 0x0 */

 /* opaque address transport */
/**
 * Binds the language menu value row to its text table (EU-X build).
 * @param field Row whose table pointer is set. MUST be valid.
 * @return Always 0.
 * @behavior Sets field->table to g_languageMenuTextTable.
 */
s32 Items_SetLanguageTextTable(struct MenuBuildEntry *field) {
    field->table = &g_languageMenuTextTable; /* types.abi.opaque_pointer: field carries an address only */
    return 0;
}
#endif
