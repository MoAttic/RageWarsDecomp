<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_updateplayercamera.md) | [Up](../../Home.md) | [Next](weapon.md)

# playerai

Source: `Include/Ai/playerai.h`, `Source/Ai/playerai.c`

## Data

### struct Shared_ReactionSource

```c
struct Shared_ReactionSource
```

The source of a reaction, such as a hit, with its kind, type and position.

Behavior:

- A hit reaction reads where the source stands and what kind it is through this layout.

### struct Shared_ReactionAttribution

```c
struct Shared_ReactionAttribution
```

Who a reaction is credited to, with its kind, type and flags.

Behavior:

- Credit for a hit is worked out from the kind, type and flags stored here.

### struct Shared_ReactionObjectStatistics

```c
struct Shared_ReactionObjectStatistics
```

Counts of the reactions an object has caused.

Behavior:

- Scoring reads how many primary and secondary reactions an object caused through this layout.

## Functions

### Playerai_AdvanceRouteCursor

```c
void Playerai_AdvanceRouteCursor(Cursor *cursor);
```

Steps a route cursor one frame forward or backward along its clip, wrapping a looping clip and reversing a ping pong clip at the ends.

Behavior:

- A route cursor walks its path one frame per call, loops at the end of a looping path and turns around on a ping pong path.

Parameters:

- `cursor`: Route cursor with the clip, frame and state.

### Playerai_InitializeRouteCursor

```c
void Playerai_InitializeRouteCursor(RouteCursorState *cursorState, s32 initialState, void *position);
```

Starts a route cursor at the clip frame nearest to a position.

Behavior:

- A new route cursor begins at the point of its path that lies closest to the given position.

Parameters:

- `cursorState`: Route cursor state to initialize.
- `initialState`: Clip index.
- `position`: Position to find the nearest frame to.

### Playerai_GetRouteCursorPoint

```c
ApproachLocation *Playerai_GetRouteCursorPoint(Cursor *cursor);
```

Returns the route point at the cursor's current frame.

Behavior:

- The caller gets the point the cursor stands on now.

Parameters:

- `cursor`: Route cursor.

Returns: The route point.

### Playerai_GetRouteCursorNextPoint

```c
void *Playerai_GetRouteCursorNextPoint(Cursor *cursor);
```

Returns the route point at the cursor's previous frame.

Behavior:

- The caller gets the point one frame behind the cursor, which is where a cursor moving the other way would step.

Parameters:

- `cursor`: Route cursor.

Returns: The route point at the previous frame.

### Playerai_InitializeCompactAnimationState

```c
void Playerai_InitializeCompactAnimationState(CompactAnimationState *record);
```

Sets a compact animation state record to its defaults.

Behavior:

- A fresh animation record starts from a known default, with nothing playing.

Parameters:

- `record`: Record to initialize.

### Playerai_EmptyWeaponEffectHook

```c
void Playerai_EmptyWeaponEffectHook(void *effect, void *player);
```

Empty weapon effect hook that reserves the original stack frame.

Behavior:

- Does nothing, so a weapon effect that uses it adds no extra step.

Parameters:

- `effect`: Effect, unused.
- `player`: Player, unused.

### Playerai_DrawAnimatedSprite

```c
void Playerai_DrawAnimatedSprite(char *object, char *camera);
```

Draws an animated sprite model in front of the camera view with its own matrix and lighting.

Behavior:

- An animated sprite model appears in front of the camera, lit and placed by its own matrix.

Parameters:

- `object`: Animated sprite with the model, scale and position.
- `camera`: Gameplay camera whose view rectangle is cleared and drawn into.

### reactionText

```c
static inline char *reactionText(void *text, MenuSettings *settings);
```

Returns the text for the current language from a text table, or the single text outside the European builds.

Parameters:

- `text`: Text or table of texts.
- `settings`: Menu settings with the language.

Returns: The selected text.

### nextMessage

```c
static inline void nextMessage(s32 *next);
```

Advances a message index through four slots.

Parameters:

- `next`: Index to advance in place.

### Player_PostKillMessages

```c
void Player_PostKillMessages(Shared_ReactionPlayer *killer, Shared_ReactionPlayer *victim, Shared_ReactionInteraction *interaction);
```

Posts the kill and death messages of frag tag and capture the flag kills to the killer and victim views.

Behavior:

- The killer and the victim each see an on screen message for frag tag and capture the flag kills.

Parameters:

- `killer`: Player that scored the kill.
- `victim`: Player that died.
- `interaction`: Interaction, unused.

### Playerai_ApplyDamagePacket

```c
void Playerai_ApplyDamagePacket(struct Shared_ReactionActor *attacker, void *damageState, struct Shared_ReactionInteraction *packet);
```

Applies a damage packet to the damaged player: handles special sources, stun and healing, credits the attacker and records scores and statistics.

Behavior:

- A hit changes the victim's health, stun or healing by the packet, and the attacker earns credit for it.

Parameters:

- `attacker`: Reaction actor that holds the damaged player.
- `damageState`: Damage state, unused.
- `packet`: Interaction packet with the damage and source.

### Player_DrawPlayerBodyAndWeapon

