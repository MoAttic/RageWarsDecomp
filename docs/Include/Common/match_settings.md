<!-- cakeunbake:generated, do not edit by hand -->

[Prev](manager.md) | [Up](../../Home.md) | [Next](material_tree.md)

# match_settings

Source: `Include/Common/match_settings.h`

## Data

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

## Functions

None.

---

## Related

- Uses: [active](active.md), [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [frontend_dispatchplayercountevent](../Frontend/frontend_dispatchplayercountevent.md)
- Related Blobs: none
