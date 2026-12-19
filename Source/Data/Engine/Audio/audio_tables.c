/**
 * @file audio_tables.c
 * @brief Small retained audio tables of the engine, one block per cartridge version.
 *
 * Each table sits at its own fixed ROM address in the version that holds it, so
 * every definition is placed by its own data section (the linker script names
 * each symbol). A version builds only the blocks gated for it.
 *
 * @note The N64 CPU is big endian. The halfword and word values below are the
 *       values the CPU reads, so 0x800C, 0xBB20 is the word 0x800CBB20.
 * @note Several tables are address words of the sound pool and decode stream.
 *       They are kept as pointer expressions so the linker resolves them.
 */

#if defined(VERSION_US_REV1)
#include "Common/self.h"

/** Pitch ratio curve of the audio engine. Two pool handle addresses, the decode stream record, then three floats. */
unsigned int g_audiopitchratiocurve[6] = {
    (unsigned int)(&g_lastResumedPoolSoundHandle + 1), (unsigned int)(&g_lastResumedPoolSoundHandle + 5), (unsigned int)g_dialogDecodeStreamRecord,
    0x403F0000, 0x3F8BD1C1, 0x3F8BADA9,
};

/** Twelve bytes: four zero bytes, then the text "binaries" with its terminator. */
char s_binariesText[12] = "\000\000\000\000binaries";
#endif

#if defined(VERSION_EU_X)
/** The same twelve bytes as s_binariesText, found at this symbol in the European extended cartridge. */
char g_ControlRestoreactorsnapshotEncodedBytes[12] = "\000\000\000\000binaries";
#endif

#if defined(VERSION_DE)
/** Pitch ratio curve of the audio engine, halfword view, for the German cartridge. */
unsigned short k_GAudiopitchratiocurveEncodedHalfwords[12] = {
    0x800C, 0xBB20, 0x800C, 0xBB30, 0x8010, 0x8060, 0x403F, 0x0000, 0x3442, 0x0010, 0x8C42, 0x0000,
};

/** Three floats of the Raxplayer table: 0.01, 32767.0 and 0.01. */
float k_Raxplayer[3] = {
    0.01f, 32767.0f, 0.01f,
};
#endif

#if defined(VERSION_EU_X)
/** Pitch ratio curve of the audio engine, halfword view, for the European extended cartridge. */
unsigned short k_GAudiopitchratiocurveEncodedHalfwords[12] = {
    0x800C, 0xD0D0, 0x800C, 0xD0E0, 0x8011, 0x2060, 0x403F, 0x0000, 0x3F8B, 0x4141, 0x3F8B, 0x1D14,
};
#endif

#if defined(VERSION_US)
/** Pitch ratio curve of the audio engine, halfword view, for the US cartridge. */
unsigned short k_GAudiopitchratiocurveEncodedHalfwords[12] = {
    0x800C, 0xBA30, 0x800C, 0xBA40, 0x8010, 0x6060, 0x403F, 0x0000, 0x4252, 0x414C, 0x5F42, 0x4F52,
};

#include "data_overlay_layouts.h"

/** Retained head tag words of the navigation constant storage, the text "istHeadT" and a trailing count. */
struct {
    u8 retainedHeadTagWords[12];
} g_navigationConstantStorageRetainedWordsEuEuXUs __attribute__((aligned(4))) = {
    { 0x69, 0x73, 0x74, 0x48, 0x65, 0x61, 0x64, 0x54, 0x00, 0x00, 0xE8, 0x02 }
};
#endif
