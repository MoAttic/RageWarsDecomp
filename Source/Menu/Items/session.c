#include "Engine/session.h"
#if ((defined(VERSION_EU)))
#include "Ovlgame/confirming_controller.h"
#endif
#if ((defined(VERSION_EU)))
#endif
#if ((defined(VERSION_EU)))
#include "Ovlgame/match.h"
#endif
#if ((defined(VERSION_EU)))
#endif

#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_US_REV1)

#endif





#if defined(VERSION_EU_X)

#endif
#if defined(VERSION_EU)

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

#endif

#if defined(VERSION_EU)
/**
 * Puts the player of the menu back into the round when the row is activated (EU build).
 * @param entry Menu entry; not used.
 * @param rules Menu state viewed as MenuRules; the word at offset 0x1C (rules->locked) is the menu's Player pointer
 * and MUST be valid.
 * @return Always 1.
 * @behavior Calls Player_PlacePlayerForRound on that player.
 */
s32 Items_ForwardRulesLock(void *entry, MenuRules *rules) {
    Player_PlacePlayerForRound(rules->locked);
    return 1;
}

/**
 * Handles the second choice of the session option page: end the match or clear the player's actor state (EU build).
 * @param entry Menu entry; not used.
 * @param menu Menu state as pointer words; menu[7] (offset 0x1C) is the Player and MUST be valid unless
 * g_sessionOptionResetMode is 1.
 * @return Always 1.
 * @behavior When g_sessionOptionResetMode is 1, calls Match_ResetMatchControllerState on g_gameSession. Otherwise
 * sets the player's actorState to 0.
 */
s32 Items_HandleSessionOptionPage(void *entry, void **menu) {
    if (g_sessionOptionResetMode == 1) {
        Match_ResetMatchControllerState(&g_gameSession);
    } else {
        ((Player *)menu[7])->actorState = 0;
    }
    return 1;
}
#endif

/* Retained data for this translation unit. */
#if !(defined(VERSION_US_REV1))
const char k_cmenuprofileUpdategamespeedlabelDataConstantWords[4] =
    "%3d\000";
#endif
#if defined(VERSION_US_REV1)
const char k_cmenuprofileUpdategamespeedlabelDataTextBytes[4] =
    "%3d";
#endif

const float k_confirmingInitmatchcountersDataFloatConstantWords[2] = {
    9.0e+02f, -1.0f,
};

const float k_cmenuProfileAdjustGameSpeedFactorUnit[1] = {
    1.0f,
};
#if defined(VERSION_EU_X)
const unsigned int k_cmenuprofileFormatprofilequantitylabelDataConstantWords[3] = {
    0x00419F50, 0x00000000, 0x00000000,
};
#endif
#if defined(VERSION_EU)
const unsigned int k_cmenuprofileFormatprofilequantitylabelDataLinkGapWords[3] = {
    0xAE6A0154, 0xCA7C382A, 0xC97B0805,
};
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char k_cmenuprofileFormatprofilequantitylabelDataTextBytes[5] =
    "%02d";
#endif
