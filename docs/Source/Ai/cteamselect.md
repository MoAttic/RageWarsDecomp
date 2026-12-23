<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cbarrel.md) | [Up](../../Home.md) | [Next](earlier_weapon_requirements.md)

# cteamselect

Source: `Include/Ai/cteamselect.h`, `Source/Ai/cteamselect.c`

## Data

### struct ControllerButtonFlagsView

```c
struct ControllerButtonFlagsView
```

The button word of a controller.

Behavior:

- Menus read which buttons are held through this layout.

### struct ControllerAxesView

```c
struct ControllerAxesView
```

The stick position of a controller.

Behavior:

- Menus read how far the stick leans left, right, up or down through this layout.

### struct Object6C

```c
struct Object6C
```

An object with a value word at its sixth slot.

Behavior:

- The team menu reads that value word through this layout.

### struct WeaponMenuPlayer

```c
struct WeaponMenuPlayer
```

A player as the weapon menu sees it, with its camera view.

Behavior:

- The weapon menu draws inside the player's camera view.

### struct ResetTimerStorage

```c
struct ResetTimerStorage
```

The close delay and chosen slot of a menu.

Behavior:

- A menu closes after its close delay, and the chosen slot says what the player picked.

### struct ResetOwnerStorage

```c
struct ResetOwnerStorage
```

The owner of a menu with its controller.

Behavior:

- A menu reads the controller of its owner through this layout.

### struct ResetFlagsStorage

```c
struct ResetFlagsStorage
```

The button flags of a menu owner.

Behavior:

- A menu reads which buttons the owner holds through this layout.

### struct Shared_MenuItemRecord

```c
struct Shared_MenuItemRecord
```

One slot of a wheel menu.

Behavior:

- A wheel slot knows whether it is enabled, where it sits on the wheel and which image it shows.

### struct Shared_MenuItemList

```c
struct Shared_MenuItemList
```

The four slots of a wheel menu with the chosen one.

Behavior:

- A team menu holds four slots, and the selection says which slot the player chose.

### struct CWeapon_t

```c
struct CWeapon_t (typedef CWeapon)
```

No docblock yet.

## Functions

### TeamSelect_DrawWeaponIcons

```c
void TeamSelect_DrawWeaponIcons(CBarrel *menu, Item *items, s32 count, Player *player);
```

Draws the weapon wheel icons at their view positions, highlighting the selected slot and dimming weapons without ammo.

Behavior:

- The weapon wheel shows its icons, with the chosen slot highlighted and empty weapons dimmed.

Parameters:

- `menu`: Weapon wheel with the alpha, selection and glow.
- `items`: Icon items to draw.
- `count`: Number of items.
- `player`: Player whose camera view and ammo are used.

### TeamSelect_DrawWeaponWheel

```c
void TeamSelect_DrawWeaponWheel(CBarrel *menu, s32 unusedView, s32 viewPlayer);
```

Lays out the eight weapon slots of an open wheel, easing each slot's scale toward its target and placing it by its angle, then draws the icons.

Behavior:

- An open weapon wheel spreads its eight slots around the screen, and each slot grows toward its target size.

Parameters:

- `menu`: Weapon wheel to lay out, ignored when closed.
- `unusedView`: View, unused.
- `viewPlayer`: Player the icons are drawn for.

### TeamSelect_GetEightWayStickSlot

```c
s32 TeamSelect_GetEightWayStickSlot(TeamMenuPlayerControllerView *player);
```

Returns which of eight directions the player's stick points in, or -1 inside the dead zone.

Behavior:

- The caller learns which of eight directions the stick points to, or that it rests in the dead zone.

Parameters:

- `player`: Player view with the controller stick axes.

Returns: The direction slot from 0 to 7, or -1.

### TeamSelect_UpdateWeaponWheelInput

```c
void TeamSelect_UpdateWeaponWheelInput(CBarrel *menu, void *player, s32 selectionContext);
```

Runs the weapon wheel input: opens or closes the wheel by the menu button and selects the weapon under the stick.

Behavior:

- The menu button opens and closes the wheel, and the stick picks the weapon in the chosen slot.

Parameters:

- `menu`: Weapon wheel being updated.
- `player`: Player whose controller and weapons are read.
- `selectionContext`: Selection context, unused.

### TeamSelect_UpdateDraftPanel