```c
void Player_DrawPlayerBodyAndWeapon(LevelActor *actor, s32 animationContext, Draw *context);
```

Draws a player's body, with a ghost or tint effect when active, and its held weapon model.

Behavior:

- A player appears as a body and a held weapon, ghosted or tinted while those effects are on.

Parameters:

- `actor`: Level actor with the controller and matrices.
- `animationContext`: Animation context passed to the tinted draw.
- `context`: Draw context with the model.

### Playerai_InitializeMovementAndAim

```c
void Playerai_InitializeMovementAndAim(void *playerObject);
```

Clears a player's movement, aim and bob state, initializes its controller input and sets player state 2.

Behavior:

- A new player starts still, aiming straight ahead with no bob, and begins in the standing state.

Parameters:

- `playerObject`: Player to initialize.

### containsFire

```c
static __inline__ s32 containsFire(s16 **entries, s32 effect);
```

Searches up to three weapon class entries for one that holds the effect.

Parameters:

- `entries`: Weapon class entry table.
- `effect`: Effect id to find.

Returns: 1 when found, otherwise 0.

### Playerai_DispatchWeaponFireEffect

```c
void Playerai_DispatchWeaponFireEffect(AimPlayer *aimPlayer, s32 effect);
```

Spawns the effect group of a weapon fire effect, consuming ammo, advancing the fire animation and counting the shot.

Behavior:

- Firing a weapon spawns its effects, spends ammo, advances the fire animation and counts the shot.

Parameters:

- `aimPlayer`: Player that fires.
- `effect`: Fire effect id.

### Player_ResetPlayerWeapons

```c
void Player_ResetPlayerWeapons(struct Player *player);
```

Resets a player's ammo and weapon actions for a round and chooses the starting weapon and its animation table.

Behavior:

- A round starts with the player's ammo and weapons refilled and its first weapon in hand.

Parameters:

- `player`: Player to reset.

### Player_PlacePlayerAtSpawnPoint

```c
void Player_PlacePlayerAtSpawnPoint(struct Player *player, s32 model, s32 scale, s32 reset);
```

Places the player at a level spawn point, choosing the one farthest from other players in multiplayer, and updates its navigation cell.

Behavior:

- A player spawns at a level start point, and in multiplayer at the one farthest from the other players.

Parameters:

- `player`: Player to place.
- `model`: Spawn key to look up.
- `scale`: Scale value passed to the selection fallback.
- `reset`: Nonzero to clear the reserved words.

### Player_UpdateFragTagSelection

```c
void Player_UpdateFragTagSelection(s8 *world);
```

Advances an elimination round: counts the players still in, revives the first waiting player by the round state and ends the round on a team point win.

Behavior:

- An elimination round brings back waiting players as the round state allows and ends when a team wins on points.

Parameters:

- `world`: World state block that holds the round and players.

### Weapons_CountRelease

```c
static inline void Weapons_CountRelease(s16 *counter);
```

Increments a counter.

Parameters:

- `counter`: Counter to increment.

### Weapons_CountPlayersIn

```c
static inline s32 Weapons_CountPlayersIn(Round *round);
```

Counts the players of a round whose wait state is 0.

Parameters:

- `round`: Round with the player list.

Returns: The number of players in.

### Weapons_FindWaitingPlayer

```c
static inline ActorNode *Weapons_FindWaitingPlayer(Round *round);
```

Finds the first player of a round that is waiting or has a waiting request.

Parameters:

- `round`: Round with the player list.

Returns: The waiting player, or null when none.

### Player_ReleaseWaitingPlayer

```c
void Player_ReleaseWaitingPlayer(Round *round);
```

Releases the first waiting player in a capture the flag round by its mode and ends the round on a team point win.

Behavior:

- A capture the flag round lets the next waiting player back in and ends when a team wins on points.

Parameters:

- `round`: Round whose players are released.

### currentGame

```c
static inline Shared_Game *currentGame(void);
```

Returns the shared game settings.

Returns: Pointer to g_gameSettings.

### gameStatus

```c
static inline CGameStatus *gameStatus(void);
```

Returns the game status counters.

Returns: Pointer to the counters of g_gameSettings.

### Player_CheckScoreLimit

```c
s32 Player_CheckScoreLimit(Round *round);
```

Checks whether a team (team rounds) or a player has reached the score limit. With a controller mode set, humanWon records whether a human got there; in mode 1 a computer winner does not end the round.

Behavior:

- A nonzero result means a team or a player has reached the score limit of the match.

Parameters:

- `round`: Round whose player list is scanned in non-team rounds.

Returns: 1 when the score limit is reached, otherwise 0.

Note: Retail bug: Frag Tag stores a score limit of 0, so every score meets the limit and this returns 1 for a Frag Tag match from the start.

### player_at

```c
static inline SharedPlayer *player_at(PlayerWorldActorTables *world, u32 index);
```

Returns the player at an index of the world's player list, or null past its end.

Parameters:

- `world`: World with the player list.
- `index`: Player index below 8.

Returns: The player, or null when not found.

### Player_CheckTotalScoreWin

