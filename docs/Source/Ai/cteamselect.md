<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cbarrel.md) | [Up](../../Home.md) | [Next](earlier_weapon_requirements.md)

# cteamselect

Source: `Include/Ai/cteamselect.h`, `Source/Ai/cteamselect.c`

## Data

### struct Object6C

```c
struct Object6C
```

An object with a value word at its sixth slot.

Behavior:

- The team menu reads that value word through this layout.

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

Draws the weapon wheel icons over a player's viewport, emphasizing the selected slot and dimming empty weapons.

Behavior:

- Maps each item position into the player's camera viewport, scaled from a 320 by 240 reference, and draws its icon centered with alpha from m_Alpha and the HUD fade. The selected slot pulses with cos(m_Glow); others are grey 200 with ammo and 100 without. Appends to the display list; skips items with no icon.

Parameters:

- `menu`: Weapon wheel supplying m_Alpha, m_Selected and m_Glow.
- `items`: Icon items; width is used as the alpha factor and height as the sprite scale.
- `count`: Number of items.
- `player`: Player whose camera and ammo are read.

### TeamSelect_DrawWeaponWheel

```c
void TeamSelect_DrawWeaponWheel(CBarrel *menu, s32 unusedView, s32 viewPlayer);
```

Arranges the weapons of an open wheel in a ring and draws their icons.

Behavior:

- Does nothing when m_Mode is 0. For each of eight slots holding a weapon it eases m_Scale toward the base size (1.3 times for the selected slot), rotates an offset that slides in with m_Alpha by m_Rot and lists the icon from g_weaponInfoByType (none outside 0 to 21), then calls TeamSelect_DrawWeaponIcons.

Parameters:

- `menu`: Weapon wheel; slot scales are updated.
- `unusedView`: Unused.
- `viewPlayer`: Address of the Player the icons are drawn for.

Note: The eased m_Scale is not copied into the drawn items, which always use size 1.0.

### TeamSelect_GetEightWayStickSlot

```c
s32 TeamSelect_GetEightWayStickSlot(Player *player);
```

Converts the analog stick position into one of eight wheel directions.

Behavior:

- Reads x and y through the controller record. A squared magnitude below 3600 is dead zone. When both axes are nonzero and their magnitudes differ by less than 46 the result is a diagonal; otherwise the larger axis wins.

Parameters:

- `player`: Player whose stick is read. MUST have a controller.

Returns: -1 in the dead zone, else 0 to 7 clockwise: 0 up (positive y), 2 right, 4 down, 6 left.

### TeamSelect_UpdateWeaponWheelInput

```c
void TeamSelect_UpdateWeaponWheelInput(CBarrel *menu, void *player, s32 selectionContext);
```

Handles one frame of weapon wheel input: opening, closing and choosing a weapon with the stick.

Behavior:

- Button 0x8000 (ignored at round end or for a frag-tag player) opens the wheel, locks the player and refills the slots; pressing it while m_Time is positive closes it. A pending weapon opens it unpressed. With m_DisplaySlot -1, a new stick slot sets m_Selected and player->weapon, swaps the slot to the owned alternate unless movementFlags has 0x1000, and plays sound 3405 for a disabled slot.

Parameters:

- `menu`: Weapon wheel; mode, selection and slots are updated.
- `player`: Player record; reads controller and weapons, writes weaponWheel.m_DisplaySlot, locked and weapon.
- `selectionContext`: Unused.

Note: A disabled slot leaves m_WheelIndexLastFrame unchanged, so the sound repeats each frame the stick stays.

### TeamSelect_UpdateDraftPanel

```c
void TeamSelect_UpdateDraftPanel(CBarrel *wheel, Player *player, s32 selectionContext);
```

Advances a player's weapon selection for one frame, including the wheel's open and close animation.

Behavior:

- Returns in states 17 and 18, while the team wheel is open, during cooldown or a cinema sequence. It picks a random armed weapon (state 14), the next available one (quick mode) or runs the wheel input. A weapon change stops rumble and clears weaponDraftHold and fireFrame. It then fades m_Alpha and switches m_Mode through opening, open and closing, spins m_Glow while shown, and releases the lock when closed.

Parameters:

- `wheel`: Weapon wheel of the player.
- `player`: Player being updated.
- `selectionContext`: Passed to the input update, which ignores it.

### TeamSelect_InitWeaponChoices

```c
void TeamSelect_InitWeaponChoices(CBarrel *barrel, s32 buttonAWheel, Player *player);
```

Rebuilds the eight weapon wheel slots from the weapons assigned to each slot of the player.

Behavior:

