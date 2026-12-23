#include "Common/menu_overlay.h"
#include "Ui/Quag/N64_Eng.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Frontend/widget_drawtextwidget.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "menu.h"
#include "Menu/Event/widget.h"

#if defined(VERSION_US)

/**
 * Accepts a widget value and discards it.
 * @param unusedValue value that is ignored.
 * @return zero.
 * @behavior Always reports zero, whatever value it is given.
 */
s32 Event_IgnoreWidgetValueUs(s32 unusedValue) {
    unusedValue << 0;
    return 0;
}

/**
 * Draws the visible children of a widget, narrowing the clip rectangle to the widget bounds when the widget asks for clipping.
 * @param widget parent widget.
 * @param args draw context of the parent.
 * @behavior Draws nothing when the widget bounds are off screen, and restores the previous clip rectangle after the children are drawn.
 */
void Event_DrawClippedWidgetChildren(void *widget, sm_dldc args) {
    NumericWidgetChildView *record = widget;
    QuadN64EngDrawNumericWidgetChildren first;
    QuadN64EngDrawNumericWidgetChildren basis;
    QuadN64EngDrawNumericWidgetChildren value;
    QuadN64EngDrawNumericWidgetChildren transformed;
    s32 changed;

    changed = 0;
    if (Widget_ComputeWidgetBounds(&first, &basis, widget, &args) != 0) {
        if ((record->flags & 0x200) != 0) {
            N64Eng_GetClipBounds(&value.x, &value.z, &value.y, &value.w);
            transformed = value;
            Node_ClampRectToClip(&transformed, &basis);
            N64Eng_SetClipBounds(transformed.x, transformed.z,
                          transformed.y, transformed.w);
            changed = 1;
        }
        Widget_DrawVisibleSiblings(record->firstChild, args);
        if (changed != 0) {
            N64Eng_SetClipBounds(value.x, value.z, value.y, value.w);
        }
    }
}
#endif
