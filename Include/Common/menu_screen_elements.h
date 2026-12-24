#ifndef COMMON_MENU_SCREEN_ELEMENTS_H
#define COMMON_MENU_SCREEN_ELEMENTS_H
#include "types.h"
#include "Common/callback.h"
#include "Common/aiprofile.h"
#include "Common/resident_event_handler.h"
typedef struct EntrySmosSetFocusedElement EntrySmosSetFocusedElement;
typedef struct MenuObjectContextEntry MenuObjectContextEntry;



struct ScreenManager;
extern void Menu_ReturnToPreviousScreen(void);


typedef s32 (*MenuElementHandler)(void *element, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);

struct Element;
struct ScreenEventTreeNode;
struct Widget;
/**
 * A widget of a screen tree with the screen its select action opens and its event handler.
 * @behavior Menu element with left and right event tree links, an id, kind, flags, a linked id and an event handler.
 */
struct Element {
    /** Parent node of the screen tree. @behavior Null for a screen root. */
    struct ScreenEventTreeNode *parent;
    /** Next sibling. @behavior Events are passed along this link. */
    struct ScreenEventTreeNode *left;
    /** First child. @behavior Events descend through this link. */
    struct ScreenEventTreeNode *right;
    /** Resource id. @behavior Lookups compare it with the requested id. */
    s16 id;
    /** Widget kind. @behavior Selects the registered kind handlers. */
    u16 kind;
    /** Opacity of the widget. @behavior Drawing scales colors by it. */
    u8 alpha;
    /** Widget flags. @behavior Bit 0x10 opens the linked screen on select. */
    u16 flags;
    /** Horizontal position. @behavior Relative to the parent. */
    s16 x;
    /** Vertical position. @behavior Relative to the parent. */
    s16 y;
    /** Width in pixels. @behavior Used to center scaling. */
    s16 width;
    /** Height in pixels. @behavior Used to center scaling. */
    s16 height;
    /** Horizontal drawing offset. @behavior Added to the position. */
    s16 offsetX;
    /** Vertical drawing offset. @behavior Added to the position. */
    s16 offsetY;
    /** Horizontal scale. @behavior Applies to the widget and its children. */
    f32 scaleX;
    /** Vertical scale. @behavior Applies to the widget and its children. */
    f32 scaleY;
    /** Scaling word of the widget. @behavior MUST match the widget record. */
    s32 scaled;
    /** Focus links of the widget. @behavior Directional input follows them. */
    struct Widget *links[4];
    /** Screen opened by select. @behavior Zero for none. */
    s32 linked_id;
    /** Event handler of the element. @behavior Runs before the default action. */
    MenuElementHandler handler;
};

struct ScreenManager;
typedef struct ScreenManager ScreenManager;




struct Element;
typedef struct Element Element;




extern void Menu_PopScreen(void);

/* Draw providers use several existing aggregate declarations. Registration
 * stores these functions; this type does not prescribe a call signature. */
typedef void (*MenuDrawHandler)();

/**
 * Handlers registered for one widget kind.
 * @behavior Handler registration for one menu kind, holding its id, default and override event handlers, draw handler and flags.
 */
typedef struct MenuHandlerEntry {
    /** Widget kind. @behavior -1 marks a free slot. */
    s32 id;
    /** Default event handler. @behavior Runs when no override handles the event. */
    MenuElementHandler default_handler;
    /** Override event handler. @behavior Null when none is set. */
    MenuElementHandler override_handler;
    /** Draw handler. @behavior Draws widgets of the kind. */
    MenuDrawHandler draw_handler;
    /** Kind flags. @behavior Set at registration. */
    s32 flags;
} MenuHandlerEntry;


extern void Menu_SetKindEventHandler(s32 id, s32 mode, MenuElementHandler handler);


extern int g_dispatchingScreenOwner;

struct MenuObjectContextEntry;
/**
 * One remembered element lookup.
 * @behavior Cache entry associating a menu object id with its element pointer and event context.
 */
struct MenuObjectContextEntry {
    /** Requested resource id. @behavior Compared on lookup. */
    s32 id;
    /** Element found for the id. @behavior Null when the screen has none. */
    struct Element *object;
    /** Screen tree the lookup searched. @behavior A hit MUST match the current tree. */
    s32 context;
};
struct MenuObjectContextEntry;

extern void Menu_DestroyScreenManager(void);

struct Widget;
/**
 * A node of a screen tree as drawing and focus code uses it.
 * @behavior Menu widget linked to its parent, next sibling and first child, with id, kind, flags, position, size, scale and four links.
 */
