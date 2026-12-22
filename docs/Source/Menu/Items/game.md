<!-- cakeunbake:generated, do not edit by hand -->

[Prev](character.md) | [Up](../../../Home.md) | [Next](gameover.md)

# game

Source: `Source/Menu/Items/game.c`

## Data

### struct OptionRowEu

```c
struct OptionRowEu
```

No docblock yet.

## Functions

### Items_CopyDefaultLocalizedPlayerName

```c
void Items_CopyDefaultLocalizedPlayerName(Shared_PlayerSettingsRecord *record);
```

No docblock yet.

### Items_ResetGameOptions

```c
void Items_ResetGameOptions(COptions *options);
```

No docblock yet.

### Items_ResetPlayerSettings

```c
void Items_ResetPlayerSettings(CPlayerOptions *player, s8 controller);
```

No docblock yet.

### Items_SetDefaultPlayerName

```c
void Items_SetDefaultPlayerName(u8 *recordBytes);
```

No docblock yet.

### Items_ResetScreenModeFadeCooldown

```c
void Items_ResetScreenModeFadeCooldown(void);
```

No docblock yet.

### Items_GetPlayerSettingsText

```c
char *Items_GetPlayerSettingsText(struct PlayerSettingsTextHolder *actor);
```

No docblock yet.

### Items_CycleSceneMask

```c
s32 Items_CycleSceneMask(void);
```

No docblock yet.

### Items_SelectSceneMaskText

```c
s32 Items_SelectSceneMaskText(SceneMaskLabelItem *item);
```

No docblock yet.

### Items_AdjustPlayerOptionControlType

```c
s32 Items_AdjustPlayerOptionControlType(void *first, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_SelectPlayerOptionControlTypeText

```c
s32 Items_SelectPlayerOptionControlTypeText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_AdjustPlayerOptionControlSide

```c
s32 Items_AdjustPlayerOptionControlSide(void *first, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_SelectPlayerOptionControlSideText

```c
s32 Items_SelectPlayerOptionControlSideText(struct PakActionLabelView *field, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_AdjustPlayerOptionLookSpring

```c
s32 Items_AdjustPlayerOptionLookSpring(void *first, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_SelectPlayerOptionLookSpringText

```c
s32 Items_SelectPlayerOptionLookSpringText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_AdjustPlayerOptionAutoAim

```c
s32 Items_AdjustPlayerOptionAutoAim(void *first, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_SelectPlayerOptionAutoAimText

```c
s32 Items_SelectPlayerOptionAutoAimText(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_AdjustBloodColor

```c
s32 Items_AdjustBloodColor(void *first, void *second);
```

No docblock yet.

### Items_SelectBloodColorText

```c
s32 Items_SelectBloodColorText(struct PakActionLabelView *field);
```

No docblock yet.

### Items_AdjustSplitScreenPreference

```c
s32 Items_AdjustSplitScreenPreference(void *first, void *second);
```

No docblock yet.

### Items_SelectSplitScreenPreferenceText

```c
s32 Items_SelectSplitScreenPreferenceText(MenuBuildEntry *textRow);
```

No docblock yet.

### Items_FormatPackedGameOption

```c
s32 Items_FormatPackedGameOption(LayeredText *field);
```

No docblock yet.

### Items_AdjustPackedGameOption

```c
s32 Items_AdjustPackedGameOption(void *first, void *second);
```

No docblock yet.

### Items_AdjustPlayerOptionStickHorizontal

```c
s32 Items_AdjustPlayerOptionStickHorizontal(void *first, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_FormatPlayerOptionStickHorizontalStep

```c
s32 Items_FormatPlayerOptionStickHorizontalStep(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_AdjustPlayerOptionStickVertical

```c
s32 Items_AdjustPlayerOptionStickVertical(void *first, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_FormatPlayerOptionStickVerticalStep

```c
s32 Items_FormatPlayerOptionStickVerticalStep(struct Field *field, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_SelectQuickWeaponSelectText

```c
s32 Items_SelectQuickWeaponSelectText(struct PakActionLabelView *field, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_ToggleQuickWeaponSelect

```c
s32 Items_ToggleQuickWeaponSelect(void *entry, struct PlayerSettingsTextHolder *holder);
```

No docblock yet.

### Items_UpdateScreenModeMenuItem

```c
s32 Items_UpdateScreenModeMenuItem(struct MenuBuildEntry *record);
```

No docblock yet.

### Items_RequestScreenModeFade

```c
s32 Items_RequestScreenModeFade(void);
```

No docblock yet.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [game_and_player_options](../../../Include/Menu/Items/game_and_player_options.md), [built_menu](../../../Include/Menu/built_menu.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [menu_event_handlers](../../../Include/Menu/menu_event_handlers.md), [defs](../../Engine/defs.md)
- Used By: none
- Related Blobs: none
