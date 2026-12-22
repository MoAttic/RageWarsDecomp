#include "data_overlay_sn_records.h"

#if defined(VERSION_US_REV1)
/* These are SN debug symbols from an earlier link. Their positions and
 * register masks describe that build. The three turret symbols are
 * contiguous in its data section, starting with seven 32 byte modes. */
#define TURRET_SOURCE "C:\\PROJECTS\\DM\\N64\\SOURCE\\AI\\ENEMIES\\TURRETAI.CPP"
#define TURRET_MODES 0x800CD760
#define TURRET_INFO (TURRET_MODES + 7 * 32)
#define TURRET_EFFECTS (TURRET_INFO + 8)

/* Each name occupies exactly its counted bytes, without a terminator.
 * FIRST begins one byte into the value. EQUATE combines the enum tag,
 * its member and the matching end of scope. */
#define SN_LAYOUT_SYMBOL(v, c, t, z, n) \
    struct { SnLe32 value; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size; u8 nameLength; \
        char name[sizeof(n) - 1]; }
#define SN_VALUE_SYMBOL(v, c, t, z, n) \
    { SN_LE32(v), 0x94, SN_LE16(c), SN_LE16(t), SN_LE32(z), sizeof(n) - 1, n }

#define SN_LAYOUT_FIRST(z, n) \
    struct { u8 low[3]; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size; u8 nameLength; \
        char name[sizeof(n) - 1]; }
#define SN_VALUE_FIRST(z, n) \
    { { 0, 0, 0 }, 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(z), sizeof(n) - 1, \
        n }

#define SN_LAYOUT_TAG(v, c, t, z, g, n) \
    struct { SnLe32 value; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size; SnLe16 dimensions; \
        u8 tagLength; char tag[sizeof(g) - 1]; u8 nameLength; char name[sizeof(n) - 1]; \
        }
#define SN_VALUE_TAG(v, c, t, z, g, n) \
    { SN_LE32(v), 0x96, SN_LE16(c), SN_LE16(t), SN_LE32(z), SN_LE16(0), sizeof(g) - 1, g, sizeof(n) - 1, \
        n }

#define SN_LAYOUT_VECTOR(v, c, t, z, d, n) \
    struct { SnLe32 value; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size; SnLe16 dimensions; \
        SnLe32 count; u8 tagLength; u8 nameLength; char name[sizeof(n) - 1]; }
#define SN_VALUE_VECTOR(v, c, t, z, d, n) \
    { SN_LE32(v), 0x96, SN_LE16(c), SN_LE16(t), SN_LE32(z), SN_LE16(1), SN_LE32(d), 0, sizeof(n) - 1, \
        n }

#define SN_LAYOUT_TAG_VECTOR(v, c, t, z, d, g, n) \
    struct { SnLe32 value; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size; SnLe16 dimensions; \
        SnLe32 count; u8 tagLength; char tag[sizeof(g) - 1]; u8 nameLength; char name[sizeof(n) - 1]; \
        }
#define SN_VALUE_TAG_VECTOR(v, c, t, z, d, g, n) \
    { SN_LE32(v), 0x96, SN_LE16(c), SN_LE16(t), SN_LE32(z), SN_LE16(1), SN_LE32(d), sizeof(g) - 1, g, \
        sizeof(n) - 1, n }

#define SN_LAYOUT_MATRIX(v, c, t, z, x, y, n) \
    struct { SnLe32 value; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size; SnLe16 dimensions; \
        SnLe32 rows; SnLe32 columns; u8 tagLength; u8 nameLength; char name[sizeof(n) - 1]; \
        }
#define SN_VALUE_MATRIX(v, c, t, z, x, y, n) \
    { SN_LE32(v), 0x96, SN_LE16(c), SN_LE16(t), SN_LE32(z), SN_LE16(2), SN_LE32(x), SN_LE32(y), 0, \
        sizeof(n) - 1, n }

#define SN_LAYOUT_EQUATE(id, n) \
    struct { SN_LAYOUT_SYMBOL(0, 15, 10, 4, n "equ") begin; SN_LAYOUT_SYMBOL(id, 16, 11, 0, n) value; \
        SN_LAYOUT_TAG(4, 102, 0, 4, n "equ", ".eos") end; }
#define SN_VALUE_EQUATE(id, n) \
    { SN_VALUE_SYMBOL(0, 15, 10, 4, n "equ"), SN_VALUE_SYMBOL(id, 16, 11, 0, n), SN_VALUE_TAG(4, 102, 0, \
        4, n "equ", ".eos") }

#define SN_LAYOUT_FRAME(v, z, m, o, l, f, n) \
    struct { SnLe32 address; u8 kind; SnLe16 stackRegister; SnLe32 frameSize; SnLe16 returnRegister; \
        SnLe32 mask; SnLe32 offset; SnLe32 line; u8 fileLength; char file[sizeof(f) - 1]; u8 nameLength; \
        char name[sizeof(n) - 1]; }
