#ifndef COMMON_ANIMATION_H
#define COMMON_ANIMATION_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/sharedplayer.h"
struct FlickerUpdateState;
struct Widget;
/**
 * A flicker controller widget of kind 2914.
 * @behavior Makes the alpha of its target widget flicker around a resting value with up to five timed entries.
 */
struct FlickerUpdateState {
    /** Parent widget in the screen tree (+0x0). */
    struct Widget *parent;
    /** Next sibling widget (+0x4). */
    struct Widget *next;
    /** First child widget (+0x8). */
    struct Widget *child;
    /** Resource id, 2914 (+0xC). */
    s16 id;
    /** Widget kind that selects the registered handlers, 2914 (+0xE). */
    s16 kind;
    /** Opacity byte of the widget header; the controller draws nothing (+0x10). */
    u8 alpha;
    /** Widget state flags (+0x12). */
    u16 flags;
    /** Widget horizontal position (+0x14). */
    s16 x;
    /** Widget vertical position (+0x16). */
    s16 y;
    /** Widget width (+0x18). */
    s16 width;
    /** Widget height (+0x1A). */
    s16 height;
    /** Horizontal draw offset (+0x1C). */
    s16 offsetX;
    /** Vertical draw offset (+0x1E). */
    s16 offsetY;
    /** Horizontal draw scale (+0x20). */
    f32 scaleX;
    /** Vertical draw scale (+0x24). */
    f32 scaleY;
    /** Non-zero when the widget is drawn scaled (+0x28). */
    s32 scaled;
    /** Directional focus links (+0x2C). */
    struct Widget *links[4];
    /** Screen the default select action opens when widget flag 0x10 is set, 0 for none (+0x3C). */
    s32 linkedScreen;
    /** The widget's own event handler, or 0 (+0x40). */
    s32 (*handler)(void *element, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
    /** Non-zero while a flicker burst is running (+0x44). */
    s32 flickering;
    /** Number of entries in the current burst (+0x48). */
    s32 entryCount;
    /** Alpha shown by each entry (+0x4C). */
    s32 entryValues[5];
    /** Ticks each entry is held (+0x60). */
    s32 entryHoldCounts[5];
    /** Index of the current entry (+0x74). */
    s32 entryIndex;
    /** Widget whose alpha flickers (+0x78). */
    struct ResourceSmpFlickerCreateFlickerWidget *target;
    /** Ticks left before another burst may start (+0x7C). */
    s32 timer;
    /** Resting alpha of the target, 0 to 255 (+0x80). */
    s32 restoreValue;
    /** Non-zero while the tick update runs (+0x84). */
    s32 armed;
};

struct MenuFadeWidget;
/**
 * A fade controller widget of kind 2912, also the view of the frame and colour widgets it works on.
 * @behavior The controller zooms its frame widget open and closed and keeps a copy of the item's colours.
 */
struct MenuFadeWidget {
    /** Parent widget in the screen tree (+0x0). */
    struct Widget *parent;
    /** Next sibling widget (+0x4). */
    struct Widget *next;
    /** First child widget (+0x8). */
    struct Widget *child;
    /** Resource id, 2912 on a controller (+0xC). */
    s16 kindA;
    /** Widget kind that selects the registered handlers, 2912 on a controller (+0xE). */
    s16 kindB;
    /** Opacity byte of the widget header (+0x10). */
    u8 alpha;
    /** Widget state flags; a new controller sets 8 (+0x12). */
    s16 flags;
    /** Widget horizontal position (+0x14). */
    s16 x;
    /** Widget vertical position (+0x16). */
    s16 y;
    /** Widget width (+0x18). */
    s16 width;
    /** Widget height (+0x1A). */
    s16 height;
    /** Horizontal draw offset (+0x1C). */
    s16 offsetX;
    /** Vertical draw offset (+0x1E). */
    s16 offsetY;
    union {
        /** Raw word of the horizontal draw scale, used to clear it (+0x20). */
        s32 progressXWord;
        /** Horizontal draw scale of a frame widget, its opening progress (+0x20). */
        f32 progressX;
    };
    /** Vertical draw scale of a frame widget, its opening progress (+0x24). */
    f32 progressY;
    /** Non-zero when the widget is drawn scaled (+0x28). */
    s32 scaled;
    /** Four colour words of a colour widget, in the place of the focus links (+0x2C). */
    u32 colours[4];
    /** Screen the default select action opens when widget flag 0x10 is set, 0 for none (+0x3C). */
    s32 linkedScreen;
    /** The widget's own event handler, or 0 (+0x40). */
    s32 (*handler)(void *element, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
    /** Widget that the controller zooms (+0x44). */
    struct MenuFadeWidget *frame;
    /** Widget whose colours are copied (+0x48). */
    struct MenuFadeWidget *item;
    /** Horizontal scale step per tick (+0x4C). */
    f32 scaleX;
    /** Vertical scale step per tick (+0x50). */
    f32 scaleY;
    char pad54[4];
    /** Zoom phase: 1 opening, 2 closing, 3 open, 4 closed (+0x58). */
    s32 phase;
    /** Non-zero while the zoom animates (+0x5C). */
    s32 running;
    /** Copy of the item's colour words (+0x60). */
    u32 copies[4];
    /** Green colour change per tick (+0x70). */
    u32 greenStep;
    /** Red colour change per tick (+0x74). */
    u32 redStep;
    /** Non-zero once the controller is created (+0x78). */
    s32 active;
};

struct Animation;
typedef struct Animation Animation;

extern float g_fadeWidgetInitialScale;

struct FrameSequence;



extern float g_fadeWidgetInitialProgress;

struct Animation;
/**
 * A frame animation controller widget of kind 2911.
 * @behavior Shows a -1 terminated list of frame handles on a target widget, one frame at a time.
 */
struct Animation {
    /** Parent widget in the screen tree (+0x0). */
    struct Widget *parent;
    /** Next sibling widget (+0x4). */
    struct Widget *next;
    /** First child widget (+0x8). */
    struct Widget *child;
    /** Resource id, 2911 (+0xC). */
    s16 kindA;
    /** Widget kind that selects the registered handlers, 2911 (+0xE). */
    s16 kindB;
    /** Opacity byte of the widget header (+0x10). */
    u8 alpha;
    /** Widget state flags; a new controller sets 8 (+0x12). */
    s16 flags;
    /** Widget horizontal position (+0x14). */
    s16 x;
    /** Widget vertical position (+0x16). */
    s16 y;
    /** Widget width (+0x18). */
    s16 width;
    /** Widget height (+0x1A). */
    s16 height;
    /** Horizontal draw offset (+0x1C). */
    s16 offsetX;
    /** Vertical draw offset (+0x1E). */
    s16 offsetY;
    /** Horizontal draw scale (+0x20). */
    f32 scaleX;
    /** Vertical draw scale (+0x24). */
    f32 scaleY;
    /** Non-zero when the widget is drawn scaled (+0x28). */
    s32 scaled;
    /** Directional focus links (+0x2C). */
    struct Widget *links[4];
    /** Screen the default select action opens when widget flag 0x10 is set, 0 for none (+0x3C). */
    s32 linkedScreen;
    /** The widget's own event handler, or 0 (+0x40). */
    s32 (*handler)(void *element, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
    /** Address of the widget that shows the current frame (+0x44). */
    s32 widget;
    /** Frame handles ending with -1 (+0x48). */
    s32 *frames;
    /** Index of the current frame (+0x4C). */
    s32 frame;
    /** Number of frames before the terminator (+0x50). */
    s32 count;
    /** Time spent on the current frame, cleared on creation; FrameSequence calls it elapsed (+0x54). */
    s32 reservedWordA;
    /** Time a frame stays before the next one (+0x58). */
    s32 duration;
    /** Playback mode bits, cleared on creation; FrameSequence calls it flags (+0x5C). */
    s32 reservedWordB;
    /** Restarts left in counted loop mode (+0x60). */
    s32 loops;
};

struct FrameSequence;

struct MenuFadeWidget;
typedef struct MenuFadeWidget MenuFadeWidget;


extern s32 SmpFlicker_IsFlickerIdle(struct FlickerUpdateState *object);


struct Triple;

struct FrameSequence;


struct ResourceSmpFlickerCreateFlickerWidget;
struct Triple;

extern struct FlickerUpdateState *SmpFlicker_CreateFlickerWidget(s32, s32);

struct FlickerUpdateState;
extern void SmpFlicker_RestoreFlickerValue(struct FlickerUpdateState *source);

typedef struct FlickerUpdateState FlickerUpdateState;

struct FrameSequence;



extern f32 g_fadeProgressRetreatStep;
extern f32 g_fadeProgressHorizontalMaximum;
extern f32 g_fadeProgressHorizontalAdvanceStep;

struct MenuFadeWidget *SmpFade_CreateFadeWidget(s32 frameId, s32 itemId);

#endif
