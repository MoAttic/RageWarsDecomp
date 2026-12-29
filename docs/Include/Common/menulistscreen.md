<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_ui_providers.md) | [Up](../../Home.md) | [Next](menuselectionmessage.md)

# menulistscreen

Source: `Include/Common/menulistscreen.h`

## Data

### struct StateMenuUpdateScrollingChoiceScreen

```c
struct StateMenuUpdateScrollingChoiceScreen
```

State of the scrolling choice screen, the record g_unlockGatedListScreen points at.

Behavior:

- The screen update MUST scroll the list and leave for the target screen.

### struct MenuMenuCreateTitleButtonScreen

```c
struct MenuMenuCreateTitleButtonScreen
```

State of the title button screen.

Behavior:

- The screen MUST keep its widgets and choice here.

### struct MenuListScreen

```c
struct MenuListScreen
```

State of the alternate player settings screen, the record g_alternatePlayerSettingsScreen points at.

Behavior:

- Selecting and storing a player MUST go through its list and slider widgets.

### struct StateMenuSelectPlayerSettingsEntry

```c
struct StateMenuSelectPlayerSettingsEntry
```

State of the player settings screen, the record g_playerSettingsScreen points at.

Behavior:

- The screen MUST keep its widgets, current player and pending screen change here.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [achieve_advanceresultmodelpreview](../Achieve/achieve_advanceresultmodelpreview.md), [menuselectionmessage](menuselectionmessage.md), [match_qualifies](../../Source/Achieve/match_qualifies.md), [Source/Achieve/results](../../Source/Achieve/results.md), [playerai](../../Source/Ai/playerai.md), [Source/Engine/scene](../../Source/Engine/scene.md), [achievement](../../Source/Frontend/achievement.md), [Source/Frontend/game](../../Source/Frontend/game.md), [Source/Frontend/join](../../Source/Frontend/join.md), [Source/Frontend/match](../../Source/Frontend/match.md), [match_options](../../Source/Frontend/match_options.md), [Source/Frontend/results](../../Source/Frontend/results.md), [timed_transition](../../Source/Frontend/timed_transition.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md)
- Related Blobs: none
