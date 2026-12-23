#include "Render/resident_texture_menu_views.h"
#include "Engine/session.h"
#include "Ai/player.h"
#include "Engine/simppool.h"

/* SIMPPOOL.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)

/**
 * Opens the idle-time prompt when allowed and reports whether the pause input remains active.
 *
 * @behavior When no match message is live and the cinema sequence window is open with request 120, it opens the prompt once unless the request suppresses it, and asks the camera to refresh. It returns 1 when the playback pause state is set and the prompt step or the settings counter allows it.
 * @param request Sequence prompt request holding the suppress flag.
 * @return 1 when the pause input remains active, otherwise 0.
 */
s32 Simppool_CheckSequencePromptRequest(struct SequencePromptRequestView *request) {
    s32 unusedInteger1;
    Prompt *prompt;

    if ((Menu_CountLiveNodes(&g_gameSession.match.messages.head) == 0) && (Cinema_IsSequenceInWindow() != 0)) {
        if (Cinema_GetSequenceRequest() == 120) {
            prompt = &((struct SequencePromptStateView *)&g_gameSession.match)->prompt;
            if (prompt->opened == 0) {
                if (request->suppressPrompt == 0) {
                    prompt->opened = 1;
                    Track_RequestCameraRefresh();
                }
                goto block_6;
            }
            goto block_7;
        }
    }
block_6:
    if (g_gameSettings.counters.first != 0) {
block_7:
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
 * @behavior Frees all nodes of the controller rumble pool, then resets the player controllers against the player view render context.
 */
void Simppool_ResetEffectsAndControllers(void) {
    Rumble_FreeAllPoolNodes(&g_controllerRumblePool);
    Playerai_ResetPlayerControllers(&g_playerViewRenderContext);
}
#endif
