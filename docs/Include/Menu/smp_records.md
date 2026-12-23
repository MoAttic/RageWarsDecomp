<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scroll.md) | [Up](../../Home.md) | [Next](state.md)

# smp_records

Source: `Include/Menu/smp_records.h`

## Data

### struct SmpControlItemView

```c
struct SmpControlItemView
```

Partial view of a control item of an Smp list with its next link, kind and alpha.

Behavior:

- Lets Smp code walk a chain of control items and read how each is drawn.

### struct SmpControlItemListView

```c
struct SmpControlItemListView
```

Partial view of an Smp control list with its first item at offset 8 and its state at 0x54.

Behavior:

- Gives Smp code the head of the control items and the state of the list.

### struct Key

```c
struct Key
```

A 20 byte key label text.

Behavior:

- Holds the text of a button key that the button owner shows as selected.

### struct SmpButtonOwnerView

```c
struct SmpButtonOwnerView
```

Partial view of a button owner whose selected key pointer sits at offset 0x38.

Behavior:

- Tells a button which key its owner has selected.

### struct SmpOverlaySlotsView

```c
struct SmpOverlaySlotsView
```

Partial view of an overlay whose widget node slots start at offset 0x4C.

Behavior:

- Gives Smp overlay code the widget node held in each slot.

### struct Access_s32_5C

```c
struct Access_s32_5C
```

Partial view of a record whose word at offset 0x5C is read.

Behavior:

- Lets Smp code read that one word of the record.

### struct StateBlock

```c
struct StateBlock
```

Partial view of a state block whose flicker pending flag sits at offset 0x84.

Behavior:

- Tells the flicker widget whether a flicker still has to start.

### struct ResourceSmpFlickerCreateFlickerWidget

```c
struct ResourceSmpFlickerCreateFlickerWidget
```

Partial view of a flicker resource with its value byte at offset 0x10 and frame at 0x2C.

Behavior:

- Gives flicker creation the value and frame that it copies into the new widget.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [menu_overlay](../Common/menu_overlay.md), [selectionscreenstate](../Common/selectionscreenstate.md), [scroll](scroll.md)
- Related Blobs: none
