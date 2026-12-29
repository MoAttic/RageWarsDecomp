<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_updateplayercamera.md) | [Up](../../Home.md) | [Next](weapon.md)

# playerai

Source: `Include/Ai/playerai.h`, `Source/Ai/playerai.c`

## Data

### struct AimPlayer

```c
struct AimPlayer
```

A player record with the aim and lock-on state laid over it.

Behavior:

- Aiming reads the player through player and keeps its crosshair springs and target lock in the overlay at 0x788, where the player record names the words after the controller reset that clears them.

## Functions

### Playerai_AdvanceRouteCursor

```c
void Playerai_AdvanceRouteCursor(Cursor *cursor);
```

Pointer hazard: A clip mode other than 0 or 1 leaves frame outside the route once it passes an end.

Steps a route cursor one frame along its platform route, looping or turning around at the ends.

Behavior:

- Looks up the route record for cursor->clip in g_world and copies frame into previous. States 1 and 2 set state to 1 and increment frame; states 3 and 4 set state to 3 and decrement it. Past an end, clip mode 1 wraps to the other end; mode 0 reflects to the second frame from that end and flips the direction state. Any other state changes only previous.

Parameters:

- `cursor`: Route cursor holding the route index, current and previous frame, and direction state.

### Playerai_InitializeRouteCursor

```c
void Playerai_InitializeRouteCursor(RouteCursorState *cursorState, s32 initialState, void *position);
```

Starts a forward-moving route cursor at the route frame nearest to a position.

Behavior:

- Sets state to 1, stores the route index in clip, sets frame from Scene_FindNearestRouteFrame on g_world and clears previous to 0.

Parameters:

- `cursorState`: Route cursor to initialize.
- `initialState`: Platform route index, stored in clip (not a direction state).
- `position`: World position to search from.

### Playerai_GetRouteCursorPoint

```c
PathMotionWaypoint *Playerai_GetRouteCursorPoint(Cursor *cursor);
```

Pointer hazard: Neither the route index nor the frame is range checked.

Returns the route point at the cursor's current frame.

Behavior:

- Returns Scene_GetPlatformRoutePoint of g_world for cursor->clip and cursor->frame.

Parameters:

- `cursor`: Route cursor.

Returns: Pointer into the route's point table.

### Playerai_GetRouteCursorNextPoint

```c
PathMotionWaypoint *Playerai_GetRouteCursorNextPoint(Cursor *cursor);
```

Pointer hazard: Neither the route index nor the frame is range checked.

Returns the route point at the cursor's previous frame, despite the name.

Behavior:

- Returns Scene_GetPlatformRoutePoint of g_world for cursor->clip and cursor->previous, the frame held before the last advance (0 right after initialization).

Parameters:

- `cursor`: Route cursor.

Returns: Pointer into the route's point table.

### Playerai_InitializeCompactAnimationState

```c
void Playerai_InitializeCompactAnimationState(CompactAnimationState *record);
```

Sets an actor definition header to its defaults.

Behavior:

- Writes gate = 1, kind = 0, character = 0, first = 0 and send = -1.

Parameters:

- `record`: Header to initialize.

### Playerai_EmptyWeaponEffectHook

```c
void Playerai_EmptyWeaponEffectHook(void *effect, void *player);
```

Provides an empty weapon effect hook.

Behavior:

- Does nothing; it only reserves a 16 byte stack frame.

Parameters:

- `effect`: Weapon effect record, unused.
- `player`: Owning player, unused.

### Playerai_DrawAnimatedSprite

```c
void Playerai_DrawAnimatedSprite(char *object, char *camera);
```

Draws a player's animated effect model into a camera view with its own matrix and fixed lighting.

Behavior:

- Invalidates material keys and returns if the model is 0 or active is 0. Otherwise appends perspective and bilinear commands to g_displayListCursor, clears the depth rectangle of the camera view, builds a scale, yaw, pitch and translate matrix, and stores it in fixed point inside the object, in the slot chosen by g_lightingBufferIndex. Video mode index 2 rescales it first. Queues the model with g_playerModelLighting, flushes the batch, then resets color dither and the alpha override.

