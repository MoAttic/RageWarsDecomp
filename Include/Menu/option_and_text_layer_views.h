#ifndef MENU_OPTION_AND_TEXT_LAYER_VIEWS_H
#define MENU_OPTION_AND_TEXT_LAYER_VIEWS_H
#include "types.h"
#include "Menu/built_menu.h"
/**
 * A menu entry as the option sprite drawing reads it.
 * @behavior Gives option screens the flags and the resource shown for one option.
 */
typedef struct MenuOption {
    /** Position of the entry in the menu. @behavior MUST match its table row. */
    s32 index;
    /** Kind of the entry. @behavior MUST be copied from the item. */
    s16 type;
    /** Layout, style and behaviour bits. @behavior Drawing and input MUST honour them. */
    s32 flags;
    /** Position of the entry. @behavior Drawing MUST add the menu offset. */
    s16 x, y;
    /** Colour of the entry. @behavior Drawing MUST apply it. */
    u8 red, green, blue, alpha;
    /** Image resource of the option. @behavior The sprite MUST be drawn from it. */
    s32 resource;
} MenuOption;
/**
 * A live menu block as the option sprite drawing reads its fade.
 * @behavior Tells the drawing code how faded an option is and records that it was highlighted.
 */
typedef struct MenuOptionFade {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** How the menu opens. @behavior The builder MUST set it. */
    s32 openMode;
    /** Player of the menu. @behavior Drawing MUST NOT change it. */
    struct Player *player;
    /** Controller of the menu. @behavior Drawing MUST NOT read input. */
    struct ControllerProfile *input;
    /** Extra word of the menu. @behavior Drawing MAY ignore it. */
    void *extraArgument;
    /** Open and close state. @behavior Drawing MUST NOT change it. */
    s16 state;
    /** Rotation slot of the owning list. @behavior Drawing MUST NOT change it. */
    u16 ownerSlot;
    /** Fade level of the menu. @behavior The update MUST drive it. */
    f32 menuFade;
    /** First opening factor. @behavior The sprite alpha MUST use it. */
    f32 fade;
    /** Second opening factor. @behavior The sprite alpha MUST use it. */
    f32 alpha;
    /** Activity flag of the menu. @behavior Drawing MUST NOT change it. */
    s32 active;
    /** Set when a box was drawn instead of a sprite. @behavior Drawing MUST write 1 in that case. */
    s32 highlighted;
} MenuOptionFade;
/**
 * The measured size of one text layer entry.
 * @behavior Reports the entry index, width and height that text layout measured for a layer.
 */
struct TextLayerMetrics {
    /** Index of the measured entry. @behavior MUST identify the layer. */
    int entryIndex;
    /** Measured width. @behavior Centring MUST use it. */
    int width;
    /** Measured height. @behavior Stacking MUST use it. */
    int height;
    /** Remaining words of the metrics record. @behavior Measuring MUST be given room for them. */
    int rest[7];
};
typedef struct TextLayerMetrics TextLayerMetrics;
/**
 * A live menu as the source of the four words of a child menu.
 * @behavior Passes the parent definition, player, controller and extra word to a new menu.
 */
struct ParamsPakAllocateMenu {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition of the parent, as a word. @behavior MUST become the open mode of the child. */
    s32 a;
    /** How the parent opened. @behavior The child MUST NOT copy it. */
    s32 openMode;
    /** Player of the new menu. @behavior MUST be stored on it. */
    struct Player *b;
    /** Controller of the new menu. @behavior MUST be stored on it. */
    struct ControllerProfile *c;
    /** Extra word of the new menu. @behavior MUST be stored on it. */
    void *d;
};
/**
 * A live menu as the source of a menu built from a template.
 * @behavior Passes the open mode, player, controller and extra word to a new menu.
 */
struct MenuTemplateParameters {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Open mode of the source menu. @behavior MUST become the open mode of the new menu. */
    s32 a;
    /** Player of the new menu. @behavior MUST be stored on it. */
    struct Player *b;
    /** Controller of the new menu. @behavior MUST be stored on it. */
    struct ControllerProfile *c;
    /** Extra word of the new menu. @behavior MUST be stored on it. */
    void *d;
};
/**
 * Font settings of a menu text style, with its kind, cell size, scale, shadow offset and six colour entries.
 * @behavior Tells the menu text drawing which font kind, size and colours a style uses.
 */
