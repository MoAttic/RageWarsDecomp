#include "Ai/Nav/nav_updatevisiblepursuit.h"
extern char addrLow_Nav_UpdateVisiblePursuit[];
extern char addrLow_Nav_InitVisiblePursuit[];
#if defined(VERSION_US_REV1)
PlayerControllerStateHeaderUsRev1Layout g_playerControllerStateHeader_usrev1_CEDEC = {
    { 0, 0 },
    1.0f,
    { 5, 0 },
};
PlayerControllerStateThirteenWords g_playerControllerStateIdThirteen_usrev1_CEE00 = {
    13,
};
unsigned int g_playerControllerStartCallback_usrev1_CEE04[1] = {
    (unsigned int)addrLow_Nav_InitVisiblePursuit,
};
unsigned int g_playerControllerUpdateCallback_usrev1_CEE08[1] = {
    (unsigned int)addrLow_Nav_UpdateVisiblePursuit,
};
PlayerControllerStateHeaderAlternateUsRev1Layout g_playerControllerStateHeaderAlternate_usrev1_CEE0C = {
    { 0, 0 },
    1.0f,
    { 5, 0 },
};
PlayerControllerStateEndWords g_playerControllerStateEnd_usrev1_CEE20 = {
    -1,
};
#endif
