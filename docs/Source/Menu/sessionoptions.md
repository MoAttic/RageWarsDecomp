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

Applies the locked player placement from a rules row.

Behavior:

- Places the player for the round using the lock value of the rules.

Parameters:

- `unusedContext`: menu context, not used.
- `menuRules`: rules whose lock value is applied.

Returns: one.

### Menu_ForwardRulesLock

```c
s32 Menu_ForwardRulesLock(void *owner, MenuRules *rules);
```

Applies the locked player placement from a rules row.

Behavior:

- Places the player for the round using the lock value of the rules.

Parameters:

- `owner`: menu owner, not used.
- `rules`: rules whose lock value is applied.

Returns: one.

### Menu_HandleSessionOptionPage

```c
s32 Menu_HandleSessionOptionPage(void *menuOwner, struct Holder *holder);
```

Handles entry into the session option page.

Behavior:

- Resets the match controller state when the reset mode is 1, and otherwise clears the value of the holder's owner.

Parameters:

- `menuOwner`: menu owner, not used.
- `holder`: holder whose owner value is cleared.

Returns: one.

---

## Related

- Uses: [menu_handlesessionoptionpage](../../Include/Ovlgame/menu_handlesessionoptionpage.md)
- Used By: none
- Related Blobs: none
