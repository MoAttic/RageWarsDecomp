#include "Common/menu_screen_elements.h"
#include "menu.h"
#include "Ui/smos_screen_events.h"

/**
 * Sends an event to the descendants of a screen tree node, left then right, and then to the node itself when it is a valid element, restoring the handled flag.
 * @param node tree node to start from.
 * @param event event code.
 * @param source first event argument.
 * @param control second event argument.
 * @param extra third event argument.
 * @param depth depth of the node in the tree.
 * @behavior Delivers one event to every element below a screen tree node and then to the node itself. A handler that consumes the event leaves the handled flag as the caller found it.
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
 * Returns the screen manager.
 * @return the screen manager.
 * @behavior Reports the single screen manager that owns the screen stack and the widget handler table.
 */
void *Smos_GetScreenManager(void) {
    return g_screenManager;
}
