<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ovlgame.md) | [Up](../Home.md) | [Next](pickup.md)

# pause

Source: `Source/pause.c`

## Data

None.

## Functions

### Frontend_OpenGameplayFrontend

```c
void Frontend_OpenGameplayFrontend(void);
```

Calls InitFrontendMenus and then SmXlate_SwitchScreen with 1.

Behavior:

- The frontend menus are built for the current version and the first screen is shown.

### Frontend_CreatePauseMenu

```c
s32 Frontend_CreatePauseMenu(MenuWidget *root);
```

Allocates menu state, selects the language-dependent title and enables the appropriate menu item.

Behavior:

- The pause menu opens centered for the screen mode, audio stops, the controller setup is saved and the game clock pauses.

Parameters:

- `root`: Root widget of the pause menu.

Returns: Always 0.

### Frontend_DestroyPauseMenu

```c
s32 Frontend_DestroyPauseMenu(void);
```

Releases the object g_pauseMenuState holds through Cache_FreeMemory, clears g_pauseMenuState, calls Tsmos_SetMenuModelFlag with 2 and Control_RestoreControllerSetup_FrontendDestroypausemenu, and returns zero.

Behavior:

- The pause menu state is freed and the controller setup from before the pause is restored.

Returns: Always 0.

### Frontend_SetPauseMenuInputMode

```c
s32 Frontend_SetPauseMenuInputMode(void);
```

Calls Tsmos_SetMenuModelFlag with 2 and returns zero.

Behavior:

- The menu model flag is set to 2 so the pause menu takes input.

Returns: Always 0.

### Frontend_ReturnPauseEventZero

```c
s32 Frontend_ReturnPauseEventZero(void);
```

Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is either reached through a pointer built at run time or never used.

Behavior:

- A pause event handler that does nothing and reports no result.

Returns: Always 0.

### Frontend_ReturnPauseEventZeroAlt

```c
s32 Frontend_ReturnPauseEventZeroAlt(void);
```

Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is either reached through a pointer built at run time or never used.

Behavior:

- A second pause event handler that does nothing and reports no result.

Returns: Always 0.

---

## Related

- Uses: [game_session](../Include/Common/game_session.md)
- Used By: none
- Related Blobs: none