Parameters:

- `object`: AnimationSprite record with model, active flag, scale, angles, position and matrix buffers.
- `camera`: GameplayCamera whose view rectangle is used.

### reactionText

```c
static inline char *reactionText(void *text, MenuSettings *settings);
```

Pointer hazard: The language index is not range checked.

Selects the current language's string from a per-language text pointer table (European builds).

Behavior:

- Returns entry settings->language of the pointer table at text.

Parameters:

- `text`: Table of string pointers, one per language.
- `settings`: Menu settings supplying the language index.

Returns: The selected string.

### nextMessage

```c
static inline void nextMessage(s32 *next);
```

Advances a message slot index around the four-entry message ring.

Behavior:

- Increments the value and reduces it modulo 4.

Parameters:

- `next`: Slot index updated in place.

### Player_PostKillMessages

```c
void Player_PostKillMessages(Shared_ReactionPlayer *killer, Shared_ReactionPlayer *victim, Shared_ReactionInteraction *interaction);
```

Posts the frag tag or capture the flag kill messages to the dead player's and the scorer's views.

Behavior:

- Returns unless the match is local. For two different players it returns unless the first one's profile byte 0x8F (the frag tag or flag marker) is set, and unless frag tag or capture the flag is on. It formats "tagged by" or "killed by" plus a name, and "you tagged" plus a name, into each player's four-slot message ring; capture the flag adds one follow-up line each. Messages are posted only where the player has a view. Finally advances the second player's messageNext, also when killer equals victim.

Parameters:

- `killer`: Despite the name, the player who died (the only caller passes the damaged player).
- `victim`: Despite the name, the player credited with the kill.
- `interaction`: Damage packet, unused.

Note: Capture the flag reuses the frag tag "you tagged" string for the scorer.

### Playerai_ApplyDamagePacket

```c
void Playerai_ApplyDamagePacket(struct Shared_ReactionActor *attacker, void *damageState, struct Shared_ReactionInteraction *packet);
```

Original bug: A killing hit from projectile type 1003 or 1046 increments special_hits through the credited player without checking that one was found.

Pointer hazard: packet is tested for NULL but then dereferenced by the normal damage path anyway.

Applies a damage packet to a player and, on death, records kill statistics and scores.

Behavior:

- Does nothing during cinema or when g_gameSettings.flags bit 0 is set. Some projectile types only stun and return, add stun, heal (reactionFlags 0x1000) or zero the damage. Otherwise calls Playerai_CreditDamageSource and Player_ApplyPlayerDamage, sets hitDirection, counts g_playerHitCounts and marks a bot's lastAttacker. On the first processed death with a credited player it updates kill and death tables, kill history, lastKiller, scores, g_teamScores and navigation node counters, posts messages and retires the victim's particles. A suicide lowers the score; frag tag and flag modes keep the team score.

Parameters:

- `attacker`: Actor record of the DAMAGED player (its player field takes the damage).
- `damageState`: Damage state, unused.
- `packet`: Damage packet with source object, amount and flags; its amount may be rewritten.

### Player_DrawPlayerBodyAndWeapon

```c
void Player_DrawPlayerBodyAndWeapon(LevelActor *actor, s32 animationContext, Draw *context);
```

Draws a player's body, with stun, tint or overlay effects, followed by its held weapon model.

Behavior:

- While cooldown (stun) is positive, draws the body with a green (flags 0x4000) or blue model fill and returns the fill globals and flag 0x8000 to normal. Otherwise skips dead tagged or overkilled players in local matches, then draws tinted (flags 0x20) or normal plus a color overlay while opacity is positive. Sets actor->team to the frag tag skin or definition default. The weapon is drawn unless the state is 15, 17 or 18, the player is tagged in frag tag, dead, flags 0x20, or uses the frag tag model.

