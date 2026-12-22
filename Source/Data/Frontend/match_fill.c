#include "types.h"

/* Between match message dispatch and widget storage. US retains the
 * tail of an SN .eos name and the next record. EU repeats three signed Huffman nodes. */
#if defined(VERSION_US)
char g_matchMessageFill[12] = "eosR\0\0\0\0\0\0\017";
#elif defined(VERSION_EU)
#include "Common/audio_loaddecodedsamples.h"
const DecodeNode g_matchMessageFill[3] = {
    { 0x0800, -54 }, { 139, 140 }, { 0x0800, -58 }
};
#endif
