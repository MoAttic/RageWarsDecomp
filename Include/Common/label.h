#ifndef COMMON_LABEL_H
#define COMMON_LABEL_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/resident_event_handler.h"
#include "Common/menu_model_preview.h"
struct MenuWidget;





struct ModelPreview;

struct ProfileStatisticsScreen;
typedef struct ProfileStatisticsScreen ProfileStatisticsScreen;

extern void Focus_RefreshUnlockedFocusLabel(void);

extern void Focus_RefreshProfileStatistics(void);

struct ModelPreview;

struct ModelPreview;




struct ModelPreview;










struct StridedTable;

struct ProfileStatisticsScreen;
/**
 * The player record screen block, which overlays the focus menu block and adds the text of the five statistics.
 * @behavior Keeps the screen's root, menu widgets, preview model, transition state and formatted statistics, which the focus functions read and fill.
 */
struct ProfileStatisticsScreen {
    /** Root widget of the screen. @behavior Widget lookups for the screen MUST start here. */
    void *handle; /* +0x000 */
    /** Slot overlay of the screen. @behavior It MUST be asked for the focused widget. */
    s32 slotOverlay; /* +0x004 */
    /** Menu model item of the focused unlock entry. @behavior MUST stay 0xC0 bytes, the size of a MenuModelItem. */
    char preview[0xC0]; /* +0x008 */
    /** Left side panel. @behavior The transition MUST slide it with leftStep. */
    struct MenuWidget *leftPanel; /* +0x0C8 */
    /** Slide step of the left panel. @behavior Only the low half is used as the step. */
    s32 leftStep; /* +0x0CC */
    /** Right side panel. @behavior The transition MUST slide it with rightStep. */
    struct MenuWidget *rightPanel; /* +0x0D0 */
    /** Slide step of the right panel. @behavior Only the low half is used as the step. */
    s32 rightStep; /* +0x0D4 */
    /** Transition state of the screen. @behavior The animation handler MUST select its work by this value. */
    s32 menuPhase; /* +0x0D8 */
    /** Frames left in the transition state. @behavior MUST count down before the state advances. */
    s32 phaseTimer; /* +0x0DC */
    /** Handle of the title flicker. @behavior MUST be released with the screen. */
    s32 flicker; /* +0x0E0 */
    /** Title widget. @behavior The title effect MUST be attached to it. */
    struct MenuWidget *titleItem; /* +0x0E4 */
    /** Marker drawn over the focused entry. @behavior MUST follow the focused widget. */
    struct MenuWidget *highlightItem; /* +0x0E8 */
    /** Focused unlock entry widget. @behavior MAY be null when no entry is focused. */
    struct MenuWidget *focus; /* +0x0EC */
    /** Caption of the focused entry. @behavior Its text MUST match the focused entry. */
    struct MenuWidget *label; /* +0x0F0 */
    /** Button prompt widget. @behavior MUST be refreshed with the screen. */
    struct MenuWidget *promptItem; /* +0x0F4 */
    /** Entry alpha added per frame while fading in. @behavior MUST be applied once per frame of the fade. */
    s32 styleStep; /* +0x0F8 */
    /** Alpha of the unlock entries. @behavior MUST be passed to the entry display. */
    s32 style; /* +0x0FC */
    /** Widget faded in with the entries. @behavior Its alpha MUST follow alphaStep. */
    struct MenuWidget *fadeItem; /* +0x100 */
    /** Fade alpha step. @behavior Only the low byte is used. */
    s32 alphaStep; /* +0x104 */
    /** Player index on entry, then the highlight pulse clock. @behavior The pulse MUST advance it each frame. */
    s32 clock; /* +0x108 */
    /** Profile slot the statistics describe. @behavior MUST select the profile whose flags and totals are shown. */
    s32 index; /* +0x10C */
    /** Formatted kill count. @behavior MUST be shown by the kills widget. */
    char kills[50]; /* +0x110 */
    /** Formatted win count. @behavior MUST be shown by the wins widget. */
    char wins[50]; /* +0x142 */
    /** Formatted death count. @behavior MUST be shown by the deaths widget. */
    char deaths[50]; /* +0x174 */
    /** Formatted count of earned achievements. @behavior MUST be shown by its statistics widget. */
    char score[50]; /* +0x1A6 */
    /** Formatted count statistic. @behavior MUST be shown by its statistics widget. */
    char count[50]; /* +0x1D8 */
};



struct StridedTable;






extern void Focus_UpdateFocusCaption(void);

struct Object6C;
extern void SmpOverlay_SetObjectValue(struct Object6C *object, s32 value);
extern void Focus_ShowUnlockedEntries(s32 style);

struct MenuModelItem;
extern void Model_SetPreviewRenderFlags(struct MenuModelItem *, s32);
#endif
