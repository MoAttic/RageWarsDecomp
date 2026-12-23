<!-- cakeunbake:generated, do not edit by hand -->

[Prev](archivedata.md) | [Up](../../Home.md) | [Next](frontend_address_symbols.md)

# frontend

Source: `Include/Frontend/frontend.h`

## Data

### struct Pool

```c
struct Pool
```

Resource node pool: word 0 is the free-node count, word 0x11 the frame stamp; the cache record g_resourceRecencyList sits 0xBCC bytes below.

Behavior:

- Tracks how many resource nodes are free and the use counter that stamps recently used nodes, which the resource cache reads when it picks a node to reuse.

### struct FrontendArchiveHandleView

```c
struct FrontendArchiveHandleView
```

Partial view of a frontend object whose only named field is the archive handle at offset 0x2C.

Behavior:

- Lets frontend code read the open archive handle stored in a larger screen object.

### struct FieldRow

```c
struct FieldRow
```

One 12 byte row of a frontend table that leads with a value word.

Behavior:

- Gives frontend code access to the leading value of each row in a field table.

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

- Holds a widget's tree links, resource id, kind, flags, position, size, alpha and value, plus the cell grid fields used by grid widgets, which screen layout and input code read and update.

### struct TextSpriteGlyphKey

```c
struct TextSpriteGlyphKey
```

Partial view of a text sprite whose only named field is the glyph key at offset 0x14.

Behavior:

- Lets the text renderer read the glyph key of a queued sprite.

### struct StateFlags

```c
struct StateFlags
```

A pair of halfwords holding a state value and its flags.

Behavior:

- Carries a state value with its flag bits for frontend screens that test or set them together.

### struct StateFrontendUpdateOptionsPageExit

```c
struct StateFrontendUpdateOptionsPageExit
```

State record of the options page whose menu pointer sits at offset 0 and exit value at offset 0x20.

Behavior:

- Gives the options page update access to its menu and the value that decides how it exits.

### struct ListScreenRecord

```c
struct ListScreenRecord
```

One player slot record of a list screen, 0x96 bytes with the active flag at 0x78 and the controller, character, costume and bot flag after it.

Behavior:

- Describes who occupies a player slot on the roster screens, so they can show the slot's controller, selected character and costume and whether it is a bot.

### struct ProfileWeaponRowEntry

```c
struct ProfileWeaponRowEntry
```

One 28 byte row of the profile weapon table that leads with a value word.

Behavior:

- Gives the profile screen access to the leading value of each weapon row.

### struct FrontendTextureTimerEntry

```c
struct FrontendTextureTimerEntry
```

Use record of one cached menu texture or font, holding its id and whether it is retained.

Behavior:

- Lets the resource cache decide when an unused texture or font can be released.

### struct Label

```c
struct Label
```

Partial view of a label widget whose only named field is the text pointer at offset 0x38.

Behavior:

- Lets frontend code read or replace the string a label widget shows.

### struct RecordFrontendSetPreviewModel

```c
struct RecordFrontendSetPreviewModel
```

Partial view of a preview owner with a count at offset 0 and a model handle at offset 0x34.

Behavior:

- Lets the preview setup read how many previews are present and store the handle of the model it loaded.

### struct Header

```c
struct Header
```

An opaque 204 byte header block.

Behavior:

- Reserves the bytes of a header that frontend code copies or passes around as one unit.

### struct HudStatusShared_MatchRules

```c
struct HudStatusShared_MatchRules
```

The match rule block of the shared settings, holding the time limit, hud visibility, team and squad scores, count rule, squads and markers.

Behavior:

- Tells the hud and results screens which rules the current match runs under and the scores kept for teams and squads.

### struct Pair14

```c
struct Pair14
```

Partial view of a record holding two halfwords at offset 0x14.

Behavior:

- Lets frontend code read the first and second halfword of that pair.

### struct List

```c
struct List
```

Partial view of a list widget that holds its visible size, maximum, cursor, scroll and minimum positions from offset 0x48.

Behavior:

- Gives menu input code the cursor and scroll state of a list, so it can move the selection within its visible window.

### struct Status

```c
struct Status
```

Partial view of a 150 byte player slot status with the active flag at 0x78, the kind at 0x80 and the pending clear flag at 0x91.

Behavior:

- Tells frontend code whether a player slot is active, what kind it is and whether it is waiting to be cleared.

### struct HudStatusShared_Settings

```c
struct HudStatusShared_Settings
```

The shared match settings: flags, selection, hud state, the eight player roster, language, match rules and the human won result.

Behavior:

- Carries the settings chosen on the frontend screens into the match and the outcome back out, and the hud and results screens read it.

## Functions

None.

---

## Related

- Uses: [active](../Common/active.md), [model_preview_transform](../Common/model_preview_transform.md), [small_records](../Common/small_records.md), [types](../types.md)
- Used By: [archive_chunk_images](../Common/archive_chunk_images.md), [label](../Common/label.md), [listnode](../Common/listnode.md), [match_settings](../Common/match_settings.md), [menu_options_and_results](../Common/menu_options_and_results.md), [menu_overlay](../Common/menu_overlay.md), [menu_screen_setup](../Common/menu_screen_setup.md), [menulistscreen](../Common/menulistscreen.md), [name](../Common/name.md), [numberpadscreen](../Common/numberpadscreen.md), [resultsoptionsscreen](../Common/resultsoptionsscreen.md), [runtime_declarations](../Common/runtime_declarations.md), [selectionscreenstate](../Common/selectionscreenstate.md), [widget_tree](../Common/widget_tree.md), [archivedata](archivedata.md), [frontend_address_symbols](frontend_address_symbols.md), [layout](layout.md), [playmodemenu_state](playmodemenu_state.md), [results_player_panels](results_player_panels.md), [frame_sequence](../Menu/frame_sequence.md), [options_types](../Menu/options_types.md), [Source/Ai/player](../../Source/Ai/player.md), [insthdr](../../Source/Engine/Instance/insthdr.md), [control](../../Source/Engine/control.md), [Source/Frontend/player](../../Source/Frontend/player.md), [random](../../Source/Frontend/random.md), [optiontransition](../../Source/Menu/optiontransition.md), [Source/Ui/Smos/menu](../../Source/Ui/Smos/menu.md), [match_reason](../../Source/Ui/Tsmos/Screens/match_reason.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md), [smp_fade](../../Source/Ui/Tsmos/Smp/smp_fade.md), [smp_flicker](../../Source/Ui/Tsmos/Smp/smp_flicker.md), [smp_frameanim](../../Source/Ui/Tsmos/Smp/smp_frameanim.md), [smp_overlay](../../Source/Ui/Tsmos/Smp/smp_overlay.md), [tsmos_updatefrontend](../../Source/Ui/Tsmos/tsmos_updatefrontend.md), [Source/frontend](../../Source/frontend.md)
- Related Blobs: none
