#ifndef COMMON_SHAREDPLAYER_H
#define COMMON_SHAREDPLAYER_H
struct LevelActor;
#include "types.h"
#include "Cache/cache_allocresourceblock.h"
struct SharedPlayer;
typedef struct SharedPlayer SharedPlayer;
struct Box;
typedef struct Box Box;

#include "Common/vector.h"
#include "Common/small_records.h"
#include "Ai/Player/player_placeplayerforround.h"

struct Box;
/**
 * @behavior Axis-aligned bounding box stored as minimum and maximum corner vectors.
 */
struct Box {
    CVector3 min;
    CVector3 max;
};

struct NavigationNodeOwnerView;
typedef struct NavigationNodeOwnerView NavigationNodeOwnerView;

struct Shared_Input;
typedef struct Shared_Input Shared_Input;

struct MemoryUsageStats;
/**
 * @behavior Single integer counter reporting a memory usage value.
 */
struct MemoryUsageStats {
    int value;
};


struct Settings;
/**
 * @behavior Partial view of the settings block exposing the two option flags at offsets 0x78 and 0x80.
 */
struct Settings {
    char pad0[0x78];
    s32 flag78;
    s32 pad7C;
    s32 flag80;
};

struct Held;
/**
 * @behavior Partial view of a held actor exposing its type byte, flag word at 0x100 and option word at 0x122C.
 */
struct Held {
    u8 type;
    char pad1[0x100 - 0x1];
    s32 flags;
    char pad104[0x122C - 0x104];
    s32 options;
};
typedef struct Held Held;

struct Model;
/**
 * @behavior Partial view of a model definition exposing its class, flag word, eight slot entries and weapon height.
 */
struct Model {
    s32 kind; /* 0x00: definition class */
    char pad4[0x10];
    u32 flags; /* +0x14: Player_UpdateSwimmingState */
    char pad18[0x34];
    s32 slots[8];
    char pad6C[0xF4 - 0x6C];
    f32 height; /* 0xF4: weapon height source */
};

struct Shared_Quad;
/**
 * @behavior Four-word value read either as integer transport words or as quaternion float coefficients.
 */
struct Shared_Quad {
    union { s32 w[4]; f32 f[4]; }; /* Integer transport or quaternion coefficients. */
};

/**
 * @behavior Holds a mount's embedded animation record and its current animation selector.
 */
struct Mount {
    char pad0[0x170];
    char animation[52];
    s8 animationId;
};

struct Rider;
/**
 * @behavior Rider state with facing direction, frame record, throttle, base position and change value.
 */
struct Rider {
    char pad0[0x37];
    s8 direction;
    char pad38[0x1C];
    char frame[16];
    f32 throttle;
    char pad68[0x38];
    CVector3 base;
    char padAC[0x7C];
    f32 change;
};
typedef struct Rider Rider;

struct Shared_Effect;
typedef struct Shared_Effect Shared_Effect;

struct Shared_Slot;
typedef struct Shared_Slot Shared_Slot;

struct Matrix;
typedef struct Matrix Matrix;

struct Profile;
/**
 * @behavior Saved player profile record holding name, progress, unlock and achievement flags, best times and per-slot level bits.
 */
struct Profile {
    union {
        struct {
    u8 name[8];
    s32 time;
    s8 owner;
    s8 player;
    s8 fresh; /* +0xE: cleared once the profile has been shown */
    u8 slot;
    s32 progress; /* +0x10: Player_SetProfileProgress */
    u8 bonus2;
    u8 bonus0;
    u8 bonus1;
    u8 count;
    u8 levelProgress[13]; /* +0x18: completion count for levels 0-10 and bonuses 17-18. */
    u8 rank;
    u8 plays[36]; /* +0x26: per-character match count */
    u8 achievementFlags[0x54 - 0x4A]; /* +0x4A: one bit per achievement */
    u8 kindFlags[0x6C - 0x54]; /* +0x54: one bit per character kind finished with */
    s32 totals[3]; /* +0x6C: initialized alongside statistics */
    u8 resetByte; /* +0x78: explicitly cleared by Player_InitializeProfile */
    u8 unlockFlags[4]; /* +0x79: Player_HasProfileUnlockFlag / Player_SetAchievementFlag2F */
    u8 groupFlags; /* +0x7D: bits 0-2 for the level-count milestones */
    u8 levelFlags[4][5]; /* +0x7E: one bit per level finished, per game mode 1-4 (Achieve_MarkLevelPlayed) */
    char pad92[0x94 - 0x92];
    s32 times[(0x124 - 0x94) / 4]; /* +0x94: best time per level */
    u8 trackFlags; /* +0x124: Achieve_AwardMilestoneCompletion */
    u8 slotLevels[20][5]; /* +0x125: one bit per level, per save slot */
    u8 setting[5];
    char pad18E[0x190 - 0x18E];
        };
        struct { char pad0[0x6C]; s32 wins, kills, deaths; } statistics;
    };
};
typedef struct Profile Profile;

