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

Caches the resource range of the active actor kind for the menu return.

Behavior:

- Stores the range and marks the controller return as pending.

### Items_PrepareMenuReturnUs

```c
void Items_PrepareMenuReturnUs(void);
```

Prepares the return from the menu for the North American build.

Behavior:

- Stores the resource range of the active actor kind and marks the controller return as pending.

### Items_PrepareControllerReturnEuX

```c
void Items_PrepareControllerReturnEuX(void);
```

Prepares the controller return for the extended European build.

Behavior:

- Stores the resource range of the active actor kind and marks the controller return as not pending.

### Items_PrepareMenuReturnDe

```c
void Items_PrepareMenuReturnDe(void);
```

Prepares the return from the menu for the German build.

Behavior:

- Stores the menu code of the active actor kind and marks the controller return as pending.

### Items_PrepareControllerReturn

```c
void Items_PrepareControllerReturn(void);
```

Prepares the controller return after the menu closes.

Behavior:

- Stores the resource range of the active actor kind and marks the controller return as not pending.

---

## Related

- Uses: [game_and_player_options](../../../Include/Menu/Items/game_and_player_options.md), [Include/Menu/menu](../../../Include/Menu/menu.md)
- Used By: none
- Related Blobs: none
