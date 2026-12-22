<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cbarrel.md) | [Up](../../Home.md) | [Next](earlier_weapon_requirements.md)

# cteamselect

Source: `Include/Ai/cteamselect.h`, `Source/Ai/cteamselect.c`

## Data

### struct ControllerButtonFlagsView

```c
struct ControllerButtonFlagsView
```

No docblock yet.

### struct ControllerAxesView

```c
struct ControllerAxesView
```

No docblock yet.

### struct Object6C

```c
struct Object6C
```

No docblock yet.

### struct WeaponMenuPlayer

```c
struct WeaponMenuPlayer
```

No docblock yet.

### struct ResetTimerStorage

```c
struct ResetTimerStorage
```

No docblock yet.

### struct ResetOwnerStorage

```c
struct ResetOwnerStorage
```

No docblock yet.

### struct ResetFlagsStorage

```c
struct ResetFlagsStorage
```

No docblock yet.

### struct Shared_MenuItemRecord

```c
struct Shared_MenuItemRecord
```

No docblock yet.

### struct Shared_MenuItemList

```c
struct Shared_MenuItemList
```

No docblock yet.

### struct CWeapon_t

```c
struct CWeapon_t (typedef CWeapon)
```

No docblock yet.

### struct TeamWeaponPlayer

```c
struct TeamWeaponPlayer
```

No docblock yet.

## Functions

### TeamSelect_DrawWeaponIcons

```c
void TeamSelect_DrawWeaponIcons(CBarrel *menu, Item *items, s32 count, Player *player);
```

No docblock yet.

### TeamSelect_DrawWeaponWheel

```c
void TeamSelect_DrawWeaponWheel(CBarrel *menu, s32 unusedView, s32 viewPlayer);
```

No docblock yet.

### TeamSelect_GetEightWayStickSlot

```c
s32 TeamSelect_GetEightWayStickSlot(TeamMenuPlayerControllerView *player);
```

No docblock yet.

### TeamSelect_UpdateWeaponWheelInput

```c
void TeamSelect_UpdateWeaponWheelInput(CBarrel *menu, void *player, s32 selectionContext);
```

No docblock yet.

### TeamSelect_UpdateDraftPanel

```c
void TeamSelect_UpdateDraftPanel(CBarrel *wheel, Player *player, s32 selectionContext);
```

No docblock yet.

### TeamSelect_InitWeaponChoices

```c
void TeamSelect_InitWeaponChoices(CBarrel *barrel, s32 buttonAWheel, Player *player);
```

No docblock yet.

### TeamSelect_ResetWeaponWheel

```c
void TeamSelect_ResetWeaponWheel(CBarrel *menu);
```

Reset the weapon menu: closed, no cursor or hover, and its thirty-six slots fanned 30 degrees apart.

### TeamSelect_DrawWeaponWheelSprites

```c
void TeamSelect_DrawWeaponWheelSprites(s32 menu, s32 unusedView, s32 player);
```

No docblock yet.

### TeamSelect_EmptyWeaponWheelHook

```c
void TeamSelect_EmptyWeaponWheelHook(void *weaponWheelState);
```

Empty hook. Its callers pass addresses of weaponBusy or animationState, which it ignores.

### TeamSelect_TryCloseWeaponWheel

```c
s32 TeamSelect_TryCloseWeaponWheel(CBarrel *wheel, Player *player);
```

No docblock yet.

### CTeamSelect_ComputeDirectedAngleStep

```c
f32 CTeamSelect_ComputeDirectedAngleStep(f32 currentAngle, f32 targetAngle, s32 turnDirection, f32 approachRate);
```

No docblock yet.

### Cteamselect_DrawTeamIcons

```c
void Cteamselect_DrawTeamIcons(struct TeamMenu *menu, TeamMenuIconView *items, s32 count, SharedPlayer *player);
```

No docblock yet.

### Cteamselect_GetFourWayStickSlot

```c
s32 Cteamselect_GetFourWayStickSlot(void *object);
```

No docblock yet.

### Cteamselect_UpdateTeamWheel

```c
void Cteamselect_UpdateTeamWheel(TeamMenu *menu, SharedPlayer *player, void *selectionContext);
```

No docblock yet.

### TeamSelect_ResetTeamWheel

```c
void TeamSelect_ResetTeamWheel(TeamMenu *menu);
```

Reset the team menu: closed, no cursor or hover, and its four team slots fanned 30 degrees apart.

### TeamSelect_DrawTeamWheelSprites

```c
void TeamSelect_DrawTeamWheelSprites(s32 menu, s32 viewContext, s32 player);
```

No docblock yet.

### TeamSelect_CloseTeamWheel

```c
void TeamSelect_CloseTeamWheel(void *record);
```

Reset a record and mark its word as invalid.

### Cteamselect_DrawTeamWheel

```c
void Cteamselect_DrawTeamWheel(MenuCteamselectDrawTeamWheel *menu, s32 viewContext, void *player);
```

No docblock yet.

### Cteamselect_InitTeamChoices

```c
void Cteamselect_InitTeamChoices(Shared_MenuItemList *list, s32 heldButtons, void *player);
```

No docblock yet.

### Cteamselect_TryConfirmTeamChoice

```c
s32 Cteamselect_TryConfirmTeamChoice(void *menu, void *player);
```

No docblock yet.

### Cteamselect_UpdateTeamChoiceInput

```c
void Cteamselect_UpdateTeamChoiceInput(char *menu, void *player);
```

No docblock yet.

---

## Related

- Uses: [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [navigation_actor_search_views](../../Include/Common/navigation_actor_search_views.md), [player_record_and_fragtag_views](../../Include/Common/player_record_and_fragtag_views.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [small_records](../../Include/Common/small_records.md), [teammenu](../../Include/Menu/teammenu.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [channel](../Engine/Audio/channel.md)
- Used By: [Source/Ai/player](player.md), [player_updateplayercamera](player_updateplayercamera.md), [playerai](playerai.md), [volume](../Engine/volume.md), [timer](../Menu/Pak/timer.md), [Source/Ovlgame/player](../Ovlgame/player.md), [smp_overlay](../Ui/Tsmos/Smp/smp_overlay.md), [ai](../ai.md)
- Related Blobs: none
