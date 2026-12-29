<!-- cakeunbake:generated, do not edit by hand -->

[Prev](screen.md) | [Up](../../Home.md) | [Next](widget_layouts.md)

# text_render

Source: `Include/Frontend/text_render.h`

## Data

### struct TextWidget

```c
struct TextWidget
```

A text widget: the common tree links, bounds and transform followed by the text styles and string.

Behavior:

- Holds the string, fonts, styles and alignment of a text widget, which the text renderer reads to queue its glyphs.

### struct TextSprite

```c
struct TextSprite
```

One queued glyph, with its resolved position, dimensions and packed colour.

Behavior:

- Records a glyph that is waiting to be drawn, so the text renderer can flush the whole queue at once.

## Functions

None.

---

## Related

- Uses: [widget_tree](../Common/widget_tree.md)
- Used By: [node](../../Source/Frontend/node.md), [Source/Menu/Event/widget](../../Source/Menu/Event/widget.md), [combine](../../Source/Menu/Gfx/combine.md), [Source/Menu/Gfx/image](../../Source/Menu/Gfx/image.md), [N64_Eng](../../Source/Ui/Quag/N64_Eng.md), [Source/Ui/Smos/menu](../../Source/Ui/Smos/menu.md), [smp_button](../../Source/Ui/Tsmos/Smp/smp_button.md), [smp_overlay](../../Source/Ui/Tsmos/Smp/smp_overlay.md), [smp_slider](../../Source/Ui/Tsmos/Smp/smp_slider.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
