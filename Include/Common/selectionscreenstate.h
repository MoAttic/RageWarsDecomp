#ifndef COMMON_SELECTIONSCREENSTATE_H
#define COMMON_SELECTIONSCREENSTATE_H
#include "Frontend/frontend.h"
#include "Common/gameplay_settings.h"
#include "types.h"
#include "Common/menu_overlay.h"
#include "Common/sharedplayer.h"
#include "Menu/smp_records.h"
#include "Frontend/smp_overlay.h"

struct SlotSelectionLayout;
struct MenuWidget;
struct SelectionScreenState;
struct SlotSelectionMenuBlock;
/* Selection items are menu widgets; w is the legacy width spelling. */
typedef MenuWidget SlotSelectionWidget;

/**
 * @behavior Per-player entry of the selection screen that holds the highlight widget, selection state, current choice and tint timer.
 */
struct SelectionScreenPlayer {
    SlotSelectionWidget *highlight;
    s32 slotOverlay;
    s32 kind;
    s32 selectionState;
    s32 choice;
    char pad14[4];
    char model[0x4C0 - 0x18];
    s32 tintFramesLeft;
    s32 pad4C4;
};
typedef struct SelectionScreenPlayer SelectionScreenPlayer;

/**
 * @behavior State of the character selection screen that holds four player entries, header and footer widgets, phase, timer and result.
 */
struct SelectionScreenState {
    void *screen;
    struct sm_dlmultiuser_t *slotOverlay;
    SelectionScreenPlayer players[4];
    SlotSelectionWidget *header;
    s32 headerStep;
    SlotSelectionWidget *footer;
    s32 footerStep;
    s32 phase;
    s32 timer;
    void *prompt;
    SlotSelectionWidget *promptItem;
    SlotSelectionWidget *pulse;
    s32 pulseStep;
    s32 clock;
    s32 result;
};
typedef struct SelectionScreenState SelectionScreenState;

/**
 * @behavior One cell of a slot selection layout that stores a 16-bit resource id.
 */
struct SlotSelectionLayoutCell {
    u16 pad;
    u16 id;
};
typedef struct SlotSelectionLayoutCell SlotSelectionLayoutCell;

/**
 * @behavior Layout of one slot selection page that holds the kind, cursor, title and three cell and three option ids.
 */
struct SlotSelectionLayout {
    s32 kind; /* the low half is the preview frame */
    u16 pad4;
    u16 cursor;
    u16 pad8;
    u16 title;
    SlotSelectionLayoutCell cells[3];
    SlotSelectionLayoutCell options[3];
};
typedef struct SlotSelectionLayout SlotSelectionLayout;


/**
 * @behavior Player record shown on the slot selection screen with match score counters, active flag, kind, name and rank.
 */
struct SlotSelectionPlayerConfig {
    s16 total, score, kills, selected, other;
    s16 rewardStatistic; /* +0x0A: end-of-match reward statistic */
    char padC[0x78 - 0xC];
    u8 active;
    char pad79[7];
    s8 kind;
    char pad81[3];
    char name[13];
    u8 out, rankPad, rank;
    char tail[2];
};
typedef struct SlotSelectionPlayerConfig SlotSelectionPlayerConfig;

/**
 * @behavior The 528-byte menu block at g_profileStatisticsScreen that Frontend_CreateSlotSelectionMenu allocates, with named widget slots, focus and active slot.
 */
struct SlotSelectionMenuBlock {
    void *root;
    s32 list;
    struct StateFrontendInitModelPreviewTransform record; /* 0x08: preview of the selected profile's character */
    char pad40[0xC8 - 0x40]; /* matrices and render flags of the preview */
    SlotSelectionWidget *item492; /* 0xC8: left panel */
    union { s32 round492; struct { u16 round492High; u16 leftStep; }; }; /* 0xCC: slide step of the left panel in the low half */
    SlotSelectionWidget *item491; /* 0xD0: right panel */
    union { s32 round491; struct { u16 round491High; u16 rightStep; }; }; /* 0xD4: slide step of the right panel in the low half */
    s32 menuPhase; /* 0xD8: transition state */
    s32 reservedWord; /* 0xDC: transition timer */
    s32 lookup486;
    SlotSelectionWidget *item486;
    SlotSelectionWidget *item563;
    SlotSelectionWidget *focus;
    SlotSelectionWidget *item510;
    SlotSelectionWidget *item512;
    s32 reservedWord1; /* 0xF8: style step */
    s32 style;
    SlotSelectionWidget *item511;
    union { s32 reservedWord2; struct { u8 reservedWord2High[3]; u8 alphaStep; }; }; /* 0x104: alpha step in the low byte */
    union { s32 player; s32 clock; }; /* 0x108: profile index, then the elapsed animation clock */
    s32 activeSlot;
};
typedef struct SlotSelectionMenuBlock SlotSelectionMenuBlock;









extern struct SelectionScreenState *g_characterSelectionMenu;
extern struct SlotSelectionLayout g_characterSelectionMenuEntries[];


/* Focus_AdvanceActiveSlot_Menu advances the cursor word it is handed, the menu block's slot at +0x10C. */
extern struct SlotSelectionMenuBlock *g_profileStatisticsScreen;
extern void Focus_AdvanceActiveSlot(int *cursor);
extern struct Record *Cache_AllocateMemory(s32 size);


extern void Random_SetSelectedStage(s32, s32);
extern s32 Key_FindCharacterPreviewRow(s32);
extern struct MenuWidget *Node_FindWidgetByResourceId(void *, s32);
extern void Widget_SetWidgetFlag08(void *object, int enabled);
extern void Menu_ShowPlayerCharacterSelection(s32);
extern void Tsmos_DeactivateControllerState(void);
#endif
