#include "Common/menu_screen_elements.h"
#include "Common/statepair.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Menu/teammenu.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ui/smp_slider.h"
#include "Engine/Audio/T2SoundElement.h"

/* Marks the command list menu as dimmed, plays the menu click sound, dims every child of the list except the kind-8 ones, and returns zero. */

/* Marks a menu's state as 2 when XMath_AbsoluteInteger's value for the fifth argument
   is below Smos_GetControlRepeatLimit's; then, when the fourth argument is one, stores the fourth argument as the state and scrolls down through SmpSlider_IncrementSliderItem. Returns zero. */

/* Scrolls a menu one step in the direction its state records: up through
   SmpSlider_DecrementSliderItem for state 0, down through SmpSlider_IncrementSliderItem for state 1, and returns zero. */

/* Calls Cache_FreeMemory with the arguments it was given and returns zero. */

/**
 * Sets the menu state to 2, plays a sound and gives every entry not of kind 8 the command 100.
 * @param commandListMenu command list menu.
 * @return always zero.
 * @behavior Puts a list menu back to its idle state with a click and tells every selectable entry to run command 100.
 */
s32 SmpList_ResetEntryCommands(struct CommandListMenu *commandListMenu) {
    struct LinkedCommandEntry *p;

    commandListMenu->state = 2;
    SoundElement_PlayFlatSound(3700);
    p = commandListMenu->entries;
    if (p != 0) {
        do {
            if (p->kind != 8) {
                p->command = 100;
            }
            p = p->next;
        } while (p != 0);
    }
    return 0;
}

/**
 * Handles an increment event: resets the active state on a small repeat value and, on a press, steps the slider up.
 * @param menu slider step record.
 * @param second unused.
 * @param third unused.
 * @param active event value, only 1 acts.
 * @param fifth repeat amount compared with the control repeat limit.
 * @return always zero.
 * @behavior Scrolls the list slider up one step on a press and restarts the hold repeat for a small repeat count.
 */
s32 SmpList_HandleIncrementInput(struct SliderStepRecord *menu, void *second, void *third, s32 active, s32 fifth) {
    if (XMath_AbsoluteInteger(fifth) < Smos_GetControlRepeatLimit()) {
        menu->activeState = 2;
    }
    if (active == 1) {
        menu->activeState = active;
        SmpSlider_IncrementSliderItem(menu);
        return 0;
    }
    return 0;
}

/**
 * Handles a decrement event: resets the active state on a small repeat value and, on a press, steps the slider down.
 * @param menu slider step record.
 * @param second unused.
 * @param third unused.
 * @param active event value, only 1 acts.
 * @param fifth repeat amount compared with the control repeat limit.
 * @return always zero.
 * @behavior Scrolls the list slider down one step on a press and restarts the hold repeat for a small repeat count.
 */
s32 SmpList_HandleDecrementInput(struct SliderStepRecord *menu, void *second, void *third, s32 active, s32 fifth) {
    if (XMath_AbsoluteInteger(fifth) < Smos_GetControlRepeatLimit()) {
        menu->activeState = 2;
    }
    if (active == 1) {
        menu->activeState = 0;
        SmpSlider_DecrementSliderItem(menu);
        return 0;
    }
    return 0;
}

/* Sets the active state of an object to 2 when the event's upper halfword is 3 and its
   value is 6 or 7, and returns zero. */

/**
 * For an event of kind 3 with a value of 6 or 7, sets the active state to 2 and stops the stepping.
 * @param object slider step record.
 * @param eventKind unused event identifier.
 * @param event event word whose high 16 bits give the event kind.
 * @param value event value.
 * @return always zero.
 * @behavior Stops the held scrolling of the list when the control is released or cancelled.
 */
s32 SmpList_HandleStopEvent(struct SliderStepRecord *object, void *eventKind, u32 event, s32 value) {
    if ((event >> 16) == 3 && value < 8 && value >= 6) {
        object->activeState = 2;
    }
    return 0;
}

/**
 * Steps the slider down or up each frame while its active state is 0 or 1.
 * @param menu slider step record.
 * @return always zero.
 * @behavior Keeps the list scrolling each frame in the held direction until the control is released.
 */
s32 SmpList_UpdateSliderMotion(struct SliderStepRecord *menu)
{
    struct SliderStepRecord *target = menu;

    switch (menu->activeState) {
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
 * Frees a list controller allocation.
 * @param allocation memory to free.
 * @return always zero.
 * @behavior Returns the list controller's memory to the allocator and reports zero.
 */
s32 SmpList_DestroyController(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}

/**
 * Registers the event and draw handlers of the list class, 2916, with the screen manager.
 * @behavior Makes the screen manager route kind 2916 widgets to the list handlers.
 */
void SmpList_RegisterListClass(void) {
    SmSmngr_RegisterElementHandlers(2916, g_SmpButton_DispatchListEventAddress, g_SmpButton_DrawListWidgetAddress, 3);
}
