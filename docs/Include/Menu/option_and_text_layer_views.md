<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_item_views.md) | [Up](../../Home.md) | [Next](option_layouts.md)

# option_and_text_layer_views

Source: `Include/Menu/option_and_text_layer_views.h`

## Data

### struct MenuValueStepView

```c
struct MenuValueStepView
```

Partial view of a menu whose flag word sits at offset 0x20.

Behavior:

- Lets Menu_StepValue read the menu flags that decide how a value steps.

### struct MenuOption

```c
struct MenuOption
```

A menu option with its flags at offset 8 and its resource id at 0x14.

Behavior:

- Gives option screens the flags and the resource shown for one option.

### struct MenuOptionFade

```c
struct MenuOptionFade
```

The fade state of a menu option with its fade level, alpha and highlight flag.

Behavior:

- Tells the drawing code how faded and how highlighted an option is this frame.

### struct TextLayerMetrics

```c
struct TextLayerMetrics
```

The measured size of one text layer entry.

Behavior:

- Reports the entry index, width and height that text layout measured for a layer.

### struct ParamsPakAllocateMenu

```c
struct ParamsPakAllocateMenu
```

The parameter block of the pak menu allocator, with four values after offset 0x14.

Behavior:

- Passes the four values that size and place a pak menu when it is allocated.

### struct MenuTemplateParameters

```c
struct MenuTemplateParameters
```

The parameter block of a menu template, with four values after offset 0x18.

Behavior:

- Passes the four values that a menu builder reads when it makes a menu from a template.

### struct CMenuFontInfo_t

```c
struct CMenuFontInfo_t
```

Font settings of a menu text style, with its kind, scale, shadow offset and six colour entries.

Behavior:

- Tells the menu text drawing which font kind, size and colours a style uses.

### struct Outer

```c
struct Outer
```

Partial view of an outer menu record whose rules pointer sits at offset 0x14.

Behavior:

- Lets menu code reach the rules object that an outer record wraps.

### struct MenuPreviewSelectionView

```c
struct MenuPreviewSelectionView
```

Partial view of a preview selection with its flag word at offset 8 and character preview state at 0x20.

Behavior:

- Lets the selection code test the flag bits of a preview and reach its character preview state.

### struct MenuCallbackListOwner

```c
struct MenuCallbackListOwner
```

Partial view of a menu that owns a callback list whose head node sits at offset 4.

Behavior:

- Lets menu code walk the callbacks registered on a menu from the first node.

### struct ObjectPakDrawMenuCharacter

```c
struct ObjectPakDrawMenuCharacter
```

Partial view of a pak menu object whose character byte sits at offset 0x17.

Behavior:

- Tells the pak menu which character to draw.

### struct MenuCreationParameters

```c
struct MenuCreationParameters
```

The parameter block of menu creation, with a dialog list at offset 0x18 and three values after it.

Behavior:

- Passes the dialog list and values that a menu is created from.

### struct StyledMenuTextEntryView

```c
struct StyledMenuTextEntryView
```

Partial view of a styled text entry with its index and its x and y position.

Behavior:

- Lets menu code place a styled text entry on screen.

### struct TextBoundsData

```c
struct TextBoundsData
```

Partial view of a text object whose measured width, height and position sit from offset 0x29C.

Behavior:

- Reports the bounds of a text object after layout.

### struct TextBoundsFont

```c
struct TextBoundsFont
```

The font cell of a text bounds query, with its kind, width and height.

Behavior:

- Gives the glyph size that text bounds are measured with.

### struct TextBoundsBox

```c
struct TextBoundsBox
```

Partial view of a text box whose width and height sit at offsets 0x24 and 0x28.

Behavior:

- Reports the size of the box that a text bounds query fits text into.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [aiprofile](../Common/aiprofile.md), [runtime_declarations](../Common/runtime_declarations.md), [textlayermetrics](../Common/textlayermetrics.md)
- Related Blobs: none
