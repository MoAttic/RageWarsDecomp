/**
 * @file ai_tables.c
 * @brief Small data tables of the AI code, one block per cartridge version.
 *
 * Each table sits at its own fixed ROM address in the version that holds it, so
 * every definition is placed by its own data section (the linker script names
 * each symbol). A version builds only the blocks gated for it.
 *
 * @note The N64 CPU is big endian. Word and float values below are the values the
 *       CPU reads, so 0x0B000000 is stored in the ROM as the bytes 0B 00 00 00.
 * @note The record tables are kept as anonymous structs because the original
 *       field names are not known. Their sizes and offsets are fixed by the layout.
 */

#if defined(VERSION_US_REV1)
/** Three floats of the find data table: 1.024, -1.024 and 2.0. */
float g_FindData[3] = {
    1.024f, -1.024f, 2.0f,
};
#endif

#if defined(VERSION_US)
/** One word of scaled target pitch data. The value 0x0B000000 is the word the CPU reads. */
unsigned int k_ScaledUpdatetargetpitchData[1] = {
    0x0B000000,
};
#endif

#if defined(VERSION_US)
#include "Ai/Weapon/weapon.h"
typedef struct { f32 x, y, z; } Position;
struct TravelTarget { u8 pad0[0x34]; Position pos; f32 height; u8 pad44[0x1A]; u8 duration; };
typedef struct PlayerModelDefinition {
    u8 header[0x18];
    s32 startHealth;
    u8 body[0xE0];
    CVector3 spawnPosition;
} PlayerModelDefinition;

/** Sixteen floats of the decode data table. */
float k_DecodeData[16] = {
    1.7280002f, 2.7648f, 20.736f, 1.0368001f, 0.0f, 0.0f,
    0.0f, 2.88f, 21.599998f, 1.08f, 1.7280002f, 12.960001f,
    0.64800006f, 0.0f, 0.0f, 0.0f,
};
#endif

#if defined(VERSION_US)
/** Six floats of scene level loading data. */
float k_SceneLoadlevelresourcesData[6] = {
    -132.0f, 64.0f, 64.0f, 24.0f, -12.0f, -48.0f,
};
#endif

#if defined(VERSION_US)
#include "Ai/weaponai.h"

