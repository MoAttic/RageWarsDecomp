#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The embedded fault display selects a label when (reg & mask) == value.
 * These pointers refer to earlier runtime addresses of the diagnostic text. */
struct EarlyRegisterField {
    u32 mask;
    u32 value;
    const char *label;
};

extern const char g_earlyFaultBD[];
extern const char g_earlyFaultIP8[];
extern const char g_earlyFaultIP7[];
extern const char g_earlyFaultIP6[];
extern const char g_earlyFaultIP5[];
extern const char g_earlyFaultIP4[];
extern const char g_earlyFaultIP3[];
extern const char g_earlyFaultIP2[];
extern const char g_earlyFaultIP1[];
extern const char g_earlyFaultInterrupt[];
extern const char g_earlyFaultTlbModification[];
extern const char g_earlyFaultTlbLoad[];
extern const char g_earlyFaultTlbStore[];
extern const char g_earlyFaultAddressLoad[];
extern const char g_earlyFaultAddressStore[];
extern const char g_earlyFaultInstructionBus[];
extern const char g_earlyFaultDataBus[];
extern const char g_earlyFaultSystemCall[];
extern const char g_earlyFaultBreakpoint[];
extern const char g_earlyFaultReservedInstruction[];
extern const char g_earlyFaultCoprocessorUnusable[];
extern const char g_earlyFaultArithmeticOverflow[];
extern const char g_earlyFaultTrap[];
extern const char g_earlyFaultInstructionCoherency[];
extern const char g_earlyFaultFloatingPoint[];
extern const char g_earlyFaultWatchpoint[];
extern const char g_earlyFaultDataCoherency[];
extern const char g_earlyFaultEnd[];
extern const char g_earlyFaultCU3[];
extern const char g_earlyFaultCU2[];
extern const char g_earlyFaultCU1[];
extern const char g_earlyFaultCU0[];
extern const char g_earlyFaultRP[];
extern const char g_earlyFaultFR[];
extern const char g_earlyFaultRE[];
extern const char g_earlyFaultBEV[];
extern const char g_earlyFaultTS[];
extern const char g_earlyFaultSR[];
extern const char g_earlyFaultCH[];
extern const char g_earlyFaultCE[];
extern const char g_earlyFaultDE[];
extern const char g_earlyFaultIM8[];
extern const char g_earlyFaultIM7[];
extern const char g_earlyFaultIM6[];
extern const char g_earlyFaultIM5[];
extern const char g_earlyFaultIM4[];
extern const char g_earlyFaultIM3[];
extern const char g_earlyFaultIM2[];
extern const char g_earlyFaultIM1[];
extern const char g_earlyFaultKX[];
extern const char g_earlyFaultSX[];
extern const char g_earlyFaultUX[];
extern const char g_earlyFaultUSR[];
extern const char g_earlyFaultSUP[];
extern const char g_earlyFaultKER[];
extern const char g_earlyFaultERL[];
extern const char g_earlyFaultEXL[];
extern const char g_earlyFaultIE[];
extern const char g_earlyFaultFS[];
extern const char g_earlyFaultC[];
extern const char g_earlyFaultUnimplementedOperation[];
extern const char g_earlyFaultInvalidOperation[];
extern const char g_earlyFaultDivisionByZero[];
extern const char g_earlyFaultOverflow[];
extern const char g_earlyFaultUnderflow[];
extern const char g_earlyFaultInexactOperation[];
extern const char g_earlyFaultEV[];
extern const char g_earlyFaultEZ[];
extern const char g_earlyFaultEO[];
extern const char g_earlyFaultEU[];
extern const char g_earlyFaultEI[];
extern const char g_earlyFaultFV[];
extern const char g_earlyFaultFZ[];
extern const char g_earlyFaultFO[];
extern const char g_earlyFaultFU[];
extern const char g_earlyFaultFI[];
extern const char g_earlyFaultRN[];
extern const char g_earlyFaultRZ[];
extern const char g_earlyFaultRM[];

