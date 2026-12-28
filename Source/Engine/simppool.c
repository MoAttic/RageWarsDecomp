#include "Render/resident_texture_menu_views.h"
#include "Engine/session.h"
#include "Ai/player.h"
#include "Engine/simppool.h"
#include "Menu/track_angles.h"

/* SIMPPOOL.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)

/**
 * Ends the cinema sequence once at request 120 and reports whether paused playback holds the input.
 *
 * @behavior With no live match message, an open sequence window and sequence request 120: if the rules' opened flag is clear and the clock is not paused, it sets the flag and requests the sequence end. When the flag was already set, or the first settings counter is nonzero, it returns 1 if the playback pause state is nonzero.
 * @param request Game session whose clockPaused word suppresses the end request.
 * @return 1 when the playback pause state is nonzero and one of those conditions holds, otherwise 0.
 */
s32 Simppool_CheckSequencePromptRequest(struct GameSession *request) {
    s32 unusedInteger1;
    CGameStatus *prompt;

    if ((Menu_CountLiveNodes(&g_gameSession.match.messages.head) == 0) && (Cinema_IsSequenceInWindow() != 0)) {
        if (Cinema_GetSequenceRequest() == 120) {
            prompt = &g_gameSession.match.settings.counters;
            if (prompt->first == 0) {
                if (request->clockPaused == 0) {
                    prompt->first = 1;
                    Track_RequestCameraRefresh();
                }
                goto checkCountedPlayback;
            }
            goto checkCinemaPause;
        }
    }
checkCountedPlayback:
    if (g_gameSettings.counters.first != 0) {
checkCinemaPause:
        if (Cinema_GetPlaybackPauseState() != 0) return 1;
    }
    return 0;
}
#endif
struct Context;

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Clears the rumble pool and resets every player controller.
 *
 * @behavior Frees all nodes of g_controllerRumblePool, then stops rumble and clears the controller state of each player in g_playerViewRenderContext.
 */
void Simppool_ResetEffectsAndControllers(void) {
    Rumble_FreeAllPoolNodes(&g_controllerRumblePool);
    Playerai_ResetPlayerControllers(&g_playerViewRenderContext);
}
#endif
