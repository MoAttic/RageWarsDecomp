#include "Ui/ui_address_symbols.h"
#include "Common/archive_chunk_images.h"
#include "Common/texture.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Menu/Gfx/init.h"
#include "Common/record.h"
#include "Ui/Tsmos/tsmos_scalewidgettree.h"
#include "Frontend/node.h"
#include "Ui/Quag/E_SMem.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/**
 * Shuts the frontend down and releases its resources.
 * @behavior Destroys the screen manager, closes the resource archive, frees the frame heaps, stops the frontend
 *   graphics services, marks the frontend inactive, turns controller handling off and clears the shutdown request.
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
 * Applies the frontend scale factors once to every widget of a tree.
 * @behavior Recurses into siblings, children and, for kind 8, the three linked trees. An unscaled kind 4 widget
 *   gets its scaleX and scaleY set; any other has x, y, width and height multiplied and truncated to integers. Each
 *   is then marked scaled and skipped later.
 * @param widget First widget of the tree; may be null.
 * @param parent Parent of the widget; only passed on to the recursion for siblings.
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
