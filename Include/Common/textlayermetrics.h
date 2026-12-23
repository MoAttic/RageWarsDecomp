#ifndef COMMON_TEXTLAYERMETRICS_H
#define COMMON_TEXTLAYERMETRICS_H
#include "types.h"
#include "Menu/built_menu.h"
#include "Common/session_state.h"
#include "Common/level_actor.h"
#include "Menu/option_and_text_layer_views.h"
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern const char g_playerMenuValueFormat[];
#endif
#include "Common/aiprofile.h"
struct CMenu_t;
typedef struct CMenu_t Node_Pak_CountLiveNodes;

struct EntryPakCreateMenuFromParameters;

struct StyledMenuTextPanel;
typedef struct StyledMenuTextPanel StyledMenuTextPanel;

struct TextLayerMetrics;

struct TextLayerMetrics;

struct MenuCharacterPreviewState;
typedef struct MenuCharacterPreviewState MenuCharacterPreviewState;

struct LayeredText;
typedef struct LayeredText LayeredText;

struct LayeredText;
/**
 * @behavior Layered text entry with a mode, flags, spacing and a per language array of message strings.
 */
struct LayeredText {
    int value;
    short mode;
    short reserved;
    int flags;
    int reservedWord1;
    int reservedWord2;
    char **text; /* one message per language */
    int reservedWord3;
    int spacing;
    int reservedWord4;
    int reservedWord5;
};

struct StyledMenuTextPanel;
/**
 * @behavior Styled menu text panel with selected index, screen position, entry list and count, alpha and fade, shadow state and bounds data.
 */
struct StyledMenuTextPanel {
    s16 selectedIndex;
    s16 x; /* 0x02 */
    s16 y; /* 0x04 */
    char pad6[6];
    struct TextBoundsText *entries; /* 0x0C */
    s32 count; /* 0x10 */
    char pad14[0x1C];
    f32 alpha; /* 0x30 */
    f32 fade; /* 0x34 */
    s32 shadowEnabled;
    s32 shadowClearRequest;
    struct TextBoundsData *data; /* 0x40 */
};

struct PakMenuInputStateView;
/**
 * @behavior Partial view of a Controller Pak menu exposing its held buttons, newly pressed buttons and first history word.
 */
struct PakMenuInputStateView {
    char pad00[0xB0];
    s32 buttons;
    s32 pressedButtons;
    char padB8[0xBC - 0xB8];
    s32 history1;
};


struct CMenu_t;
struct PakMenuInputStateView;
struct TablePakUpdateDialogList;
struct ParamsPakAllocateMenu;

struct PakMenuInputStateView;
typedef struct PakMenuInputStateView PakMenuInputStateView;

struct MenuTemplateParameters;

struct CMenuFontInfo_t;

struct MenuRules;
struct Outer;

struct Outer;

struct PreviewWidget;
typedef struct PreviewWidget PreviewWidget;

struct PreviewWidget;
/**
 * @behavior Menu preview widget with a position and depth, a direction vector and a size.
 */
struct PreviewWidget {
    float x;
    float y;
    float depth;
    char padc[8];
    float dx;
    float dy;
    float dz;
    char pad20[0xD4];
    float size;
    char padf8[0x90];
};

struct MenuCharacterPreviewState;
/**
 * @behavior Character preview state in a menu holding the selection, a preview widget, an embedded actor, an active flag and a size.
 */
struct MenuCharacterPreviewState {
    int selection;
    PreviewWidget model;
    s32 reserved18C;
    LevelActor actor; /* 0x190 */
    int active;
    float size;
};

struct MenuCharacterPreviewState;
struct MenuPreviewSelectionView;

struct PakMenuVirtualNode;
/**
 * @behavior Controller Pak menu node with a virtual function table pointer at offset 0x14 and a link to the next node.
 */
struct PakMenuVirtualNode {
    char pad0[0x14];
    void **vtable;
    char pad18[0x1B8];
    struct PakMenuVirtualNode *next;
};

struct MenuPreviewSelectionView;


struct PakMenuVirtualNode;
struct MenuCallbackListOwner;

struct StyledMenuTextEntryView;

struct ObjectPakDrawMenuCharacter;



struct CMenuFontInfo_t;
typedef struct CMenuFontInfo_t CMenuFontInfo;


struct MenuCreationParameters;

struct StyledMenuTextEntryView;

#endif
