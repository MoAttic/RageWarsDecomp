#include "types.h"

/* Alignment after the trial catalogue dispatch table. The copies occur
 * in German link data, the EU signed Huffman tree and the EU X video
 * mode table respectively. None is part of the dispatch table. */
#if defined(VERSION_DE)
u32 g_trialCatalogueFill[3] = { 0x00429058, 0x00429060, 0x00429068 };
#elif defined(VERSION_EU)
#include "Common/audio_loaddecodedsamples.h"
const DecodeNode g_trialCatalogueFill[3] = {
    { 0x0800, -40 }, { 0x0800, 42 }, { 132, 133 }
};
#elif defined(VERSION_EU_X)
u32 g_trialCatalogueFill[3] = { 10, 11, 14 };
#endif