struct Shared_Emitter;
typedef struct Shared_Emitter Shared_Emitter;

struct Matrix;
/**
 * @behavior Sixteen-float transform matrix stored as a flat array.
 */
struct Matrix {
    f32 m[16];
};

struct Controls;
/**
 * @behavior Partial view of a player control record exposing the control mode, team and active flag.
 */
struct Controls {
    char pad0[0x80];
    s8 mode;
    char pad81[0x94 - 0x81];
    u8 team;
    u8 active;
};

struct Shared_Quad;
typedef struct Shared_Quad Shared_Quad;

struct Shared_Emitter;
struct Shared_Model;
/**
 * @behavior Emitter record with a world position, owning model pointer, quaternion rotation and yaw angle.
 */
struct Shared_Emitter {
    char pad0[0x8];
    CVector3 pos;
    struct Shared_Model * model;
    char pad18[0x28];
    f32 reservedFloat;
    char pad44[0x18];
    Shared_Quad rotation;
    f32 yaw;
};

struct Shared_Effect;
/**
 * @behavior Partial view of an effect record exposing its state word at offset 0xB4.
 */
struct Shared_Effect {
    char pad0[0xB4];
    s32 state;
};

struct Record;
/**
 * @behavior Per-player match record exposing character id, frag tag enable, team, difficulty and display fields.
 */
struct Record {
    char pad0[0x80];
    s8 characterId; /* Player_PlacePlayerForRound passes it to Player_GetLevelProgress_MatchGetresulttext */
    char pad81[0x8F - 0x81];
    u8 fragTagEnabled;
    char pad90[0x92 - 0x90];
    u8 team;
    u8 difficulty;
    u8 display;
};

struct View;
typedef struct View View;
/**
 * @behavior Camera view state with key pointer, viewport rectangle, position, plane normal, blend values and colors.
 */
struct View {
    char pad0[0x58];
    u16 *key; /* 0x58 */
    f32 blendOffset; /* 0x5C */
    char pad60[0x128 - 0x60];
    CVector3 position;
    char pad134[0x29C - 0x134];
    f32 viewport[4]; /* 0x29C: width, height, x, y */
    char pad2AC[0x340 - 0x2AC];
    CVector3 normal;
    f32 distance;
    char pad350[0x518 - 0x350];
    s32 lastKey; /* 0x518 */
    f32 blendTime;
    u8 color[4];
    u8 secondaryColor[4];
    f32 blendA;
    f32 previousA;
    f32 blendB;
    f32 previousB;
    char pad538[4];
    u32 blendN;
    u32 previousN;
    char pad544[0x554 - 0x544];
    char menu[16]; /* 0x554 */
    s32 shieldActive;
};

struct Shared_Body;
/**
 * @behavior Partial view of a physics body exposing its kind code and ceiling height.
 */
struct Shared_Body {
    char pad0[0xC];
    s16 kind;
    char padE[0xE6];
    f32 ceiling;
};

struct Shared_Input;
struct Shared_Shadow;
/**
 * @behavior Input record with transport words, a shadow pointer and the held and pressed button masks.
 */
struct Shared_Input {
    s32 word0;
    s32 word4;
    s32 word8;
    s32 wordC;
    struct Shared_Shadow * shadow;
    s32 word14;
    s32 word18;
    s32 word1C;
    s32 word20;
    s32 held;
    s32 pressed;
    s32 reservedWord;
    s32 reservedWord1;
    s32 reservedWord2;
};

struct Shared_Slot;
/**
 * @behavior Powerup slot with an owned flag and an action id where -1 marks the slot free.
 */
struct Shared_Slot {
    s8 owned;
    s8 action; /* Shared_Slot: -1 is free; 3 and 7 are mutually exclusive powerups. */
};

struct Body;
/**
 * @behavior Partial view of a body record exposing its speed value at offset 0x24.
 */
struct Body {
    u8 pad[0x24];
    f32 speed;
};
typedef struct Body Body;
struct Controller;

/**
 * @behavior Player controller state with raw buttons, current weapon, button mask, state code and owning actor.
 */
struct Controller {
    u8 pad0[0xB0];
    s32 rawButtons;
    u8 padB4[0x62E - 0xB4];
    s16 currentWeapon; /* 0x62E: CPlayerLoadSaveData_t m_CurrentWeapon */
    u8 pad630[0x6AC - 0x630];
    u32 buttons; /* 0x6AC: CPlayerContState_t m_dwButtons */
    u8 pad6B0[0x788 - 0x6B0];
    s32 state;
    u8 pad78C[8];
    struct LevelActor *owner;
};
typedef struct Controller Controller;
struct Ctrl;
/**
 * @behavior Partial view of a control record exposing one flag byte at offset 0x8F.
 */
