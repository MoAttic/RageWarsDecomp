#ifndef COMMON_LABEL_H
#define COMMON_LABEL_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/resident_event_handler.h"
#include "Common/menu_model_preview.h"
struct Label;





struct MenuFrontendRefreshUnlockedFocusLabel;
typedef struct MenuFrontendRefreshUnlockedFocusLabel MenuFrontendRefreshUnlockedFocusLabel;

struct PreviewPositionView;
/**
 * @behavior Partial view of a preview model exposing its world position vector.
 */
struct PreviewPositionView {
    char pad[0x480];
    CVector3 position;
};

struct ProfileStatisticsScreen;
typedef struct ProfileStatisticsScreen ProfileStatisticsScreen;

extern void Focus_RefreshUnlockedFocusLabel(void);

extern void Focus_RefreshProfileStatistics(void);

struct Object49C;
/**
 * @behavior Partial view of an overlay object that exposes the value word at offset 0x49C.
 */
struct Object49C {
    char pad[0x49C];
    s32 value;
};

struct PreviewFacingView;
/**
 * @behavior Partial view of a preview model exposing its facing vector.
 */
struct PreviewFacingView {
    char pad[0x48C];
    CVector3 facing;
};

struct PreviewFacingView;
typedef struct PreviewFacingView PreviewFacingView;



struct FrontendPanelTransitionView;
typedef struct FrontendPanelTransitionView FrontendPanelTransitionView;

struct PreviewPositionView;
typedef struct PreviewPositionView PreviewPositionView;





struct PreviewAngleView;
/**
 * @behavior Partial view of a preview model exposing its rotation angle.
 */
struct PreviewAngleView {
    char pad[0x498];
    s32 angle;
};




struct PreviewAngleView;
typedef struct PreviewAngleView PreviewAngleView;



struct NodeFrontendAnimateSlotSelectionMenu;
typedef struct NodeFrontendAnimateSlotSelectionMenu NodeFrontendAnimateSlotSelectionMenu;

struct FrontendPreviewMenuView;
/**
 * @behavior Partial view of a frontend preview menu that exposes the start of its model data.
 */
struct FrontendPreviewMenuView {
    char pad0[8];
    char model[1];
};

struct ProfileStatisticsScreen;
/**
 * @behavior Profile statistics screen holding a handle, an index and the formatted kills, wins, deaths, score and count text buffers.
 */
struct ProfileStatisticsScreen {
    void *handle;
    char pad4[0x10C - 4];
    s32 index;
    char kills[50];
    char wins[50];
    char deaths[50];
    char score[50];
    char count[50];
};



struct NodeFrontendAnimateSlotSelectionMenu;
/**
 * @behavior Slot selection menu node holding a style byte and the x and y screen position that the frontend animates.
 */
struct NodeFrontendAnimateSlotSelectionMenu {
    char pad0[0x10];
    u8 style;
    char pad11[0x14 - 0x11];
    u16 x;
    u16 y;
};

struct Label;
struct MenuFrontendRefreshUnlockedFocusLabel;
/**
 * @behavior Partial view of a menu used to refresh the unlocked focus label, exposing the focused widget, its label and the player index.
 */
struct MenuFrontendRefreshUnlockedFocusLabel {
    char pad0[0xEC];
    struct MenuWidget *focus;
    struct Label *label;
    char padF4[0x18];
    s32 player;
};

struct OverlayWidgetListView;
typedef struct OverlayWidgetListView OverlayWidgetListView;

struct FrontendPreviewMenuView;
typedef struct FrontendPreviewMenuView FrontendPreviewMenuView;


struct OverlayWidgetListView;
/**
 * @behavior Partial view of an overlay widget list holding the item count followed by the item pointers.
 */
struct OverlayWidgetListView {
    char pad[0x48];
    int count;
    void *items[1];
};




struct FrontendPanelTransitionView;
struct NodeFrontendAnimateSlotSelectionMenu;
/**
 * @behavior Frontend panel transition state holding the left and right slot nodes with their steps, the state, timer, fade, group nodes and alpha step.
 */
struct FrontendPanelTransitionView {
    char pad0[4];
    void *handle;
    char pad8[0xC8 - 8];
    struct NodeFrontendAnimateSlotSelectionMenu *left;
    char padCC[2];
    u16 leftStep;
    struct NodeFrontendAnimateSlotSelectionMenu *right;
    char padD4[2];
    u16 rightStep;
    s32 state;
    s32 timer;
    s32 fade;
    struct NodeFrontendAnimateSlotSelectionMenu *groupA;
    struct NodeFrontendAnimateSlotSelectionMenu *cursor;
    struct NodeFrontendAnimateSlotSelectionMenu *focus;
    char padF0[4];
    struct NodeFrontendAnimateSlotSelectionMenu *groupB;
    s32 styleStep;
    s32 styleValue;
    struct NodeFrontendAnimateSlotSelectionMenu *groupC;
    char pad104[3];
    u8 alphaStep;
    s32 clock;
};

extern void Focus_UpdateFocusCaption(void);

struct Object6C;
extern void SmpOverlay_SetObjectValue(struct Object6C *object, s32 value);
extern void Focus_ShowUnlockedEntries(s32 style);

struct ObjectB8;
extern void Model_SetPreviewRenderFlags(struct ObjectB8 *, s32);
#endif
