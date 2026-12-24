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

struct RecordSmpButtonEnsureButtonWrapper;
/**
 * Button widget seen while a wrapper is ensured.
 *
 * @behavior Record of a button widget being ensured, holding its resource, kind, width and surrounding word fields.
 */
struct RecordSmpButtonEnsureButtonWrapper {
    s32 words_00[3]; /* tree links */
    s16 resource; /* resource id */
    u16 kind; /* widget class */
    s32 words_10[2]; /* alpha, flags and position words */
    s16 width; /* widget width */
    s16 reservedWord; /* height halfword, copied unchanged */
    s32 words_1C[4]; /* offset and scale words */
    s32 fields_2C[5]; /* navigation links and one further word */
    s32 reservedWord1; /* last word of the widget head */
};

struct Mixer;
typedef struct Mixer Mixer;

struct sm_dlmultiuser_t;
typedef struct sm_dlmultiuser_t sm_dlmultiuser;

struct NodeMenuCreateOverlayNode;
/**
 * Overlay node of a menu.
 *
 * @behavior Overlay node created for a menu, holding its tag, kind, alpha, flags, owner view and a value.
 */
struct NodeMenuCreateOverlayNode {
    s32 words_00[3]; /* tree links */
    s16 tag; /* resource id */
    s16 kind; /* widget class */
    s8 alpha; /* 0x10: opacity */
    u8 unusedAfterAlpha; /* alignment byte */
    s16 flags; /* widget flags */
    s32 words_14[12]; /* geometry and link words of the widget head */
    struct MenuWidget *owner; /* view that owns the overlay */
    s32 value; /* value of the overlay */
    s32 words_4C[8]; /* words after the value, up to the last one */
    s32 reservedWord; /* last word of the node */
};


struct MenuWidget;

struct MenuWidget;

extern void SmpButton_WrapButtonWidget(s32 widgetId);


extern void SmpButton_RegisterButtonClass(void);

struct NodeMenuShowSlotById;
typedef struct NodeMenuShowSlotById NodeMenuShowSlotById;

extern s32 SmpOverlay_CountUsedSlots(struct sm_dlmultiuser_t *object);



struct NodeMenuShowSlotById;
/**
 * Overlay slot node looked up by id.
 *
 * @behavior Overlay slot node identified by a 16-bit id, looked up when a slot is shown by id.
 */
struct NodeMenuShowSlotById {
    s32 words_00[3]; /* tree links */
    s16 id; /* resource id that the lookup matches */
};

struct sm_dlmultiuser_t;
/**
 * Context of a multi user overlay.
 *
 * @behavior Multi user overlay context with a root pointer, user count, up to four shown slot nodes and their lock flags.
 */
struct sm_dlmultiuser_t {
    s32 words_00[17]; /* widget head of the context */
    void *root; /* root of the overlay widgets */
    s32 NUsers; /* number of users */
    struct NodeMenuShowSlotById *shown[4]; /* node shown in each slot */
    s32 locked[4]; /* non-zero blocks input for the slot */
    s32 shared; /* non-zero when users share one view */
};

struct sm_dlmultiuser_t;

struct RecordSmpButtonWrapButtonWidget;
/**
 * Button widget seen while it is wrapped.
 *
 * @behavior Record of a button widget being wrapped, holding its resource, kind, width and surrounding word fields.
 */
struct RecordSmpButtonWrapButtonWidget {
    s32 words_00[3]; /* tree links */
    s16 resource; /* resource id */
    s16 kind; /* widget class */
    s32 words_10[2]; /* alpha, flags and position words */
    s16 width; /* widget width */
    s16 reservedWord2; /* height halfword, copied unchanged */
    s32 words_1C[4]; /* offset and scale words */
    s32 fields_2C[5]; /* navigation links and one further word */
    s32 reservedWord3; /* last word of the widget head */
};

extern s32 SmpButton_DispatchButtonEvent(void *actor, s32 event, s32 itemId, s32 value, s32 context);


struct RecordSmpButtonWrapButtonWidget;
typedef struct RecordSmpButtonWrapButtonWidget RecordSmpButtonWrapButtonWidget;

extern void SmpOverlay_RegisterOverlayClass(void);

struct Mixer;
/* The layout is in smp_overlay.c, its only reader: this header is inside the menu_screen_elements.h include cycle. */

extern void SmpOverlay_ShowSlotNodeById(sm_dlmultiuser *context, s32 index, s32 id);

struct RecordSmpButtonEnsureButtonWrapper;
typedef struct RecordSmpButtonEnsureButtonWrapper RecordSmpButtonEnsureButtonWrapper;

struct Key;
struct MenuListWidget;

struct MenuWidget;

struct MenuWidget;
#endif