Parameters:

- `actor`: Player's level actor; controller points to the player.
- `animationContext`: Passed to Player_DrawTintedPlayer.
- `context`: Draw context holding the body model.

### Playerai_InitializeMovementAndAim

```c
void Playerai_InitializeMovementAndAim(void *playerObject);
```

Resets a player's movement, aim, bob and camera state and binds its controller profile.

Behavior:

- Initializes the tuning block with g_botControllerProfile for computer players or g_controllerProfiles[slot] otherwise. Clears motion, pitch, sway, crouch, charge and controller fields, sets baseHeight from the owner height, copies pos into previousPosition and previousTarget, takes heightDelta from the definition (0 without one), requests player state 2 and clears profile->roundFlags[0].

Parameters:

- `playerObject`: Player to initialize; its profile MUST be valid.

### containsFire

```c
static __inline__ s32 containsFire(s16 **entries, s32 effect);
```

Tests whether any of a weapon's fire class records belongs to an effect.

Behavior:

- Scans up to three record pointers, stopping at the first NULL, and compares each record's third halfword with the effect id.

Parameters:

- `entries`: Table of up to three fire record pointers.
- `effect`: Effect id to find.

Returns: 1 when a record matches, otherwise 0.

### Playerai_DispatchWeaponFireEffect

```c
void Playerai_DispatchWeaponFireEffect(AimPlayer *aimPlayer, s32 effect);
```

Fires a weapon effect for a player, spending ammo, advancing the fire animation and counting the shot.

Behavior:

- Returns for states below 2, 16 and 17. Ammo is spent when the effect matches the weapon's fire records, or for weapons 0 and 16 (which spend none); an emptied weapon whose slot type is 3 or 7 is removed. That path also advances the fire animation or consumes its timer and clears animationPending. Always spawns the group with Particle_SpawnEffectGroup, decrements effectResetFlag for effects 1044 and 1069 and increments g_playerCountedShots except for weapons 9, 20 and 21. Some effect ids leave gear set to 1.

Parameters:

- `aimPlayer`: Firing player.
- `effect`: Effect group id.

### Player_ResetPlayerWeapons

```c
void Player_ResetPlayerWeapons(struct Player *player);
```

Resets a player's ammo and weapon slots for a round and selects the starting weapon.

Behavior:

- Clears the ammo and owned flags. In local matches with a definition, applies the profile, level or option unlocks by controllerMode, first emptying slots 1 to 21 unless a tagged frag tag player. Gives ammo 100/100/50 without a definition, else 50. Selects weapon 16 (state 17), 17 (state 18), 0 (tagged in frag tag), the definition loadout for computer players, or the first slot marked 1. In local matches loads the weapon animation table and count.

Parameters:

- `player`: Player to reset.

### Player_PlacePlayerAtSpawnPoint

```c
void Player_PlacePlayerAtSpawnPoint(struct Player *player, s32 model, s32 scale, s32 reset);
```

Moves a player to a spawn point matching a key and refreshes its floor and navigation cell.

Behavior:

- Stops the player's sounds and resets its controller profile mode. In local matches picks, from up to 32 matching points, the one farthest from its nearest player. Otherwise uses the first match; if that lies in another link sequence, or nothing matches, calls Scene_SetSelection. On placement writes position, yaw and floor and calls Player_InitActorHudState. Always stores the nearest navigation point in the AI controller.

Parameters:

- `player`: Player to place.
- `model`: Spawn object key.
- `scale`: Selection mode passed to Scene_SetSelection.
- `reset`: Nonzero clears reservedWord864 and reservedWord868.

### Player_UpdateFragTagSelection

```c
void Player_UpdateFragTagSelection(s8 *world);
```

Runs the frag tag state machine that picks and revives the tagged players.

Behavior:

