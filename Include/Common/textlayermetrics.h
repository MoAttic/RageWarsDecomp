#ifndef COMMON_TEXTLAYERMETRICS_H
#define COMMON_TEXTLAYERMETRICS_H
#include "types.h"
#include "Menu/built_menu.h"
#include "Common/vector.h"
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
 * A menu entry as the text formatting callbacks read it.
 * @behavior Text callbacks MUST format into or repoint the message list of this entry.
 */
struct LayeredText {
    /** Index of the entry the text belongs to. @behavior Selection tests MUST compare it. */
    int value;
    /** Entry type. @behavior Drawing MUST treat type 3 as never highlighted. */
    short mode;
    /** Draw, alignment and style flags. @behavior Drawing MUST choose font and colour from them. */
    int flags;
    /** Horizontal position. @behavior Text callbacks MUST NOT change it. */
    s16 x;
    /** Vertical position. @behavior Text callbacks MUST NOT change it. */
    s16 y;
    /** Red, green, blue and alpha. @behavior Text callbacks MUST NOT change them. */
    u8 color[4];
    /** One message per language. @behavior Callbacks MUST edit or repoint the message of the current language. */
    char **text;
    /** Item definition of the entry. @behavior Text callbacks MUST NOT change it. */
    struct MenuBuildItem *definition;
    /** Selection value of the entry. @behavior Callbacks MAY keep their phase in it. */
    int spacing;
    /** Private block of the entry. @behavior Text callbacks MUST NOT change it. */
    u8 *extra;
    /** Menu that owns the entry. @behavior Text callbacks MUST NOT change it. */
    struct MenuBuildState *menu;
};

struct StyledMenuTextPanel;
/**
 * A live menu block as the text drawing code reads it.
 * @behavior Text drawing MUST take selection, position, fade and shadow choices from this block.
 */
struct StyledMenuTextPanel {
    /** Index of the selected entry. @behavior The selected entry MUST be drawn brighter. */
    s16 selectedIndex;
    /** Horizontal draw offset. @behavior The panel MUST be centred on the view plus this. */
    s16 x;
    /** Vertical draw offset. @behavior Entry layout MUST add it to the block centre. */
    s16 y;
    /** Allocation handle of the block. @behavior Drawing MUST NOT change it. */
    void **allocation;
    /** First menu entry. @behavior Measuring MUST walk it up to count. */
    struct TextBoundsText *entries;
    /** Number of entries. @behavior Entry loops MUST stop at it. */
    s32 count;
    /** Definition the menu was built from. @behavior Drawing MAY read it. */
    struct MenuBuildDefinition *definition;
    /** How the menu opens. @behavior Drawing MUST NOT change it. */
    s32 openMode;
    /** Player the menu belongs to. @behavior Drawing MUST NOT change it. */
    struct Player *player;
    /** Controller of the menu. @behavior Drawing MUST NOT read input. */
    struct ControllerProfile *input;
    /** Extra argument of the menu. @behavior Drawing MAY ignore it. */
    void *extraArgument;
    /** Open and close state. @behavior Drawing MUST NOT change it. */
    s16 state;
    /** Slot of the owning list. @behavior Drawing MUST NOT change it. */
    u16 ownerSlot;
    /** Fade of the whole menu. @behavior Drawing MAY ignore it. */
    f32 openFade;
    /** Opening alpha fraction. @behavior Draw alpha MUST be scaled by it. */
    f32 alpha;
    /** Second opening fraction. @behavior Draw alpha MUST be scaled by it. */
    f32 fade;
    /** Nonzero while text shadows are drawn. @behavior Drawing MUST skip shadows when it is zero. */
    s32 shadowEnabled;
    /** Request to turn shadows off behind a panel. @behavior A backing panel MUST honour it. */
    s32 shadowClearRequest;
    /** View of the menu. @behavior MUST NOT be null while the menu is drawn. */
    struct TextBoundsData *data;
};

struct CMenu_t;
struct TablePakUpdateDialogList;
struct ParamsPakAllocateMenu;

struct MenuTemplateParameters;

struct CMenuFontInfo_t;

struct MenuRules;
struct Outer;

struct Outer;

struct PreviewWidget;
typedef struct PreviewWidget PreviewWidget;

struct PreviewWidget;
/**
 * The 0x188 byte actor definition a preview entry copies and places at the menu.
 * @behavior Preview code MUST copy the whole record, zero its placement words and build its actor from the copy.
 */