- Finds for each slot the weapon among 22 whose weaponSlots action equals it, limited by m_DisplaySlot. Filled slots get the id, info, ammo-based enable flag, scale and a 45 degree spaced angle, and m_Selected follows selectedAction. Others get -1 and disabled. Sets m_QuickSelect to 1.

Parameters:

- `barrel`: Weapon wheel to fill.
- `buttonAWheel`: Stored in m_ButtonAWheel.
- `player`: Player whose weapon slots, selection and ammo are read.

### TeamSelect_ResetWeaponWheel

```c
void TeamSelect_ResetWeaponWheel(CBarrel *menu);
```

Puts the weapon wheel into its initial closed state.

Behavior:

- Zeroes mode, timers, alpha, rotation and glow, sets selection, display slot and last stick index to -1 and quick select to 1, and gives all 36 slots a rot of minus i times g_weaponWheelResetAngleStep, no spin and the initial scale.

Parameters:

- `menu`: Weapon wheel to reset.

### TeamSelect_DrawWeaponWheelSprites

```c
void TeamSelect_DrawWeaponWheelSprites(s32 menu, s32 unusedView, s32 player);
```

Prepares sprite rendering state and draws a player's weapon wheel.

Behavior:

- Calls Onscrn_SetupSpriteMode(0xFF), appends a bilinear texture filter command and calls TeamSelect_DrawWeaponWheel.

Parameters:

- `menu`: Address of the CBarrel.
- `unusedView`: Passed on and unused.
- `player`: Address of the Player the wheel belongs to.

### TeamSelect_EmptyWeaponWheelHook

```c
void TeamSelect_EmptyWeaponWheelHook(void *weaponWheelState);
```

Serves as the weapon wheel hook that game code calls but that has no effect.

Behavior:

- Returns immediately; reads and writes nothing.

Parameters:

- `weaponWheelState`: Unused.

### TeamSelect_TryCloseWeaponWheel

```c
s32 TeamSelect_TryCloseWeaponWheel(CBarrel *wheel, Player *player);
```

Decides whether an open weapon wheel may start closing.

Behavior:

- While the close delay (m_Time) is positive it subtracts g_frameElapsedTime and refuses. It also refuses while button 0x8000 is held. Otherwise it sets m_Selected to -1 and accepts.

Parameters:

- `wheel`: Weapon wheel; the delay and selection are written.
- `player`: Player whose controller buttons are read.

Returns: 1 when the wheel may close, otherwise 0.

### CTeamSelect_ComputeDirectedAngleStep

```c
f32 CTeamSelect_ComputeDirectedAngleStep(f32 currentAngle, f32 targetAngle, s32 turnDirection, f32 approachRate);
```

Computes this frame's rotation step toward a target angle, going only in the requested direction.

Behavior:

- Wraps both angles, shifts the target by a full turn so that the difference has the requested sign, takes difference times approachRate times g_frameElapsedTime, and limits it to the difference.

Parameters:

- `currentAngle`: Current angle in radians.
- `targetAngle`: Target angle in radians.
- `turnDirection`: Positive turns toward increasing angle, otherwise toward decreasing.
- `approachRate`: Fraction of the remaining difference covered per unit of elapsed time.

Returns: Signed angle step in radians.

### Cteamselect_DrawTeamIcons

```c
void Cteamselect_DrawTeamIcons(struct TeamMenu *menu, TeamMenuIcon *items, s32 count, Player *player);
```

Draws the team menu icons and its title over a player's viewport.

Behavior:

- Maps each item into the viewport and draws its icon with alpha from menu->open and the HUD fade. The item at cursor pulses with cos(spin); others are grey 150 at three quarters alpha. Then draws "Select Team" at the viewport center. Appends to the display list and changes the text scale and colors.

Parameters:

- `menu`: Team menu supplying open, cursor and spin.
- `items`: Icon items.
- `count`: Number of items.
- `player`: Player whose view is used.

### Cteamselect_GetFourWayStickSlot

```c
s32 Cteamselect_GetFourWayStickSlot(void *object);
```

Converts the analog stick position into one of four team menu directions.

Behavior:

- Returns -1 below a squared magnitude of 3600, or when both axes are nonzero and their magnitudes differ by less than 46; otherwise the larger axis decides.

Parameters:

- `object`: Player viewed as StickPlayer; its stick is read.

Returns: -1 for none, else 0 up (positive y), 1 right, 2 down, 3 left.

### Cteamselect_UpdateTeamWheel

```c
void Cteamselect_UpdateTeamWheel(TeamMenu *menu, Player *player, void *selectionContext);
```

Runs the team selection menu for one player for one frame, from opening through confirmation to closing.

Behavior:

