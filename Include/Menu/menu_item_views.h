#ifndef MENU_MENU_ITEM_VIEWS_H
#define MENU_MENU_ITEM_VIEWS_H
#include "types.h"
#include "Common/packed_callback_symbols.h"
#include "Common/runtime_declarations.h"
struct MenuItemTrailingPairView;
/**
 * Partial view of a menu item whose two trailing words sit at offsets 0x1C8 and 0x1CC.
 * @behavior Lets item code read and write the last pair of values stored in a menu item.
 */
struct MenuItemTrailingPairView {
    char pad[0x1C8];
    s32 first;
    s32 second;
};

struct WidgetDescriptor;
/**
 * Descriptor of a widget's type, flags, position, colour and value.
 * @behavior Describes how a menu item widget should look when the menu creates it, which each created item keeps a pointer to.
 */
struct WidgetDescriptor {
    short type;
    short pad;
    int flags;
    unsigned short x;
    unsigned short y;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    int value;
};

struct MenuItemVisibilityFlagView;
/**
 * Partial view of a menu item whose visibility flag sits at offset 0x478.
 * @behavior Lets menu code test or change whether an item is shown.
 */
struct MenuItemVisibilityFlagView {
    char pad[0x478];
    s32 flag;
};

struct MenuItemVisibilityFlagView;

struct MenuItemFlagsView;
/**
 * Partial view of a menu item whose flag word sits at offset 8.
 * @behavior Lets menu code read and update the flag bits of an item.
 */
struct MenuItemFlagsView {
    char pad[8];
    u32 flags;
};

struct WidgetDescriptor;
struct CMenuItem_t;
/**
 * One menu item with its id, type, flags, position, colour, value, widget descriptor, index, extra data and owning menu.
 * @behavior Represents a single entry of a menu that the menu code creates, updates on input and draws.
 */
struct CMenuItem_t {
    int id;
    unsigned short type;
    unsigned short pad;
    int flags;
    unsigned short x;
    unsigned short y;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    int value;
    struct WidgetDescriptor *desc;
    int index;
    void *extra;
    int m_pMenu;
};

struct WidgetDescriptor;
typedef struct WidgetDescriptor WidgetDescriptor;

struct CMenuItem_t;
typedef struct CMenuItem_t CMenuItem;


/**
 * Partial view of an input state with three values at offsets 0xB0, 0xB4 and 0xBC.
 * @behavior Lets menu items read the input values a handler needs when it runs.
 */
typedef struct MenuItemInputStateView {
    char pad0[0xB0];
    s32 a;
    s32 b;
    s32 padB8;
    s32 c;
} MenuItemInputStateView;

struct HandlersItemsInvokeHandlerAndClearItemState;
/**
 * Partial view of a handler table whose callback sits at offset 0xC.
 * @behavior Lets the item code call the handler and then clear the item state.
 */
struct HandlersItemsInvokeHandlerAndClearItemState {
    char pad[0xC];
    void (*callback)();
};
struct HandlersItemsInvokeHandlerAndClearItemState;
struct MenuItemCallbackAndStateView;
/**
 * Partial view of a menu item whose handler table sits at offset 0x14 and input state at 0x20.
 * @behavior Gives the item code the handlers it calls and the input state it passes them.
 */
struct MenuItemCallbackAndStateView {
    char pad[0x14];
    struct HandlersItemsInvokeHandlerAndClearItemState *handlers;
    char pad18[0x20 - 0x18];
    struct MenuItemInputStateView *state;
};

struct MenuItemCallbackAndStateView;

struct MenuItemCountView;
/**
 * Partial view of a menu item whose count sits at offset 0x1C8.
 * @behavior Lets menu code read how many entries an item holds.
 */
struct MenuItemCountView {
    char pad[0x1C8];
    s32 count;
};

struct MenuSpriteElement;
typedef struct MenuSpriteElement MenuSpriteElement;

struct MenuItemTrailingPairView;

struct MenuSpriteElement;
struct Shared_HudView;
/**
 * Partial view of a menu sprite element with its owner hud, animation frame and active flag.
 * @behavior Lets the menu animate a sprite by reading its frame and active flag and finding the hud that owns it.
 */
struct MenuSpriteElement {
    char pad0[0x40];
    struct Shared_HudView *owner;
    char pad44[0x184];
    s32 frame;
    s32 active;
};



struct Handlers;
/**
 * Partial view of a handler table whose two argument callback sits at offset 0xC.
 * @behavior Lets resource items call the handler registered for them.
 */
struct Handlers {
    char pad[0xC];
    void (*callback)(void *, void *);
};
struct Handlers;
struct MenuResourceItemView;
/**
 * Partial view of a menu item that carries a resource id, a handler table and an input state.
 * @behavior Lets menu code find the resource an item shows and call its handler with the input state.
 */
struct MenuResourceItemView {
    char pad0[8];
    s32 resource;
    char padC[0x14 - 0xC];
    struct Handlers *handlers;
    char pad18[0x20 - 0x18];
    struct MenuItemInputStateView *state;
};

struct MenuItemCountView;

struct MenuItemControllerView;
/**
 * Partial view of a menu item whose controller value sits at offset 0x698.
 * @behavior Lets menu code read which controller value an item belongs to.
 */
struct MenuItemControllerView {
    char pad[0x698];
    s32 value;
};

struct MenuItemOwnerLinkView;
struct MenuItemControllerView;
/**
 * Partial view of a menu item whose owner pointer sits at offset 0x1C.
 * @behavior Lets menu code reach the controller view that owns an item.
 */
struct MenuItemOwnerLinkView {
    char pad[0x1C];
    struct MenuItemControllerView *owner;
};

struct MenuItemOwnerLinkView;


struct MenuItemFlagsView;
typedef struct MenuItemFlagsView MenuItemFlagsView;


struct MenuResourceItemView;
struct ListPakClearMenuItemList;
/**
 * Head of the list of menu items the pak clear screen shows.
 * @behavior Gives the pak clear screen the first item of its list.
 */
struct ListPakClearMenuItemList {
    struct MenuResourceItemView *head;
};

struct MenuItemTargetView;
/**
 * Partial view of a menu item with a kind halfword at offset 4 and a target pointer at 0x14.
 * @behavior Lets menu code find the value an item edits through its target pointer.
 */
struct MenuItemTargetView {
    s32 pad0;
    s16 kind;
    char pad6[0x14 - 6];
    void **target;
};


/**
 * Partial view of a localized text item whose x and y positions sit at offsets 0x14 and 0x20.
 * @behavior Lets menu code place a localized text item on screen.
 */
typedef struct MenuLocalizedTextItemView {
    char pad0[0x14];
    s32 x;
    char pad18[8];
    s32 y;
} MenuLocalizedTextItemView;
/**
 * Partial view of a text entry item whose text buffer pointer sits at offset 0x14.
 * @behavior Lets name entry code read and edit the characters typed so far.
 */
typedef struct TextEntryBufferView {
    char pad[0x14];
    u8 **textBuffer;
} TextEntryBufferView;


extern const char g_cinemaDirectoryText[];
#endif
