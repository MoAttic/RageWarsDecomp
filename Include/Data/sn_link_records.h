#ifndef DATA_SN_LINK_RECORDS_H
#define DATA_SN_LINK_RECORDS_H

#include "data_overlay_sn_records.h"

/* Retained object fragments use the SN linker byte order even
 * for records adjacent to big endian code. The section switch and code
 * header can be separated from the payload by a linker boundary. */
typedef struct { u8 opcode; SnLe16 offset; } SnLinkMark;
typedef struct { u8 opcode; SnLe16 offset; u8 delta; } SnLinkDelta;
typedef struct { u8 opcode; SnLe16 offset; SnLe32 line; } SnLinkLine;
typedef struct { u8 opcode; SnLe16 offset; SnLe32 line; SnLe16 file; } SnLinkFileLine;
typedef struct { u8 opcode; SnLe16 number; } SnLinkSection;
typedef struct { u8 opcode; SnLe16 length; } SnLinkCode;

typedef struct { u8 opcode; u8 kind; SnLe16 offset; } SnLinkRelocation;
typedef struct { u8 opcode; SnLe16 index; } SnLinkReference;
typedef struct { u8 opcode; SnLe32 value; } SnLinkConstant;

typedef struct {
    SnLinkRelocation patch;
    SnLinkReference symbol;
} SnLinkPatch;

typedef struct {
    SnLinkRelocation patch;
    u8 operation;
    SnLinkReference section;
    SnLinkConstant addend;
} SnLinkSectionOffset;

typedef struct {
    SnLinkRelocation patch;
    u8 operation;
    SnLinkConstant addend;
    SnLinkReference symbol;
} SnLinkSymbolOffset;

#define SN_LINK_MARK(pos) { 50, SN_LE16(pos) }
#define SN_LINK_DELTA(pos, step) { 52, SN_LE16(pos), step }
#define SN_LINK_LINE(pos, line) { 56, SN_LE16(pos), SN_LE32(line) }
#define SN_LINK_FILE_LINE(pos, line, file) { 58, SN_LE16(pos), SN_LE32(line), SN_LE16(file) }
#define SN_LINK_SECTION(id) { 6, SN_LE16(id) }
#define SN_LINK_CODE(size) { 2, SN_LE16(size) }

#define SN_LINK_RELOCATION(kind, pos) { 10, kind, SN_LE16(pos) }
#define SN_LINK_PATCH(kind, pos, id) { SN_LINK_RELOCATION(kind, pos), { 2, SN_LE16(id) } }
#define SN_LINK_SECTION_OFFSET(kind, pos, section, addend) \
    { SN_LINK_RELOCATION(kind, pos), 44, { 4, SN_LE16(section) }, { 0, SN_LE32(addend) } }
#define SN_LINK_SYMBOL_OFFSET(kind, pos, addend, id) \
    { SN_LINK_RELOCATION(kind, pos), 44, { 0, SN_LE32(addend) }, { 2, SN_LE16(id) } }

#endif
