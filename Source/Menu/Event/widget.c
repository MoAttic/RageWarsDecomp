#include "Common/menu_overlay.h"
#include "Ui/Quag/N64_Eng.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Common/widget_tree.h"
#include "Frontend/text_render.h"
struct TextWidget;
#include "Frontend/widget_findwidgetatpoint.h"
#include "menu.h"
#include "Menu/Event/widget.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"

#if defined(VERSION_US)

/**
 * Widget value hook that discards its argument.
 * @param unusedValue Not used.
 * @return Always 0.
 * @behavior Reads and writes no state.
 */
s32 Event_IgnoreWidgetValueUs(s32 unusedValue) {
    unusedValue << 0;
    return 0;
}

/**
 * Draws a widget's visible children, narrowing the clip rectangle to its bounds when the widget asks for it.
 * @param widget Parent widget; MUST NOT be null.
 * @param args Draw context, passed by value; bounds computation updates this copy before the children receive it.
 * @behavior Draws nothing when Widget_ComputeWidgetBounds reports the widget not visible. With widget flag 0x200
 * set, intersects the current clip rectangle with the hit box for the children and restores it afterwards.
 */
void Event_DrawClippedWidgetChildren(void *widget, sm_dldc args) {
    Widget *record = widget;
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
        Widget_DrawVisibleSiblings(record->child, args);
        if (changed != 0) {
            N64Eng_SetClipBounds(value.x, value.z, value.y, value.w);
        }
    }
}
#endif
