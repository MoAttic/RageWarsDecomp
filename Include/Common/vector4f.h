#ifndef COMMON_VECTOR4F_H
#define COMMON_VECTOR4F_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/mtx.h"
#include "Ai/Player/player_buildplayerviewtransform.h"
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU_X)
#define RW_LOCALIZED_TEXT(fixed, eu_table, eu_x_table, language) ((eu_x_table)[language])
#else
#define RW_LOCALIZED_TEXT(fixed, eu_table, eu_x_table, language) ((eu_table)[language])
#endif
#else
#define RW_LOCALIZED_TEXT(fixed, eu_table, eu_x_table, language) (fixed)
#endif



struct CQuatern_t;
typedef struct CQuatern_t CQuatern;

struct CQuatern_t;
/**
 * @behavior Quaternion with x, y, z and w float components.
 */
struct CQuatern_t {
    float x;
    float y;
    float z;
    float w;
};

struct PlayerWeaponStateView;
/**
 * @behavior Partial view of a player exposing the current weapon action code at offset 0x650.
 */
struct PlayerWeaponStateView {
    char pad0[0x650];
    s16 action;
};

struct CompactOptionsPageView;
/**
 * @behavior Partial view of a compact options page exposing its flag word at offset 0xC.
 */
struct CompactOptionsPageView {
    char pad0[0xC];
    s32 flagWord;
};

struct Hook;
/**
 * @behavior Hook record holding a callback function pointer that takes two opaque arguments, located at offset 0x8.
 */
struct Hook {
    char pad[8];
    void (*fn)(void *, void *);
};

struct Hook;
typedef struct Hook Hook;




struct WeaponGlobalRuntimeView;
/**
 * @behavior View of the global weapon runtime state exposing its class mode value.
 */
struct WeaponGlobalRuntimeView {
    int classMode;
};



struct NavigationNodeCostView;
typedef struct NavigationNodeCostView NavigationNodeCostView;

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
struct TurretRiderTargetView;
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

/**
 * @behavior Turret rider view holding the targeted player, a heading angle and the aim or position vector.
 */
struct TurretRiderTargetView {
    char pad0[0x80];
    struct Player *target;
    char pad84[0x18];
    f32 heading; /* 0x9C */
    char padA0[0x88];
    union {
        CVector3 position;
        struct {
            char pad128[8];
            CVector3 aim;
        };
    };
};
typedef struct TurretRiderTargetView TurretRiderTargetView;

struct WeaponFireState;
/**
 * @behavior Weapon firing state with animation table, trigger mode, queued action, charge, spin, cooldown and remaining rounds.
 */
struct WeaponFireState {
    char pad0[0x2C];
    struct AiBehaviourTable *animation;
    char pad30[4];
    s8 variant;
    s8 queuedAction; /* 0x35 */
    char pad36[0x64 - 0x36];
    f32 cueTimer;
    char pad68[0xCB - 0x68];
    s8 triggerMode; /* 0xCB */
    char padCC[0x120 - 0xCC];
    s32 animationCount;
    f32 spinStep;
    f32 spin;
    char pad12C[4];
    f32 charge; /* 0x130 */
    char pad134[4];
    s32 resetState; /* 0x138 */
    s32 mode;
    char pad140[4];
    s32 rounds;
    f32 cooldown; /* 0x148 */
    s32 triggered;
    s32 alternate;
};

union FloatOrWord;
typedef union FloatOrWord FloatOrWord;

union FloatOrWord;
/**
 * @behavior Four byte value read either as a float or as a signed word.
 */
union FloatOrWord {
    f32 value;
    s32 word;
};


struct Shared_Actor;
typedef struct Shared_Actor Shared_Actor;







struct SliderTransitionView;
typedef struct SliderTransitionView SliderTransitionView;

struct SettingsE;
/**
 * @behavior Partial view of a settings block exposing the player count byte at offset 0xD.
 */
struct SettingsE {
    char pad0[0xD];
    u8 players;
};




struct SoundPlayerStateTableView;
typedef struct SoundPlayerStateTableView SoundPlayerStateTableView;



