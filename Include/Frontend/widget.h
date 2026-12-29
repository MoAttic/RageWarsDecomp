#ifndef FRONTEND_WIDGET_H
#define FRONTEND_WIDGET_H
#include "Common/widget_tree.h"
#include "Frontend/frontend.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct DraftWidget;
struct TextWidget;
struct WidgetLayout;
struct WidgetRect;

extern void Widget_SetWidgetFlag08(void *object, int enabled);
/* TextWidget (FRONTEND/TEXT_RENDER.H) is the widget Widget_DrawTextWidget_NodeCreategridlistfromwidget draws; sm_dldc is the 40-byte draw block a
 * caller hands it by value. */
extern void Widget_FlushTextBatches(void);
/* Resolves a widget's draw and hit rectangles for the given draw block; returns zero when the widget is not visible there. */
extern s32 Widget_ComputeWidgetBounds(struct WidgetRect *draw, struct WidgetRect *hit, struct WidgetLayout *widget, sm_dldc *ctx);
extern void Widget_DrawTextWidget(struct TextWidget *widget, sm_dldc args);
void Widget_DrawWidget(struct DraftWidget *widget, sm_dldc args);
void Widget_DrawImageWidget(WidgetFrontendDrawImageWidget *widget, sm_dldc args);
void Widget_DrawGradientWidget(WidgetLayout *widget, sm_dldc args);
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
s32 Frontend_ReturnZeroCallback(void);
#endif
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
#if defined(VERSION_EU_X)
void Frontend_DrawEuropeanClippedChildren(MenuWidget *widget, sm_dldc args);
#endif
#endif
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
#if defined(VERSION_US_REV1)
void Frontend_DrawChildListWithClip(MenuWidget *widget, sm_dldc args);
#endif
#endif

#endif
