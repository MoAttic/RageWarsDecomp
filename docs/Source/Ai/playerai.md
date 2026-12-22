<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_updateplayercamera.md) | [Up](../../Home.md) | [Next](weapon.md)

# playerai

Source: `Include/Ai/playerai.h`, `Source/Ai/playerai.c`

## Data

### struct Shared_ReactionSource

```c
struct Shared_ReactionSource
```

No docblock yet.

### struct Shared_ReactionAttribution

```c
struct Shared_ReactionAttribution
```

No docblock yet.

### struct Shared_ReactionObjectStatistics

```c
struct Shared_ReactionObjectStatistics
```

No docblock yet.

## Functions

### Playerai_AdvanceRouteCursor

```c
void Playerai_AdvanceRouteCursor(Cursor *cursor);
```

No docblock yet.

### Playerai_InitializeRouteCursor

```c
void Playerai_InitializeRouteCursor(RouteCursorState *cursorState, s32 initialState, void *position);
```

No docblock yet.

### Playerai_GetRouteCursorPoint

```c
ApproachLocation *Playerai_GetRouteCursorPoint(Cursor *cursor);
```

No docblock yet.

### Playerai_GetRouteCursorNextPoint

```c
void *Playerai_GetRouteCursorNextPoint(Cursor *cursor);
```

No docblock yet.

### Playerai_InitializeCompactAnimationState

```c
void Playerai_InitializeCompactAnimationState(CompactAnimationState *record);
```

Initialize the compact state record to its default values.

### Playerai_EmptyWeaponEffectHook

```c
void Playerai_EmptyWeaponEffectHook(void *effect, void *player);
```

No docblock yet.

### Playerai_DrawAnimatedSprite

```c
void Playerai_DrawAnimatedSprite(char *object, char *camera);
```

No docblock yet.

### reactionText

```c
static inline char *reactionText(void *text, MenuSettings *settings);
```

No docblock yet.

### nextMessage

```c
static inline void nextMessage(s32 *next);
```

No docblock yet.

### Player_PostKillMessages

```c
void Player_PostKillMessages(Shared_ReactionPlayer *killer, Shared_ReactionPlayer *victim, Shared_ReactionInteraction *interaction);
```

No docblock yet.

### Playerai_ApplyDamagePacket

```c
void Playerai_ApplyDamagePacket(struct Shared_ReactionActor *attacker, void *damageState, struct Shared_ReactionInteraction *packet);
```

No docblock yet.

### Player_DrawPlayerBodyAndWeapon

```c
void Player_DrawPlayerBodyAndWeapon(LevelActor *actor, s32 animationContext, Draw *context);
```

No docblock yet.

### Playerai_InitializeMovementAndAim

```c
void Playerai_InitializeMovementAndAim(void *playerObject);
```

No docblock yet.

### containsFire

```c
static __inline__ s32 containsFire(s16 **entries, s32 effect);
```

No docblock yet.

### Playerai_DispatchWeaponFireEffect

```c
void Playerai_DispatchWeaponFireEffect(AimPlayer *aimPlayer, s32 effect);
```

No docblock yet.

### Player_ResetPlayerWeapons

```c
void Player_ResetPlayerWeapons(struct Player *player);
```

No docblock yet.

### Player_PlacePlayerAtSpawnPoint

```c
void Player_PlacePlayerAtSpawnPoint(struct Player *player, s32 model, s32 scale, s32 reset);
```

No docblock yet.

### Player_UpdateFragTagSelection

```c
void Player_UpdateFragTagSelection(s8 *world);
```

No docblock yet.

### Weapons_CountRelease

```c
static inline void Weapons_CountRelease(s16 *counter);
```

No docblock yet.

### Weapons_CountPlayersIn

```c
static inline s32 Weapons_CountPlayersIn(Round *round);
```

No docblock yet.

### Weapons_FindWaitingPlayer

```c
static inline ActorNode *Weapons_FindWaitingPlayer(Round *round);
```

No docblock yet.

### Player_ReleaseWaitingPlayer

```c
void Player_ReleaseWaitingPlayer(Round *round);
```

No docblock yet.

### currentGame

```c
static inline Shared_Game *currentGame(void);
```

No docblock yet.

### gameStatus

```c
static inline CGameStatus *gameStatus(void);
```

No docblock yet.

### Player_CheckScoreLimit

```c
s32 Player_CheckScoreLimit(Round *round);
```

Checks whether a team (team rounds) or a player has reached the score limit. With a controller mode set, humanWon records whether a human got there; in mode 1 a computer winner does not end the round.

Parameters:

- `round`: Round whose player list is scanned in non-team rounds.

Returns: 1 when the score limit is reached, otherwise 0.

Note: Retail bug: Frag Tag stores a score limit of 0, so every score meets the limit and this returns 1 for a Frag Tag match from the start.

### player_at

```c
static inline SharedPlayer *player_at(PlayerWorldActorTables *world, u32 index);
```

No docblock yet.

### Player_CheckTotalScoreWin

```c
s32 Player_CheckTotalScoreWin(Root *root);
```

No docblock yet.

### Player_CheckTeamPointWin

```c
s32 Player_CheckTeamPointWin(struct Shared_World *world);
```

No docblock yet.

### Playerai_UpdateRoundLimits

```c
void Playerai_UpdateRoundLimits(PlayerWorldActorTables *world);
```

No docblock yet.

### Playerai_StopInactivePlayerSounds

```c
void Playerai_StopInactivePlayerSounds(char *game);
```

No docblock yet.

### Playerai_UpdateViewModelBounds

```c
void Playerai_UpdateViewModelBounds(void *game, void *view);
```

No docblock yet.

### Playerai_DrawPlayerModelsForView

```c
void Playerai_DrawPlayerModelsForView(Shared_MenuData *game, s32 view);
```

No docblock yet.

### Player_DrawMatchCountdown

```c
void Player_DrawMatchCountdown(void *unusedPlayer, ViewState *viewState);
```

No docblock yet.

### buildForceMarkerTransform

```c
static inline void buildForceMarkerTransform(Player *player, s32 attract, CVector3 *normal);
```

No docblock yet.

### Playerai_ToggleForceMarkerEuropean

```c
void Playerai_ToggleForceMarkerEuropean(Player *player, s32 attract);
```

No docblock yet.

### playerHasForce

```c
static inline s32 playerHasForce(ForcePlayer *player, f32 zero);
```

No docblock yet.

### Playerai_ApplyPlayerForces

```c
void Playerai_ApplyPlayerForces(void *listObject, void *bodyObject);
```

No docblock yet.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [achieve_match_setup](../../Include/Achieve/achieve_match_setup.md), [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [player_updatefragtagselection_data_player_updatefragtagselection_data](../../Include/Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.md), [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [approachlocation](../../Include/Common/approachlocation.md), [gameplay_reactions](../../Include/Common/gameplay_reactions.md), [gameplay_round_rules](../../Include/Common/gameplay_round_rules.md), [integerstate2c](../../Include/Common/integerstate2c.md), [menu_ui_providers](../../Include/Common/menu_ui_providers.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_record_and_fragtag_views](../../Include/Common/player_record_and_fragtag_views.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [self](../../Include/Common/self.md), [shared_debugfield](../../Include/Common/shared_debugfield.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [shared_reactioninteraction](../../Include/Render/shared_reactioninteraction.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [cteamselect](cteamselect.md), [Source/Engine/session](../Engine/session.md), [pakinterfacescreen](../Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: none
- Related Blobs: none