struct PreviewWidget {
    /** First definition word. @behavior The preview MUST zero it. */
    float x;
    /** Second definition word. @behavior The preview MUST zero it. */
    float y;
    /** Third definition word. @behavior The preview MUST set it to 10240. */
    float depth;
    char padC[0x14 - 0xC];
    /** Flag word of the definition. @behavior The preview MUST zero it. */
    float dx;
    /** First bound of the definition. @behavior The preview MUST zero it. */
    float dy;
    /** Second bound of the definition. @behavior The preview MUST zero it. */
    float dz;
    char pad20[0xF4 - 0x20];
    /** Model height. @behavior The preview MUST offset the model by it. */
    float size;
    char padF8[0x188 - 0xF8];
};

struct MenuCharacterPreviewState;
/**
 * Private block of a menu entry that shows a spinning model.
 * @behavior Preview code MUST keep the definition copy, the actor and the height together.
 */
struct MenuCharacterPreviewState {
    /** Actor definition kind on show. @behavior Kind 11 MUST swap in the character model. */
    int selection;
    /** Copy of the actor definition. @behavior MUST be refreshed when the selection changes. */
    PreviewWidget model;
    /** Word before the actor. @behavior Code MUST NOT depend on it. */
    s32 unusedBeforeActor;
    /** Actor drawn for the preview. @behavior MUST be initialised from model before it is drawn. */
    LevelActor actor;
    /** Nonzero when a definition was found. @behavior Drawing MUST skip the preview when it is zero. */
    int active;
    /** Height of the model. @behavior Drawing MUST offset the model by it. */
    float size;
};

struct MenuCharacterPreviewState;

struct PakMenuVirtualNode;
/**
 * A live menu block as the list draw dispatcher walks it.
 * @behavior Dispatch MUST call the draw callback of each menu, following the previous links.
 */
struct PakMenuVirtualNode {
    /** Index of the selected entry. @behavior Dispatch MUST NOT change it. */
    s16 selected;
    /** Vertical offset of the menu. @behavior Dispatch MUST NOT change it. */
    s16 y;
    /** Menu kind. @behavior Dispatch MUST NOT change it. */
    s16 kind;
    /** Allocation handle of the block. @behavior Dispatch MUST NOT release it. */
    void **allocation;
    /** First menu entry. @behavior Dispatch MUST NOT change it. */
    struct MenuBuildEntry *entries;
    /** Number of entries. @behavior Dispatch MUST NOT change it. */
    s32 count;
    /** Definition the menu was built from. @behavior Its draw callback MUST NOT be null. */
    struct MenuBuildDefinition *definition;
    /** How the menu opens. @behavior Dispatch MUST NOT change it. */
    s32 openMode;
    /** Player the menu belongs to. @behavior Dispatch MUST NOT change it. */
    struct Player *player;
    /** Controller of the menu. @behavior Dispatch MUST NOT read input. */
    struct ControllerProfile *input;
    /** Extra argument of the menu. @behavior Dispatch MAY ignore it. */
    void *extraArgument;
    /** Open and close state. @behavior Dispatch MUST NOT change it. */
    s16 state;
    /** Slot of the owning list. @behavior Dispatch MUST NOT change it. */
    u16 ownerSlot;
    /** Fade of the menu. @behavior Draw callbacks MAY read it. */
    f32 fade;
    /** First opening fraction. @behavior Draw callbacks MAY read it. */
    f32 openA;
    /** Second opening fraction. @behavior Draw callbacks MAY read it. */
    f32 openB;
    /** Nonzero while the menu is active. @behavior Draw callbacks MAY read it. */
    s32 active;
    /** Word cleared after the active flag. @behavior Dispatch MUST NOT depend on it. */
    s32 clearedAfterActive;
    /** Context of the menu. @behavior Draw callbacks MAY read it. */
    void *context;
    /** List that owns the menu. @behavior MUST match the dispatched list. */
    struct MessageList *owner;
    /** Highlight vertex buffers, two of eight vertices. @behavior Only draw code MUST write them. */
    Vtx_t vertices[2][8];
    char padAfterVertices[0x1C8 - 0x148];
    /** Frame of the selection pulse. @behavior The menu update MUST step it. */
    s32 pulseFrame;
    /** Nonzero while the pulse runs. @behavior The menu update MUST honour it. */
    s32 pulseActive;
    /** Previous menu of the list. @behavior Dispatch MUST stop when it is null. */
    struct PakMenuVirtualNode *next;
};

struct MenuCallbackListOwner;

struct MenuBuildEntry;

struct ObjectPakDrawMenuCharacter;



struct CMenuFontInfo_t;
typedef struct CMenuFontInfo_t CMenuFontInfo;


struct MenuCreationParameters;

struct MenuBuildEntry;

#endif
