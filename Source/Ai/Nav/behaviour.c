#include "Common/ai_behaviour_types.h"
#include "Common/self.h"
#include "Behaviour/behaviour.h"

/**
 * Runs one step of the handler sequence of the controller's current behavior state.
 * @behavior Resets a state of 14 or more to 0, calls the handler at handlerIndex (wrapping at the null entry),
 * advances the index when it returns nonzero, and zeroes the index if the handler changed the state.
 * @param aiController AI controller to run.
 * @note The US build reads the sequences from k_playerNavDirectionAndHandlerTable, other builds from
 * g_aiCharacterBehaviorTables.
 */
void Nav_RunBehaviorHandler(void *aiController) {
    s32 originalState;
    s32 stateIndex;
    s32 handlerIndex;
    RomCallbackWord *table;
    Handler handler;
    s32 handlerFinished;

    originalState = ((AiController *)aiController)->state;
    if ((u32)originalState >= 14) {
        ((AiController *)aiController)->state = 0;
    }
    stateIndex = ((AiController *)aiController)->state;
#if defined(VERSION_US)
    table = k_playerNavDirectionAndHandlerTable.behaviorRows[stateIndex];
#else
    table = g_aiCharacterBehaviorTables[stateIndex];
#endif
    if (table != 0) {
        handlerIndex = ((AiController *)aiController)->handlerIndex;
        handler = (Handler)table[handlerIndex].address;
        if (handler == 0) {
            ((AiController *)aiController)->handlerIndex = 0;
            handler = (Handler)table[0].address;
        }
        if (handler != 0) {
            handlerFinished = handler(aiController);
            if (handlerFinished != 0) {
                ((AiController *)aiController)->handlerIndex = ((AiController *)aiController)->handlerIndex + 1;
            }
            if (((AiController *)aiController)->state != originalState) {
                ((AiController *)aiController)->handlerIndex = 0;
            }
        }
    }
}

/* Resets a player's eight pairs of levels to g_behaviorInitialPlayerDistance, clears the word
  , sets 0x288 and loads 0x210 with g_behaviorInitialPlayerLevel, when the player exists and is active. */


/**
 * Restores the surroundings probe data of a computer player to its initial values.
 * @behavior When the state is non-null and active, sets all 8 entries of both probe arrays to
 * g_behaviorInitialPlayerDistance, clears timer, sets ready to 1 and level to g_behaviorInitialPlayerLevel.
 * @param player AI controller viewed as wheel probe state; may be null.
 */
void Nav_ResetWheelProbeState(struct WheelProbeState *player) {
    u32 i;

    if (player != 0 && player->active != 0) {
        for (i = 0; i < 8; i++) {
            player->first[i] = g_behaviorInitialPlayerDistance;
            player->second[i] = g_behaviorInitialPlayerDistance;
        }
        player->timer = 0;
        player->ready = 1;
        player->level = g_behaviorInitialPlayerLevel;
    }
}
