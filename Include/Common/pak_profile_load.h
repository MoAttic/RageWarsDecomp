#ifndef COMMON_PAK_PROFILE_LOAD_H
#define COMMON_PAK_PROFILE_LOAD_H
#include "types.h"
#include "Common/sharedplayer.h"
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
struct View;

struct MenuPakBeginProfileLoad;
typedef struct MenuPakBeginProfileLoad MenuPakBeginProfileLoad;


struct DialogPlayerState;
struct RenderBufferResources;


struct OwnerPakBeginProfileLoad;
/**
 * @behavior Views the owner of a profile load and exposes its flags word at offset 0x328.
 */
struct OwnerPakBeginProfileLoad {
    char pad0[0x328];
    s32 flags;
};
struct MenuPakBeginProfileLoad;
struct OwnerPakBeginProfileLoad;


struct MenuPakConfirmProfileOrDeleteNote;

struct RenderBufferResources;

struct RenderBufferResources;

struct ControllerButtonFlagsView;


struct DialogPlayerState;


struct DialogPlayerState;

struct PakRecord;
/**
 * @behavior Holds one pak slot record with a present flag and a 104 byte pak status block.
 */
struct PakRecord {
    u8 present;
    char pad[7];
    char pak[104];
};


struct MenuPakConfirmProfileOrDeleteNote;
typedef struct MenuPakConfirmProfileOrDeleteNote MenuPakConfirmProfileOrDeleteNote;

struct PakRecord;
typedef struct PakRecord PakRecord;

#include "Menu/Pak/note.h"
#endif
