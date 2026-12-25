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


struct Character;
struct Profile;
struct Record;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct TeamInfo;
struct GameplayCamera;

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


struct WeaponActionRecord;
typedef struct WeaponActionRecord WeaponActionRecord;

struct LevelActor;
/** @behavior Older name of LevelActor, kept for code that still spells it. */
typedef struct LevelActor Shared_Actor;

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


struct WeaponActionRecord;
/**
 * @behavior Weapon action record holding a 16-bit action code and padding to 0x18 bytes.
 */
struct WeaponActionRecord {
    s16 action;
    char pad2[0x16];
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

#endif
