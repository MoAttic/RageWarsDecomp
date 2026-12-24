#include "Common/menu_screen_elements.h"
#include "menu.h"
#include "Ui/smos_screen_events.h"

/**
 * Delivers an event to a screen tree node's left and right subtrees and then to the node itself.
 * @behavior Recurses left then right. Then, when depth is above 0, node->value is not -1 and node->type is at least
 *   9, routes the event to node->value. Saves the screen manager's handled flag, clears it while working and
 *   restores it.
 * @param node Subtree root; may be null.
 * @param event Event code.
 * @param source First event argument.
 * @param control Second event argument.
 * @param extra Third event argument.
 * @param depth Depth of node below the starting element; 0 never receives the event itself.
 * @bug The filter for events 3592 and 3593 tests (flags | 2) and (flags | 4) against 0, which is never true, so no
 *   node is filtered out.
 * @note Each recursive call restores the handled flag before returning, so consumption in a subtree does not stop
 *   the remaining delivery.
 */
void Smos_DispatchDescendantScreenEvent(ScreenEventTreeNode *node, s32 event, s32 source, s32 control, s32 extra,
                   s32 depth) {
    ScreenManager *context;
    s32 saved;
    s32 valid;
    s32 *value;

    if (node != 0) {
        context = g_screenManager;
        saved = context->handled;
        context->handled = 0;
        value = &context->handled;
        if (node->left != 0) {
            Smos_DispatchDescendantScreenEvent(node->left, event, source, control, extra, depth + 1);
        }
        if (context->handled == 0) {
            if (node->right != 0) {
                Smos_DispatchDescendantScreenEvent(node->right, event, source, control, extra, depth + 1);
            }
            if ((context->handled == 0) && (depth > 0) && (node->value != -1) &&
                (node->type >= 9U)) {
                valid = 1;
                if (((event == 3592) && ((node->flags | 2) == 0)) ||
                    ((event == 3593) && ((node->flags | 4) == 0))) {
                    valid = 0;
                }
                if (valid != 0) {
                    GetMenuScreenOwner();
                    Menu_RouteElementEvent(node->value, event, source, control, extra);
                }
            }
        }
        *value = saved;
    }
}

/**
 * Gives access to the screen manager.
 * @behavior Reads g_screenManager.
 * @return The screen manager pointer.
 */
void *Smos_GetScreenManager(void) {
    return g_screenManager;
}
