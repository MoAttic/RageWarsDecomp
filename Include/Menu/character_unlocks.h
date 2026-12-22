#ifndef MENU_CHARACTER_UNLOCKS_H
#define MENU_CHARACTER_UNLOCKS_H
#include "types.h"
struct CharacterVariantSelectionEntry;
extern void Menu_CyclePlayerCharacterVariant(int, struct CharacterVariantSelectionEntry *);
extern void Menu_ApplySlotValueGfx(int player, int choice);
#if defined(VERSION_US)
extern char k_CharacterUnlocksEncodedWords[4];
#endif
#if defined(VERSION_EU_X)
extern unsigned int k_characterUnlocksFragment[1];
#endif
#endif
