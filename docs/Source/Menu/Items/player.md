<!-- cakeunbake:generated, do not edit by hand -->

[Prev](option.md) | [Up](../../../Home.md) | [Next](pool.md)

# player

Source: `Source/Menu/Items/player.c`

## Data

### struct PartnerStatusDescriptor

```c
struct PartnerStatusDescriptor
```

No docblock yet.

### struct PartnerStatusItem

```c
struct PartnerStatusItem
```

No docblock yet.

### struct PartnerStatusMenuContext

```c
struct PartnerStatusMenuContext
```

No docblock yet.

## Functions

### Player_PartnerStatusZeroHookOne

```c
s32 Player_PartnerStatusZeroHookOne(void);
```

No docblock yet.

### Player_PartnerStatusZeroHookTwo

```c
s32 Player_PartnerStatusZeroHookTwo(void);
```

No docblock yet.

### Player_PartnerStatusZeroHookThree

```c
s32 Player_PartnerStatusZeroHookThree(void);
```

No docblock yet.

### Player_PartnerStatusZeroHookFour

```c
s32 Player_PartnerStatusZeroHookFour(void);
```

No docblock yet.

### Player_PartnerStatusZeroHookFive

```c
s32 Player_PartnerStatusZeroHookFive(void);
```

No docblock yet.

### Player_PartnerStatusZeroHookSix

```c
s32 Player_PartnerStatusZeroHookSix(void);
```

No docblock yet.

### Player_PartnerStatusZeroHookSeven

```c
s32 Player_PartnerStatusZeroHookSeven(void);
```

No docblock yet.

### Player_RestoreControlsOrCreateMenu

```c
s32 Player_RestoreControlsOrCreateMenu(void *first, void *second, void *third);
```

No docblock yet.

### Player_FormatPlayerPartnerStatus

```c
s32 Player_FormatPlayerPartnerStatus(PartnerStatusItem *item, PartnerStatusMenuContext *owner);
```

No docblock yet.

### Bound_ReadBoundValue

```c
f32 Bound_ReadBoundValue(MenuBindingItemView *item);
```

No docblock yet.

### Bound_WriteBoundValue

```c
void Bound_WriteBoundValue(MenuBindingItemView *item,float value);
```

No docblock yet.

### Bound_DrawActorWithMenuLighting

```c
void Bound_DrawActorWithMenuLighting(void *first, void *second, void *third);
```

No docblock yet.

### Bound_DrawActorWithRedMenuEffect

```c
void Bound_DrawActorWithRedMenuEffect(ObjectItemsDrawActorWithRedMenuEffect *object, void *context, void *lookup);
```

No docblock yet.

### Player_OpenPlayerDialog

```c
s32 Player_OpenPlayerDialog(void *entry, struct MenuItemOwnerLinkView *holder);
```

No docblock yet.

### Player_SetNestedItemFlag

```c
s32 Player_SetNestedItemFlag(void *entry, struct NestedPlayerMenuFlagContext *root);
```

No docblock yet.

### Player_RespawnItemPlayer

```c
s32 Player_RespawnItemPlayer(void *entry, PlayerRespawnMenuContext *menuState);
```

No docblock yet.

### Player_DrawPulsingMenuSprite

```c
void Player_DrawPulsingMenuSprite(MenuBuildEntry *spriteState, CaptionEntry *caption, s32 unusedEventKind, MenuStyle *menuStyle);
```

No docblock yet.

### Player_ResumePlayerFromMenu

```c
int Player_ResumePlayerFromMenu(int entry, PlayerMenuResumeContext *player);
```

No docblock yet.

### Player_UpdatePlayerRespawnDelay

```c
s32 Player_UpdatePlayerRespawnDelay(PlayerRespawnMenuContext *menuState);
```

No docblock yet.

### Player_SelectFragTagLabel

```c
s32 Player_SelectFragTagLabel(struct PakActionLabelView *field);
```

No docblock yet.

### Player_FormatPlayerResultScore

```c
s32 Player_FormatPlayerResultScore(LayeredText *field, struct MenuRules *holder);
```

No docblock yet.

### Player_FormatPlayerRewardScore

```c
s32 Player_FormatPlayerRewardScore(LayeredText *field, struct MenuRules *holder);
```

No docblock yet.

### Player_FormatPlayerRewardScore

```c
s32 Player_FormatPlayerRewardScore(LayeredText *field, struct Holder *holder);
```

No docblock yet.

### Player_FormatPlayerResultHalfword

```c
s32 Player_FormatPlayerResultHalfword(LayeredText *field, struct MenuRules *holder);
```

No docblock yet.

### Player_FormatPlayerFirstHalfword

```c
s32 Player_FormatPlayerFirstHalfword(Shared_DebugWidget *field, Shared_MenuHandle *holder);
```

No docblock yet.

### Player_MenuFlagsNoOp

```c
void Player_MenuFlagsNoOp(void);
```

No docblock yet.

### Player_SetFragTagItemFlag

```c
void Player_SetFragTagItemFlag(struct MenuPromptKindView *record);
```

No docblock yet.

### Player_ConfigurePlayerMenuFlags

```c
void Player_ConfigurePlayerMenuFlags(PlayerMenuFlagContext *object);
```

No docblock yet.

### Player_ConfigureAndProbeControllerPak

```c
void Player_ConfigureAndProbeControllerPak(ControllerPakMenuContext *menuContext);
```

No docblock yet.

### Player_ConfigureControllerPakMenu

```c
void Player_ConfigureControllerPakMenu(ControllerPakMenuContext *menuContext);
```

No docblock yet.

---

## Related

- Uses: [pak_preview_selection](../../../Include/Common/pak_preview_selection.md), [game_and_player_options](../../../Include/Menu/Items/game_and_player_options.md), [pak_menu_entries](../../../Include/Menu/Pak/pak_menu_entries.md), [bound](../../../Include/Menu/bound.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [menu_event_handlers](../../../Include/Menu/menu_event_handlers.md), [pak_action_prompt](../../../Include/Menu/pak_action_prompt.md), [menu_handlesessionoptionpage](../../../Include/Ovlgame/menu_handlesessionoptionpage.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md), [defs](../../Engine/defs.md)
- Used By: none
- Related Blobs: none