struct NavigationNodeCostView;
/**
 * @behavior Partial view of a navigation node exposing its travel cost at offset 0x18.
 */
struct NavigationNodeCostView {
    char pad0[0x18];
    f32 cost;
};

struct SliderStepRecord;
/**
 * @behavior Partial view of a slider step record exposing its active state at offset 0x54.
 */
struct SliderStepRecord {
    char pad0[0x54];
    s32 activeState;
};

struct WeaponActionRecord;
typedef struct WeaponActionRecord WeaponActionRecord;

struct Info;
typedef struct Info Info;

struct Info;
/**
 * @behavior Twenty byte effect info record followed by a waypoint response scale at offset 0x14.
 */
struct Info {
    unsigned char raw[20];
    f32 scale; /* 0x14: waypoint response scale */
};

struct Shared_Actor;
struct Shared_Entity;
struct Shared_Variant;
/**
 * @behavior Actor record with color, subtype, variant pointer, action, weapon flags, six effect infos and an entity pointer.
 */
struct Shared_Actor {
    u8 pad0;
    u8 color;
    u8 pad1;
    s8 subtype;
    u8 pad2[20];
    struct Shared_Variant * variant;
    u8 pad3[152];
    s32 action;
    u8 pad4[0x100 - 0xB8];
    s32 weaponFlags;
    u8 pad104[0x140 - 0x104];
    Info effects[6];
    u8 pad5[8];
    struct Shared_Entity * entity;
};

struct WeaponFireState;
typedef struct WeaponFireState WeaponFireState;

struct PaddedFloatView;
typedef struct PaddedFloatView PaddedFloatView;

struct PaddedFloatView;
/**
 * @behavior View of a record whose float value sits at offset 0x4.
 */
struct PaddedFloatView {
    char pad0[0x4];
    f32 value;
};

struct EffectSpawnModeView;



struct SliderStepRecord;
typedef struct SliderStepRecord SliderStepRecord;

struct WeaponActionRecord;
/**
 * @behavior Weapon action record holding a 16-bit action code and padding to 0x18 bytes.
 */
struct WeaponActionRecord {
    s16 action;
    char pad2[0x16];
};












struct SoundPlayerStateTableView;
/**
 * @behavior Partial view of a sound player exposing the selected sound index at 0x3C and the sound state table at 0x40.
 */
struct SoundPlayerStateTableView {
    char pad0[0x3C];
    s32 selectedSoundIndex;
    char pad3C[0x40 - 0x3C - sizeof(s32)];
    s32 soundStates;
};


struct Shared_PoseContext;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU_X)
#define RW_LOCALIZED_TEXT(fixed, eu_table, eu_x_table, language) ((eu_x_table)[language])
#else
#define RW_LOCALIZED_TEXT(fixed, eu_table, eu_x_table, language) ((eu_table)[language])
#endif
#else
#define RW_LOCALIZED_TEXT(fixed, eu_table, eu_x_table, language) (fixed)
#endif










struct Shared_PoseContext;


struct SliderTransitionView;
/**
 * @behavior Partial view of a slider exposing its transition mode state at offset 0x58.
 */
struct SliderTransitionView {
    char pad0[0x58];
    s32 modeState;
};

struct PlayerWeaponStateView;
typedef struct PlayerWeaponStateView PlayerWeaponStateView;

struct SettingsE;
typedef struct SettingsE SettingsE;






struct Owner;
struct NavigationTrack;
/**
 * @behavior Owner transform record with position, track pointer, scale, orientation quaternion, heading and a transform matrix.
 */
struct Owner {
    char pad0[8];
    CVector3 position;
    char pad14[4];
    union {
        char *track;
        struct NavigationTrack *navigationTrack;
    };
    char pad1C[0x34];
    CVector3 scale;
    CQuatern orientation;
    f32 heading;
    char pad70[4];
    struct CMatrix4 transform;
};

struct CompactOptionsPageView;
typedef struct CompactOptionsPageView CompactOptionsPageView;

struct EffectSpawnModeView;
typedef struct EffectSpawnModeView EffectSpawnModeView;



#endif