#define SN_VALUE_FRAME(v, z, m, o, l, f, n) \
    { SN_LE32(v), 0x8C, SN_LE16(29), SN_LE32(z), SN_LE16(31), SN_LE32(m), SN_LE32(o), SN_LE32(l), \
        sizeof(f) - 1, f, sizeof(n) - 1, n }

#define SN_LAYOUT_FLOAT_FRAME(v, z, m, o, a, b, l, f, n) \
    struct { SnLe32 address; u8 kind; SnLe16 stackRegister; SnLe32 frameSize; SnLe16 returnRegister; \
        SnLe32 mask; SnLe32 offset; SnLe32 floatMask; SnLe32 floatOffset; SnLe32 line; u8 fileLength; \
        char file[sizeof(f) - 1]; u8 nameLength; char name[sizeof(n) - 1]; }
#define SN_VALUE_FLOAT_FRAME(v, z, m, o, a, b, l, f, n) \
    { SN_LE32(v), 0x9C, SN_LE16(29), SN_LE32(z), SN_LE16(31), SN_LE32(m), SN_LE32(o), SN_LE32(a), \
        SN_LE32(b), SN_LE32(l), sizeof(f) - 1, f, sizeof(n) - 1, n }

#define SN_LAYOUT_MARK(v, k) \
    struct { SnLe32 address; u8 kind; }
#define SN_VALUE_MARK(v, k) \
    { SN_LE32(v), k }

#define SN_LAYOUT_BYTE(v, k, l) \
    struct { SnLe32 address; u8 kind; u8 line; }
#define SN_VALUE_BYTE(v, k, l) \
    { SN_LE32(v), k, l }

#define SN_LAYOUT_SHORT(v, k, l) \
    struct { SnLe32 address; u8 kind; SnLe16 line; }
#define SN_VALUE_SHORT(v, k, l) \
    { SN_LE32(v), k, SN_LE16(l) }

#define SN_LAYOUT_WORD(v, k, l) \
    struct { SnLe32 address; u8 kind; SnLe32 line; }
#define SN_VALUE_WORD(v, k, l) \
    { SN_LE32(v), k, SN_LE32(l) }

#define SN_LAYOUT_FILE(v, l, f) \
    struct { SnLe32 address; u8 kind; SnLe32 line; u8 fileLength; char file[sizeof(f) - 1]; \
        }
#define SN_VALUE_FILE(v, l, f) \
    { SN_LE32(v), 0x88, SN_LE32(l), sizeof(f) - 1, f }

/* Line numbers keep fields unique when different scopes reuse names. */
#define SN_JOIN(a, b) a##b
#define SN_FIELD(line) SN_JOIN(record, line)
#define SN_DECLARE(kind, args) SN_LAYOUT_##kind args SN_FIELD(__LINE__);
#define SN_EMIT(kind, args) SN_VALUE_##kind args,

struct {
#define SN_RECORD SN_DECLARE
#include "Data/Sn/sound_symbols.h"
#undef SN_RECORD
    struct {
        SnLe32 value; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size;
        u8 length; char name[10];
    } partial;
} g_snDebugSymbolRecordsSfxEquates __attribute__((aligned(2))) = {
#define SN_RECORD SN_EMIT
#include "Data/Sn/sound_symbols.h"
#undef SN_RECORD
    { SN_LE32(0), 0x94, SN_LE16(13), SN_LE16(145), SN_LE32(0), 14, "OSErrorHan" },
};
typedef char snDebugSymbolRecordsSfxEquatesSize[(sizeof(g_snDebugSymbolRecordsSfxEquates) == 63470) ? 1 : -1];

struct {
#define SN_RECORD SN_DECLARE
#include "Data/Sn/intelligence_types.h"
#undef SN_RECORD
    struct {
        SnLe32 value; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size;
        SnLe16 dimensions; u8 length; char tag[6];
    } partial;
} g_intelligenceTypeRecords __attribute__((aligned(1))) = {
#define SN_RECORD SN_EMIT
#include "Data/Sn/intelligence_types.h"
#undef SN_RECORD
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(5200), SN_LE16(0), 15, "CDecom" },
};
typedef char intelligenceTypeRecordsSize[(sizeof(g_intelligenceTypeRecords) == 20461) ? 1 : -1];

struct {
#define SN_RECORD SN_DECLARE
#include "Data/Sn/runtime_types.h"
#undef SN_RECORD
    struct {
        SnLe32 value; u8 kind; SnLe16 storage; SnLe16 type; SnLe32 size;
        SnLe16 dimensions; u8 length; char tag[5]; u8 nameLength;
    } partial;
} g_runtimeTypeRecords __attribute__((aligned(4))) = {
#define SN_RECORD SN_EMIT
#include "Data/Sn/runtime_types.h"
#undef SN_RECORD
    { SN_LE32(368), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(368), SN_LE16(0), 5, "CAI_t", 4 },
};
typedef char runtimeTypeRecordsSize[(sizeof(g_runtimeTypeRecords) == 12792) ? 1 : -1];

#endif
