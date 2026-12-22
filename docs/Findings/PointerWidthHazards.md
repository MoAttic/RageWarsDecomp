<!-- cakeunbake:nav:begin -->
[Prev](Index.md) | [Up](../Home.md) | [Next](PointerWidthHazardsDetached.md)
<!-- cakeunbake:nav:end -->

# Pointer Width Hazards

A native 64 bit build holds a pointer in 8 bytes. The original layout held it in 4. Code that kept the 4 byte assumption reads or writes the wrong bytes.

This catalog holds 239 verified defects in 149 source files. Each entry names the symptom, the C pattern with its exact symbols, the root cause and the correction.

## Pattern groups

### Integer narrowing of pointers

A pointer, handle or address passes through a 32 bit integer type. The upper half is dropped or sign extended.

65 entries on 3 pages:

- [PointerWidthHazardsNarrowingOne](PointerWidthHazardsNarrowingOne): 26 entries. Areas: Ai, Audio, Camera, Engine.
- [PointerWidthHazardsNarrowingTwo](PointerWidthHazardsNarrowingTwo): 26 entries. Areas: Engine, Frontend, Fx, Include.
- [PointerWidthHazardsNarrowingThree](PointerWidthHazardsNarrowingThree): 13 entries. Areas: Include, Menu, Onscrn, Tests, Ui.

### Fixed strides and record sizes

A loop, allocation or sort uses a record size from the 32 bit layout. The native record is larger.

25 entries on 1 pages:

- [PointerWidthHazardsStrides](PointerWidthHazardsStrides): 25 entries. Areas: Ai, Data, Engine, Frontend, Include, Ui.

### Detached globals and aliases

Storage that shared an address range in the old layout is now separate. A reader finds unrelated data.

22 entries on 1 pages:

- [PointerWidthHazardsDetached](PointerWidthHazardsDetached): 22 entries. Areas: Ai, Camera, Engine, Frontend, Fx, Menu, Ovlgame, Tests, Ui.

### Fixed offsets and padded overlay views

A struct view hard codes byte offsets or padding from the 32 bit layout. Native pointer fields shift every member after them.

127 entries on 5 pages:

- [PointerWidthHazardsOverlaysOne](PointerWidthHazardsOverlaysOne): 25 entries. Areas: Achieve, Ai.
- [PointerWidthHazardsOverlaysTwo](PointerWidthHazardsOverlaysTwo): 29 entries. Areas: Ai, Camera.
- [PointerWidthHazardsOverlaysThree](PointerWidthHazardsOverlaysThree): 25 entries. Areas: Camera, Data, Engine.
- [PointerWidthHazardsOverlaysFour](PointerWidthHazardsOverlaysFour): 27 entries. Areas: Frontend, Fx, Include, Menu, Ovlgame.
- [PointerWidthHazardsOverlaysFive](PointerWidthHazardsOverlaysFive): 21 entries. Areas: Ovlgame, Session, Tests, Ui.

## Entry fields

- Line is the line of the defect in the recorded source file.
- Symptom is the observed fault.
- Pattern is the C construct that carries the defect. Identifiers are written in code font.
- Cause is why the construct fails at 64 bit width.
- Fix is the correction that closed the defect.

## Common corrections

- Declare an address as a pointer type, or as `intptr_t` when it must be an integer.
- Index arrays through the typed element, never through a literal byte stride.
- Read a field by its member name, never through a literal byte offset.
- Share one struct definition between the producer and the reader of a record.
- Assert `sizeof` and member offsets of any record that an overlay or fixture mirrors.

## Related

- [Index](Index) lists every finding.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazardsDetached](PointerWidthHazardsDetached.md), [PointerWidthHazardsNarrowingOne](PointerWidthHazardsNarrowingOne.md), [PointerWidthHazardsNarrowingThree](PointerWidthHazardsNarrowingThree.md), [PointerWidthHazardsNarrowingTwo](PointerWidthHazardsNarrowingTwo.md), [PointerWidthHazardsOverlaysFive](PointerWidthHazardsOverlaysFive.md), [PointerWidthHazardsOverlaysFour](PointerWidthHazardsOverlaysFour.md), [PointerWidthHazardsOverlaysOne](PointerWidthHazardsOverlaysOne.md), [PointerWidthHazardsOverlaysThree](PointerWidthHazardsOverlaysThree.md), [PointerWidthHazardsOverlaysTwo](PointerWidthHazardsOverlaysTwo.md), [PointerWidthHazardsStrides](PointerWidthHazardsStrides.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
