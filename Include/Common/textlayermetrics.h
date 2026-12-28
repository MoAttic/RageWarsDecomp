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


struct TextLayerMetrics;

struct TextLayerMetrics;

struct MenuCharacterPreviewState;
typedef struct MenuCharacterPreviewState MenuCharacterPreviewState;

struct CMenu_t;
struct TablePakUpdateDialogList;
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


struct MenuCallbackListOwner;

struct MenuBuildEntry;

struct ObjectPakDrawMenuCharacter;



struct CMenuFontInfo_t;
typedef struct CMenuFontInfo_t CMenuFontInfo;


struct MenuBuildEntry;

#endif