struct Ctrl {
    u8 pad[0x8F];
    u8 flag;
};
typedef struct Ctrl Ctrl;
struct RibbonSegment;

/**
 * @behavior Action-resource physics header carrying the player movement gravity, independent of allocated ribbon segments.
 */
struct PlayerActionPhysics {
    u8 header[8];
    f32 gravity; /* +0x8: vertical acceleration in player movement */
};
struct Mode;
/**
 * @behavior Movement mode record that points to the action physics used by the player.
 */
struct Mode {
    char pad0[8];
    struct PlayerActionPhysics *physics;
    char padC[12];
};
typedef struct Mode Mode;
struct StateInfo;
/**
 * @behavior State table entry with an enter callback, a timer and a state parameter.
 */
struct StateInfo {
    void (*enter)(void *, void *);
    s32 pad4;
    s32 pad8;
    s32 timer;
    s32 parameter;
    s32 pad14;
};
typedef struct StateInfo StateInfo;
struct Body;
/**
 * @behavior Partial view of a character definition exposing the per ammo type maximum counts at offset 0x108.
 */
struct Character {
    char pad0[0x108];
    s32 caps[4]; /* 0x108: per ammo type maximum */
};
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


struct PakStatusProfile;
/**
 * @behavior Controller Pak status profile with four word values, a flag byte and an eight byte name.
 */
struct PakStatusProfile {
    u16 words[4];
    char pad8[0x78];
    u8 flags;
    char pad81[3];
    u8 name[8];
};

struct PlayerDamageFlagsView;
/**
 * @behavior Partial view of a player exposing the damage flag word at offset 0x122C.
 */
struct PlayerDamageFlagsView {
    char pad0[0x122C];
    s32 flags;
};



struct ActorEmitterSource;
/**
 * @behavior Partial view of an actor used as an emitter source exposing its kind byte and flag word.
 */
struct ActorEmitterSource {
    u8 actorKind;
    char pad0[0x100 - 0x0 - sizeof(u8)];
    s32 flags;
};

struct ActorEmitterSource;
typedef struct ActorEmitterSource ActorEmitterSource;


struct AttackBehaviorDefinitionView;
typedef struct AttackBehaviorDefinitionView AttackBehaviorDefinitionView;

struct FragTagProfileFlagView;
typedef struct FragTagProfileFlagView FragTagProfileFlagView;

struct LinkedWorldFlagsView;
typedef struct LinkedWorldFlagsView LinkedWorldFlagsView;

struct LinkedWorldFlagsView;
/**
 * @behavior Partial view of a linked world record exposing its flag word at offset 0x14.
 */
struct LinkedWorldFlagsView {
    char pad0[0x14];
    int flags;
};


struct PakMenuSlot;
/**
 * @behavior Controller Pak menu slot with its controller port and the input flags used for selection.
 */
struct PakMenuSlot {
    char pad0[0x4];
    s8 controllerPort;
    char pad05[0xB0 - 5];
    s32 inputFlags; /* controller input flags used by Controller Pak selection */
};


struct PakMenuSlot;
typedef struct PakMenuSlot PakMenuSlot;

struct NavigationNodeOwnerView;
/**
 * @behavior Partial view of a navigation node owner exposing its active flag at offset 0x294.
 */
struct NavigationNodeOwnerView {
    char pad[0x294];
    s32 active;
};


struct FragTagProfileFlagView;
/**
 * @behavior Partial view of a player profile exposing the frag tag enable byte at offset 0x8F.
 */
struct FragTagProfileFlagView {
    char pad0[0x8F];
    u8 fragTagEnabled;
};

extern float g_particleSimulationTimeScale;




struct AttackBehaviorDefinitionView;




struct Saved;
/**
 * @behavior Saved status record with four word values, a flag, eight bytes and a checksum over the preceding 20 bytes.
 */
struct Saved {
    u16 values[4];
    u8 flag;
    u8 reserved[3];
    u8 bytes[8];
    u32 checksum; /* 0x14: checksum over the preceding 20 bytes. */
};

struct PlayerDamageFlagsView;
typedef struct PlayerDamageFlagsView PlayerDamageFlagsView;


struct PlayerSavedProfileOwner;
struct PakStatusProfile;
/**
 * @behavior Partial view of a player owning a saved Controller Pak status profile pointer at offset 0x5D8.
 */
struct PlayerSavedProfileOwner {
    char pad[0x5D8];
    struct PakStatusProfile *settings;
};


extern int g_pakStartButtonLatched;

struct PakStatusProfile;
typedef struct PakStatusProfile PakStatusProfile;
#endif
