#ifndef MENU_OPTION_AND_TEXT_LAYER_VIEWS_H
#define MENU_OPTION_AND_TEXT_LAYER_VIEWS_H
#include "types.h"
/**
 * Partial view of a menu whose flag word sits at offset 0x20.
 * @behavior Lets Menu_StepValue read the menu flags that decide how a value steps.
 */
struct MenuValueStepView {
    char pad0[0x20];
    int flags;
};
typedef struct MenuValueStepView MenuValueStepView;
/**
 * A menu option with its flags at offset 8 and its resource id at 0x14.
 * @behavior Gives option screens the flags and the resource shown for one option.
 */
typedef struct MenuOption {
    u8 unobserved0[8];
    s32 flags;
    u8 unobservedC[8];
    s32 resource;
} MenuOption;
/**
 * The fade state of a menu option with its fade level, alpha and highlight flag.
 * @behavior Tells the drawing code how faded and how highlighted an option is this frame.
 */
typedef struct MenuOptionFade {
    u8 unobserved0[48];
    f32 fade;
    f32 alpha;
    s32 reservedWord;
    s32 highlighted;
} MenuOptionFade;
/**
 * The measured size of one text layer entry.
 * @behavior Reports the entry index, width and height that text layout measured for a layer.
 */
struct TextLayerMetrics {
    int entryIndex;
    int width;
    int height;
    int rest[7];
};
typedef struct TextLayerMetrics TextLayerMetrics;
/**
 * The parameter block of the pak menu allocator, with four values after offset 0x14.
 * @behavior Passes the four values that size and place a pak menu when it is allocated.
 */
struct ParamsPakAllocateMenu {
    char pad[0x14];
    s32 a;
    s32 pad18;
    s32 b;
    s32 c;
    s32 d;
};
/**
 * The parameter block of a menu template, with four values after offset 0x18.
 * @behavior Passes the four values that a menu builder reads when it makes a menu from a template.
 */
struct MenuTemplateParameters {
    char pad[0x18];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
};
/**
 * Font settings of a menu text style, with its kind, scale, shadow offset and six colour entries.
 * @behavior Tells the menu text drawing which font kind, size and colours a style uses.
 */
struct CMenuFontInfo_t {
    s32 kind;
    char pad0[0x8];
    f32 scaleX;
    f32 scaleY;
    u8 shadowOffset;
    u8 color0;
    u8 color1;
    u8 color2;
    u8 color3;
    u8 color4;
    u8 color5;
    u8 pad1B;
};
/**
 * Partial view of an outer menu record whose rules pointer sits at offset 0x14.
 * @behavior Lets menu code reach the rules object that an outer record wraps.
 */
struct Outer {
    char pad[0x14];
    struct MenuRules *inner;
};
/**
 * Partial view of a preview selection with its flag word at offset 8 and character preview state at 0x20.
 * @behavior Lets the selection code test the flag bits of a preview and reach its character preview state.
 */
struct MenuPreviewSelectionView {
    char reserved00[8];
    u32 flags; /* +0x08: 80440838 tests/sets 0x02000000. */
    char reserved0C[0x14];
    struct MenuCharacterPreviewState *state;
};
typedef struct MenuPreviewSelectionView MenuPreviewSelectionView;
/**
 * Partial view of a menu that owns a callback list whose head node sits at offset 4.
 * @behavior Lets menu code walk the callbacks registered on a menu from the first node.
 */
struct MenuCallbackListOwner {
    char pad[4];
    struct PakMenuVirtualNode *head;
};
/**
 * Partial view of a pak menu object whose character byte sits at offset 0x17.
 * @behavior Tells the pak menu which character to draw.
 */
struct ObjectPakDrawMenuCharacter {
    char pad[0x17];
    u8 character;
};
/**
 * The parameter block of menu creation, with a dialog list at offset 0x18 and three values after it.
 * @behavior Passes the dialog list and values that a menu is created from.
 */
struct MenuCreationParameters {
    char pad[0x18];
    struct Dialog *list;
    s32 b;
    s32 c;
    s32 d;
};
/**
 * Partial view of a styled text entry with its index and its x and y position.
 * @behavior Lets menu code place a styled text entry on screen.
 */
struct StyledMenuTextEntryView {
    s32 index;
    char pad0[0x10];
    s32 x;
    char pad14[0x4];
    s32 y;
};
typedef struct StyledMenuTextEntryView StyledMenuTextEntryView;
/**
 * Partial view of a text object whose measured width, height and position sit from offset 0x29C.
 * @behavior Reports the bounds of a text object after layout.
 */
struct TextBoundsData {
    char pad0[0x29C];
    f32 width;
    f32 height;
    f32 x; /* 0x2A4 */
    f32 y; /* 0x2A8 */
};
typedef struct TextBoundsData TextBoundsData;
/**
 * The font cell of a text bounds query, with its kind, width and height.
 * @behavior Gives the glyph size that text bounds are measured with.
 */
struct TextBoundsFont {
    s32 kind;
    f32 width;
    f32 height;
    s32 rest[4];
};
typedef struct TextBoundsFont TextBoundsFont;
/**
 * Partial view of a text box whose width and height sit at offsets 0x24 and 0x28.
 * @behavior Reports the size of the box that a text bounds query fits text into.
 */
struct TextBoundsBox {
    char pad0[0x24];
    s32 width;
    s32 height;
};
typedef struct TextBoundsBox TextBoundsBox;
#endif