struct Widget {
    /** Parent widget. @behavior Null for a screen root. */
    struct Widget *parent;
    /** Next sibling. @behavior Null at the end of the chain. */
    struct Widget *next;
    /** First child. @behavior Null for a leaf. */
    struct Widget *child;
    /** Resource id. @behavior Lookups compare it with the requested id. */
    s16 id;
    /** Widget kind. @behavior Selects the registered kind handlers. */
    u16 kind;
    /** Opacity of the widget. @behavior Drawing scales colors by it. */
    u8 alpha;
    /** Widget flags. @behavior Drawing and focus code test its bits. */
    u16 flags;
    /** Horizontal position. @behavior Relative to the parent. */
    s16 x;
    /** Vertical position. @behavior Relative to the parent. */
    s16 y;
    /** Width in pixels. @behavior Used to center scaling. */
    s16 width;
    /** Height in pixels. @behavior Used to center scaling. */
    s16 height;
    /** Horizontal drawing offset. @behavior Added to the position. */
    s16 offsetX;
    /** Vertical drawing offset. @behavior Added to the position. */
    s16 offsetY;
    /** Horizontal scale. @behavior Applies to the widget and its children. */
    f32 scaleX;
    /** Vertical scale. @behavior Applies to the widget and its children. */
    f32 scaleY;
    /** Scaling word of the widget. @behavior MUST match the element record. */
    s32 scaled;
    /** Focus links of the widget. @behavior Directional input follows them. */
    struct Widget *links[4];
};

extern int g_screenDrawWidth;



extern double g_menuTimeTickScale;


struct ScreenManager;



struct ScreenManager;

extern s32 Menu_InvokeKindEventHandler(void *widget, s32 event, s32 itemId, s32 value, s32 context);

extern unsigned int Menu_GetScreenStackDepth(void);

extern int g_screenDrawHeight;



extern void Menu_SetPagingEnabled(s32 enabled);

struct ScreenManager;

extern double g_screenManagerFrameScale;

extern float g_menuDefaultEventWord;




extern MenuElementHandler FindKindHandler(s32 kind);

struct MenuDrawEventArgs;



struct Element;
struct EntrySmosSetFocusedElement;
/**
 * One level of the screen stack.
 * @behavior Screen stack entry holding its primary element, owner, focused element and a stream buffer of data.
 */
struct EntrySmosSetFocusedElement {
    /** Root element of the screen. @behavior Null for a free level. */
    struct Element *primary;
    /** Screen number that owns the level. @behavior Events for it go to the root. */
    s32 owner;
    /** Focused element. @behavior Null when nothing has focus. */
    struct Element *focus;
    /** Data loaded for the screen. @behavior Freed when the screen is popped. */
    StreamBuffer data;
};
typedef struct EntrySmosSetFocusedElement ScreenEntry;
struct EntrySmosSetFocusedElement;
struct ScreenManager;



extern int g_menuElementLoadPeak;

extern void Menu_SetKindHandlerFlags(s32 kind, s32 flags);


extern void Menu_DrawScreenStack(void);

struct ScreenManager;
/**
 * State of the menu system.
 * @behavior Manager of the menu screen stack with its screen entries, 64 kind handlers, focus, paging state and object context cache.
 */
struct ScreenManager {
    /** Menu wide event callback. @behavior It sees an event before the screen does. */
    s32 (*callback)(s32 event, s32, s32, s32);
    /** Top level of the stack. @behavior -1 while no screen is stacked. */
    s32 current;
    /** Lowest level that is drawn and updated. @behavior MUST NOT exceed current after a pop. */
    s32 lowIndex;
    /** Screen stack. @behavior Holds screenCount entries. */
    ScreenEntry *screens;
    /** Returns the handler of a screen number. @behavior Called when a screen is loaded. */
    s32 (*callback2)(s32);
    /** Control repeat limit. @behavior Set to 4000 at creation. */
    s32 limit;
    /** Number of stack entries. @behavior Fixed at creation. */
    s32 screenCount;
    /** Registered widget kinds. @behavior A slot with id -1 is free. */
    struct MenuHandlerEntry handlers[64];
    char pad51C[0x4];
    /** Nonzero once the event being dispatched is consumed. @behavior Saved and restored around dispatch. */
    s32 handled;
    /** Tick of the previous update. @behavior Elapsed ticks are measured from it. */
    s32 frames;
    /** Owner that was current before the last screen switch. @behavior Events for it are dropped. */
    s32 focus;
    /** Paging bits. @behavior Bit 0 enables paging. */
    s32 paging;
    /** Nonzero while a screen change is pending. @behavior Cleared by the update. */
    s32 screenChangePending;
    /** Draw origin x of the screen stack. @behavior Also used as the clip left edge. */
    s32 eventArgument0;
    /** Draw origin y of the screen stack. @behavior Also used as the clip top edge. */
    s32 eventArgument1;
    /** Element lookup cache. @behavior Holds up to 75 entries. */
    struct MenuObjectContextEntry *cache;
    /** Entries in the cache. @behavior Zeroed when the screen changes. */
    s32 cacheCount;
};
extern struct ScreenManager *g_screenManager;

