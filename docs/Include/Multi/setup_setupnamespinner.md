<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_slots.md) | [Up](../../Home.md) | [Next](../Ovlgame/menu_handlesessionoptionpage.md)

# setup_setupnamespinner

Source: `Include/Multi/setup_setupnamespinner.h`

## Data

### struct NameSpinnerMenu

```c
struct NameSpinnerMenu
```

The front of a live menu block as the name entry callbacks use it, up to the second opening factor.

Behavior:

- The name editors read the cursor row, entries, player, input and fade of their menu through this record.

### struct PlayerOptionsEntry

```c
struct PlayerOptionsEntry
```

The front of the player options menu block: cursor, placement and entries.

Behavior:

- Opening the menu selects a cursor row and changes the flags of two entries.

### struct NameSpinnerEntry

```c
struct NameSpinnerEntry
```

Name entry state of one player.

Behavior:

- The name entry keeps the cursor value, blink timer, character count and text of the name in this record.

## Functions

None.

---

## Related

- Uses: [aiprofile](../Common/aiprofile.md), [pak_enter_player_options](../Common/pak_enter_player_options.md)
- Used By: none
- Related Blobs: none
