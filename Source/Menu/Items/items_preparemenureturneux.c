#include "Menu/menu.h"
#include "Common/runtime_declarations.h"
#include "Menu/Items/items_preparemenureturneux.h"

#if defined(VERSION_EU_X)
/**
 * Prepares the return from the menu for the extended European build.
 * @behavior Records the resource range of the active actor kind and marks the controller return as pending.
 */
void Items_PrepareMenuReturnEuX(void) {
    g_controllerReturnResourceRange = Menu_ClassifyResourceRange(g_activeActorKind);
    g_controllerReturnPending = 1;
}
#endif
