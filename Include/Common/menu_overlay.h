#ifndef COMMON_MENU_OVERLAY_H
#define COMMON_MENU_OVERLAY_H
#include "Menu/smp_records.h"
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/aiprofile.h"
#include "menu.h"
struct NodeMenuShowSlotById;

struct NodeMenuCreateOverlayNode;
typedef struct NodeMenuCreateOverlayNode NodeMenuCreateOverlayNode;

extern s32 SmpOverlay_DispatchSlotEvent(void *actor, s32 event, s32 itemId, s32 value, s32 context);

struct Mixer;
typedef struct Mixer Mixer;

struct sm_dlmultiuser_t;
typedef struct sm_dlmultiuser_t sm_dlmultiuser;

struct MenuWidget;

struct MenuWidget;

extern void SmpButton_WrapButtonWidget(s32 widgetId);

extern void SmpButton_RegisterButtonClass(void);

struct NodeMenuShowSlotById;
typedef struct NodeMenuShowSlotById NodeMenuShowSlotById;

extern s32 SmpOverlay_CountUsedSlots(struct sm_dlmultiuser_t *object);

struct sm_dlmultiuser_t;

extern s32 SmpButton_DispatchButtonEvent(void *actor, s32 event, s32 itemId, s32 value, s32 context);

extern void SmpOverlay_RegisterOverlayClass(void);

struct Mixer;
struct sm_dlmultiuser_t;
/* The layouts of these widget records are in smp_overlay.c, their only reader: this header is inside the
   menu_screen_elements.h include cycle, so it cannot embed struct Widget. */

extern void SmpOverlay_ShowSlotNodeById(sm_dlmultiuser *context, s32 index, s32 id);

struct Key;
struct MenuListWidget;

struct MenuWidget;

struct MenuWidget;
#endif
