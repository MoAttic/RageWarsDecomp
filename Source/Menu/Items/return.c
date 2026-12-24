#include "Menu/Items/game_and_player_options.h"
#include "Menu/menu.h"
#include "Pickup/pickup_cancollect.h"
#include "Menu/Items/return.h"

#if defined(VERSION_EU) || defined(VERSION_US_REV1)
/**
 * Records the thousand-group of the active actor kind and requests a menu rebuild on return (EU and US rev 1).
 * @behavior Stores Menu_ClassifyResourceRange(g_activeActorKind) in g_controllerReturnResourceRange and sets
 * g_controllerReturnPending to 1, so that unpausing recreates a menu.
 */
void Items_CacheIdentifierBand(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif

#if defined(VERSION_US)

/**
 * Prepares a return that rebuilds the menu (US build).
 * @behavior Stores Menu_ClassifyResourceRange(g_activeActorKind) in g_controllerReturnResourceRange and sets
 * g_controllerReturnPending to 1, so that unpausing recreates a menu.
 */
void Items_PrepareMenuReturnUs(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif

#if defined(VERSION_EU_X)

/**
 * Prepares a return that hands control back to the game (EU-X build).
 * @behavior Stores Menu_ClassifyResourceRange(g_activeActorKind) in g_controllerReturnResourceRange and sets
 * g_controllerReturnPending to 0, so that unpausing restores the controller setup.
 */
void Items_PrepareControllerReturnEuX(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 0;
}
#endif

#if defined(VERSION_DE)

/**
 * Prepares a return that rebuilds the menu (German build).
 * @behavior Stores Pickup_ClassifyMenuCode(g_activeActorKind) in g_controllerReturnResourceRange and sets
 * g_controllerReturnPending to 1, so that unpausing recreates a menu.
 */
void Items_PrepareMenuReturnDe(void) {
    g_controllerReturnResourceRange = Pickup_ClassifyMenuCode(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif

#if !(defined(VERSION_EU_X))
/**
 * Prepares a return from the menu that hands control back to the game (all builds except EU-X).
 * @behavior Stores Menu_ClassifyResourceRange (Pickup_ClassifyMenuCode in the German build)(g_activeActorKind) in
 * g_controllerReturnResourceRange and sets g_controllerReturnPending to 0, so that unpausing restores the
 * controller setup.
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
 * Prepares a return that rebuilds the menu (EU-X build).
 * @behavior Stores Menu_ClassifyResourceRange(g_activeActorKind) in g_controllerReturnResourceRange and sets
 * g_controllerReturnPending to 1, so that unpausing recreates a menu.
 */
__attribute__((section(".text.Items_PrepareMenuReturnEuX"))) void Items_PrepareMenuReturnEuX(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif
