<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_model_preview.md) | [Up](../../Home.md) | [Next](menu_screen_elements.md)

# menu_options_and_results

Source: `Include/Common/menu_options_and_results.h`

## Data

### struct OptionsCommitContext

```c
struct OptionsCommitContext
```

Widgets and state of the options screen.

Behavior:

- Committing MUST copy each widget selection into the game settings.

### struct CompactOptionsCommitContext

```c
struct CompactOptionsCommitContext
```

Widgets of the compact options screen.

Behavior:

- Committing MUST copy each widget selection into the game settings.

### enum MatchEnd

```c
enum MatchEnd
```

Reason a match ended.

Behavior:

- The results screens MUST report the reason that ended the match.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [options_types](../Menu/options_types.md), [types](../types.md)
- Used By: [archivedata](../Frontend/archivedata.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [match_options](../../Source/Frontend/match_options.md)
- Related Blobs: none