```c
void TeamSelect_UpdateDraftPanel(CBarrel *wheel, Player *player, s32 selectionContext);
```

Advances a player's weapon wheel one frame: reads the wheel input, then opens, holds and fades the wheel by its mode.

Behavior:

- Each frame the wheel reads the input, and then opens, stays open or fades out as it should.

Parameters:

- `wheel`: Weapon wheel being advanced.
- `player`: Player whose controller and weapons are read.
- `selectionContext`: Selection context passed to the input update.

### TeamSelect_InitWeaponChoices

```c
void TeamSelect_InitWeaponChoices(CBarrel *barrel, s32 buttonAWheel, Player *player);
```

Fills the first eight wheel slots from the weapons the player holds in them, with their info, ammo state and rotation, and selects the current weapon.

Behavior:

- The wheel's first eight slots show the weapons the player holds, with their ammo state.

Parameters:

- `barrel`: Weapon wheel to fill.
- `buttonAWheel`: Button A wheel flag stored in the wheel.
- `player`: Player whose weapon slots are read.

### TeamSelect_ResetWeaponWheel

```c
void TeamSelect_ResetWeaponWheel(CBarrel *menu);
```

Resets the weapon wheel to closed with no cursor and fans its 36 slots apart by the reset step.

Behavior:

- The weapon wheel closes with no cursor and its slots sit folded together, ready to fan out again.

Parameters:

- `menu`: Weapon wheel to reset.

### TeamSelect_DrawWeaponWheelSprites

```c
void TeamSelect_DrawWeaponWheelSprites(s32 menu, s32 unusedView, s32 player);
```

Sets up the sprite mode and texture filter and draws the weapon wheel.

Behavior:

- The weapon wheel appears on screen drawn as sprites with smooth texture filtering.

Parameters:

- `menu`: Address of the weapon wheel.
- `unusedView`: View, unused.
- `player`: Address of the player the wheel is drawn for.

### TeamSelect_EmptyWeaponWheelHook

```c
void TeamSelect_EmptyWeaponWheelHook(void *weaponWheelState);
```

Empty hook that ignores the state address it is given.

Behavior:

- Does nothing, so a wheel step that uses it has no effect.

Parameters:

- `weaponWheelState`: State address, unused.

### TeamSelect_TryCloseWeaponWheel

```c
s32 TeamSelect_TryCloseWeaponWheel(CBarrel *wheel, Player *player);
```

Counts the close delay down and reports whether the wheel may close once the delay has elapsed and the wheel button is released.

Behavior:

- The wheel closes only after a short delay and once the wheel button is released. A nonzero result means it may close.

Parameters:

- `wheel`: Weapon wheel with the close delay.
- `player`: Player whose controller button is read.

Returns: 1 when the wheel may close, otherwise 0.

### CTeamSelect_ComputeDirectedAngleStep

```c
f32 CTeamSelect_ComputeDirectedAngleStep(f32 currentAngle, f32 targetAngle, s32 turnDirection, f32 approachRate);
```

Computes the angle step toward a target angle in a given turn direction, limited to the remaining difference.

Behavior:

- A wheel slot turns toward its target angle in the chosen direction at a limited rate.

Parameters:

- `currentAngle`: Current angle.
- `targetAngle`: Target angle.
- `turnDirection`: Turn direction, positive goes forward.
- `approachRate`: Rate of approach per unit of frame time.

Returns: The angle step to apply this frame.

### Cteamselect_DrawTeamIcons

```c
void Cteamselect_DrawTeamIcons(struct TeamMenu *menu, TeamMenuIconView *items, s32 count, SharedPlayer *player);
```

Draws the four team icons with the selected one highlighted and the select team text.

Behavior:

- The team menu shows four team icons with the chosen one highlighted and a select team label.

Parameters:

- `menu`: Team menu with the cursor and opening amount.
- `items`: Icon items to draw.
- `count`: Number of items.
- `player`: Player whose view is used.

### Cteamselect_GetFourWayStickSlot

```c
s32 Cteamselect_GetFourWayStickSlot(void *object);
```

Returns the cardinal team menu slot of the stick, or -1 inside the dead zone or on a diagonal.

Behavior:

- The caller learns which of four directions the stick points to, or that it rests in the dead zone or points diagonally.

Parameters:

- `object`: Player with the stick input.

Returns: The slot from 0 to 3, or -1.