const struct {
    u8 glyphs[4][16];
    u8 dollarTop[8];
} g_earlyFaultFontStart = {
    {
        { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* space */
        { 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00, 0x10, 0x38, 0x10, 0x00 }, /* ! */
        { 0x00, 0x6C, 0x6C, 0x24, 0x48, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* quotation mark */
        { 0x00, 0x24, 0x24, 0x24, 0x26, 0x3C, 0x64, 0x24, 0x24, 0x26, 0x3C, 0x64, 0x24, 0x24, 0x24, 0x00 }, /* # */
    },
    { 0, 8, 0x1C, 0x2A, 0x49, 0x48, 0x28, 0x1C },
};

const struct {
    u8 glyphs[5][16];
    u32 header[3];
    struct EarlyRegisterField cause[28];
} g_earlyFaultCauses = {
    {
        { 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x02, 0x04, 0x08, 0x08, 0x10, 0x20, 0x40, 0x7E, 0x00, 0x00 }, /* z */
        { 0x06, 0x08, 0x08, 0x08, 0x08, 0x08, 0x10, 0x30, 0x10, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x06 }, /* { */
        { 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00 }, /* | */
        { 0x30, 0x08, 0x08, 0x08, 0x08, 0x08, 0x04, 0x06, 0x04, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x30 }, /* } */
        { 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* ~ */
    },
    { 2, 0, 0 },
    {
        { 1U << 31, 1U << 31, g_earlyFaultBD },
        { 1U << 15, 1U << 15, g_earlyFaultIP8 },
        { 1U << 14, 1U << 14, g_earlyFaultIP7 },
        { 1U << 13, 1U << 13, g_earlyFaultIP6 },
        { 1U << 12, 1U << 12, g_earlyFaultIP5 },
        { 1U << 11, 1U << 11, g_earlyFaultIP4 },
        { 1U << 10, 1U << 10, g_earlyFaultIP3 },
        { 1U << 9, 1U << 9, g_earlyFaultIP2 },
        { 1U << 8, 1U << 8, g_earlyFaultIP1 },
        { 0x7C, 0U << 2, g_earlyFaultInterrupt },
        { 0x7C, 1U << 2, g_earlyFaultTlbModification },
        { 0x7C, 2U << 2, g_earlyFaultTlbLoad },
        { 0x7C, 3U << 2, g_earlyFaultTlbStore },
        { 0x7C, 4U << 2, g_earlyFaultAddressLoad },
        { 0x7C, 5U << 2, g_earlyFaultAddressStore },
        { 0x7C, 6U << 2, g_earlyFaultInstructionBus },
        { 0x7C, 7U << 2, g_earlyFaultDataBus },
        { 0x7C, 8U << 2, g_earlyFaultSystemCall },
        { 0x7C, 9U << 2, g_earlyFaultBreakpoint },
        { 0x7C, 10U << 2, g_earlyFaultReservedInstruction },
        { 0x7C, 11U << 2, g_earlyFaultCoprocessorUnusable },
        { 0x7C, 12U << 2, g_earlyFaultArithmeticOverflow },
        { 0x7C, 13U << 2, g_earlyFaultTrap },
        { 0x7C, 14U << 2, g_earlyFaultInstructionCoherency },
        { 0x7C, 15U << 2, g_earlyFaultFloatingPoint },
        { 0x7C, 23U << 2, g_earlyFaultWatchpoint },
        { 0x7C, 31U << 2, g_earlyFaultDataCoherency },
        { 0, 0, g_earlyFaultEnd },
    },
};

/* EU X supplies three parts of the register tables from assets. */
#if defined(VERSION_EU)
const u32 g_earlyStatusStart[2] = { 1U << 31, 1U << 31 };
#endif

const struct {
    const char *cu3;
    struct EarlyRegisterField cu2;
} g_earlyStatusHigh = {
    g_earlyFaultCU3,
    { 1U << 30, 1U << 30, g_earlyFaultCU2 },
};

#if defined(VERSION_EU)
const struct {
    struct EarlyRegisterField fields[4];
    u32 reverseEndian[2];
} g_earlyStatusModes = {
    {
        { 1U << 29, 1U << 29, g_earlyFaultCU1 },
        { 1U << 28, 1U << 28, g_earlyFaultCU0 },
        { 1U << 27, 1U << 27, g_earlyFaultRP },
        { 1U << 26, 1U << 26, g_earlyFaultFR },
    },
    { 1U << 25, 1U << 25 },
};
#endif

const struct {
    const char *reverseEndian;
    struct EarlyRegisterField fields[24];
} g_earlyStatusLow = {
    g_earlyFaultRE,
    {
        { 1U << 22, 1U << 22, g_earlyFaultBEV },
        { 1U << 21, 1U << 21, g_earlyFaultTS },
        { 1U << 20, 1U << 20, g_earlyFaultSR },
        { 1U << 18, 1U << 18, g_earlyFaultCH },
        { 1U << 17, 1U << 17, g_earlyFaultCE },
        { 1U << 16, 1U << 16, g_earlyFaultDE },
        { 1U << 15, 1U << 15, g_earlyFaultIM8 },
        { 1U << 14, 1U << 14, g_earlyFaultIM7 },
        { 1U << 13, 1U << 13, g_earlyFaultIM6 },
        { 1U << 12, 1U << 12, g_earlyFaultIM5 },
        { 1U << 11, 1U << 11, g_earlyFaultIM4 },
        { 1U << 10, 1U << 10, g_earlyFaultIM3 },
        { 1U << 9, 1U << 9, g_earlyFaultIM2 },
        { 1U << 8, 1U << 8, g_earlyFaultIM1 },
        { 1U << 7, 1U << 7, g_earlyFaultKX },
        { 1U << 6, 1U << 6, g_earlyFaultSX },
        { 1U << 5, 1U << 5, g_earlyFaultUX },
        { 0x18, 1U << 4, g_earlyFaultUSR },
        { 0x18, 1U << 3, g_earlyFaultSUP },
        { 0x18, 0x0, g_earlyFaultKER },
        { 1U << 2, 1U << 2, g_earlyFaultERL },
        { 1U << 1, 1U << 1, g_earlyFaultEXL },
        { 1U << 0, 1U << 0, g_earlyFaultIE },
        { 0, 0, g_earlyFaultEnd },
    },
};

#if defined(VERSION_EU)
const struct {
    struct EarlyRegisterField flush;
    u32 condition[2];
} g_earlyFpcsrStart = {
    { 1U << 24, 1U << 24, g_earlyFaultFS },
    { 1U << 23, 1U << 23 },
};
#endif

const struct {
    const char *condition;
    struct EarlyRegisterField fields[21];
    u32 padding[2];
} g_earlyFpcsrFields = {
    g_earlyFaultC,
    {
        { 1U << 17, 1U << 17, g_earlyFaultUnimplementedOperation },
        { 1U << 16, 1U << 16, g_earlyFaultInvalidOperation },
        { 1U << 15, 1U << 15, g_earlyFaultDivisionByZero },
        { 1U << 14, 1U << 14, g_earlyFaultOverflow },
        { 1U << 13, 1U << 13, g_earlyFaultUnderflow },
        { 1U << 12, 1U << 12, g_earlyFaultInexactOperation },
        { 1U << 11, 1U << 11, g_earlyFaultEV },
        { 1U << 10, 1U << 10, g_earlyFaultEZ },
        { 1U << 9, 1U << 9, g_earlyFaultEO },
        { 1U << 8, 1U << 8, g_earlyFaultEU },
        { 1U << 7, 1U << 7, g_earlyFaultEI },
        { 1U << 6, 1U << 6, g_earlyFaultFV },
        { 1U << 5, 1U << 5, g_earlyFaultFZ },
        { 1U << 4, 1U << 4, g_earlyFaultFO },
        { 1U << 3, 1U << 3, g_earlyFaultFU },
        { 1U << 2, 1U << 2, g_earlyFaultFI },
        { 0x3, 0x0, g_earlyFaultRN },
        { 0x3, 1, g_earlyFaultRZ },
        { 0x3, 2, g_earlyFaultRP },
        { 0x3, 0x3, g_earlyFaultRM },
        { 0, 0, g_earlyFaultEnd },
    },
    { 0, 0 },
};
#endif
