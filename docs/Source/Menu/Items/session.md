<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scene.md) | [Up](../../../Home.md) | [Next](../Level/event.md)

# session

Source: `Source/Menu/Items/session.c`

## Data

None.

## Functions

### Items_ForwardRulesLock

```c
s32 Items_ForwardRulesLock(void *entry, MenuRules *rules);
```

Applies the locked player placement from a rules row.

Behavior:

- Places the player for the round using the lock value of the rules.

Parameters:

- `entry`: menu entry, not used.
- `rules`: rules whose lock value is applied.

Returns: one.

### Items_HandleSessionOptionPage

```c
s32 Items_HandleSessionOptionPage(void *entry, void **menu);
```

Handles entry into the session option page.

Behavior:

- Resets the match controller state when the reset mode is 1, and otherwise clears the actor state of the menu's player.

Parameters:

- `entry`: menu entry, not used.
- `menu`: menu record whose player state is cleared.

Returns: one.

---

## Related

- Uses: [confirming_controller](../../../Include/Ovlgame/confirming_controller.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
