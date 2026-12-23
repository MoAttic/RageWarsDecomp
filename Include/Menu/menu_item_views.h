#ifndef MENU_MENU_ITEM_VIEWS_H
#define MENU_MENU_ITEM_VIEWS_H
#include "types.h"
#include "Common/packed_callback_symbols.h"
#include "Common/runtime_declarations.h"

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






struct MenuBuildState;
struct ListPakClearMenuItemList;
/**
 * Head of the list of menu items the pak clear screen shows.
 * @behavior Gives the pak clear screen the first item of its list.
 */
struct ListPakClearMenuItemList {
    struct MenuBuildState *head;
};





extern const char g_cinemaDirectoryText[];
#endif
