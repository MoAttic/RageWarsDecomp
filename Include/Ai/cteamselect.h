#ifndef AI_CTEAMSELECT_H
#define AI_CTEAMSELECT_H
#include "types.h"
#include "Common/small_records.h"

struct ControllerButtonFlagsView;
/**
 * The button word of a controller.
 * @behavior Menus read which buttons are held through this layout.
 */
struct ControllerButtonFlagsView {
    char pad0[0xB0];
    s32 buttons;
};
typedef struct ControllerButtonFlagsView ControllerButtonFlagsView;

struct ControllerAxesView;
/**
 * The stick position of a controller.
 * @behavior Menus read how far the stick leans left, right, up or down through this layout.
 */
struct ControllerAxesView {
    char pad0[0xC6];
    s8 x;
    s8 y;
};
typedef struct ControllerAxesView ControllerAxesView;

struct Object6C;
/**
 * An object with a value word at its sixth slot.
 * @behavior The team menu reads that value word through this layout.
 */
struct Object6C {
    char pad[0x6C];
    s32 value;
};

#include "Common/gameplay_camera.h"
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/triple.h"
#include "Menu/teammenu.h"
#include "Cteamselect/player_resetplayerforround_data.h"

struct GameplayCamera;
/**
 * A player as the weapon menu sees it, with its camera view.
 * @behavior The weapon menu draws inside the player's camera view.
 */
struct WeaponMenuPlayer {
    char pad[0x5DC];
    struct GameplayCamera *view;
};

/**
 * The close delay and chosen slot of a menu.
 * @behavior A menu closes after its close delay, and the chosen slot says what the player picked.
 */
typedef struct {
    u8 padding_0[4];
    f32 closeDelay;
    u8 padding_8[884];
    s32 selectedIndex;
} ResetTimerStorage;
/**
 * The owner of a menu with its controller.
 * @behavior A menu reads the controller of its owner through this layout.
 */
typedef struct {
    u8 padding_0[1688];
    void * controller;
} ResetOwnerStorage;
/**
 * The button flags of a menu owner.
 * @behavior A menu reads which buttons the owner holds through this layout.
 */
typedef struct {
    u8 padding_0[176];
    s32 buttons;
} ResetFlagsStorage;

typedef struct Shared_MenuItemRecord Shared_MenuItemRecord;
/**
 * One slot of a wheel menu.
 * @behavior A wheel slot knows whether it is enabled, where it sits on the wheel and which image it shows.
 */
struct Shared_MenuItemRecord {
    s32 index;
    s32 enabled;
    f32 angle;
    s32 image;
    f32 value;
};
typedef struct Shared_MenuItemList Shared_MenuItemList;
/**
 * The four slots of a wheel menu with the chosen one.
 * @behavior A team menu holds four slots, and the selection says which slot the player chose.
 */
struct Shared_MenuItemList {
    u32 unknown00[7];
    Shared_MenuItemRecord records[4];
    s32 selection;
};
extern f32 g_teamWheelInitialSlotScale;



struct CBarrel_t;
extern void TeamSelect_DrawWeaponWheel(struct CBarrel_t *menu, s32 unusedArgument, s32 viewPlayer);


extern f32 CTeamSelect_ComputeDirectedAngleStep(f32 currentAngle, f32 targetAngle, s32 turnDirection, f32 approachRate);
void TeamSelect_DrawWeaponWheelSprites(s32 menu, s32 unusedView, s32 player);
struct CBarrel_t;
void TeamSelect_ResetWeaponWheel(struct CBarrel_t *menu);
struct Player;
void TeamSelect_UpdateDraftPanel(CBarrel *wheel, struct Player *player, s32 selectionContext);
s32 TeamSelect_TryCloseWeaponWheel(CBarrel *wheel, struct Player *player);
extern void TeamSelect_EmptyWeaponWheelHook(void *weaponWheelState);

#endif
