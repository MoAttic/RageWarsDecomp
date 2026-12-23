#ifndef DATA_SN_LINK_RECORDS_H
#define DATA_SN_LINK_RECORDS_H

#include "data_overlay_sn_records.h"

/**
 * Linker record that marks an offset.
 * @behavior The linker data reads the opcode and the little endian offset of the mark from this record.
 */
typedef struct { u8 opcode; SnLe16 offset; } SnLinkMark;
/**
 * Linker record of an offset with a delta.
 * @behavior The linker data reads the opcode, the offset and the delta byte from this record.
 */
typedef struct { u8 opcode; SnLe16 offset; u8 delta; } SnLinkDelta;
/**
 * Linker record of a source line.
 * @behavior The linker data reads the opcode, the offset and the line number from this record.
 */
typedef struct { u8 opcode; SnLe16 offset; SnLe32 line; } SnLinkLine;
/**
 * Linker record of a source file and line.
 * @behavior The linker data reads the opcode, the offset, the line number and the file from this record.
 */
typedef struct { u8 opcode; SnLe16 offset; SnLe32 line; SnLe16 file; } SnLinkFileLine;
/**
 * Linker record that switches the section.
 * @behavior The linker data reads the opcode and the section number from this record.
 */
typedef struct { u8 opcode; SnLe16 number; } SnLinkSection;
/**
 * Linker record of a run of code.
 * @behavior The linker data reads the opcode and the code length from this record.
 */
typedef struct { u8 opcode; SnLe16 length; } SnLinkCode;

/**
 * Linker record of a relocation.
 * @behavior The linker data reads the opcode, the relocation kind and the offset from this record.
 */
typedef struct { u8 opcode; u8 kind; SnLe16 offset; } SnLinkRelocation;
/**
 * Linker record that names a symbol or section by index.
 * @behavior The linker data reads the opcode and the index from this record.
 */
typedef struct { u8 opcode; SnLe16 index; } SnLinkReference;
/**
 * Linker record of a constant.
 * @behavior The linker data reads the opcode and the little endian value from this record.
 */
typedef struct { u8 opcode; SnLe32 value; } SnLinkConstant;

/**
 * Linker patch of a symbol.
 * @behavior The linker data reads the relocation and the symbol it points at from this record.
 */
typedef struct {
    SnLinkRelocation patch;
    SnLinkReference symbol;
} SnLinkPatch;

/**
 * Linker patch of a section plus an offset.
 * @behavior The linker data reads the relocation, the operation, the section and the addend from this record.
 */
typedef struct {
    SnLinkRelocation patch;
    u8 operation;
    SnLinkReference section;
    SnLinkConstant addend;
} SnLinkSectionOffset;

/**
 * Linker patch of a symbol plus an offset.
 * @behavior The linker data reads the relocation, the operation, the addend and the symbol from this record.
 */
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
