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

struct ModelPreview;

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

struct ModelPreview;

struct ModelPreview;




struct ModelPreview;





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




struct StridedTable;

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

struct StridedTable;


struct OverlayWidgetListView;
/**
 * @behavior Partial view of an overlay widget list holding the item count followed by the item pointers.
 */
struct OverlayWidgetListView {
    char pad[0x48];
    int count;
    void *items[1];
};




extern void Focus_UpdateFocusCaption(void);

struct Object6C;
extern void SmpOverlay_SetObjectValue(struct Object6C *object, s32 value);
extern void Focus_ShowUnlockedEntries(s32 style);

struct ObjectB8;
extern void Model_SetPreviewRenderFlags(struct ObjectB8 *, s32);
#endif
