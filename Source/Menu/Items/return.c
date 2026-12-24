#include "Menu/Items/game_and_player_options.h"
#include "Menu/menu.h"
#include "Pickup/pickup_cancollect.h"
#include "Menu/Items/return.h"

#if defined(VERSION_EU) || defined(VERSION_US_REV1)
/* Stores what Menu_ClassifyResourceRange returns for g_activeActorKind in g_controllerReturnResourceRange and sets g_controllerReturnPending to 1. */
/**
 * Caches the resource range of the active actor kind for the menu return.
 * @behavior Stores the range and marks the controller return as pending.
 */
void Items_CacheIdentifierBand(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif

#if defined(VERSION_US)

/**
 * Prepares the return from the menu for the North American build.
 * @behavior Stores the resource range of the active actor kind and marks the controller return as pending.
 */
void Items_PrepareMenuReturnUs(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif

#if defined(VERSION_EU_X)

/**
 * Prepares the controller return for the extended European build.
 * @behavior Stores the resource range of the active actor kind and marks the controller return as not pending.
 */
void Items_PrepareControllerReturnEuX(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 0;
}
#endif

#if defined(VERSION_DE)

/**
 * Prepares the return from the menu for the German build.
 * @behavior Stores the menu code of the active actor kind and marks the controller return as pending.
 */
void Items_PrepareMenuReturnDe(void) {
    g_controllerReturnResourceRange = Pickup_ClassifyMenuCode(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif

#if !(defined(VERSION_EU_X))
/* Stores what Menu_ClassifyResourceRange returns for g_activeActorKind in g_controllerReturnResourceRange and sets g_controllerReturnPending to 0. */
/**
 * Prepares the controller return after the menu closes.
 * @behavior Stores the resource range of the active actor kind and marks the controller return as not pending.
 */
void Items_PrepareControllerReturn(void) {
    g_controllerReturnResourceRange =
#if defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
Menu_ClassifyResourceRange
#else
Pickup_ClassifyMenuCode
#endif
(g_activeActorKind);
    g_controllerReturnPending = 0;
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
const char g_fmtDecPadLong[8] =
    "%04d\000\000\000\000";
#endif

#if defined(VERSION_US)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_EU_X)
/**
 * Prepares the return from the menu for the extended European build.
 * @behavior Records the resource range of the active actor kind and marks the controller return as pending.
 */
__attribute__((section(".text.Items_PrepareMenuReturnEuX"))) void Items_PrepareMenuReturnEuX(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif
