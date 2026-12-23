#ifndef MENU_PLAYERSETTINGS_H
#define MENU_PLAYERSETTINGS_H
#include "types.h"
#include "Common/sharedplayer.h"
struct PakMenuSlot;
struct SharedPlayer;
struct PlayerSettings;
/**
 * Partial view of a 150 byte player slot with its active flag at offset 0x78 and selected flag at 0x80.
 * @behavior Tells the settings screens whether a slot is in use and selected.
 */
struct PlayerSettings {
    char pad0[0x78];
    s8 active;
    char pad79[6];
    s8 selected;
    char pad80[150 - 0x80];
};

struct StatusView;
/**
 * Partial view of a player status whose active flag sits at offset 0x150.
 * @behavior Tells the menu whether a status entry is active.
 */
struct StatusView {
    char pad[336];
    s8 active;
};

struct Body;
struct Character;
struct Controller;
struct Controls;
struct Ctrl;
struct Held;
struct Mode;
struct Model;
struct Mount;
struct Profile;
struct Record;
struct Rider;
struct Shared_Body;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct StateInfo;
struct TeamInfo;
struct View;
struct AiProfile;

struct MenuCMenuProfileUpdatePlayerAnimationChoice;
/**
 * Partial view of the profile menu with its player pointer at offset 0x1C and an input value after it.
 * @behavior Gives the animation choice update the player it changes and the input that picked the choice.
 */
struct MenuCMenuProfileUpdatePlayerAnimationChoice {
    char pad[0x1C];
    struct SharedPlayer *player;
    s32 input;
};



struct PlayerProfileMenuContext;
typedef struct PlayerProfileMenuContext PlayerProfileMenuContext;


struct PlayerProfileMenuContext;
struct Player;
/**
 * Partial view of a profile menu with its owning player at offset 0x1C and its widget slot after it.
 * @behavior Gives profile menu handlers the player and the widget they act on.
 */
struct PlayerProfileMenuContext {
    char pad0[0x1C];
    struct Player *owner;
    struct PakMenuSlot *widget;
};


struct GameSpeedMenuValue;
/**
 * Partial view of the game speed menu whose controller index sits at offset 0x20.
 * @behavior Tells the game speed menu which controller is changing the value.
 */
struct GameSpeedMenuValue {
    unsigned char padding_0[32];
    int controllerIndex;
};

struct Obj1C;
/**
 * Partial view of a player with its dialog parameter, character kind view, dialog parent, dialog controller and alternate dialog flag.
 * @behavior Gives the player dialog menus the fields they read to open a dialog for a player.
 */
struct Obj1C {
    char pad0[0x5D4];
    s32 dialogParameter;
    struct AiProfile *characterKindView;
    s32 dialogParentBase;
    char pad5E0[0x698 - 0x5E0];
    s32 dialogController;
    char pad69C[0x858 - 0x69C];
    s32 alternateDialogFlag;
};

struct PlayerDialogMenuContext;
struct Obj1C;
/**
 * Partial view of a dialog menu whose selection player pointer sits at offset 0x1C.
 * @behavior Gives dialog handlers the player whose selection they act on.
 */
struct PlayerDialogMenuContext {
    char pad0[0x1C];
    struct Obj1C *selectionPlayer;
};



extern float g_profileGameSpeedWrapLimit;

struct ProfileModeMenuContext;
typedef struct ProfileModeMenuContext ProfileModeMenuContext;

struct PlayerDialogMenuContext;
typedef struct PlayerDialogMenuContext PlayerDialogMenuContext;


struct Shared_PakMenu;

struct PlayerSettings;
typedef struct PlayerSettings PlayerSettings;

struct StatusView;
typedef struct StatusView StatusView;


struct ProfileOptions;
/**
 * Partial view of a profile options block whose mode byte sits at offset 0x7B.
 * @behavior Tells the profile menu which mode a profile is set to.
 */
struct ProfileOptions {
    u8 pad0[0x7B];
    s8 profileMode;
};

struct ProfileModeSelectionPlayer;
struct ProfileOptions;
/**
 * Partial view of a player whose profile options pointer sits at offset 0x5D8.
 * @behavior Lets the profile mode menu reach the options of the selecting player.
 */
struct ProfileModeSelectionPlayer {
    u8 pad0[0x5D8];
    struct ProfileOptions *characterKindView;
};
typedef struct ProfileModeSelectionPlayer ProfileModeSelectionPlayer;
struct ProfileModeSelectionPlayer;
struct ProfileModeMenuContext;
/**
 * Partial view of the profile mode menu whose selection player pointer sits at offset 0x1C.
 * @behavior Gives the profile mode handlers the player whose mode is being chosen.
 */
struct ProfileModeMenuContext {
    u8 pad0[0x1C];
    struct ProfileModeSelectionPlayer *selectionPlayer;
};

struct StatusStep;
typedef struct StatusStep StatusStep;

struct StatusStep;
/**
 * One 150 byte player slot status record.
 * @behavior Reserves the space of one slot status so the menu can step through a table of them.
 */
struct StatusStep {
    char pad[150];
};

struct Obj1C;
typedef struct Obj1C Obj1C;

struct FlaggedRosterView;
/**
 * Partial view of a roster entry whose flag byte sits at offset 0x148.
 * @behavior Lets the roster menu test the flag of an entry.
 */
struct FlaggedRosterView {
    char pad0[0x148];
    u8 flag;
};




struct FlaggedRosterView;
typedef struct FlaggedRosterView FlaggedRosterView;

struct MenuCMenuProfileUpdatePlayerAnimationChoice;
typedef struct MenuCMenuProfileUpdatePlayerAnimationChoice MenuCMenuProfileUpdatePlayerAnimationChoice;





struct ProfileOptions;
typedef struct ProfileOptions ProfileOptions;

#endif
