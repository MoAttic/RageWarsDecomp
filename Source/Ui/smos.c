#include "Math/shared_widgetide.h"

s32 Smos_InvokeWidgetCallback(struct Shared_WidgetIdE *widget, sm_dldc event) {
    WidgetCallback cb = Menu_FindKindDrawHandler(widget->id);

    if (cb != 0) {
        cb(widget, event);
        return 1;
    }
    return 0;
}

void Smos_SetAxisThreshold(int threshold) {
    g_screenManager->limit = threshold;
}

/** Return how many control repeats the screen manager allows. */
s32 Smos_GetControlRepeatLimit(void) {
    return g_screenManager->limit;
}
