#include "Common/screen.h"
#include "Menu/Event/slider.h"
#if ((defined(VERSION_US)))
#endif
#if ((defined(VERSION_US)))
#include "Frontend/frontend_updateslidergeometry.h"
#endif
#if ((defined(VERSION_US)))
#include "menu.h"
#endif

#if defined(VERSION_US)


/**
 * Tells the slider geometry and the parent screen that the slider changed.
 * @param slider Slider that changed.
 */
static inline void Slider_NotifyChanged_slider(Slider *slider) {
    Frontend_UpdateSliderGeometry(slider);
    Menu_RouteElementEvent(GetMenuScreenOwner(), SLIDER_MSG_VALUE_CHANGED, slider->parentId, slider->value, 0);
    MarkMenuEventHandled();
}

/* Clamps the slider value into its range, then answers a read message with the requested field,
   or applies an input or write message and notifies the parent. Returns zero for everything else. */
/**
 * Handles one message for a slider widget, clamping its value into range first.
 * @param slider slider widget.
 * @param msg message code.
 * @param value value carried by a write message.
 * @param inputState nonzero while the input is pressed.
 * @return the answer to a read message, otherwise zero.
 * @behavior Steps the slider up or down by its step while the input is held, always keeps the value inside the minimum and maximum, and answers read messages with the requested field.
 */
s32 Event_HandleSliderMessage(Slider *slider, s32 msg, s32 value, s32 inputState) {
    s32 result;
    Slider *widget = slider;

    if (widget->value < widget->min) {
        widget->value = widget->min;
    }
    if (widget->value > widget->max) {
        widget->value = widget->max;
    }

    switch (msg) {
        case 5:
        case 8:
            if (inputState != 0) {
                s32 v = widget->value + widget->step;
                s32 hi = widget->max;
                widget->value = v;
                if (hi < v) {
                    widget->value = hi;
                }
            }
            goto post;

        case 6:
        case 7:
            if (inputState != 0) {
                s32 v = widget->value - widget->step;
                s32 lo = widget->min;
                widget->value = v;
                if (v < lo) {
                    widget->value = lo;
                }
            }
            goto post;

        case 4096:
            result = widget->value;
            goto end;

        case 4098:
            result = widget->min;
            goto end;

        case 4099:
            result = widget->max;
            goto end;

        case 4102:
            result = widget->step;
            goto end;

        case 4104:
            result = widget->flags;
            goto end;

        case 4101:
            if (value < widget->min) {
                goto post;
            }
            if (widget->max < value) {
                goto post;
            }
            widget->value = value;
            goto post;

        case 4100:
            if (widget->min < value) {
                widget->max = value;
            }
            if (inputState < widget->max) {
                widget->min = inputState;
            }
            goto post;

        case 4103:
            if (value < (widget->max - widget->min)) {
                widget->step = value;
            }
            goto post;

        case 4105:
            widget->flags = value;
            goto post;

        default:
            result = 0;
            goto end;
    }

post:
    Frontend_UpdateSliderGeometry(widget);
    Menu_RouteElementEvent(GetMenuScreenOwner(), 4106, slider->parentId, widget->value, 0);
    MarkMenuEventHandled();
    result = 0;

end:
    return result;
}
#endif
