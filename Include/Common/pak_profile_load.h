#ifndef COMMON_PAK_PROFILE_LOAD_H
#define COMMON_PAK_PROFILE_LOAD_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Menu/built_menu.h"
struct Body;
struct Character;
struct Controller;
struct Controls;
struct Ctrl;
struct Held;
struct Mode;
struct Model;
struct Mount;
struct PakStatusProfile;
struct Record;
struct Rider;
struct Settings;
struct Shared_Body;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct StateInfo;
struct TeamInfo;
struct GameplayCamera;

struct MenuPakBeginProfileLoad;


struct DialogPlayerState;
struct RenderBufferResources;


struct OwnerPakBeginProfileLoad;
/**
 * The entries of the profile load menu, up to the flags of entry 20.
 * @behavior The load handlers MUST treat the owner of the menu as its entry array.
 */
struct OwnerPakBeginProfileLoad {
    /** Entries 0 to 19. @behavior Handlers MAY change their flags. */
    MenuBuildEntry precedingEntries[20];
    /** Index of the entry. @behavior The menu builder MUST set it. */
    s32 index;
    /** Entry type. @behavior Builders MUST copy it from the item. */
    s16 type;
    /** Flags of entry 20. @behavior MUST control whether it is lit. */
    s32 flags;
};
struct MenuPakBeginProfileLoad;
struct OwnerPakBeginProfileLoad;


struct MenuPakConfirmProfileOrDeleteNote;

struct RenderBufferResources;

struct RenderBufferResources;

struct ControllerProfile;


struct DialogPlayerState;


struct DialogPlayerState;

struct PakRecord;
/**
 * One pak slot record with its present flag and motor file system handle.
 * @behavior A probe MUST set present only when the handle was initialised.
 */
struct PakRecord {
    /** Nonzero when the accessory was found. @behavior Callers MUST check it before using the handle. */
    u8 present;
    char pad1[8 - 1];
    /** Controller Pak file system handle. @behavior MUST be passed to the motor functions. */
    char pak[104];
};


struct MenuPakConfirmProfileOrDeleteNote;

struct PakRecord;
typedef struct PakRecord PakRecord;

#include "Menu/Pak/note.h"
typedef struct OwnerPakBeginProfileLoad OwnerPakBeginProfileLoad;
#endif
