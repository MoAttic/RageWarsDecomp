#include "Ai/weapon_fire_state_table_row.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The final two scripts have the same row order as chargedAlternate
 * and forceMarker. Their targets belong to the earlier image. */
extern u32 g_objectTemplateWords[];
extern u32 g_earlyChargedAlternateMode[];
extern u32 g_earlyApproachSpinPhase[];
extern u32 g_earlyForceMarkerTrigger[];
extern u32 g_earlyInitializeFireCallbacks[];

typedef struct EarlierWeaponTableHeader {
    u32 *base;
    u32 reserved[7];
} EarlierWeaponTableHeader;

typedef struct EarlierAmmoRequirement {
    u16 kind;
    u16 amount;
    u16 resource;
    u16 quantity;
} EarlierAmmoRequirement;

struct {
    f32 releaseSpinRate;
    EarlierWeaponTableHeader chargedAlternate;
    WeaponFireStateTableRow chargedStates[4];
    EarlierWeaponTableHeader forceMarker;
    WeaponFireStateTableRow markerStates[3];
    u32 *initialize;
    u32 reserved;
    EarlierAmmoRequirement requirements[60];
} g_earlyWeaponScriptTail = {
    30.0f,
    { g_objectTemplateWords, { 0 } },
    {
        { 2, 0, g_earlyChargedAlternateMode, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, g_earlyChargedAlternateMode, 0, 20110, 1.0f, 0, 0 },
        { 5, 0, g_earlyApproachSpinPhase, 0, 20100, 1.0f, 3, 0 },
        { -1 }
    },
    { g_objectTemplateWords, { 0 } },
    {
        { 2, 0, g_earlyForceMarkerTrigger, 0, 20100, 1.0f, 0, 0 },
        { 3, 0, g_earlyForceMarkerTrigger, 0, 20110, 1.0f, 0, 0 },
        { -1 }
    },
    g_earlyInitializeFireCallbacks, 0,
    {
        { 1, 100, 1044, 10 },
        { 1, 100, 1069, 20 },
        { 1, 100, 1000, 10 },
        { 1, 100, 1003, 25 },
        { 0, 200, 1009, 1 },
        { 0, 200, 1073, 25 },
        { 0, 200, 7, 1 },
        { 0, 200, 1081, 12 },
        { 0, 200, 1075, 1 },
        { 0, 200, 1079, 1 },
        { 0, 200, 1017, 2 },
        { 1, 100, 1013, 10 },
        { 1, 100, 1046, 5 },
        { 1, 100, 1029, 3 },
        { 1, 100, 1051, 50 },
        { 1, 100, 1025, 10 },
        { 1, 100, 1027, 50 },
        { 2, 75, 1015, 1 },
        { 2, 75, 1061, 1 },
        { 2, 75, 1004, 1 },
        { 2, 75, 1007, 1 },
        { 1, 100, 1019, 10 },
        { 1, 100, 1022, 100 },
        { 1, 100, 1032, 10 },
        { 1, 100, 1074, 50 },
        { 1, 100, 1023, 5 },
        { 1, 100, 1049, 50 },
        { 3, 20, 297, 1 },
        { 4, 20, 1034, 1 },
        { 5, 1, 1036, 1 },
        { 6, 20, 1038, 1 },
        { 1, 100, 1200, 10 },
        { 1, 100, 1201, 25 },
        { 0, 200, 1211, 1 },
        { 0, 200, 1212, 25 },
        { 0, 200, 7, 1 },
        { 0, 200, 1220, 12 },
        { 0, 200, 1217, 1 },
        { 0, 200, 1218, 1 },
        { 0, 200, 1227, 2 },
        { 1, 100, 1221, 10 },
        { 1, 100, 1046, 5 },
        { 1, 100, 1242, 3 },
        { 1, 100, 1245, 50 },
        { 1, 100, 1025, 10 },
        { 1, 100, 1027, 50 },
        { 2, 75, 1225, 1 },
        { 2, 75, 1226, 1 },
        { 2, 75, 1204, 1 },
        { 2, 75, 1007, 1 },
        { 1, 100, 1229, 10 },
        { 1, 100, 1232, 100 },
        { 1, 100, 1248, 10 },
        { 1, 100, 1251, 50 },
        { 1, 100, 1233, 5 },
        { 1, 100, 1235, 50 },
        { 3, 20, 297, 1 },
        { 4, 20, 1034, 1 },
        { 5, 1, 1036, 1 },
        { 6, 20, 1038, 1 },
    }
};
typedef char EarlierWeaponTailSizeCheck[sizeof(g_earlyWeaponScriptTail) == 780 ? 1 : -1];
#endif