/** Weapon switch state words of the US cartridge, kept as one 4 byte aligned struct. */
struct {
    f32 targetFacingEaseRate;
    f32 reactionReserveApproachRate;
    f32 aimRates[3];
    s16 weaponAnimationDurationPairs[30];
    s32 handMirrorAxesAndFlags[5];
    f32 weaponRestOffset;
    void * nextTable;
    u32 stateTableHeaderReserved[7];
    s32 state0Id;
    RomCallbackWord state0Enter;
    RomCallbackWord state0Update;
    u32 state0Reserved;
    s32 state0Animation;
    f32 state0Rate;
    s32 state0Threshold;
    u32 state0Flags;
    s32 state1Id;
    RomCallbackWord state1Enter;
    RomCallbackWord state1Update;
    u32 state1Reserved;
    s32 state1Animation;
    f32 state1Rate;
    s32 state1Threshold;
    u32 state1Flags;
    s32 state2Id;
    RomCallbackWord state2Enter;
    RomCallbackWord state2Update;
    u32 state2Reserved;
    s32 state2Animation;
    f32 state2Rate;
    s32 state2Threshold;
    u32 state2Flags;
    s32 state3Id;
    RomCallbackWord state3Enter;
    RomCallbackWord state3Update;
    u32 state3Reserved;
    s32 state3Animation;
    f32 state3Rate;
    s32 state3Threshold;
    u32 state3Flags;
    s32 state4Id;
    RomCallbackWord state4Enter;
    RomCallbackWord state4Update;
    u32 state4Reserved;
    void * state4AnimationList;
    f32 state4Rate;
    s32 state4Threshold;
    u32 state4Flags;
    s32 state5Id;
    RomCallbackWord state5Enter;
    RomCallbackWord state5Update;
    u32 state5Reserved;
    void * state5AnimationList;
    f32 state5Rate;
    s32 state5Threshold;
    u32 state5Flags;
    s32 state6Id;
    RomCallbackWord state6Enter;
    RomCallbackWord state6Update;
    u32 state6Reserved;
    s32 state6Animation;
    f32 state6Rate;
    s32 state6Threshold;
    u32 state6Flags;
    s32 state7Id;
    RomCallbackWord state7Enter;
    RomCallbackWord state7Update;
    u32 state7Reserved;
    s32 state7Animation;
    f32 state7Rate;
    s32 state7Threshold;
    u32 state7Flags;
    void * table8Next;
    u32 table8HeaderReserved[7];
    s32 state9Id;
    RomCallbackWord state9Enter;
    RomCallbackWord state9Update;
    u32 state9Reserved;
    s32 state9Animation;
    f32 state9Rate;
    s32 state9Threshold;
    u32 state9Flags;
    s32 state10Id;
    RomCallbackWord state10Enter;
    RomCallbackWord state10Update;
    u32 state10Reserved;
    s32 state10Animation;
    f32 state10Rate;
    s32 state10Threshold;
    u32 state10Flags;
    s32 state11Id;
    RomCallbackWord state11Enter;
    RomCallbackWord state11Update;
    u32 state11Reserved;
    s32 state11Animation;
    f32 state11Rate;
    s32 state11Threshold;
    u32 state11Flags;
    s32 state12Id;
    RomCallbackWord state12Enter;
    RomCallbackWord state12Update;
    u32 state12Reserved;
    s32 state12Animation;
    f32 state12Rate;
    s32 state12Threshold;
    u32 state12Flags;
    void * table13Next;
    u32 table13HeaderReserved[7];
    s32 state14Id;
    RomCallbackWord state14Enter;
    RomCallbackWord state14Update;
    u32 state14Reserved;
    s32 state14Animation;
    f32 state14Rate;
    s32 state14Threshold;
    u32 state14Flags;
    s32 state15Id;
    RomCallbackWord state15Enter;
    RomCallbackWord state15Update;
    u32 state15Reserved;
    s32 state15Animation;
    f32 state15Rate;
    s32 state15Threshold;
    u32 state15Flags;
    s32 state16Id;
    RomCallbackWord state16Enter;
    RomCallbackWord state16Update;
    u32 state16Reserved;
    s32 state16Animation;
    f32 state16Rate;
    s32 state16Threshold;
    u32 state16Flags;
    s32 state17Id;
    RomCallbackWord state17Enter;
    RomCallbackWord state17Update;
    u32 state17Reserved;
    s32 state17Animation;
    f32 state17Rate;
    s32 state17Threshold;
    u32 state17Flags;
    s32 state18Id;
    RomCallbackWord state18Enter;
    RomCallbackWord state18Update;
    u32 state18Reserved;
    s32 state18Animation;
    f32 state18Rate;
    s32 state18Threshold;
    u32 state18Flags;
} g_weaponSwitchStateWordsUs __attribute__((aligned(4))) = {
    0.349999994f,
    0.00625000009f,
    { 7.53039893e+28f, 0.0f, 1.0f },
    { 20210, 10, 20220, 10, 20230, 10, 20240, 10, -1, 0, 20550, 10, 20551, 10, 20552, 10, 20553, 10, -1, 0, 20510, 10, 20520, 10, 20530, 10, 20540, 10, -1, 0 },
    { 0, 0, 0, 0, 0 },
    -3.0f,
    0,
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    0,
    { 0x0022FEE4 },
    { 0x00232B44 },
    0x0,
    20000,
    1.0f,
    0,
    0x0,
    1,
    { 0x00232DD4 },
    { 0x00230610 },
    0x0,
    20010,
    1.0f,
    2,
    0x0,
    2,
    { 0x00232C48 },
    { 0x00230380 },
    0x0,
    20100,
    1.0f,
    0,
    0x0,
    3,
    { 0 },
    { 0x00230380 },
    0x0,
    20110,
    1.0f,
    0,
    0x0,
    4,
    { 0x00232C68 },
    { 0x00232CCC },
    0x0,
    (void *)((char *)&g_weaponSwitchStateWordsUs + 20),
    1.0f,
    3,
    0x0,
    8,
    { 0x002328B8 },
    { 0x00232384 },
    0x0,
    (void *)((char *)&g_weaponSwitchStateWordsUs + 40),
    1.0f,
    3,
    0x0,
    7,
    { 0 },
    { 0x00230610 },
    0x0,
    20249,
    1.0f,
    3,
    0x0,
    -1,
    { 0 },
    { 0 },
    0x0,
    0,
    0.0f,
    0,
    0x0,
    (void *)&g_weaponFireStateCallbackTable,
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    2,
    { 0 },
    { 0x002307DC },
    0x0,
    20100,
    1.0f,
    0,
    0x0,
    3,
    { 0 },
    { 0x002307DC },
    0x0,
    20110,
    1.0f,
    0,
    0x0,
    5,
    { 0x00232E18 },
    { 0x00232E44 },
    0x0,
    20200,
    1.0f,
    3,
    0x0,
    -1,
    { 0 },
    { 0 },
    0x0,
    0,
    0.0f,
    0,
    0x0,
    (void *)&g_weaponFireStateCallbackTable,
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    4,
    { 0 },
    { 0x00230AE4 },
    0x0,
    20200,
    1.0f,
    3,
    0x0,
    8,
    { 0 },
    { 0x00230AE4 },
    0x0,
    20200,
    1.0f,
    3,
    0x20,
    5,
    { 0 },
    { 0x00232CCC },
    0x0,
    20210,
    1.0f,
    3,
    0x20,
    9,
    { 0 },
    { 0x00232CCC },
    0x0,
    20550,
    1.0f,
    3,
    0x20,
    -1,
    { 0 },
    { 0 },
    0x0,
    0,
    0.0f,
    0,
    0x0,
};
#endif

