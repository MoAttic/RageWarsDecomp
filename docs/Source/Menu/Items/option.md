<!-- cakeunbake:generated, do not edit by hand -->

[Prev](language.md) | [Up](../../../Home.md) | [Next](player.md)

# option

Source: `Source/Menu/Items/option.c`

## Data

None.

## Functions

### Option_UpdateOptionInvincibilityItem

```c
s32 Option_UpdateOptionInvincibilityItem(TextBoundsText *optionItem);
```

Refreshes the invincibility row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `optionItem`: row to refresh.

Returns: zero.

### Option_ToggleOptionInfiniteLives

```c
s32 Option_ToggleOptionInfiniteLives(void);
```

Flips the infinite lives option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionInfiniteLivesItem

```c
s32 Option_UpdateOptionInfiniteLivesItem(TextBoundsText *item);
```

Refreshes the infinite lives row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_RefreshOptionInfiniteLivesItem

```c
s32 Option_RefreshOptionInfiniteLivesItem(struct MenuOptionLabel *optionItem);
```

Refreshes the infinite lives row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `optionItem`: row to refresh.

Returns: zero.

### Option_ToggleOptionAllWeapons

```c
s32 Option_ToggleOptionAllWeapons(void);
```

Flips the all weapons option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionAllWeaponsItem

```c
s32 Option_UpdateOptionAllWeaponsItem(struct MenuBuildEntry *item);
```

Refreshes the all weapons row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionUnlimitedAmmo

```c
s32 Option_ToggleOptionUnlimitedAmmo(void);
```

Flips the unlimited ammo option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionUnlimitedAmmoItem

```c
s32 Option_UpdateOptionUnlimitedAmmoItem(struct MenuBuildEntry *item);
```

Refreshes the unlimited ammo row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionAllSpecialObjects

```c
s32 Option_ToggleOptionAllSpecialObjects(void);
```

Flips the all special objects option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionAllSpecialObjectsItem

```c
s32 Option_UpdateOptionAllSpecialObjectsItem(struct MenuBuildEntry *item);
```

Refreshes the all special objects row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionBigHeadMode

```c
s32 Option_ToggleOptionBigHeadMode(void);
```

Flips the big head mode option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionBigHeadModeItem

```c
s32 Option_UpdateOptionBigHeadModeItem(struct MenuBuildEntry *item);
```

Refreshes the big head mode row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionTinyMode

```c
s32 Option_ToggleOptionTinyMode(void);
```

Flips the tiny mode option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionTinyModeItem

```c
s32 Option_UpdateOptionTinyModeItem(struct MenuBuildEntry *item);
```

Refreshes the tiny mode row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionStickMode

```c
s32 Option_ToggleOptionStickMode(void);
```

Flips the stick mode option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionStickModeItem

```c
s32 Option_UpdateOptionStickModeItem(struct MenuBuildEntry *item);
```

Refreshes the stick mode row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionBigHandsFeetMode

```c
s32 Option_ToggleOptionBigHandsFeetMode(void);
```

Flips the big hands and feet mode option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionBigHandsFeetModeItem

```c
s32 Option_UpdateOptionBigHandsFeetModeItem(struct MenuBuildEntry *item);
```

Refreshes the big hands and feet mode row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionPenAndInkMode

```c
s32 Option_ToggleOptionPenAndInkMode(void);
```

Flips the pen and ink mode option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionPenAndInkModeItem

```c
s32 Option_UpdateOptionPenAndInkModeItem(struct MenuBuildEntry *item);
```

Refreshes the pen and ink mode row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionGouraudMode

```c
s32 Option_ToggleOptionGouraudMode(void);
```

Flips the Gouraud mode option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionGouraudModeItem

```c
s32 Option_UpdateOptionGouraudModeItem(struct MenuBuildEntry *item);
```

Refreshes the Gouraud mode row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionJuansCheat

```c
s32 Option_ToggleOptionJuansCheat(void);
```

Flips the Juan's cheat option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionJuansCheatItem

```c
s32 Option_UpdateOptionJuansCheatItem(struct MenuBuildEntry *item);
```

Refreshes the Juan's cheat row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionZachAttackCheat

```c
s32 Option_ToggleOptionZachAttackCheat(void);
```

Flips the Zach attack cheat option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionZachAttackCheatItem

```c
s32 Option_UpdateOptionZachAttackCheatItem(struct MenuBuildEntry *item);
```

Refreshes the Zach attack cheat row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionAllMap

```c
s32 Option_ToggleOptionAllMap(void);
```

Flips the all map option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionAllMapItem

```c
s32 Option_UpdateOptionAllMapItem(struct MenuBuildEntry *item);
```

Refreshes the all map row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionBlackout

```c
s32 Option_ToggleOptionBlackout(void);
```

Flips the blackout option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionBlackoutItem

```c
s32 Option_UpdateOptionBlackoutItem(struct MenuBuildEntry *item);
```

Refreshes the blackout row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

### Option_ToggleOptionFrootyStripes

```c
s32 Option_ToggleOptionFrootyStripes(void);
```

Flips the frooty stripes option.

Behavior:

- Turns the option on when it is off and off when it is on.

Returns: zero.

### Option_UpdateOptionFrootyStripesItem

```c
s32 Option_UpdateOptionFrootyStripesItem(struct MenuBuildEntry *item);
```

Refreshes the frooty stripes row of the options menu.

Behavior:

- Makes the row selectable only when the option is available and shows the enabled or disabled text that matches the current setting.

Parameters:

- `item`: row to refresh.

Returns: zero.

---

## Related

- Uses: [rg](../../../Include/Common/rg.md)
- Used By: none
- Related Blobs: none
