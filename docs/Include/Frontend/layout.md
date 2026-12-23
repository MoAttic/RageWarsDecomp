<!-- cakeunbake:generated, do not edit by hand -->

[Prev](join_player_names.md) | [Up](../../Home.md) | [Next](node_layouts.md)

# layout

Source: `Include/Frontend/layout.h`

## Data

### struct GridList

```c
struct GridList
```

Partial view of a grid list widget whose named fields are its column and row counts at offset 0x48.

Behavior:

- Lets menu layout code read how many columns and rows a grid list has.

### struct EntryFrontendSetGridCellValues

```c
struct EntryFrontendSetGridCellValues
```

Partial view of a grid widget with its cell array at offset 0x44 and its width at 0x4B.

Behavior:

- Lets the grid setup write one value into each cell of the grid.

### struct ObjectFrontendDestroyGridList

```c
struct ObjectFrontendDestroyGridList
```

Partial view of a grid list object whose child pointer sits at offset 0x44.

Behavior:

- Lets the destroy path reach the child object that it must release along with the grid list.

### struct Layout

```c
struct Layout
```

The 0x2C byte layout header that every widget starts with, holding its screen rectangle.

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

A text widget that holds a layout header, its font and palette choices for normal and highlighted text, and the string.

Behavior:

- Shows one string in a chosen font, switching to the highlighted font and palette when the widget is selected.

### struct EntryFrontendSetGridDimensionArrays

```c
struct EntryFrontendSetGridDimensionArrays
```

Partial view of a grid widget whose two dimension array values sit at offsets 0x58 and 0x5C.

Behavior:

- Lets the grid setup store the column and row dimension arrays of the grid.

### struct sm_dllistbox

```c
struct sm_dllistbox
```

A list box widget with its layout header, cell contents, selection, scroll offsets, header sizes, colours and per column widths and heights.

Behavior:

- Presents a grid of cells with a selection and scrolling, which menu input moves and the drawing code renders.

### struct ImageDescriptor

```c
struct ImageDescriptor
```

Descriptor of an image with its pixel format, width, pixel data and palette.

Behavior:

- Tells the image copy routines how to read or write the pixels of one image.

## Functions

None.

---

## Related

- Uses: [format](../Common/format.md), [runtime_declarations](../Common/runtime_declarations.md), [Include/Frontend/frontend](frontend.md), [types](../types.md)
- Used By: [archivedata](archivedata.md)
- Related Blobs: none
