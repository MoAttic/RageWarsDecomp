#include "Math/shared_widgetide.h"

/**
 * Calls the draw handler registered for a widget's kind.
 * @param widget widget to draw.
 * @param event draw context passed to the handler.
 * @return 1 when a handler ran, otherwise 0.
 * @behavior Runs the draw handler that belongs to the widget's kind with the given event and returns its result.
 */
s32 Smos_InvokeWidgetCallback(struct Shared_WidgetIdE *widget, sm_dldc event) {
    WidgetCallback cb = Menu_FindKindDrawHandler(widget->id);

    if (cb != 0) {
        cb(widget, event);
        return 1;
    }
    return 0;
}

/**
 * Sets the control repeat limit of the screen manager.
 * @param threshold new limit.
 * @behavior Changes how many control repeats the screen manager accepts before it stops repeating an input.
 */
void Smos_SetAxisThreshold(int threshold) {
    g_screenManager->limit = threshold;
}

/**
 * Returns how many control repeats the screen manager allows.
 * @return the repeat limit.
 * @behavior Reports the control repeat limit last set for the screen manager.
 */
s32 Smos_GetControlRepeatLimit(void) {
    return g_screenManager->limit;
}
