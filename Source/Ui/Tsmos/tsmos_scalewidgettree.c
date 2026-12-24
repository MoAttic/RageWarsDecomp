#include "Ui/ui_address_symbols.h"
#include "Frontend/node_getimagetexture.h"
#include "Common/texture.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Menu/Gfx/init.h"
#include "Resmgr/frame_heap_lifetime.h"

/**
 * Shuts the frontend down: destroys the screen manager, closes the resource archive, frees the frame heaps and graphics services and deactivates the controller state.
 * @behavior Closes the frontend and releases its screens, archive and heaps, leaving the game free to start a match.
 */
void Tsmos_ShutdownFrontend(void) {
    s32 *selected;
    Menu_DestroyScreenManager();
    Node_CloseResourceArchive();
    ESmem_FreeFrameHeaps();
    Gfx_ShutdownFrontendServices();
    selected = &g_frontendShutdownState.z;
    *selected = 0;
    Tsmos_DeactivateControllerState();
    g_frontendShutdownState.x = 0;
}

/**
 * Scales the position and size of every unscaled widget in a tree by the frontend scale factors, or sets the text scale for text widgets.
 * @param widget first widget of the tree.
 * @param parent parent of the widget.
 * @behavior Resizes every widget of a tree once to the frontend scale, and scales text instead of size for text widgets.
 */
void Tsmos_ScaleWidgetTree(Widget *widget, Widget *parent) {
    if (widget != 0) {
        if (widget->next != 0) Tsmos_ScaleWidgetTree(widget->next, parent);
        if (widget->child != 0) Tsmos_ScaleWidgetTree(widget->child, widget);
        if (widget->kind == 8) {
            if (widget->links[0] != 0) Tsmos_ScaleWidgetTree(widget->links[0], widget);
            if (widget->links[2] != 0) Tsmos_ScaleWidgetTree(widget->links[2], widget);
            if (widget->links[1] != 0) Tsmos_ScaleWidgetTree(widget->links[1], widget);
        }
        if (widget->scaled == 0) {
            f32 factorX = g_frontendWidgetHorizontalScale;
            f32 factorY = g_frontendWidgetVerticalScale;
            if (widget->kind == 4) {
                widget->scaleX = factorX;
                widget->scaleY = factorY;
            } else {
                f32 value;
                s32 x, y, width, height;
                value = (f32)widget->x * factorX;
                x = (s32)value;
                value = (f32)widget->y * factorY;
                y = (s32)value;
                value = (f32)widget->width * factorX;
                width = (s32)value;
                value = (f32)widget->height * factorY;
                height = (s32)value;
                widget->x = x;
                widget->y = y;
                widget->width = width;
                widget->height = height;
            }
            widget->scaled = 1;
        }
    }
}
