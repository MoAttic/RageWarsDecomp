#ifndef MENU_PLAYERSETTINGS_H
#define MENU_PLAYERSETTINGS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Menu/built_menu.h"
struct ControllerProfile;
struct Player;

struct Character;
struct Profile;
struct Record;
struct TurretSetupState;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct TeamInfo;
struct GameplayCamera;
struct AiProfile;

struct MenuCMenuProfileUpdatePlayerAnimationChoice;
/**
 * A live profile menu as the animation choice row reads it.
 * @behavior Gives the animation choice update the player it changes and the input that picked the choice.
 */
struct MenuCMenuProfileUpdatePlayerAnimationChoice {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player the menu belongs to. @behavior Handlers MUST act on this player. */
    struct Player *player;
    /** Controller of the menu, as a word. @behavior Input tests MUST read it. */
    s32 input;
};



struct PlayerProfileMenuContext;
typedef struct PlayerProfileMenuContext PlayerProfileMenuContext;


struct PlayerProfileMenuContext;
struct Player;
/**
 * A live profile menu with its owning player and controller.
 * @behavior Gives profile menu handlers the player and the controller they act on.
 */
struct PlayerProfileMenuContext {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player of the menu. @behavior Handlers MUST act on this player. */
    struct Player *owner;
    /** Controller of the menu. @behavior Its port MUST select the pak. */
    struct ControllerProfile *widget;
};


struct GameSpeedMenuValue;
/**
 * A live game speed menu.
 * @behavior Tells the game speed menu which controller is changing the value.
 */
struct GameSpeedMenuValue {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player of the menu. @behavior MUST NOT change while the menu is open. */
    s32 player;
    /** Controller of the menu, as a word. @behavior Input tests MUST read it. */
    int controllerIndex;
};

struct PlayerDialogMenuContext;
/**
 * A live dialog menu whose player word is the selecting player.
 * @behavior Gives dialog handlers the player whose selection they act on.
 */
struct PlayerDialogMenuContext {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player that is selecting. @behavior MUST NOT be null. */
    struct Obj1C *selectionPlayer;
};



extern float g_profileGameSpeedWrapLimit;

struct ProfileModeMenuContext;
typedef struct ProfileModeMenuContext ProfileModeMenuContext;

struct PlayerDialogMenuContext;
typedef struct PlayerDialogMenuContext PlayerDialogMenuContext;


struct Shared_PakMenu;




struct ProfileModeMenuContext;
/**
 * A live profile mode menu.
 * @behavior Gives the profile mode handlers the player whose mode is being chosen.
 */
struct ProfileModeMenuContext {
    /** Cursor, placement and entries of the menu block. @behavior MUST stay the first member. */
    MenuBlockHead head;
    /** Definition the menu was built from. @behavior Handlers MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player that is selecting. @behavior Its profile MUST be valid. */
    struct Player *selectionPlayer;
};

struct Ovldat10EncodedWordsBlock14RestLayout;




struct Ovldat10EncodedWordsBlock14RestLayout;

struct MenuCMenuProfileUpdatePlayerAnimationChoice;
typedef struct MenuCMenuProfileUpdatePlayerAnimationChoice MenuCMenuProfileUpdatePlayerAnimationChoice;






#endif
