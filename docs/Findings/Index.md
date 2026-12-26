<!-- cakeunbake:nav:begin -->
[Prev](CollisionPolygonStructLayout.md) | [Up](../Home.md) | [Next](PointerWidthHazards.md)
<!-- cakeunbake:nav:end -->

# Findings Index

Hand authored findings of the reverse engineering work.

## Collision struct layout

- [CollisionPolygonStructLayout](CollisionPolygonStructLayout): `CollisionBuildTriangle` and `Node75` stride and offset divergence under 64 bit pointers.

## Menu motion

- [UiTransitionsSpec](UiTransitionsSpec): entry, exit and rest behaviour of every menu screen.
- [UiTransitionsElements](UiTransitionsElements): element appearance order.
- [UiTransitionsCurves](UiTransitionsCurves): motion curves.
- [UiTransitionsStationary](UiTransitionsStationary): refresh band, flicker, scanlines and pulses.
- [UiTransitionsAlgorithms](UiTransitionsAlgorithms): C code for each motion.

## Pointer width hazards

- [PointerWidthHazards](PointerWidthHazards): the full catalog, with the pattern groups and the entry fields.
- [PointerWidthHazardsNarrowingOne](PointerWidthHazardsNarrowingOne): Integer narrowing of pointers, 26 entries.
- [PointerWidthHazardsNarrowingTwo](PointerWidthHazardsNarrowingTwo): Integer narrowing of pointers, 26 entries.
- [PointerWidthHazardsNarrowingThree](PointerWidthHazardsNarrowingThree): Integer narrowing of pointers, 13 entries.
- [PointerWidthHazardsStrides](PointerWidthHazardsStrides): Fixed strides and record sizes, 25 entries.
- [PointerWidthHazardsDetached](PointerWidthHazardsDetached): Detached globals and aliases, 22 entries.
- [PointerWidthHazardsOverlaysOne](PointerWidthHazardsOverlaysOne): Fixed offsets and padded overlay views, 25 entries.
- [PointerWidthHazardsOverlaysTwo](PointerWidthHazardsOverlaysTwo): Fixed offsets and padded overlay views, 29 entries.
- [PointerWidthHazardsOverlaysThree](PointerWidthHazardsOverlaysThree): Fixed offsets and padded overlay views, 25 entries.
- [PointerWidthHazardsOverlaysFour](PointerWidthHazardsOverlaysFour): Fixed offsets and padded overlay views, 27 entries.
- [PointerWidthHazardsOverlaysFive](PointerWidthHazardsOverlaysFive): Fixed offsets and padded overlay views, 21 entries.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
