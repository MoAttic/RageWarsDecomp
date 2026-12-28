<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scene_switch.md) | [Up](../../Home.md) | [Next](self.md)

# selectionscreenstate

Source: `Include/Common/selectionscreenstate.h`

## Data

### struct SelectionScreenPlayer

```c
struct SelectionScreenPlayer
```

No docblock yet.

Behavior:

- Per-player entry of the selection screen that holds the highlight widget, selection state, current choice and tint timer.

### struct SelectionScreenState

```c
struct SelectionScreenState
```

No docblock yet.

Behavior:

- State of the character selection screen that holds four player entries, header and footer widgets, phase, timer and result.

### struct SlotSelectionLayoutCell

```c
struct SlotSelectionLayoutCell
```

No docblock yet.

Behavior:

- One cell of a slot selection layout that stores a 16-bit resource id.

### struct SlotSelectionLayout

```c
struct SlotSelectionLayout
```

No docblock yet.

Behavior:

- Layout of one slot selection page that holds the kind, cursor, title and three cell and three option ids.

### struct SlotSelectionMenuBlock

```c
struct SlotSelectionMenuBlock
```

No docblock yet.

Behavior:

- The 528-byte menu block at g_profileStatisticsScreen that Frontend_CreateSlotSelectionMenu allocates, with named widget slots, focus and active slot.

## Functions

None.

---

## Related

- Uses: [player_settings](player_settings.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [smp_records](../Menu/smp_records.md), [types](../types.md)
- Used By: [menu_screen_setup](menu_screen_setup.md), [statepair](statepair.md), [character_unlocks](../../Source/Menu/character_unlocks.md), [Source/Ui/Smos/stream](../../Source/Ui/Smos/stream.md)
- Related Blobs: none
