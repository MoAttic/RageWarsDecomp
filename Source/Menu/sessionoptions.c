#include "Ovlgame/menu_handlesessionoptionpage.h"
#include "Menu/sessionoptions.h"
#if ((!(defined(VERSION_EU))))
#endif
#if ((!(defined(VERSION_EU))))
#endif
#if ((!(defined(VERSION_EU))))
#include "Ovlgame/match.h"
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US)
/**
 * Menu activate callback that starts the round of the player who owns the menu.
 * @param unusedContext Not read.
 * @param menuRules The menu block viewed as rules: its word at offset 0x1C, the player, MUST be a valid Player
 * pointer.
 * @return 1, which closes the menu.
 * @behavior Calls Player_PlacePlayerForRound, which resets the player and places it at its spawn point.
 */
s32 Menu_ForwardRulesLock(void *unusedContext, MenuRules *menuRules) {
    Player_PlacePlayerForRound(menuRules->locked);
    return 1;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_US_REV1)
/**
 * Menu activate callback that starts the round of the player who owns the menu.
 * @param owner Not read.
 * @param rules The menu block viewed as rules: its word at offset 0x1C, the player, MUST be a valid Player pointer.
 * @return 1, which closes the menu.
 * @behavior Calls Player_PlacePlayerForRound, which resets the player and places it at its spawn point.
 */
s32 Menu_ForwardRulesLock(void *owner, MenuRules *rules) {
    Player_PlacePlayerForRound(rules->locked);
    return 1;
}
#endif

#if !(defined(VERSION_EU))
/* Calls Match_ResetMatchControllerState on g_gameSession when g_sessionOptionResetMode is one; otherwise clears
   the option word of the second argument's owner. Returns one. */

/**
 * Menu activate callback that either resets the match or clears the owning player's actor state.
 * @param menuOwner Not read.
 * @param holder Menu block; its player pointer at offset 0x1C MUST be valid when the reset mode is not 1.
 * @return 1, which closes the menu.
 * @behavior When g_sessionOptionResetMode is 1 calls Match_ResetMatchControllerState on g_gameSession, otherwise
 * sets the player's actorState to 0.
 */
s32 Menu_HandleSessionOptionPage(void *menuOwner, struct Holder *holder) {
    if (g_sessionOptionResetMode == 1) {
        Match_ResetMatchControllerState(&g_gameSession);
    } else {
        holder->owner->actorState = 0;
    }
    return 1;
}
#endif