```c
s32 Player_CheckTotalScoreWin(Root *root);
```

Reports a win when, for some player, the scores earned against the other seven players reach the total score target.

Behavior:

- A nonzero result means one player scored enough against the seven others to win on total score.

Parameters:

- `root`: Root with the player list.

Returns: 1 when the target is reached, otherwise 0.

### Player_CheckTeamPointWin

```c
s32 Player_CheckTeamPointWin(struct Shared_World *world);
```

Reports whether a team's points reached the point target, recording in humanWon whether it is the human side.

Behavior:

- A nonzero result means a team reached the point target, and the world notes whether the humans won.

Parameters:

- `world`: World, unused.

Returns: 1 when a team won, otherwise 0.

### Playerai_UpdateRoundLimits

```c
void Playerai_UpdateRoundLimits(PlayerWorldActorTables *world);
```

Counts the time limit down, ends the round on expiry, a reached score limit or all players out, unless paused or locked.

Behavior:

- The round clock runs down, and the round ends on timeout, on the score limit or when every player is out. Pause and locks hold it.

Parameters:

- `world`: World with the players.

### Playerai_StopInactivePlayerSounds

```c
void Playerai_StopInactivePlayerSounds(char *game);
```

Stops the sounds of inactive players and updates the actor state of players that are active and not shielded.

Behavior:

- Players who are out of play go quiet, and active players that are not shielded keep their state current.

Parameters:

- `game`: Menu data block with the transient player list.

### Playerai_UpdateViewModelBounds

```c
void Playerai_UpdateViewModelBounds(void *game, void *view);
```

Updates the model bounds of each transient player for a view, with a blob shadow for the view's own player.

Behavior:

- Each player model gets its screen bounds for a view, and the view's own player gets a blob shadow.

Parameters:

- `game`: Menu data block with the transient player list.
- `view`: View being drawn.

### Playerai_DrawPlayerModelsForView

```c
void Playerai_DrawPlayerModelsForView(Shared_MenuData *game, s32 view);
```

Draws the zoom models, the red marker quads and the team aim markers of the players for a view.

Behavior:

- A view shows the zoom models, the red marker quads and the team aim markers of the players.

Parameters:

- `game`: Menu data block with the transient player list.
- `view`: View being drawn.

### Player_DrawMatchCountdown

```c
void Player_DrawMatchCountdown(void *unusedPlayer, ViewState *viewState);
```

Draws the match countdown digits and label over a view while the timer runs, blinking in its last seconds.

Behavior:

- The match countdown digits and label appear over the view while the timer runs, and blink in the last seconds.

Parameters:

- `unusedPlayer`: Player, unused.
- `viewState`: View state with the width and height.

### buildForceMarkerTransform

```c
static inline void buildForceMarkerTransform(Player *player, s32 attract, CVector3 *normal);
```

Builds the force marker transform from a surface normal and stores it in the player.

Parameters:

- `player`: Player that receives the transform.
- `attract`: Attract flag, unused.
- `normal`: Surface normal of the marker.

### Playerai_ToggleForceMarkerEuropean

```c
void Playerai_ToggleForceMarkerEuropean(Player *player, s32 attract);
```

Removes the force marker or places it at the aim point as attract or repulse and posts the localized notice.

Behavior:

- The force marker is placed as an attractor or repeller or removed again, and the notice is shown in the local language.

Parameters:

- `player`: Player whose marker is toggled.
- `attract`: Nonzero for attract, zero for repulse.

### playerHasForce

```c
static inline s32 playerHasForce(ForcePlayer *player, f32 zero);
```

Reports whether the player's force strength is above zero.

Parameters:

- `player`: Force player to test.
- `zero`: Zero value to compare with.

Returns: 1 when the strength is positive, otherwise 0.

### Playerai_ApplyPlayerForces

```c
void Playerai_ApplyPlayerForces(void *listObject, void *bodyObject);
```

Adds the pull or push of every active force marker to the body's velocity and refreshes its direction.

Behavior:

- Each active force marker pulls or pushes the body, so players can be dragged around by another player's marker.

Parameters:

- `listObject`: List of force players.
- `bodyObject`: Body whose velocity and direction are updated.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [achieve_match_setup](../../Include/Achieve/achieve_match_setup.md), [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [player_updatefragtagselection_data_player_updatefragtagselection_data](../../Include/Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.md), [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [approachlocation](../../Include/Common/approachlocation.md), [gameplay_reactions](../../Include/Common/gameplay_reactions.md), [gameplay_round_rules](../../Include/Common/gameplay_round_rules.md), [integerstate2c](../../Include/Common/integerstate2c.md), [menu_ui_providers](../../Include/Common/menu_ui_providers.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_record_and_fragtag_views](../../Include/Common/player_record_and_fragtag_views.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [self](../../Include/Common/self.md), [shared_debugfield](../../Include/Common/shared_debugfield.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [shared_reactioninteraction](../../Include/Render/shared_reactioninteraction.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [cteamselect](cteamselect.md), [contpad](../Engine/contpad.md), [Source/Engine/session](../Engine/session.md), [pakinterfacescreen](../Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: none
- Related Blobs: none