### Cteamselect_UpdateTeamWheel

```c
void Cteamselect_UpdateTeamWheel(TeamMenu *menu, SharedPlayer *player, void *selectionContext);
```

Runs a player's team selection menu each frame: opens it for a player without a team, tracks the stick, confirms the choice, announces it and closes the menu.

Behavior:

- A player without a team sees the team menu open and can pick a team with the stick.

Parameters:

- `menu`: Team menu being updated.
- `player`: Player whose team is chosen.
- `selectionContext`: Selection context, unused.

### TeamSelect_ResetTeamWheel

```c
void TeamSelect_ResetTeamWheel(TeamMenu *menu);
```

Resets the team menu to closed with no cursor or hover and fans its four slots apart by the reset step.

Behavior:

- The team menu closes with no cursor and its four slots sit folded together.

Parameters:

- `menu`: Team menu to reset.

### TeamSelect_DrawTeamWheelSprites

```c
void TeamSelect_DrawTeamWheelSprites(s32 menu, s32 viewContext, s32 player);
```

Sets up the sprite mode and texture filter and draws the team wheel.

Behavior:

- The team wheel appears on screen drawn as sprites with smooth texture filtering.

Parameters:

- `menu`: Address of the team menu.
- `viewContext`: View context passed to the draw.
- `player`: Address of the player the menu is drawn for.

### TeamSelect_CloseTeamWheel

```c
void TeamSelect_CloseTeamWheel(void *record);
```

Resets the team menu state, cursor and opening amount.

Behavior:

- The team menu closes and forgets its cursor and how far it was open.

Parameters:

- `record`: Team menu to close.

### Cteamselect_DrawTeamWheel

```c
void Cteamselect_DrawTeamWheel(MenuCteamselectDrawTeamWheel *menu, s32 viewContext, void *player);
```

Lays out the four team choices around the open menu, easing their scales, and draws their icons.

Behavior:

- An open team menu spreads its four choices around the screen, and each grows toward its target size.

Parameters:

- `menu`: Team menu to lay out, ignored when inactive.
- `viewContext`: View context, unused.
- `player`: Player the icons are drawn for.

### Cteamselect_InitTeamChoices

```c
void Cteamselect_InitTeamChoices(Shared_MenuItemList *list, s32 heldButtons, void *player);
```

Initializes the four team menu slots and clears the selection.

Behavior:

- The team menu starts with its four slots set and nothing chosen.

Parameters:

- `list`: Menu item list with the four records.
- `heldButtons`: Held buttons, unused.
- `player`: Player, unused.

### Cteamselect_TryConfirmTeamChoice

```c
s32 Cteamselect_TryConfirmTeamChoice(void *menu, void *player);
```

Confirms the team choice when the confirm button is held and the player has a team, and clears the menu value.

Behavior:

- The player's team is confirmed when the confirm button is held, and the menu choice clears.

Parameters:

- `menu`: Menu whose value is cleared.
- `player`: Player with the controller and options.

Returns: 1 when confirmed, otherwise 0.

### Cteamselect_UpdateTeamChoiceInput

```c
void Cteamselect_UpdateTeamChoiceInput(char *menu, void *player);
```

Opens the team menu for a player without a team, locks the player and moves the cursor to the slot under the stick, choosing its team.

Behavior:

- A player without a team gets the team menu, cannot do anything else, and picks a team with the stick.

Parameters:

- `menu`: Team menu state.
- `player`: Player with the controller and options.

---

## Related

- Uses: [player_updatefragtagselection_data_player_updatefragtagselection_data](../../Include/Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [cteamselect_layouts](../../Include/Ai/cteamselect_layouts.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [navigation_actor_search_views](../../Include/Common/navigation_actor_search_views.md), [player_record_and_fragtag_views](../../Include/Common/player_record_and_fragtag_views.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [small_records](../../Include/Common/small_records.md), [teammenu](../../Include/Menu/teammenu.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [channel](../Engine/Audio/channel.md)
- Used By: [Source/Ai/player](player.md), [player_updateplayercamera](player_updateplayercamera.md), [playerai](playerai.md), [volume](../Engine/volume.md), [timer](../Menu/Pak/timer.md), [Source/Ovlgame/player](../Ovlgame/player.md), [smp_overlay](../Ui/Tsmos/Smp/smp_overlay.md), [ai](../ai.md)
- Related Blobs: none
