<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_ui_providers.md) | [Up](../../Home.md) | [Next](menuselectionmessage.md)

# menulistscreen

Source: `Include/Common/menulistscreen.h`

## Data

### struct StateMenuUpdateScrollingChoiceScreen

```c
struct StateMenuUpdateScrollingChoiceScreen
```

No docblock yet.

Behavior:

- State of a scrolling choice screen, holding its parent menu, list widget, input delay, target value and seen flag.

### struct MenuMenuCreateTitleButtonScreen

```c
struct MenuMenuCreateTitleButtonScreen
```

No docblock yet.

Behavior:

- State of a title button screen, holding its title and button pointers, flicker item, item count and selection.

### struct MenuStepState

```c
struct MenuStepState
```

No docblock yet.

Behavior:

- State of a menu step, holding the menu pointer, a value, the current item, its label and trailing text.

### struct MenuListScreen

```c
struct MenuListScreen
```

No docblock yet.

Behavior:

- List screen state holding two panels, three list widgets, the current selection and the window pointer.

### struct StateMenuSelectPlayerSettingsEntry

```c
struct StateMenuSelectPlayerSettingsEntry
```

No docblock yet.

Behavior:

- State of the player settings entry screen, holding the pointers to its five list and widget objects.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [achieve_advanceresultmodelpreview](../Achieve/achieve_advanceresultmodelpreview.md), [achieve_match_setup](../Achieve/achieve_match_setup.md), [menuselectionmessage](menuselectionmessage.md), [Source/Frontend/game](../../Source/Frontend/game.md), [Source/Frontend/join](../../Source/Frontend/join.md), [Source/Frontend/match](../../Source/Frontend/match.md), [match_options](../../Source/Frontend/match_options.md), [Source/Frontend/results](../../Source/Frontend/results.md), [timed_transition](../../Source/Frontend/timed_transition.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md)
- Related Blobs: none
