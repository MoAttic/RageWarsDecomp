<!-- cakeunbake:generated, do not edit by hand -->

[Prev](archivedata.md) | [Up](../../Home.md) | [Next](frontend_address_symbols.md)

# frontend

Source: `Include/Frontend/frontend.h`

## Data

### struct sm_font_char

```c
struct sm_font_char
```

Font records contain a four-byte header and 147 eight-byte glyph records.

Behavior:

- Describes one glyph of a font, where its bitmap data sits and its width, height, physical width and baseline offset for text layout.

### struct GlyphBuffer

```c
struct GlyphBuffer
```

A font glyph table: a header word followed by 147 glyph records.

Behavior:

- Holds the glyph records of a loaded font, which text drawing indexes to find each character's size and bitmap offset.

### struct MenuWidget

```c
struct MenuWidget
```

A menu widget node in the sibling and child tree of a frontend screen.

Behavior:

- Holds a widget's tree links, resource id, kind, flags, bounds, scale, four links, default action, handler and the cell grid used by grid widgets, which screen layout and input code read and update.

### struct StateFlags

```c
struct StateFlags
```

A pair of halfwords holding a state value and its flags.

Behavior:

- Carries a state value with its flag bits for frontend screens that test or set them together.

### struct FrontendTextureTimerEntry

```c
struct FrontendTextureTimerEntry
```

Use record of one cached menu texture or font, holding its id and whether it is retained.

Behavior:

- Lets the resource cache decide when an unused texture or font can be released.

## Functions

None.

---

## Related

- Uses: [channel_set](../Common/channel_set.md), [model_preview_transform](../Common/model_preview_transform.md), [small_records](../Common/small_records.md), [types](../types.md)
- Used By: [archive_chunk_images](../Common/archive_chunk_images.md), [label](../Common/label.md), [listnode](../Common/listnode.md), [match_settings](../Common/match_settings.md), [menu_options_and_results](../Common/menu_options_and_results.md), [menu_screen_setup](../Common/menu_screen_setup.md), [menulistscreen](../Common/menulistscreen.md), [name](../Common/name.md), [numberpadscreen](../Common/numberpadscreen.md), [resultsoptionsscreen](../Common/resultsoptionsscreen.md), [runtime_declarations](../Common/runtime_declarations.md), [selectionscreenstate](../Common/selectionscreenstate.md), [widget_tree](../Common/widget_tree.md), [archivedata](archivedata.md), [frontend_address_symbols](frontend_address_symbols.md), [layout](layout.md), [playmodemenu_state](playmodemenu_state.md), [results_player_panels](results_player_panels.md), [options_types](../Menu/options_types.md), [Source/Ai/player](../../Source/Ai/player.md), [insthdr](../../Source/Engine/Instance/insthdr.md), [control](../../Source/Engine/control.md), [Source/Frontend/player](../../Source/Frontend/player.md), [random](../../Source/Frontend/random.md), [Source/Menu/join](../../Source/Menu/join.md), [optiontransition](../../Source/Menu/optiontransition.md), [Source/Ui/Smos/menu](../../Source/Ui/Smos/menu.md), [match_reason](../../Source/Ui/Tsmos/Screens/match_reason.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md), [smp_fade](../../Source/Ui/Tsmos/Smp/smp_fade.md), [smp_flicker](../../Source/Ui/Tsmos/Smp/smp_flicker.md), [smp_frameanim](../../Source/Ui/Tsmos/Smp/smp_frameanim.md), [smp_overlay](../../Source/Ui/Tsmos/Smp/smp_overlay.md), [tsmos_updatefrontend](../../Source/Ui/Tsmos/tsmos_updatefrontend.md), [Source/frontend](../../Source/frontend.md)
- Related Blobs: none
