<!-- cakeunbake:generated, do not edit by hand -->

[Prev](join_player_names.md) | [Up](../../Home.md) | [Next](node_layouts.md)

# layout

Source: `Include/Frontend/layout.h`

## Data

### struct Layout

```c
struct Layout
```

The 0x2C byte header that widgets start with: tree links, identity, flags, rectangle, draw offset and scale.

Behavior:

- Gives the position and size of a widget on screen, which drawing and hit testing read.

### struct OwnedImage

```c
struct OwnedImage
```

An image the menu owns, with its stream, flags, size, stride, palette and pixel data.

Behavior:

- Describes a decoded menu image so the drawing code can read its pixels and palette, and so its owner can release them.

### struct t_dltext

```c
struct t_dltext
```

A text widget: the layout header, its font and style choices and its string.

Behavior:

- Shows one string in a chosen font, switching to the highlighted font and palette when the widget is selected.

### struct sm_dllistbox

```c
struct sm_dllistbox
```

A list box widget with its cell contents, selection, scroll offsets, header sizes, colours and per column widths and heights.

Behavior:

- Presents a grid of cells with a selection and scrolling, which menu input moves and the drawing code renders.

### struct ImageDescriptor

```c
struct ImageDescriptor
```

Descriptor of an image with its pixel format, size, stride and buffers, in the layout of OwnedImage.

Behavior:

- Tells the image copy routines how to read or write the pixels of one image.

## Functions

None.

---

## Related

- Uses: [format](../Common/format.md), [runtime_declarations](../Common/runtime_declarations.md), [Include/Frontend/frontend](frontend.md), [types](../types.md)
- Used By: [archivedata](archivedata.md), [Source/Frontend/image](../../Source/Frontend/image.md), [node](../../Source/Frontend/node.md), [combine](../../Source/Menu/Gfx/combine.md), [Source/Menu/Gfx/image](../../Source/Menu/Gfx/image.md), [smp](../../Source/Ui/smp.md)
- Related Blobs: none