- Acts only in frag tag outside cinema. Ends the round on a total score win. Otherwise, by m_FragTagMode: resets everyone, chooses a random or next player, spins an icon over eligible players until the tick count expires, or flips every player's tag after a countdown. Newly tagged players get the marker, a sound and a respawn; tagged health is counters.mask, others get character health plus any controller mode 1 bonus. Updates player health, camera sprites, the timers and possibly music playback.

Parameters:

- `world`: World block holding the player list.

Note: The rotating states restore the same chosen player once per eligible player plus one, not each player.

### Weapons_CountRelease

```c
static inline void Weapons_CountRelease(s16 *counter);
```

Adds one point to a halfword score counter.

Behavior:

- Increments the value at counter.

Parameters:

- `counter`: Counter to increment.

### Weapons_CountPlayersIn

```c
static inline s32 Weapons_CountPlayersIn(Round *round);
```

Counts the players of a round that are not sitting out.

Behavior:

- Walks the player list and counts records whose profile assigned byte is 0.

Parameters:

- `round`: Round holding the player list.

Returns: Number of such players.

### Weapons_FindWaitingPlayer

```c
static inline Player *Weapons_FindWaitingPlayer(Round *round);
```

Finds the first player waiting to come back into a round.

Behavior:

- Returns the first list entry whose profile bonus or assigned byte is 1.

Parameters:

- `round`: Round holding the player list.

Returns: The waiting player, or NULL.

### Player_ReleaseWaitingPlayer

```c
void Player_ReleaseWaitingPlayer(Round *round);
```

Lets a waiting player back into a capture the flag round and checks for a team point win.

Behavior:

- Acts only in capture the flag outside cinema with at least one player in. Clears g_ctfWaitingPlayerFlag if someone waits. In CTF mode 0 (or unlisted) revives the first waiting player and sets mode 3; in mode 1 sets mode 2, revives that player and adds a point to it. Then calls Playerai_EndRound if Player_CheckTeamPointWin succeeds and the round has not ended.

Parameters:

- `round`: Round holding the player list.

### currentGame

```c
static inline Shared_Game *currentGame(void);
```

Gives access to the shared game settings record.

Behavior:

- Returns the address of g_gameSettings.

Returns: Pointer to g_gameSettings.

### gameStatus

```c
static inline CGameStatus *gameStatus(void);
```

Gives access to the match status counters.

Behavior:

- Returns the address of g_gameSettings.counters.

Returns: Pointer to the counters.

### Player_CheckScoreLimit

```c
s32 Player_CheckScoreLimit(Round *round);
```

Original bug: In VERSION_US the zero-limit check covers only team matches, and frag tag stores a limit of 0, so any player score of 0 or more counts as reaching it. Other versions return 0 for a zero limit.

Pointer hazard: In team matches with a controller mode set, the search for an enabled player slot is unbounded.

Reports whether a team or player has reached the match score limit (counters.mode).

Behavior:

- Returns 0 during cinema and, per version, for a limit of 0. Team matches test the five team scores, others every player's score. With a controller mode set it writes counters.humanWon by whether the winner is the human team or a human player (index below 4); in mode 1 a computer winner is ignored.

Parameters:

- `round`: Round whose player list is scanned in non-team matches.

Returns: 1 when the limit is reached, otherwise 0.

### player_at

```c
static inline Player *player_at(PlayerWorldActorTables *world, u32 index);
```

Fetches a player by its position in the world player list.

Behavior:

- Walks the list from world->players, only for indices below 8.

Parameters:

- `world`: World holding the player list.
- `index`: Zero-based list position.

Returns: The player, or NULL when the index is 8 or more or past the list end.

### Player_CheckTotalScoreWin

```c
s32 Player_CheckTotalScoreWin(Root *root);
```

Reports whether one player's summed score against the other seven reaches the total score target.

Behavior:

- Returns 0 when the target (match rules totalScoreTarget) is 0. For each player sums its eight per-opponent scores, skipping its own index. With a trial kind set, writes humanWon by whether the winner has an index below 4; in trial kind 1 a computer winner is ignored.

