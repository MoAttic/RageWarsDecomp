#include "Common/player_join_requests.h"
#include "Menu/course.h"
#include "Frontend/join.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

#if defined(VERSION_DE)

/* Opens the 0x20-byte screen state g_courseOptionsScreen for owner owner: a four-row list, the widgets 0x385, 0x386, 0x38F, 0x390 and three 0x38C rows (shown one by one through Join_UpdateJoinRequestDisplay); returns zero. */
/**
 * Builds the course options screen of the German version.
 * @param owner Address of the screen's root widget; MUST contain widgets 901, 902, 911 and 912.
 * @return 0.
 * @behavior Allocates the 32 byte g_courseOptionsScreen state, creates an overlay node and shows widget 899 in its
 * four slots, sets byte 16 (alpha) of widget 901 to 140 and hides it when the previous screen owner is 22. It
 * records the three rows and the used join slot count, redraws the rows, activates controller handling and shows
 * the cursor (widget 908) of the first row only.
 * @hazard The allocation and widget lookups are not checked.
 */
s32 Menu_CreateGermanCourseOptions(s32 owner) {
    u8 *widget;
    s32 i;
    g_courseOptionsScreen = (CourseSelectionState *)Cache_AllocateMemory(32);
    g_courseOptionsScreen->handle = owner;
    g_courseOptionsScreen->mode = SmpOverlay_CreateOverlayNode(owner, 4);
    SmpOverlay_ShowSlotById(owner, 0, 899);
    SmpOverlay_ShowSlotById(owner, 1, 899);
    SmpOverlay_ShowSlotById(owner, 2, 899);
    SmpOverlay_ShowSlotById(owner, 3, 899);
    widget = Node_FindWidgetByResourceId(owner, 901);
    widget[16] = 140;
    if (Menu_GetPreviousScreenOwner(0) == 22) {
        Widget_SetWidgetFlag08(widget, 0);
    }
    g_courseOptionsScreen->timer = 0;
    g_courseOptionsScreen->selection = 0;
    g_courseOptionsScreen->rows[0] = Node_FindWidgetByResourceId(owner, 902);
    g_courseOptionsScreen->rows[1] = Node_FindWidgetByResourceId(owner, 911);
    g_courseOptionsScreen->rows[2] = Node_FindWidgetByResourceId(owner, 912);
    g_courseOptionsScreen->step = (s32)Join_CountUsedSlots();
    for (i = 0; i < 3; ) {
        Join_UpdateJoinRequestDisplay(i);
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId((s32)g_courseOptionsScreen->rows[i], 908), 0);
        i++;
    }
    Tsmos_ActivateControllerState();
    Widget_SetWidgetFlag08(Node_FindWidgetByResourceId((s32)g_courseOptionsScreen->rows[(s32)g_courseOptionsScreen->selection], 908), 1);
    return 0;
}
#endif