#if defined(VERSION_EU)
#include "pickup.h"

/** Scene effect lookup words of the European cartridge, kept as one struct of float pairs, index rows and address rows. */
SceneEffectLookupWordsEuEncodedHalfwordsLayout k_SceneEffectLookupWordsEuEncodedHalfwords = {
    { 1.0f, 0.0f },
    { 4, 0, 3, 1, 0, 5, 5, 0, 3, 0, 2, 6, 6, 1, 0, 1, 8, 0, 3, 0, 8, 0, 8, 7, 7, 1, 4, 5, 5, 0, 3, 0, 8, 0, 8, 0, 8, 0, 8, 0, 0, 0, 0, 0, 0 },
    { 1.0f, 0.70710677f, 0.0f, 0.70710677f, 1.0f, 0.0f, 0.0f, 0.70710677f, 0.0f, -0.70710677f, 0.0f, 0.0f, -1.0f, -0.70710677f,
        0.0f, -0.70710677f, -1.0f, 0.0f, 0.0f, -0.70710677f, 0.0f, 0.70710677f },
    { 2163280, 2160352, 2166440, 2153984, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157312, 2163280, 2160352, 2161200, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157936, 2157312, 2163280, 2160352, 2163104, 2153984, 2161200, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 2157312, 2163280, 2160352, 2161200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157312,
        2163280, 2160352, 2153520, 2151312, 2162824, 2153984, 2161200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157312, 2163280,
        2160352, 2153520, 2151312, 2162784, 2153984, 2161200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157312, 2163280, 2160352,
        2153520, 2162744, 2153984, 2161200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157312, 2163280, 2160352, 2162864, 2153984,
        2161200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157312, 2163280, 2160352, 2162904, 2153984, 2161200, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 2158464, 2157312, 2163280, 2160352, 2162904, 2153984, 2161200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 2159304, 2157312, 2163280, 2160352, 2161200, 2162784, 2153984, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2159528, 2157312,
        2163280, 2160352, 2162784, 2153984, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2159716, 2157312, 2163280, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157312, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2157312, 2163280,
        2160352, 2162824, 2153984, 2161200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { (void *)g_navBehaviorCallbackRows[0], (void *)g_navBehaviorCallbackRows[1], (void *)g_navBehaviorCallbackRows[2],
        (void *)g_navBehaviorCallbackRows[3], (void *)g_navBehaviorCallbackRows[4], (void *)g_navBehaviorCallbackRows[5],
        (void *)g_navBehaviorCallbackRows[6], (void *)g_navBehaviorCallbackRows[7], (void *)g_navBehaviorCallbackRows[8],
        (void *)g_navBehaviorCallbackRows[9], (void *)g_navBehaviorCallbackRows[10], (void *)g_navBehaviorCallbackRows[11],
        (void *)g_navBehaviorCallbackRows[12], (void *)g_navBehaviorCallbackRows[13] },
    { 65536.0f, 2.1474836e+09f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 2174940, 2174512, 0, 0 },
    1.0f,
    { 5, 0, 1, 2174336, 2174388, 0, 0 },
    1.0f,
    { 5, 0, 2, 2176780, 2176288, 0, 0 },
    1.0f,
    { 5, 0, 3, 2171900, 2167104, 0, 0 },
    1.0f,
    { 5, 0, 4, 2172016, 2167952, 0, 0 },
    1.0f,
    { 5, 0, 5, 2172228, 2169500, 0, 0 },
    1.0f,
    { 5, 0, 6, 2172948, 2173000, 0, 0 },
    1.0f,
    { 5, 0, 7, 2173228, 2173288, 0, 0 },
    1.0f,
    { 5, 0, 8, 2175436, 2174976, 0, 0 },
    1.0f,
    { 5, 0, 9, 2173936, 2173988, 0, 0 },
    1.0f,
    { 5, 0, 10, 2174128, 2174180, 0, 0 },
    1.0f,
    { 5, 0, 11, 2175488, 2175548, 0, 0 },
    1.0f,
    { 5, 0, 12, 2173536, 2173596, 0, 0 },
    1.0f,
    { 5, 0, 13, 2172432, 2171048, 0, 0 },
    1.0f,
    { 5, 0, -1, 0, 0, 0, 0, 0, 0, 0, 1, 1701, 2, 1702, 4, 1703, 8, 1704, 16, 1705, 32, 1706, 64, 2200, 128, 2200, 256, 2200, 512,
        2200, 1024, 2200, 2048, 2200, 4096, 2200, 8192, 2200, 16384, 2200, 32768, 2200, 65536, 2200, 131072, 2200, 262144, 2200,
        524288, 2200, 1048576, 2200, 2097152, 2200, 4194304, 2200, 8388608, 2200 },
    0x01000000,
    2200,
    0x02000000,
    2200,
    0x04000000,
    2200,
    0x08000000,
    2200,
    0x10000000,
    2200,
    0x20000000,
    2200,
    2.0f,
    2200,
    (void *)&g_tlbMissExceptionVector,
    { 2200, 0, 0, 1, 2200, 0, 0 },
    { 0.01f, 2.1474836e+09f },
    { 65536, 327680, 262144, 786432, 524288, 655360, 131072, 196608 },
    { 3e+01f, 48.0f, 1.3e+02f },
};
#endif

#if defined(VERSION_EU)
#include "Ai/weaponai.h"

/** Player AI health initialisation words of the European cartridge, kept as one 4 byte aligned struct. */
struct {
    f32 targetFacingEaseRate;
    f32 reactionReserveApproachRate;
    f32 aimRates[3];
    s16 weaponAnimationDurationPairs[30];
    s32 handMirrorAxesAndFlags[5];
    f32 weaponRestOffset;
    void * nextTable;
    u32 stateTableHeaderReserved[7];
    s32 state0Id;
    RomCallbackWord state0Enter;
    RomCallbackWord state0Update;
    u32 state0Reserved;
    s32 state0Animation;
    f32 state0Rate;
    s32 state0Threshold;
    u32 state0Flags;
    s32 state1Id;
    RomCallbackWord state1Enter;
    RomCallbackWord state1Update;
    u32 state1Reserved;
    s32 state1Animation;
    f32 state1Rate;
    s32 state1Threshold;
    u32 state1Flags;
    s32 state2Id;
    RomCallbackWord state2Enter;
    RomCallbackWord state2Update;
    u32 state2Reserved;
    s32 state2Animation;
    f32 state2Rate;
    s32 state2Threshold;
    u32 state2Flags;
    s32 state3Id;
    RomCallbackWord state3Enter;
    RomCallbackWord state3Update;
    u32 state3Reserved;
    s32 state3Animation;
    f32 state3Rate;
    s32 state3Threshold;
    u32 state3Flags;
    s32 state4Id;
    RomCallbackWord state4Enter;
    RomCallbackWord state4Update;
    u32 state4Reserved;
    void * state4AnimationList;
    f32 state4Rate;
    s32 state4Threshold;
    u32 state4Flags;
    s32 state5Id;
    RomCallbackWord state5Enter;
    RomCallbackWord state5Update;
    u32 state5Reserved;
    void * state5AnimationList;
    f32 state5Rate;
    s32 state5Threshold;
    u32 state5Flags;
    s32 state6Id;
    RomCallbackWord state6Enter;
    RomCallbackWord state6Update;
    u32 state6Reserved;
    s32 state6Animation;
    f32 state6Rate;
    s32 state6Threshold;
    u32 state6Flags;
    s32 state7Id;
    RomCallbackWord state7Enter;
    RomCallbackWord state7Update;
    u32 state7Reserved;
    s32 state7Animation;
    f32 state7Rate;
    s32 state7Threshold;
    u32 state7Flags;
    void * table8Next;
    u32 table8HeaderReserved[7];
    s32 state9Id;
    RomCallbackWord state9Enter;
    RomCallbackWord state9Update;
    u32 state9Reserved;
    s32 state9Animation;
    f32 state9Rate;
    s32 state9Threshold;
    u32 state9Flags;
    s32 state10Id;
    RomCallbackWord state10Enter;
    RomCallbackWord state10Update;
    u32 state10Reserved;
    s32 state10Animation;
    f32 state10Rate;
    s32 state10Threshold;
    u32 state10Flags;
    s32 state11Id;
    RomCallbackWord state11Enter;
    RomCallbackWord state11Update;
    u32 state11Reserved;
    s32 state11Animation;
    f32 state11Rate;
    s32 state11Threshold;
    u32 state11Flags;
    s32 state12Id;
    RomCallbackWord state12Enter;
    RomCallbackWord state12Update;
    u32 state12Reserved;
    s32 state12Animation;
    f32 state12Rate;
    s32 state12Threshold;
    u32 state12Flags;
    void * table13Next;
    u32 table13HeaderReserved[7];
    s32 state14Id;
    RomCallbackWord state14Enter;
    RomCallbackWord state14Update;
    u32 state14Reserved;
    s32 state14Animation;
    f32 state14Rate;
    s32 state14Threshold;
    u32 state14Flags;
    s32 state15Id;
    RomCallbackWord state15Enter;
    RomCallbackWord state15Update;
    u32 state15Reserved;
    s32 state15Animation;
    f32 state15Rate;
    s32 state15Threshold;
    u32 state15Flags;
    s32 state16Id;
    RomCallbackWord state16Enter;
    RomCallbackWord state16Update;
    u32 state16Reserved;
    s32 state16Animation;
    f32 state16Rate;
    s32 state16Threshold;
    u32 state16Flags;
    s32 state17Id;
    RomCallbackWord state17Enter;
    RomCallbackWord state17Update;
    u32 state17Reserved;
    s32 state17Animation;
    f32 state17Rate;
    s32 state17Threshold;
    u32 state17Flags;
    s32 state18Id;
    RomCallbackWord state18Enter;
    RomCallbackWord state18Update;
    u32 state18Reserved;
    s32 state18Animation;
    f32 state18Rate;
    s32 state18Threshold;
    u32 state18Flags;
} k_PlayeraiInitializeplayerhealthData __attribute__((aligned(4))) = {
    0.349999994f,
    0.00625000009f,
    { 0.166666672f, 1.0f, 1.0f },
    { 20210, 10, 20220, 10, 20230, 10, 20240, 10, -1, 0, 20550, 10, 20551, 10, 20552, 10, 20553, 10, -1, 0, 20510, 10, 20520, 10, 20530, 10, 20540, 10, -1, 0 },
    { 0, 0, 0, 0, 0 },
    -3.0f,
    0,
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    0,
    { 0x00232B44 },
    { 0x00232B74 },
    0x0,
    20000,
    1.0f,
    0,
    0x0,
    1,
    { 0x00232E04 },
    { 0x00230604 },
    0x0,
    20010,
    1.0f,
    2,
    0x0,
    2,
    { 0x00232C78 },
    { 0x00230358 },
    0x0,
    20100,
    1.0f,
    0,
    0x0,
    3,
    { 0 },
    { 0x00230358 },
    0x0,
    20110,
    1.0f,
    0,
    0x0,
    4,
    { 0x00232C98 },
    { 0x00232CFC },
    0x0,
    (void *)((char *)&k_PlayeraiInitializeplayerhealthData + 20),
    1.0f,
    3,
    0x0,
    8,
    { 0x002328B8 },
    { 0x00232470 },
    0x0,
    (void *)((char *)&k_PlayeraiInitializeplayerhealthData + 40),
    1.0f,
    3,
    0x0,
    7,
    { 0 },
    { 0x00230604 },
    0x0,
    20249,
    1.0f,
    3,
    0x0,
    -1,
    { 0 },
    { 0 },
    0x0,
    0,
    0.0f,
    0,
    0x0,
    (void *)&g_weaponFireStateCallbackTable,
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    2,
    { 0 },
    { 0x002307E0 },
    0x0,
    20100,
    1.0f,
    0,
    0x0,
    3,
    { 0 },
    { 0x002307E0 },
    0x0,
    20110,
    1.0f,
    0,
    0x0,
    5,
    { 0x00232E48 },
    { 0x00232E74 },
    0x0,
    20200,
    1.0f,
    3,
    0x0,
    -1,
    { 0 },
    { 0 },
    0x0,
    0,
    0.0f,
    0,
    0x0,
    (void *)&g_weaponFireStateCallbackTable,
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    4,
    { 0 },
    { 0x00230B04 },
    0x0,
    20200,
    1.0f,
    3,
    0x0,
    8,
    { 0 },
    { 0x00230B04 },
    0x0,
    20200,
    1.0f,
    3,
    0x20,
    5,
    { 0 },
    { 0x00232CFC },
    0x0,
    20210,
    1.0f,
    3,
    0x20,
    9,
    { 0 },
    { 0x00232CFC },
    0x0,
    20550,
    1.0f,
    3,
    0x20,
    -1,
    { 0 },
    { 0 },
    0x0,
    0,
    0.0f,
    0,
    0x0,
};
#endif
