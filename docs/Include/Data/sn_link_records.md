<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rom_callback_word.md) | [Up](../../Home.md) | [Next](totals_panels.md)

# sn_link_records

Source: `Include/Data/sn_link_records.h`

## Data

### struct SnLinkMark

```c
struct SnLinkMark
```

Linker record that marks an offset.

Behavior:

- The linker data reads the opcode and the little endian offset of the mark from this record.

### struct SnLinkDelta

```c
struct SnLinkDelta
```

Linker record of an offset with a delta.

Behavior:

- The linker data reads the opcode, the offset and the delta byte from this record.

### struct SnLinkLine

```c
struct SnLinkLine
```

Linker record of a source line.

Behavior:

- The linker data reads the opcode, the offset and the line number from this record.

### struct SnLinkFileLine

```c
struct SnLinkFileLine
```

Linker record of a source file and line.

Behavior:

- The linker data reads the opcode, the offset, the line number and the file from this record.

### struct SnLinkSection

```c
struct SnLinkSection
```

Linker record that switches the section.

Behavior:

- The linker data reads the opcode and the section number from this record.

### struct SnLinkCode

```c
struct SnLinkCode
```

Linker record of a run of code.

Behavior:

- The linker data reads the opcode and the code length from this record.

### struct SnLinkRelocation

```c
struct SnLinkRelocation
```

Linker record of a relocation.

Behavior:

- The linker data reads the opcode, the relocation kind and the offset from this record.

### struct SnLinkReference

```c
struct SnLinkReference
```

Linker record that names a symbol or section by index.

Behavior:

- The linker data reads the opcode and the index from this record.

### struct SnLinkConstant

```c
struct SnLinkConstant
```

Linker record of a constant.

Behavior:

- The linker data reads the opcode and the little endian value from this record.

### struct SnLinkPatch

```c
struct SnLinkPatch
```

Linker patch of a symbol.

Behavior:

- The linker data reads the relocation and the symbol it points at from this record.

### struct SnLinkSectionOffset

```c
struct SnLinkSectionOffset
```

Linker patch of a section plus an offset.

Behavior:

- The linker data reads the relocation, the operation, the section and the addend from this record.

### struct SnLinkSymbolOffset

```c
struct SnLinkSymbolOffset
```

Linker patch of a symbol plus an offset.

Behavior:

- The linker data reads the relocation, the operation, the addend and the symbol from this record.

## Functions

None.

---

## Related

- Uses: [data_overlay_sn_records](../data_overlay_sn_records.md)
- Used By: none
- Related Blobs: none
