<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game.md) | [Up](../../../Home.md) | [Next](items_preparemenureturneux.md)

# gameover

Source: `Source/Menu/Items/gameover.c`

## Data

None.

## Functions

### Items_ResetGameOverTimer

```c
void Items_ResetGameOverTimer(MenuBuildState *menuContext);
```

Restarts the game over countdown.

Behavior:

- Sets the game over timer to 120 and clears the pending flag bit on the second menu entry.

Parameters:

- `menuContext`: menu state whose second entry is updated.

---

## Related

- Uses: [shared_gameslot](../../../Include/Common/shared_gameslot.md), [built_menu](../../../Include/Menu/built_menu.md)
- Used By: none
- Related Blobs: none
