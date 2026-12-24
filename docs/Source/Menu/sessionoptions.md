<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player.md) | [Up](../../Home.md) | [Next](sound.md)

# sessionoptions

Source: `Source/Menu/sessionoptions.c`

## Data

None.

## Functions

### Menu_ForwardRulesLock

```c
s32 Menu_ForwardRulesLock(void *unusedContext, MenuRules *menuRules);
```

Menu activate callback that starts the round of the player who owns the menu.

Behavior:

- Calls Player_PlacePlayerForRound, which resets the player and places it at its spawn point.

Parameters:

- `unusedContext`: Not read.
- `menuRules`: The menu block viewed as rules: its word at offset 0x1C, the player, MUST be a valid Player pointer.

Returns: 1, which closes the menu.

### Menu_ForwardRulesLock

```c
s32 Menu_ForwardRulesLock(void *owner, MenuRules *rules);
```

Menu activate callback that starts the round of the player who owns the menu.

Behavior:

- Calls Player_PlacePlayerForRound, which resets the player and places it at its spawn point.

Parameters:

- `owner`: Not read.
- `rules`: The menu block viewed as rules: its word at offset 0x1C, the player, MUST be a valid Player pointer.

Returns: 1, which closes the menu.

### Menu_HandleSessionOptionPage

```c
s32 Menu_HandleSessionOptionPage(void *menuOwner, struct Holder *holder);
```

Menu activate callback that either resets the match or clears the owning player's actor state.

Behavior:

- When g_sessionOptionResetMode is 1 calls Match_ResetMatchControllerState on g_gameSession, otherwise sets the player's actorState to 0.

Parameters:

- `menuOwner`: Not read.
- `holder`: Menu block; its player pointer at offset 0x1C MUST be valid when the reset mode is not 1.

Returns: 1, which closes the menu.

---

## Related

- Uses: [menu_handlesessionoptionpage](../../Include/Ovlgame/menu_handlesessionoptionpage.md)
- Used By: none
- Related Blobs: none
