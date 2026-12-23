<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontend_address_symbols.md) | [Up](../../Home.md) | [Next](frontend_drawmodelpreview.md)

# frontend_dispatchplayercountevent

Source: `Include/Frontend/frontend_dispatchplayercountevent.h`

## Data

### struct SettingsScreenState

```c
struct SettingsScreenState
```

The one object g_playerCountScreen points to; the settings screens each read their own fields of it.

Behavior:

- Holds the shared state of the player count and settings screens, the menu head, a text buffer and the counter value, which their event handlers read and change.

## Functions

None.

---

## Related

- Uses: [match_settings](../Common/match_settings.md), [frontend_address_symbols](frontend_address_symbols.md)
- Used By: [playercount](../../Source/Frontend/playercount.md)
- Related Blobs: none
