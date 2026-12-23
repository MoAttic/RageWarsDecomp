#include "Menu/built_menu.h"
#include "Common/shared_gameslot.h"
#include "Menu/Items/gameover.h"

#if defined(VERSION_DE)
/* Resets the game-over timer to 120.0f and clears bit 26 of the flags in the record in menuContext. */
/**
 * Restarts the game over countdown.
 * @param menuContext menu state whose second entry is updated.
 * @behavior Sets the game over timer to 120 and clears the pending flag bit on the second menu entry.
 */
void Items_ResetGameOverTimer(MenuBuildState *menuContext) {
    g_gameSettings.counters.m_GameOverTimer = 120.0f;
    menuContext->entries[1].flags &= 0xFBFFFFFF;
}
#endif
