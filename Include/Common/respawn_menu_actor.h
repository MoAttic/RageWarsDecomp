#ifndef COMMON_RESPAWN_MENU_ACTOR_H
#define COMMON_RESPAWN_MENU_ACTOR_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/textlayermetrics.h"
typedef struct PlayerMenuResumeActor PlayerMenuResumeActor;

struct Record;
struct MenuBuildEntry;
struct ControllerPakMenuContext;
/**
 * @behavior Menu callback context that carries the Controller Pak menu entries and the owning player address.
 */
struct ControllerPakMenuContext {
    char pad[12];
    struct MenuBuildEntry *actor; /* first of the menu entries */
    char pad2[12];
    int playerAddress;
};


struct ControllerPakMenuContext;
typedef struct ControllerPakMenuContext ControllerPakMenuContext;


struct PlayerRespawnMenuActor;
/**
 * @behavior Partial view of a player actor that exposes the respawn delay in frames and the computer controlled flag.
 */
struct PlayerRespawnMenuActor {
    char pad0[4928];
    s32 respawnDelayFrames;
    char pad1344[268];
    s32 computerControlled;
};

struct PlayerRespawnMenuActor;
struct PlayerRespawnMenuContext;
/**
 * @behavior Menu callback context that points at the player actor whose respawn state the menu reads.
 */
struct PlayerRespawnMenuContext {
    char pad0[28];
    struct PlayerRespawnMenuActor * actor;
};

struct CaptionEntry;
typedef struct CaptionEntry CaptionEntry;


struct PlayerMenuFlagContext;
typedef struct PlayerMenuFlagContext PlayerMenuFlagContext;

struct Leaf;
/**
 * @behavior Innermost record of the nested menu flag chain that holds a single flag byte at offset 0x8E.
 */
struct Leaf {
    char pad[0x8E];
    u8 flag;
};
struct Leaf;
struct Middle;
/**
 * @behavior Intermediate record of the nested menu flag chain that links to the Leaf holding the flag byte.
 */
struct Middle {
    char pad[0x5D8];
    struct Leaf *leaf;
};
struct Middle;
struct NestedPlayerMenuFlagContext;
/**
 * @behavior Menu callback context whose Middle pointer leads through a Leaf to a player menu flag byte.
 */
struct NestedPlayerMenuFlagContext {
    char pad[0x1C];
    struct Middle *middle;
};

struct Player;

struct MenuBuildEntry;
struct PlayerMenuFlagContext;
/**
 * @behavior Menu callback context that carries the menu entries and the parent Player used for flag lookups.
 */
struct PlayerMenuFlagContext {
    char pad[0xC];
    struct MenuBuildEntry *actor; /* first of the menu entries */
    char pad10[0xC];
    struct Player *parent;
};


struct PlayerMenuResumeActor;
/**
 * @behavior Partial view of a menu actor that exposes its waiting flag and the profile flag info pointer used when resuming.
 */
struct PlayerMenuResumeActor {
    char pad[0x5D0];
    int waiting;
    char pad5D4[4];
    struct Record *info;
};
struct PlayerMenuResumeActor;
struct PlayerMenuResumeContext;
/**
 * @behavior Menu callback context that points at the menu actor being resumed.
 */
struct PlayerMenuResumeContext {
    char pad[0x1C];
    struct PlayerMenuResumeActor *actor;
};

struct PlayerMenuResumeContext;
typedef struct PlayerMenuResumeContext PlayerMenuResumeContext;


struct CaptionEntry;
/**
 * @behavior Layout record for one caption that stores its width, X and Y screen position and horizontal and vertical scale.
 */
struct CaptionEntry {
    char pad0[4];
    s32 width;
    char pad8[4];
    f32 scaleX;
    f32 scaleY;
    char pad14[2];
    u16 x;
    char pad18[6];
    u16 y;
};


struct PlayerRespawnMenuActor;
typedef struct PlayerRespawnMenuActor PlayerRespawnMenuActor;

struct NestedPlayerMenuFlagContext;


struct PlayerRespawnMenuContext;
typedef struct PlayerRespawnMenuContext PlayerRespawnMenuContext;



struct MenuRules;
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Player_FormatPlayerResultScore(struct LayeredText *field, struct MenuRules *holder);
#endif



#endif