Parameters:

- `root`: Root holding the player list.

Returns: 1 when a qualifying player reaches the target, otherwise 0.

### Player_CheckTeamPointWin

```c
s32 Player_CheckTeamPointWin(struct Shared_World *world);
```

Pointer hazard: The search for an enabled player record is unbounded.

Reports whether a team has reached the point target, recording whether it is the human team.

Behavior:

- Returns 0 when the match rules pointTarget is 0. With a trial kind set, the human team is that of the first enabled player record. Scans five team point totals: a human team win sets humanWon to 1; another team's win clears it and counts only when no trial kind is set.

Parameters:

- `world`: World, unused.

Returns: 1 for a counted win, otherwise 0.

### Playerai_UpdateRoundLimits

```c
void Playerai_UpdateRoundLimits(PlayerWorldActorTables *world);
```

Runs the round clock and ends the round on time, score limit or elimination.

Behavior:

- Does nothing during cinema, after the round ended, or when settings.local is 0. With no live menu messages it subtracts g_frameElapsedTime from timeLimit while players are active and the clock is not paused; expiry ends the round (humanWon = 0 in trial kind 3). A positive score limit ends it outside frag tag. In last standing matches it ends when every displayed player has 0 health and sets humanWon to 1; if a character 14 is displayed this waits for rounds to reach 3.

Parameters:

- `world`: World holding the player list.

### Playerai_StopInactivePlayerSounds

```c
void Playerai_StopInactivePlayerSounds(char *game);
```

Silences out-of-play players and keeps the animation state of unshielded players advancing.

Behavior:

- Returns in round states 8 and 11. For each player, during a cinema window or when the halfword at 0x5EA is 0, stops and clears both voice handles. Otherwise, while g_frontendScreenStatus.status[7] is 0 and the camera is not shielded, updates the actor controller (and root displacement once cooldown is 0 or less), restores g_frameElapsedTime and saves position, yaw, source handle and resource block.

Parameters:

- `game`: Menu data block holding the transient player list.

### Playerai_UpdateViewModelBounds

```c
void Playerai_UpdateViewModelBounds(void *game, void *view);
```

Updates the bounds of player models for a view and draws the blob shadow of the view's own player.

Behavior:

- For each player with a camera and model flag 0x40000, loads the model resource, updates bounds and unlocks it. The view's own player with camera bobSuppressed 0 uses the second actor part and also gets GameObject_DrawBlobShadow toward the camera; all others use the first actor part.

Parameters:

- `game`: Menu data block holding the transient player list.
- `view`: Camera being drawn.

### sessionStatus

```c
static inline CGameStatus *sessionStatus(void);
```

Gives access to the status counters of the running session.

Behavior:

- Returns the address of g_gameSession.match.settings.counters.

Returns: Pointer to the counters.

### Playerai_DrawPlayerModelsForCamera

```c
void Playerai_DrawPlayerModelsForCamera(Shared_MenuData *game, s32 view);
```

Pointer hazard: In team matches the player found for the view is dereferenced without a NULL check.

Draws the per-view player markers: force markers, the red marker quad and teammate aim markers.

Behavior:

- For every player with zoom above 0, queues model 3204 (zoomMode set) or 3205 at its transform1600. The view's own player with an overlay gets Weaponai_DrawRedMarkerQuad. In team or capture the flag matches, teammates of the viewer (not the viewer) get Playerai_DrawAimMarker. Runs inside one model batch.

Parameters:

- `game`: Menu data block holding the transient player list.
- `view`: Camera address of the view being drawn.

### Player_DrawMatchCountdown

```c
void Player_DrawMatchCountdown(void *unusedPlayer, ViewState *viewState);
```

Draws the remaining match time as minutes and seconds over a view.

Behavior:

- Returns during cinema or when the timer (counters.timeLimit, 15 units per second) is 0 or less. Under one minute and 30 seconds it is hidden 5 of every 15 frames. Position and scale depend on the view size, g_playerWeaponClassMode and the video mode. Draws two numbers and the separator text.

