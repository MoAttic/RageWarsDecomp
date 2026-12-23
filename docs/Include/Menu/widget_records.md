<!-- cakeunbake:generated, do not edit by hand -->

[Prev](track_types.md) | [Up](../../Home.md) | [Next](Build/definition_data.md)

# widget_records

Source: `Include/Menu/widget_records.h`

## Data

### struct Args

```c
struct Args
```

A block of ten argument words.

Behavior:

- Carries the ten words that a widget creation call passes along.

### struct Header44

```c
struct Header44
```

The 0x2C byte header block that opens a widget.

Behavior:

- Holds the leading words of a widget that numeric widget creation copies from the widget it replaces.

### struct InstanceHdr

```c
struct InstanceHdr
```

The five word instance header of a widget, readable as plain words or as two header words and a position.

Behavior:

- Holds the placement of a widget instance, which creation copies between widgets.

### struct QuadN64EngDrawNumericWidgetChildren

```c
struct QuadN64EngDrawNumericWidgetChildren
```

Four words that the numeric widget draw reads from its children.

Behavior:

- Gives the numeric widget draw the x, y, z and w values of a child.

### struct WidgetFlagsView

```c
struct WidgetFlagsView
```

Partial view of a widget whose alpha byte sits at offset 0x10.

Behavior:

- Lets menu code read the opacity of a widget.

### struct WidgetLabelTextView

```c
struct WidgetLabelTextView
```

Partial view of a label widget whose text pointer sits at offset 0x38.

Behavior:

- Lets menu code read or replace the text a label shows.

### struct ObjRecAt40V1

```c
struct ObjRecAt40V1
```

Partial view of a record whose value word sits at offset 0x40.

Behavior:

- Lets menu code read that value of the record.

## Functions

None.

---

## Related

- Uses: [vector](../Common/vector.md), [types](../types.md)
- Used By: [actorrec](../Common/actorrec.md)
- Related Blobs: none