struct CMenuFontInfo_t {
    /** Font kind. @behavior Measuring MUST select its method by it. */
    s32 kind;
    /** Width of one cursor step. @behavior Fixed width text MUST advance by it. */
    f32 characterWidth; /* 0x4: width of one cursor step */
    /** Height of one glyph cell. @behavior Line height MUST use it. */
    f32 characterHeight;
    /** Horizontal scale. @behavior Drawing MUST apply it. */
    f32 scaleX;
    /** Vertical scale. @behavior Drawing MUST apply it. */
    f32 scaleY;
    /** Offset of the drop shadow. @behavior Drawing MUST displace the shadow by it. */
    u8 shadowOffset;
    /** Text red. @behavior MUST be scaled by the fade. */
    u8 color0;
    /** Text green. @behavior MUST be scaled by the fade. */
    u8 color1;
    /** Text blue. @behavior MUST be scaled by the fade. */
    u8 color2;
    /** First shadow colour byte. @behavior MUST be scaled by the fade. */
    u8 color3;
    /** Second shadow colour byte. @behavior MUST be clamped to 255. */
    u8 color4;
    /** Third shadow colour byte. @behavior MUST be clamped to 255. */
    u8 color5;
};
/**
 * Partial view of an outer menu record whose rules pointer sits at offset 0x14.
 * @behavior Lets menu code reach the rules object that an outer record wraps.
 */
struct Outer {
    u8 pad0[0x14];
    /** Wrapped rules object. @behavior MUST NOT be null. */
    struct MenuRules *inner;
};
/**
 * A message list viewed from its second word, the oldest menu.
 * @behavior Lets menu code walk the menus of a list from the oldest one.
 */
struct MenuCallbackListOwner {
    /** Newest menu of the list. @behavior The walk MUST NOT start here. */
    struct PakMenuVirtualNode *newest;
    /** Oldest menu of the list. @behavior The draw walk MUST start here. */
    struct PakMenuVirtualNode *head;
};
/**
 * A menu entry whose resource word ends in the character it shows.
 * @behavior Tells the pak menu which character to draw.
 */
struct ObjectPakDrawMenuCharacter {
    /** Position of the entry in the menu. @behavior MUST match its table row. */
    s32 index;
    /** Kind of the entry. @behavior MUST be copied from the item. */
    s16 type;
    /** Layout, style and behaviour bits. @behavior Drawing and input MUST honour them. */
    s32 flags;
    /** Position of the entry. @behavior Drawing MUST add the menu offset. */
    s16 x, y;
    /** Colour of the entry. @behavior Drawing MUST apply it. */
    u8 red, green, blue, alpha;
    /** Upper half of the resource word. @behavior The character draw MUST ignore it. */
    u16 resourceUpper;
    /** Third byte of the resource word. @behavior The character draw MUST ignore it. */
    u8 resourceMiddle;
    /** Low byte of the resource word. @behavior It MUST be drawn as one character. */
    u8 character;
};
/**
 * A live menu as the source of a menu made from a dialog.
 * @behavior Passes the dialog, player, controller and extra word that a menu is created from.
 */
struct MenuCreationParameters {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog the new menu is built from. @behavior A null dialog MUST create nothing. */
    struct MenuBuildDefinition *list;
    /** Player of the new menu. @behavior MUST be stored on it. */
    struct Player *b;
    /** Controller of the new menu. @behavior MUST be stored on it. */
    struct ControllerProfile *c;
    /** Extra word of the new menu. @behavior MUST be stored on it. */
    void *d;
};
typedef struct TextBoundsData TextBoundsData;
/**
 * The font cell of a text bounds query, with its kind, width and height.
 * @behavior Gives the glyph size that text bounds are measured with.
 */
struct TextBoundsFont {
    /** Font kind. @behavior Measuring MUST select its method by it. */
    s32 kind;
    /** Cell width. @behavior Fixed width text MUST multiply by it. */
    f32 width;
    /** Cell height. @behavior Line height MUST use it. */
    f32 height;
    /** Remaining words of the style record. @behavior Indexing the style table MUST step over them. */
    s32 rest[4];
};
typedef struct TextBoundsFont TextBoundsFont;
/**
 * Partial view of a text box whose width and height sit at offsets 0x24 and 0x28.
 * @behavior Reports the size of the box that a text bounds query fits text into.
 */
struct TextBoundsBox {
    u8 pad0[0x24];
    /** Box width in view units. @behavior Measuring MUST scale it to the view. */
    s32 width;
    /** Box height in view units. @behavior Measuring MUST scale it to the view. */
    s32 height;
};
typedef struct TextBoundsBox TextBoundsBox;
#endif
