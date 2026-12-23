<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_options_and_results.md) | [Up](../../Home.md) | [Next](menu_screen_elements.md)

# menu_overlay

Source: `Include/Common/menu_overlay.h`

## Data

### struct RecordSmpButtonEnsureButtonWrapper

```c
struct RecordSmpButtonEnsureButtonWrapper
```

No docblock yet.

Behavior:

- Record of a button widget being ensured, holding its resource, kind, width and surrounding word fields.

### struct NodeMenuCreateOverlayNode

```c
struct NodeMenuCreateOverlayNode
```

No docblock yet.

Behavior:

- Overlay node created for a menu, holding its tag, kind, alpha, flags, owner view and a value.

### struct MenuOverlayOwnerView

```c
struct MenuOverlayOwnerView
```

No docblock yet.

Behavior:

- Owner of a menu overlay exposing its root overlay node and its current overlay node.

### struct MenuCountedSlotValueArrayView

```c
struct MenuCountedSlotValueArrayView
```

No docblock yet.

Behavior:

- Menu object exposing a slot count at offset 0x48 and the array of slot values that follows at offset 0x5C.

### struct MenuOverlayTargetView

```c
struct MenuOverlayTargetView
```

No docblock yet.

Behavior:

- Menu overlay object exposing its flags at offset 0x12 and its target pointer at offset 0x38.

### struct MenuSlotValueArrayView

```c
struct MenuSlotValueArrayView
```

No docblock yet.

Behavior:

- Menu object exposing the array of slot values that starts at offset 0x5C.

### struct Child

```c
struct Child
```

No docblock yet.

Behavior:

- Child menu object exposing its flags at offset 0x12 and its target pointer at offset 0x34.

### struct MenuObjectSlotArrayView

```c
struct MenuObjectSlotArrayView
```

No docblock yet.

Behavior:

- Menu object exposing the array of widget entries that starts at offset 0x4C.

### struct MenuListTargetView

```c
struct MenuListTargetView
```

No docblock yet.

Behavior:

- Menu list object exposing its flags at offset 0x12 and its target pointer at offset 0x2C.

### struct NodeMenuShowSlotById

```c
struct NodeMenuShowSlotById
```

No docblock yet.

Behavior:

- Overlay slot node identified by a 16-bit id, looked up when a slot is shown by id.

### struct sm_dlmultiuser_t

```c
struct sm_dlmultiuser_t
```

No docblock yet.

Behavior:

- Multi user overlay context with a root pointer, user count, up to four shown slot nodes and their lock flags.

### struct MenuMultiUserOwnerView

```c
struct MenuMultiUserOwnerView
```

No docblock yet.

Behavior:

- Owner of a multi user overlay exposing the multi user context pointer at offset 0x8.

### struct RecordSmpButtonWrapButtonWidget

```c
struct RecordSmpButtonWrapButtonWidget
```

No docblock yet.

Behavior:

- Record of a button widget being wrapped, holding its resource, kind, width and surrounding word fields.

### struct Mixer

```c
struct Mixer
```

No docblock yet.

Behavior:

- Audio mixer menu object with four handler widgets and a muted flag for each of them.

### struct MenuKeyListView

```c
struct MenuKeyListView
```

No docblock yet.

Behavior:

- Menu object holding a list of key entries with an owner pointer, current index and entry count.

### struct MenuTextTargetView

```c
struct MenuTextTargetView
```

No docblock yet.

Behavior:

- Menu text object exposing its flags at offset 0x12 and its target pointer at offset 0x30.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [Include/Frontend/frontend](../Frontend/frontend.md), [smp_records](../Menu/smp_records.md), [types](../types.md)
- Used By: [selectionscreenstate](selectionscreenstate.md), [results_player_panels](../Frontend/results_player_panels.md), [Source/Menu/Event/widget](../../Source/Menu/Event/widget.md)
- Related Blobs: none
