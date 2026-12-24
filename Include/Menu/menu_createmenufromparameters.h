#ifndef MENU_MENU_CREATEMENUFROMPARAMETERS_H
#define MENU_MENU_CREATEMENUFROMPARAMETERS_H
#include "Common/session_state.h"
struct Field;
struct MenuBuildItem;
struct LayeredText;
int Menu_CountLineChars(struct LayeredText *item);
struct MenuCreationParameters;
struct MenuBuildEntry;
struct MenuBuildEntry;
struct StyledMenuTextPanel;
extern void Menu_DrawStyledMenuText(struct MenuBuildEntry *option, struct MenuBuildEntry *entry, s32 unusedDirection, struct StyledMenuTextPanel *menu, void *text, s32 forceTileMode);
extern void Menu_DrawLocalizedMenuItemText(struct Field *object, s32 second, s32 third, s32 fourth);
extern struct PreviewWidget *Menu_SelectPreviewModel(struct MenuBuildEntry *widget,int selection,int kind);

void *Menu_CreateMenuFromParameters(struct MessageList *owner, struct MenuCreationParameters *params);
/**
 * A live menu entry whose text is chosen from a text slot.
 *
 * @behavior Gives label callbacks the text slot and the selected choice of the entry.
 * @invariant The layout is that of the head of MenuBuildEntry.
 */
struct Field {
    /** Position of the entry in the menu. @behavior MUST match its table row. */
    s32 index;
    /** Kind of the entry. @behavior Label callbacks MUST NOT change it. */
    s16 type;
    /** Layout, style and behaviour bits. @behavior Drawing MUST honour them. */
    s32 flags;
    /** Position of the entry. @behavior Drawing MUST add the menu offset. */
    s16 x, y;
    /** Colour of the entry. @behavior Drawing MUST apply it. */
    u8 red, green, blue, alpha;
    /** Text slot of the entry. @behavior A label callback MUST point it at the text to show. */
    char **text;
    /** Item the entry was built from. @behavior Handlers MUST be read from it. */
    struct MenuBuildItem *definition;
    /** Selected choice of the entry. @behavior Label callbacks choose their text by it. */
    signed int value;
};

#endif