struct MenuDrawEventArgs;


struct Widget;
typedef struct Widget Widget;



/* Callable low-address aliases of the native code providers. The cartridge
 * registers these entry addresses, not overlay file ranges or data objects. */
/* N64Eng_DispatchNumericWidgetEvent_Address: N64Eng_DispatchNumericWidgetEvent */
extern s32 N64Eng_DispatchNumericWidgetEvent_Address(void *, s32, s32, s32, s32);
/* N64Eng_DrawNumericWidgetChildren_Address: N64Eng_DrawNumericWidgetChildren */
extern void N64Eng_DrawNumericWidgetChildren_Address();
/* Menu_KindNineDrawHandlerAddress: second return stub in Menu_ReturnStubPairGerman (+8) */
extern s32 Menu_KindNineDrawHandlerAddress(void *, s32, s32, s32, s32);
/* Menu_KindNineEventHandlerAddress: Menu_DrawClippedWidgetSiblings */
extern void Menu_KindNineEventHandlerAddress();
/* Menu_KindElevenDrawHandlerAddress: Node_DispatchTypedWidgetEvent */
extern s32 Menu_KindElevenDrawHandlerAddress(void *, s32, s32, s32, s32);
/* Menu_KindElevenEventHandlerAddress: Node_DrawGridListCells */
extern void Menu_KindElevenEventHandlerAddress();
/* g_SmpFrameAnim_DispatchEventAddress: SmpFrameAnim_DispatchEvent */
extern s32 g_SmpFrameAnim_DispatchEventAddress(void *, s32, s32, s32, s32);
/* g_SmpFrameAnim_IgnoreEventAddress: SmpFrameAnim_IgnoreEvent */
extern void g_SmpFrameAnim_IgnoreEventAddress();
/* g_SmpFlicker_DispatchEventAddress: SmpFlicker_DispatchEvent */
extern s32 g_SmpFlicker_DispatchEventAddress(void *, s32, s32, s32, s32);
/* g_SmpFlicker_IgnoreEventAddress: SmpFlicker_IgnoreEvent */
extern void g_SmpFlicker_IgnoreEventAddress();
/* g_SmpSlider_DispatchTransitionEventAddress: SmpSlider_DispatchTransitionEvent */
extern s32 g_SmpSlider_DispatchTransitionEventAddress(void *, s32, s32, s32, s32);
/* g_SmpSlider_IgnoreFormattedMessageAddress: SmpSlider_IgnoreFormattedMessage */
extern void g_SmpSlider_IgnoreFormattedMessageAddress();
/* g_SmpSlider_DispatchSliderEventAddress: SmpSlider_DispatchSliderEvent */
extern s32 g_SmpSlider_DispatchSliderEventAddress(void *, s32, s32, s32, s32);
/* g_SmpSlider_DrawSliderWidgetAddress: SmpSlider_DrawSliderWidget_Integerstate530 */
extern void g_SmpSlider_DrawSliderWidgetAddress();
/* g_SmpButton_DispatchListEventAddress: SmpButton_DispatchListEvent */
extern s32 g_SmpButton_DispatchListEventAddress(void *, s32, s32, s32, s32);
/* g_SmpButton_DrawListWidgetAddress: SmpButton_DrawListWidget_Integerstate530 */
extern void g_SmpButton_DrawListWidgetAddress();
/* g_SmpButton_DispatchButtonEventAddress: SmpButton_DispatchButtonEvent */
extern s32 g_SmpButton_DispatchButtonEventAddress(void *, s32, s32, s32, s32);
/* g_SmpButton_DrawButtonWidgetAddress: SmpButton_DrawButtonWidget_Integerstate530 */
extern void g_SmpButton_DrawButtonWidgetAddress();
/* g_SmpOverlay_DispatchSlotEventAddress: SmpOverlay_DispatchSlotEvent */
extern s32 g_SmpOverlay_DispatchSlotEventAddress(void *, s32, s32, s32, s32);
/* g_SmpOverlay_DrawOverlayWidgetAddress: SmpOverlay_DrawOverlayWidget_FrontendOpenresourcearchive */
extern void g_SmpOverlay_DrawOverlayWidgetAddress();

extern s32 GetMenuScreenOwner(void);
#endif
