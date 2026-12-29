#include "Common/menu_screen_elements.h"
#include "Common/statepair.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Menu/teammenu.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ui/smp_slider.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Ui/Tsmos/Smp/smp_list.h"
#include "Ui/smos.h"

/**
 * Stops held scrolling of a slider, plays a sound and dims the slider's children.
 *
 * @behavior Sets the slider's scroll mode to 2 (idle), plays flat sound 3700 and sets the alpha of each direct child whose kind is not 8 to 100.
 * @param commandListMenu Slider controller, seen through its child list and scroll mode.
 * @return Always 0.
 */
s32 SmpList_ResetEntryCommands(struct CommandListMenu *commandListMenu) {
    struct Widget *p;

    commandListMenu->mode = 2;
    SoundElement_PlayFlatSound(3700);
    p = commandListMenu->widget.child;
    if (p != 0) {
        do {
            if (p->kind != 8) {
                p->alpha = 100;
            }
            p = p->next;
        } while (p != 0);
    }
    return 0;
}

/**
 * Handles the increase input of a slider: steps it once and keeps it scrolling up while the input is held.
 *
 * @behavior A `fifth` magnitude below the screen manager's repeat limit sets the scroll mode to 2 (idle). When `active` is 1 it then sets the mode to 1 and calls `SmpSlider_IncrementSliderItem`, which moves the value and resizes the bar widget.
 * @param menu Slider controller.
 * @param second Not read.
 * @param third Not read.
 * @param active Input value of the event; only 1 steps the slider.
 * @param fifth Signed analog amount of the event, compared by magnitude with `Smos_GetControlRepeatLimit`.
 * @return Always 0.
 */
s32 SmpList_HandleIncrementInput(struct MenuSliderWidget *menu, void *second, void *third, s32 active, s32 fifth) {
    if (XMath_AbsoluteInteger(fifth) < Smos_GetControlRepeatLimit()) {
        menu->mode = 2;
    }
    if (active == 1) {
        menu->mode = active;
        SmpSlider_IncrementSliderItem(menu);
        return 0;
    }
    return 0;
}

/**
 * Handles the decrease input of a slider: steps it once and keeps it scrolling down while the input is held.
 *
 * @behavior A `fifth` magnitude below the screen manager's repeat limit sets the scroll mode to 2 (idle). When `active` is 1 it then sets the mode to 0 and calls `SmpSlider_DecrementSliderItem`, which moves the value and resizes the bar widget.
 * @param menu Slider controller.
 * @param second Not read.
 * @param third Not read.
 * @param active Input value of the event; only 1 steps the slider.
 * @param fifth Signed analog amount of the event, compared by magnitude with `Smos_GetControlRepeatLimit`.
 * @return Always 0.
 */
s32 SmpList_HandleDecrementInput(struct MenuSliderWidget *menu, void *second, void *third, s32 active, s32 fifth) {
    if (XMath_AbsoluteInteger(fifth) < Smos_GetControlRepeatLimit()) {
        menu->mode = 2;
    }
    if (active == 1) {
        menu->mode = 0;
        SmpSlider_DecrementSliderItem(menu);
        return 0;
    }
    return 0;
}

/**
 * Ends held scrolling of a slider when a type 3 event with code 6 or 7 arrives.
 *
 * @behavior Sets the scroll mode to 2 (idle) when the high 16 bits of `event` are 3 and `value` is 6 or 7. Otherwise it does nothing.
 * @param object Slider controller.
 * @param eventKind Not read.
 * @param event Event word whose high 16 bits give the event type.
 * @param value Event code.
 * @return Always 0.
 */
s32 SmpList_HandleStopEvent(struct MenuSliderWidget *object, void *eventKind, u32 event, s32 value) {
    if ((event >> 16) == 3 && value < 8 && value >= 6) {
        object->mode = 2;
    }
    return 0;
}

/**
 * Applies one tick of held scrolling to a slider.
 *
 * @behavior In scroll mode 0 it steps the value down and in mode 1 up, resizing the bar widget; any other mode does nothing.
 * @param menu Slider controller.
 * @return Always 0.
 */
s32 SmpList_UpdateSliderMotion(struct MenuSliderWidget *menu)
{
    struct MenuSliderWidget *target = menu;

    switch (menu->mode) {
    case 0:
        SmpSlider_DecrementSliderItem(menu);
        break;
    case 1:
        SmpSlider_IncrementSliderItem(target);
        break;
    case 2:
        break;
    }
    return 0;
}

/**
 * Releases the memory of a slider controller widget.
 *
 * @behavior Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.
 * @param allocation Controller widget to free.
 * @return Always 0.
 */
s32 SmpList_DestroyController(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}

/**
 * Registers the list widget kind with the screen manager.
 *
 * @behavior Binds `SmpButton_DispatchListEvent` as event handler and `SmpButton_DrawListWidget` as draw handler of widget kind 2916, with handler flags 3.
 */
void SmpList_RegisterListClass(void) {
    SmSmngr_RegisterElementHandlers(2916, g_SmpButton_DispatchListEventAddress, g_SmpButton_DrawListWidgetAddress, 3);
}