Parameters:

- `unusedPlayer`: Unused.
- `viewState`: View supplying width and height.

### buildForceMarkerTransform

```c
static inline void buildForceMarkerTransform(Player *player, s32 attract, CVector3 *normal);
```

Builds the force marker matrix at the player's aim position, facing along a surface normal (European builds).

Behavior:

- Builds a direction matrix from normal, offsets it 5.12 units along the normal from aimPosition and writes the fixed point result to player->transform1600.

Parameters:

- `player`: Player owning the marker.
- `attract`: Unused.
- `normal`: Surface normal at the marker.

### Playerai_ToggleForceMarkerEuropean

```c
void Playerai_ToggleForceMarkerEuropean(Player *player, s32 attract);
```

Places the player's attract or repulse force marker at its aim point, or removes an active one (European builds).

Behavior:

- Does nothing without aimTarget. If zoom (marker time) is above 0 clears it; otherwise copies aimPoint to aimPosition, sets zoomMode and the duration and builds the transform. Plays sound 1400 and, when the player has a camera, posts the localized removed, attract or repulse message.

Parameters:

- `player`: Player whose marker is toggled.
- `attract`: Nonzero for attract, 0 for repulse.

### playerHasForce

```c
static inline s32 playerHasForce(Player *player, f32 zero);
```

Tests whether a player's force marker strength is positive.

Behavior:

- Compares player->zoom, the marker strength, against the supplied zero.

Parameters:

- `player`: Force player to test.
- `zero`: Value compared against, 0.0 from the caller.

Returns: 1 when strength exceeds zero, otherwise 0.

### Playerai_ApplyPlayerForces

```c
void Playerai_ApplyPlayerForces(void *listObject, void *bodyObject);
```

Adds the pull or push of every active force marker to a body's velocity.

Behavior:

- For each listed player that is active with positive strength, takes the unit vector from the body to the marker and scales it by g_playerForceMarkerStrength over squared distance (times the frame time when below 1), negated for repulse and weighted by its alignment with the velocity. Adds it to velocity. If any marker applied, sets direction to the normalized velocity.

Parameters:

- `listObject`: Record holding the force player list head.
- `bodyObject`: Moving body whose velocity and direction are written.

Note: At squared distance at or below g_playerForceMarkerMaximumDistance the unscaled unit vector toward the marker is added, even for repulse.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [Include/Ai/Nav/Patrol/patrol](../../Include/Ai/Nav/Patrol/patrol.md), [Include/Ai/Weapon/weapon](../../Include/Ai/Weapon/weapon.md), [aiprofile](../../Include/Common/aiprofile.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [approachlocation](../../Include/Common/approachlocation.md), [characterselectionroot](../../Include/Common/characterselectionroot.md), [gameplay_reactions](../../Include/Common/gameplay_reactions.md), [integerstate2c](../../Include/Common/integerstate2c.md), [menu_ui_providers](../../Include/Common/menu_ui_providers.md), [menulistscreen](../../Include/Common/menulistscreen.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [player_score_table](../../Include/Common/player_score_table.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [self](../../Include/Common/self.md), [shared_debugfield](../../Include/Common/shared_debugfield.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector4f](../../Include/Common/vector4f.md), [weapon_unlock_presets](../../Include/Common/weapon_unlock_presets.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [Include/Render/movingai](../../Include/Render/movingai.md), [rangenode](../../Include/Render/rangenode.md), [shared_reactioninteraction](../../Include/Render/shared_reactioninteraction.md), [player_inventory](../../Include/Weapons/player_inventory.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [cteamselect](cteamselect.md), [player_updateplayercamera](player_updateplayercamera.md), [contpad](../Engine/contpad.md), [Source/Engine/session](../Engine/session.md), [pakinterfacescreen](../Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: [Source/Ai/player](player.md)
- Related Blobs: none
