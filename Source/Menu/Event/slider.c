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
 * Updates the slider's layout and tells the owning screen that its value changed.
 * @param slider Slider that changed; MUST NOT be null.
 * @behavior Calls Frontend_UpdateSliderGeometry, routes SLIDER_MSG_VALUE_CHANGED with the slider's parentId and
 * value to the current screen owner and marks the menu event handled.
 */
static inline void Slider_NotifyChanged_slider(Slider *slider) {
    Frontend_UpdateSliderGeometry(slider);
    Menu_RouteElementEvent(GetMenuScreenOwner(), SLIDER_MSG_VALUE_CHANGED, slider->parentId, slider->value, 0);
    MarkMenuEventHandled();
}

/**
 * Message handler for slider widgets: clamps the value into range, then answers a query or applies a change.
 * @param slider Slider widget; MUST NOT be null.
 * @param msg 5 or 8 step up, 6 or 7 step down, 4096, 4098, 4099, 4102, 4104 read value, min, max, step, flags; 4101
 * set value, 4100 set range, 4103 set step, 4105 set flags.
 * @param value New value, maximum (4100), step or flags, according to msg.
 * @param inputState For step messages, nonzero to apply the step; for 4100, the new minimum.
 * @return The requested field for read messages; 0 for every other message.
 * @behavior Every message first clamps the slider value to min and max. Step and set messages, even when they
 * change nothing, then update the geometry, send message 4106 with parentId and value to the screen owner and mark
 * the event handled.
 * @note 4101 ignores out of range values. 4100 sets max only if value exceeds min, then min only if inputState is
 * below max. 4103 sets the step only if value is below max minus min. The range setters do not re-clamp the current
 * value.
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
