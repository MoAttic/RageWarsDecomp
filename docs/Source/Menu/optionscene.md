<!-- cakeunbake:generated, do not edit by hand -->

[Prev](option.md) | [Up](../../Home.md) | [Next](optiontransition.md)

# optionscene

Source: `Source/Menu/optionscene.c`

## Data

None.

## Functions

### Menu_ReleaseOptionsScene

```c
void Menu_ReleaseOptionsScene(void);
```

Tears down the scene behind the options menu.

Behavior:

- Releases the cinema sequence, empties the actor and player pools and unloads the scene resources.

### Menu_SetOptionsSceneSelection

```c
void Menu_SetOptionsSceneSelection(int key);
```

Selects the track shown behind the options menu.

Behavior:

- Sets a fixed camera field of view and aspect, then requests the track for the key and selects it in the world.

Parameters:

- `key`: track key.

### Menu_InitializeOptionsScene

```c
void Menu_InitializeOptionsScene(void);
```

Builds the scene behind the options menu.

Behavior:

- Configures the camera, sets up one actor pool and one player, and selects the options track in the world.

### Menu_ConfigureOptionsCamera

```c
void Menu_ConfigureOptionsCamera(void);
```

Sets the camera used behind the options menu.

Behavior:

- Turns on looping, sets a 45 degree response and sets a fixed viewport.

---

## Related

- Uses: [menu_match_globals](../../Include/Common/menu_match_globals.md)
- Used By: none
- Related Blobs: none
