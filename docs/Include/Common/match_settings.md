<!-- cakeunbake:generated, do not edit by hand -->

[Prev](manager.md) | [Up](../../Home.md) | [Next](material_tree.md)

# match_settings

Source: `Include/Common/match_settings.h`

## Data

### struct MatchTimeSettingView

```c
struct MatchTimeSettingView
```

No docblock yet.

Behavior:

- Match settings view exposing the signed time setting byte at offset 0x24.

### struct MatchResultsRulesView

```c
struct MatchResultsRulesView
```

No docblock yet.

Behavior:

- Match rules view read by the results screen, exposing the time left and the last standing flag.

### struct MatchResultsGameSettingsView

```c
struct MatchResultsGameSettingsView
```

No docblock yet.

Behavior:

- Game settings view used by the results screen, embedding the match time setting and the match rules.

### struct Shared_Rec3

```c
struct Shared_Rec3
```

No docblock yet.

Behavior:

- Per-player record exposing an active flag at offset 0x91 and the player's rank byte.

### struct StateFrontendUpdatePlayerCountScreen

```c
struct StateFrontendUpdatePlayerCountScreen
```

No docblock yet.

Behavior:

- State of the player count screen, holding its parent menu, option list widget, input delay and target value.

### struct ResourceBank

```c
struct ResourceBank
```

No docblock yet.

Behavior:

- Bank of twenty 16-bit resource identifiers.

### struct MatchScoreScreen

```c
struct MatchScoreScreen
```

No docblock yet.

Behavior:

- Match score screen state with its transition values, embedded model preview, player rows and kill, score and ratio text.

### struct PlayerCountSettingsSlotView

```c
struct PlayerCountSettingsSlotView
```

No docblock yet.

Behavior:

- Player count settings slot view exposing the active flag at offset 0x78 and the slot index at offset 0x7F.

## Functions

None.

---

## Related

- Uses: [active](active.md), [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [frontend_dispatchplayercountevent](../Frontend/frontend_dispatchplayercountevent.md)
- Related Blobs: none
