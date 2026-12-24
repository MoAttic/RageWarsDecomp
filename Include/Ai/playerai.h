#ifndef AI_PLAYERAI_H
#define AI_PLAYERAI_H
#include "types.h"
#include "Common/gameplay_reactions.h"
#include "Common/approachlocation.h"
#include "Common/globals.h"
#include "Common/shared_debugfield.h"
#include "Ui/Tsmos/Screens/pakinterfacescreen.h"
#include "Common/menu_ui_providers.h"
#include "Common/aiprofile.h"
#include "Common/vector4f.h"
#include "Menu/player_settings_text.h"

/**
 * A player record with the aim and lock-on state laid over it.
 * @behavior Aiming reads the player through player and keeps its crosshair springs and target lock in the
 * overlay at 0x788, where the player record names the words after the controller reset that clears them.
 */
typedef struct AimPlayer {
    union {
        Player player; /**< The player record. */
        struct {
            u8 pad0[0x788];
            s32 lockState; /**< 0 hidden, 1 acquiring, 2 locked on. */
            f32 lockTimer; /**< Time spent in the current lock step. */
            u8 pad790[4];
            struct LevelActor *lockedTarget; /**< Actor the lock holds, or null. */
            s32 aimModelResource; /**< Crosshair icon id of the aim point. */
            CVector3 out; /**< Sprung position of the crosshair. */
            CVector3 velocity; /**< Spring velocity of out. */
            struct LevelActor *candidateTarget; /**< Actor under the crosshair, waiting to take the lock. */
            s32 lockedAimModelResource; /**< Crosshair icon id of the lock marker. */
            u8 pad7BC[4];
            CVector3 smooth; /**< Sprung position that follows the target. */
            CVector3 smoothVelocity; /**< Spring velocity of smooth. */
            CQuatern rotation; /**< Aim rotation toward the target. */
            s32 alternateAimMode; /**< Nonzero while the weapon's alternate sight is in use. */
        };
    };
} AimPlayer;

extern const float g_playerDamageStunIncrement[4];
#endif
