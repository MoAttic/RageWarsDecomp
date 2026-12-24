#ifndef FRONTEND_RESULTS_PLAYER_PANELS_H
#define FRONTEND_RESULTS_PLAYER_PANELS_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Common/menu_overlay.h"
#include "Common/label.h"








struct FourPlayerResultsScreen;
struct ResultsPlayerPanel;
/**
 * One player's panel on the equipment and results screen, with its preview, state, selection, values and item widget.
 * @behavior Holds what one player sees and has chosen on the equipment screen, which the screen updates and draws once per player.
 */
struct ResultsPlayerPanel {
    /** Model preview of the player. @behavior MUST be passed to the preview functions. */
    char previewTransform[0x4A8]; /* +0x000 */
    /** State of the panel. @behavior The screen MUST step it. */
    s32 state; /* +0x4A8 */
    /** Highlighted option. @behavior MUST index values. */
    s32 selection; /* +0x4AC */
    /** Chosen value per option. @behavior MUST be indexed by option. */
    s32 values[6]; /* +0x4B0 */
    /** Option widget. @behavior MUST follow the selection. */
    struct MenuWidget *item; /* +0x4C8 */
    /** Mode of the panel. @behavior MUST be kept with the panel. */
    s32 mode; /* +0x4CC */
};

struct FourPlayerResultsScreen;
struct ResultsPlayerPanel;
/**
 * The four player equipment and results screen, with four player panels, the shared arrows and state, and four badge models.
 * @behavior Runs the equipment and results screen for up to four players at once, which the frontend creates and steps through its states.
 */
struct FourPlayerResultsScreen {
    /** Root widget of the screen. @behavior Widget lookups MUST start here. */
    void *window; /* +0x0000 */
    /** Slot overlay of the panels. @behavior MUST be released with the screen. */
    void *menu; /* +0x0004 */
    /** Panel of each player. @behavior MUST be indexed by player. */
    struct ResultsPlayerPanel panels[4]; /* +0x0008 */
    /** Left arrow widget. @behavior MUST slide with leftStep. */
    struct MenuWidget *leftArrow; /* +0x1348 */
    /** Slide step of the left arrow. @behavior MUST be applied once per frame of the slide. */
    s32 leftStep; /* +0x134C */
    /** Right arrow widget. @behavior MUST slide with rightStep. */
    struct MenuWidget *rightArrow; /* +0x1350 */
    /** Slide step of the right arrow. @behavior MUST be applied once per frame of the slide. */
    s32 rightStep; /* +0x1354 */
    /** State of the screen. @behavior The animation handler MUST select its work by this value. */
    s32 state; /* +0x1358 */
    /** Frames left in the state. @behavior MUST reach zero before the state advances. */
    int timer; /* +0x135C */
    /** Flicker widget. @behavior MUST be released with the screen. */
    void *resource; /* +0x1360 */
    /** Message widget. @behavior MUST be shown when the screen has something to say. */
    struct MenuWidget *message; /* +0x1364 */
    /** Screen that follows. @behavior MUST be set before the screen leaves. */
    int next; /* +0x1368 */
    /** Menu model item of each player's badge, 8-byte aligned for its matrices. @behavior Each entry MUST stay 0xC0 bytes. */
    char badges[4][0xC0] __attribute__((aligned(8))); /* +0x1370 */
};
typedef struct FourPlayerResultsScreen FourPlayerResultsScreen;

/* The equipment and results screen: four player panels followed by the shared arrows, state and badge models. */
extern struct FourPlayerResultsScreen *g_equipmentAndResultsScreen;




struct ResourceSmpFlickerCreateFlickerWidget;

struct ResultsPlayerPanel;
struct FourPlayerResultsScreen;


struct FourPlayerResultsScreen;





extern void Equip_ApplySelectedPlayerLoadouts(void);

#endif
