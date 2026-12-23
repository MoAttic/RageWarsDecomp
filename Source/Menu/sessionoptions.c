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
 * Applies the locked player placement from a rules row.
 * @param unusedContext menu context, not used.
 * @param menuRules rules whose lock value is applied.
 * @return one.
 * @behavior Places the player for the round using the lock value of the rules.
 */
s32 Menu_ForwardRulesLock(void *unusedContext, MenuRules *menuRules) {
    Player_PlacePlayerForRound(menuRules->locked);
    return 1;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_US_REV1)
/**
 * Applies the locked player placement from a rules row.
 * @param owner menu owner, not used.
 * @param rules rules whose lock value is applied.
 * @return one.
 * @behavior Places the player for the round using the lock value of the rules.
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
 * Handles entry into the session option page.
 * @param menuOwner menu owner, not used.
 * @param holder holder whose owner value is cleared.
 * @return one.
 * @behavior Resets the match controller state when the reset mode is 1, and otherwise clears the value of the holder's owner.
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
