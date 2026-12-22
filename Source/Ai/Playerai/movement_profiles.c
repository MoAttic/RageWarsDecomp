#include "Common/multiplayeroptions.h"

#if defined(VERSION_US) || defined(VERSION_US_REV1)
/* Player_UpdateGroundThrustAndBoost receives the leap and ground records
 * through their respective addresses in the resident symbol table. */
SharedMovement g_playerMovementProfiles[2] = {
    { 10.24f, 30.72f, 13.44f, 10.24f, 35.84f, 13.44f, 0.0f, 0.0f, { 0, 0 }, 0 },
    { 5.12f, 15.36f, 3.84f, 5.12f, 17.92f, 3.84f, 0.0f, 0.0f, { 0, 0 }, 0 },
};

/* Player_UpdateViewAngles uses the air, ground and ride rows in ViewTuning
 * order: yaw scale, yaw rate, pitch rate, pitch scale, down and up. */
f32 g_playerViewAngleProfiles[3][6] = {
    { 0.25f, 0.9f, 0.6f, 0.3f, -1.5707965f, 1.5707965f },
    { 0.25f, 0.9f, 0.6f, 0.3f, -0.78539824f, 1.5707965f },
    { 0.0f, 0.0f, 0.5f, 0.25f, -0.06981318f, 1.5707965f },
};
#endif
