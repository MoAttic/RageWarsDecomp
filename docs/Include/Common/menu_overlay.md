<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_options_and_results.md) | [Up](../../Home.md) | [Next](menu_screen_elements.md)

# menu_overlay

Source: `Include/Common/menu_overlay.h`

## Data

### struct RecordSmpButtonEnsureButtonWrapper

```c
struct RecordSmpButtonEnsureButtonWrapper
```

Button widget seen while a wrapper is ensured.

Behavior:

- Record of a button widget being ensured, holding its resource, kind, width and surrounding word fields.

### struct NodeMenuCreateOverlayNode

```c
struct NodeMenuCreateOverlayNode
```

Overlay node of a menu.

Behavior:

- Overlay node created for a menu, holding its tag, kind, alpha, flags, owner view and a value.

### struct NodeMenuShowSlotById

```c
struct NodeMenuShowSlotById
```

Overlay slot node looked up by id.

Behavior:

- Overlay slot node identified by a 16-bit id, looked up when a slot is shown by id.

### struct sm_dlmultiuser_t

```c
struct sm_dlmultiuser_t
```

Context of a multi user overlay.

Behavior:

- Multi user overlay context with a root pointer, user count, up to four shown slot nodes and their lock flags.

### struct RecordSmpButtonWrapButtonWidget

```c
struct RecordSmpButtonWrapButtonWidget
```

Button widget seen while it is wrapped.

Behavior:

- Record of a button widget being wrapped, holding its resource, kind, width and surrounding word fields.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [Include/Frontend/frontend](../Frontend/frontend.md), [smp_records](../Menu/smp_records.md), [types](../types.md), [Source/menu](../../Source/menu.md)
- Used By: [selectionscreenstate](selectionscreenstate.md), [results_player_panels](../Frontend/results_player_panels.md), [Source/Menu/Event/widget](../../Source/Menu/Event/widget.md)
- Related Blobs: none
