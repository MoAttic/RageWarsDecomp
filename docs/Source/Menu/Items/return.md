<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pools.md) | [Up](../../../Home.md) | [Next](scene.md)

# return

Source: `Source/Menu/Items/return.c`

## Data

None.

## Functions

### Items_CacheIdentifierBand

```c
void Items_CacheIdentifierBand(void);
```

Records the thousand-group of the active actor kind and requests a menu rebuild on return (EU and US rev 1).

Behavior:

- Stores Menu_ClassifyResourceRange(g_activeActorKind) in g_controllerReturnResourceRange and sets g_controllerReturnPending to 1, so that unpausing recreates a menu.

### Items_PrepareMenuReturnUs

```c
void Items_PrepareMenuReturnUs(void);
```

Prepares a return that rebuilds the menu (US build).

Behavior:

- Stores Menu_ClassifyResourceRange(g_activeActorKind) in g_controllerReturnResourceRange and sets g_controllerReturnPending to 1, so that unpausing recreates a menu.

### Items_PrepareControllerReturnEuX

```c
void Items_PrepareControllerReturnEuX(void);
```

Prepares a return that hands control back to the game (EU-X build).

Behavior:

- Stores Menu_ClassifyResourceRange(g_activeActorKind) in g_controllerReturnResourceRange and sets g_controllerReturnPending to 0, so that unpausing restores the controller setup.

### Items_PrepareMenuReturnDe

```c
void Items_PrepareMenuReturnDe(void);
```

Prepares a return that rebuilds the menu (German build).

Behavior:

- Stores Pickup_ClassifyMenuCode(g_activeActorKind) in g_controllerReturnResourceRange and sets g_controllerReturnPending to 1, so that unpausing recreates a menu.

### Items_PrepareControllerReturn

```c
void Items_PrepareControllerReturn(void);
```

Prepares a return from the menu that hands control back to the game (all builds except EU-X).

Behavior:

- Stores Menu_ClassifyResourceRange (Pickup_ClassifyMenuCode in the German build)(g_activeActorKind) in g_controllerReturnResourceRange and sets g_controllerReturnPending to 0, so that unpausing restores the controller setup.

---

## Related

- Uses: [game_and_player_options](../../../Include/Menu/Items/game_and_player_options.md)
- Used By: none
- Related Blobs: none
