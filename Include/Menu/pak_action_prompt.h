#ifndef MENU_PAK_ACTION_PROMPT_H
#define MENU_PAK_ACTION_PROMPT_H
#include "Menu/pak_records.h"
struct PakActionPromptItemView;
typedef struct PakActionPromptItemView PakActionPromptItemView;




struct PakActionPromptItemView;
/**
 * Partial view of a pak action prompt item with its x and y position at offset 0x1C and its label text.
 * @behavior Lets the prompt place and label an item.
 */
struct PakActionPromptItemView {
    char pad[0x1C];
    int x;
    int y;
    char *label;
};







extern unsigned char g_controllerPakPreviewNameLastCharacter;






#endif