- Returns during a cinema sequence, and closes the menu while g_matchEndingTeamWheelClose has entries. With teams on and team 0xFF it opens. An opening or open menu locks the player, sets damageCooldown 2.0 and assigns the team under the stick. Button 0x8000 confirms: it unlocks, posts the team message (localized by language on EU and EU_X) and plays sound 742, 740, 744 or 748. open moves 0.25 per elapsed time unit.

Parameters:

- `menu`: Team menu; state, opening, cursor, hover and spin are updated.
- `player`: Player choosing; team, lock and shield fields are written.
- `selectionContext`: Unused.

### TeamSelect_ResetTeamWheel

```c
void TeamSelect_ResetTeamWheel(TeamMenu *menu);
```

Puts the team menu into its initial closed state.

Behavior:

- Zeroes state, subState, open, reset and spin, sets cursor and hover to -1 and count to 4, and gives the four slots an angle of minus i times g_teamWheelResetAngleStep, zero velocity and the initial scale.

Parameters:

- `menu`: Team menu to reset.

### TeamSelect_DrawTeamWheelSprites

```c
void TeamSelect_DrawTeamWheelSprites(s32 menu, s32 viewContext, s32 player);
```

Prepares sprite rendering state and draws a player's team menu.

Behavior:

- Calls Onscrn_SetupSpriteMode(0xFF), appends a bilinear texture filter command and calls Cteamselect_DrawTeamWheel.

Parameters:

- `menu`: Address of the team menu.
- `viewContext`: Passed on to the draw, which ignores it.
- `player`: Address of the Player the menu belongs to.

### TeamSelect_CloseTeamWheel

```c
void TeamSelect_CloseTeamWheel(void *record);
```

Closes the team menu at once, without its fade-out.

Behavior:

- Writes 0 to state, subState and open and -1 to cursor. Leaves hover, spin and the slots unchanged.

Parameters:

- `record`: Team menu to close.

### Cteamselect_DrawTeamWheel

```c
void Cteamselect_DrawTeamWheel(MenuCteamselectDrawTeamWheel *menu, s32 viewContext, void *player);
```

Arranges the four team choices of an active menu in a ring and draws them.

Behavior:

- Does nothing when active is 0. Eases each slot scale toward its base (1.3 times at the cursor), rotates an offset that slides in with open by the slot angle, assigns icons 3100 to 3103 and calls Cteamselect_DrawTeamIcons.

Parameters:

- `menu`: Team menu; slot scales are updated.
- `viewContext`: Unused.
- `player`: Player the icons are drawn for.

Note: The eased slot scale is not copied into the drawn items, which always use size 1.0.

### Cteamselect_InitTeamChoices

```c
void Cteamselect_InitTeamChoices(Shared_MenuItemList *list, s32 heldButtons, void *player);
```

Fills the team menu's four slots and clears its cursor.

Behavior:

- Sets selection to -1 and, per slot, index (the team) to its number, enabled to 1, image to 0, value to the initial slot scale and angle to i times g_teamWheelChoiceScale.

Parameters:

- `list`: Team menu viewed as a slot list.
- `heldButtons`: Unused.
- `player`: Unused.

### Cteamselect_TryConfirmTeamChoice

```c
s32 Cteamselect_TryConfirmTeamChoice(void *menu, void *player);
```

Checks whether a player confirms their team and, if so, clears the menu cursor.

Behavior:

- When button 0x8000 is held and the player's team is not 0xFF, writes -1 to the menu word at offset 0x6C (the cursor).

Parameters:

- `menu`: Team menu.
- `player`: Player whose controller and team are read.

Returns: 1 when confirmed, otherwise 0.

### Cteamselect_UpdateTeamChoiceInput

```c
void Cteamselect_UpdateTeamChoiceInput(char *menu, void *player);
```

Opens the team menu for a teamless player and applies the team under the stick.

Behavior:

- From state 0 or 3 it returns unless teams are on and the team is 0xFF, else fills the slots and sets state 1. It then sets damageCooldown from g_teamWheelPlayerShieldDuration, locks the player and, on a new stick direction with an enabled slot, updates hover, cursor and the player's team. It does not animate or confirm the menu.

Parameters:

- `menu`: Team menu record beginning with its state word.
- `player`: Player choosing a team.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [navigation_actor_search_views](../../Include/Common/navigation_actor_search_views.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [small_records](../../Include/Common/small_records.md), [teammenu](../../Include/Menu/teammenu.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [channel](../Engine/Audio/channel.md)
- Used By: [Source/Ai/player](player.md), [player_updateplayercamera](player_updateplayercamera.md), [playerai](playerai.md), [volume](../Engine/volume.md), [timer](../Menu/Pak/timer.md), [Source/Ovlgame/player](../Ovlgame/player.md), [smp_overlay](../Ui/Tsmos/Smp/smp_overlay.md), [ai](../ai.md)
- Related Blobs: none
