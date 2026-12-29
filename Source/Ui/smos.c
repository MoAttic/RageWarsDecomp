#include "Math/shared_widgetide.h"
#include "Ui/smos.h"

/**
 * Runs the draw handler registered for a widget's kind.
 * @behavior Looks the handler up by widget->id and calls it with the widget and the event; side effects are those
 *   of the handler.
 * @param widget Widget to draw, MUST NOT be null.
 * @param event Draw context passed to the handler.
 * @return 1 when a handler was called, 0 when the kind has none.
 */
s32 Smos_InvokeWidgetCallback(struct Shared_WidgetIdE *widget, sm_dldc event) {
    WidgetCallback cb = Menu_FindKindDrawHandler(widget->kind);

    if (cb != 0) {
        cb(widget, event);
        return 1;
    }
    return 0;
}

/**
 * Sets the stick deflection threshold that menu direction input uses.
 * @behavior Writes the limit field of the screen manager.
 * @param threshold Axis magnitude; an axis passing it counts as a crossing.
 */
void Smos_SetAxisThreshold(int threshold) {
    g_screenManager->limit = threshold;
}

/**
 * Reads the stick deflection threshold that menu direction and repeat handling use.
 * @behavior Reads the limit field of the screen manager.
 * @return Axis magnitude threshold; direction handlers restart hold repeat below it.
 */
s32 Smos_GetControlRepeatLimit(void) {
    return g_screenManager->limit;
}
