#include "data_overlay_sn_records.h"
#include "Common/runtime_declarations.h"

/* G_PLAYERNAMEBUFFERPOINTERS.CPP */
#if defined(VERSION_US_REV1)
void *g_playerNameBufferPointers[4] = {
    g_multiplayerNameEntryStates[0].text,
    g_multiplayerNameEntryStates[1].text,
    g_multiplayerNameEntryStates[2].text,
    g_multiplayerNameEntryStates[3].text,
};

char k_DebugMenuRetainedStorageEncodedHalfwords[2] __attribute__((aligned(2))) = "os";
#endif
