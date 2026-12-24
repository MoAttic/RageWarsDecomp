<!-- cakeunbake:generated, do not edit by hand -->

[Prev](manager.md) | [Up](../../Home.md) | [Next](material_tree.md)

# match_settings

Source: `Include/Common/match_settings.h`

## Data

### struct StateFrontendUpdatePlayerCountScreen

```c
struct StateFrontendUpdatePlayerCountScreen
```

State of the player count screen.

Behavior:

- Head of the player count screen state: the slide-out menu, its widgets and the countdown that leads to the next screen.

### struct ResourceBank

```c
struct ResourceBank
```

Table of resource identifiers.

Behavior:

- Bank of twenty 16-bit resource identifiers.

### struct MatchScoreScreen

```c
struct MatchScoreScreen
```

State of the match score screen.

Behavior:

- Match score screen state with its transition values, embedded model preview, player rows and kill, score and ratio text.

## Functions

None.

---

## Related

- Uses: [active](active.md), [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [frontend_dispatchplayercountevent](../Frontend/frontend_dispatchplayercountevent.md)
- Related Blobs: none
