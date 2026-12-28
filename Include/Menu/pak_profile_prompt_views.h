#ifndef MENU_PAK_PROFILE_PROMPT_VIEWS_H
#define MENU_PAK_PROFILE_PROMPT_VIEWS_H
struct ControllerProfile;
struct Player;
struct Player;
struct Player;
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Menu/built_menu.h"
/**
 * Four decimal digit characters.
 * @behavior Holds the digits that the pak screens print for a count.
 */
struct Digits {
    /** Digit characters, most significant first. @behavior MUST be copied as one block. */
    char c[4];
};
typedef struct Digits Digits;
#endif
