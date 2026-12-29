#ifndef COMMON_PAK_PROFILE_LOAD_H
#define COMMON_PAK_PROFILE_LOAD_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Menu/built_menu.h"
struct Character;
struct Record;
struct TurretSetupState;
struct Shared_Hud;
struct Shared_StateInfo;
struct Shared_Voice;
struct TeamInfo;
struct GameplayCamera;

struct DialogPlayerState;
struct RenderBufferResources;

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

struct PakRecord;
typedef struct PakRecord PakRecord;

#include "Menu/Pak/note.h"
#endif
