<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_item_views.md) | [Up](../../Home.md) | [Next](optioneditstate.md)

# option_and_text_layer_views

Source: `Include/Menu/option_and_text_layer_views.h`

## Data

### struct MenuOption

```c
struct MenuOption
```

A menu entry as the option sprite drawing reads it.

Behavior:

- Gives option screens the flags and the resource shown for one option.

### struct MenuOptionFade

```c
struct MenuOptionFade
```

A live menu block as the option sprite drawing reads its fade.

Behavior:

- Tells the drawing code how faded an option is and records that it was highlighted.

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

A live menu as the source of the four words of a child menu.

Behavior:

- Passes the parent definition, player, controller and extra word to a new menu.

### struct MenuTemplateParameters

```c
struct MenuTemplateParameters
```

A live menu as the source of a menu built from a template.

Behavior:

- Passes the open mode, player, controller and extra word to a new menu.

### struct CMenuFontInfo_t

```c
struct CMenuFontInfo_t
```

Font settings of a menu text style, with its kind, cell size, scale, shadow offset and six colour entries.

Behavior:

- Tells the menu text drawing which font kind, size and colours a style uses.

### struct Outer

```c
struct Outer
```

Partial view of an outer menu record whose rules pointer sits at offset 0x14.

Behavior:

- Lets menu code reach the rules object that an outer record wraps.

### struct MenuCallbackListOwner

```c
struct MenuCallbackListOwner
```

A message list viewed from its second word, the oldest menu.

Behavior:

- Lets menu code walk the menus of a list from the oldest one.

### struct ObjectPakDrawMenuCharacter

```c
struct ObjectPakDrawMenuCharacter
```

A menu entry whose resource word ends in the character it shows.

Behavior:

- Tells the pak menu which character to draw.

### struct MenuCreationParameters

```c
struct MenuCreationParameters
```

A live menu as the source of a menu made from a dialog.

Behavior:

- Passes the dialog, player, controller and extra word that a menu is created from.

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

- Uses: [built_menu](built_menu.md), [types](../types.md)
- Used By: [aiprofile](../Common/aiprofile.md), [runtime_declarations](../Common/runtime_declarations.md), [textlayermetrics](../Common/textlayermetrics.md)
- Related Blobs: none
