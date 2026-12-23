<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_model_preview.md) | [Up](../../Home.md) | [Next](menu_overlay.md)

# menu_options_and_results

Source: `Include/Common/menu_options_and_results.h`

## Data

### struct PlayerStatisticsCountView

```c
struct PlayerStatisticsCountView
```

No docblock yet.

Behavior:

- Player statistics record exposing the total deaths and total kills counters.

### struct OptionsCommitContext

```c
struct OptionsCommitContext
```

No docblock yet.

Behavior:

- Widgets and state read when the options menu commits, including the gamma slider and the blood mode, two player screen and resolution lists.

### struct StateFrontendUpdatePlayModeMenu

```c
struct StateFrontendUpdatePlayModeMenu
```

No docblock yet.

Behavior:

- State of the play mode menu, holding its parent menu, option list widget, opening flag, input delay and target value.

### struct TabOptionsCommitContext

```c
struct TabOptionsCommitContext
```

No docblock yet.

Behavior:

- Widgets read when the options tab commits, exposing the gamma slider and the blood mode and resolution lists.

### struct MessageScreen

```c
struct MessageScreen
```

No docblock yet.

Behavior:

- Message screen state with its shown flag, current and next mode, two window pointers and a timer.

### struct CompactOptionsCommitContext

```c
struct CompactOptionsCommitContext
```

No docblock yet.

Behavior:

- Compact set of widgets read when options commit, with the gamma slider, blood mode list, resolution list and a flag word.

### enum MatchEnd

```c
enum MatchEnd
```

No docblock yet.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [options_types](../Menu/options_types.md), [types](../types.md)
- Used By: [archivedata](../Frontend/archivedata.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md)
- Related Blobs: none
