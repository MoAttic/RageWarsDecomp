#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/navigation_graph.h"
#include "Common/particle_lighting.h"
#include "Ovlgame/match.h"
#include "multi.h"

/**
 * When the timer m_GameOverTimer has run out, calls Match_ResetMatchControllerState on g_gameSession and returns one; otherwise returns zero.
 * @return 1 when the delay ended, else 0.
 * @behavior When the game over timer has run out, the match controller resets and the caller is told the delay is over.
 */
s32 Multi_CompleteGameOverDelay(void) {
    if (g_gameSettings.counters.m_GameOverTimer <= 0.0f) {
        Match_ResetMatchControllerState(&g_gameSession);
        return 1;
    }
    return 0;
}

/**
 * Counts the game-over timer down by g_frameElapsedTime, stopping at zero, and returns zero.
 * @return Always 0.
 * @behavior The game over timer runs down by the frame time and stops at zero.
 */
s32 Multi_DecreaseGameOverTimer(void) {
    CGameStatus *state = &g_gameSettings.counters;
    f32 timer = state->m_GameOverTimer - g_frameElapsedTime;

    state->m_GameOverTimer = timer;
    if (timer < 0.0f) {
        state->m_GameOverTimer = 0.0f;
    }
    return 0;
}
