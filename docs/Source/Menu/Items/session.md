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

Puts the player of the menu back into the round when the row is activated (EU build).

Behavior:

- Calls Player_PlacePlayerForRound on that player.

Parameters:

- `entry`: Menu entry; not used.
- `rules`: Menu state viewed as MenuRules; the word at offset 0x1C (rules->locked) is the menu's Player pointer and MUST be valid.

Returns: Always 1.

### Items_HandleSessionOptionPage

```c
s32 Items_HandleSessionOptionPage(void *entry, void **menu);
```

Handles the second choice of the session option page: end the match or clear the player's actor state (EU build).

Behavior:

- When g_sessionOptionResetMode is 1, calls Match_ResetMatchControllerState on g_gameSession. Otherwise sets the player's actorState to 0.

Parameters:

- `entry`: Menu entry; not used.
- `menu`: Menu state as pointer words; menu[7] (offset 0x1C) is the Player and MUST be valid unless g_sessionOptionResetMode is 1.

Returns: Always 1.

---

## Related

- Uses: [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
