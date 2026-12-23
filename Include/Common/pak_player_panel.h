#ifndef COMMON_PAK_PLAYER_PANEL_H
#define COMMON_PAK_PLAYER_PANEL_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"









struct Triple;






struct LinkedProfileOwnerRecord;
/**
 * @behavior Views a 400 byte profile record that is linked to an owner and exposes its id, kind, slot and place.
 */
struct LinkedProfileOwnerRecord {
    s32 id;
    signed char kind;
    char pad5[7];
    s8 slot; /* 0xC */
    s8 place; /* 0xD */
    char padE[400 - 14];
};




struct PakNameRepeat;
/**
 * @behavior Views a pak panel and exposes its state at offset 0x58 and its phase and timer at offset 0xBA0.
 */
struct PakNameRepeat {
    char pad[0x58];
    int state;
    char pad5C[0xBA0 - 0x5C];
    int phase;
    int timer;
};

struct Triple;









extern int g_pakProfileRequestedPhase;















extern float g_pakPanelPulseUnsignedThreshold;

struct Triple;






extern float g_pakPanelPulsePhaseScale;

struct PakNameRepeat;
typedef struct PakNameRepeat PakNameRepeat;











extern void PAKInterface_LoadAllLinkedProfiles(void);
#endif
