<!-- cakeunbake:generated, do not edit by hand -->

[Prev](options.md) | [Up](../Home.md) | [Next](pause.md)

# ovlgame

Source: `Source/ovlgame.c`

## Data

None.

## Functions

### Ovlgame_InitializeSceneEffectPool

```c
void Ovlgame_InitializeSceneEffectPool(struct CAnimPool *animationPool);
```

Fills the free list of the scene effect pool.

Behavior:

- Both lists start empty, and all 32 effects are free for use.

Parameters:

- `animationPool`: Pool to initialize.

### Ovlgame_InitializeControllerSession

```c
s16 Ovlgame_InitializeControllerSession(void);
```

Resets the controller and profile state for a new session: sets up the controller queues, clears the pak state of every port and finds the connected controllers.

Behavior:

- Controller queues are set up and every port is reset, so the session knows which pads are connected.

Returns: The lowest connected controller port, or -1.

Note: Ports are visited from 3 down to 0. Ovlgame_ResetControllerProfile decides which ones count in g_connectedControllerProfileCount, and the lowest one stays in g_firstConnectedControllerPort.

### Ovlgame_ResetControllerProfile

```c
s32 Ovlgame_ResetControllerProfile(ControllerProfile *profile, s32 port);
```

Resets a controller profile for a port.

Behavior:

- All input state of the profile is cleared and the button histories start fresh.

Parameters:

- `profile`: Profile to reset.
- `port`: Port number of the pad.

Returns: Whether a controller is connected on the port.

### Effect_InitEffectPool

```c
void Effect_InitEffectPool(EffectSlotPool *world);
```

Initialises the pool of 32 effect slots in a world record: threads them into a free list (slot 0 has no predecessor, slot 31 no successor), empties the live list, sets up the two shared effect definitions and points every slot at the default definition through SetN64_InitializeEffectSlot.

Behavior:

- The 32 effect slots are linked into the free list and the default and bounded effect definitions are prepared.

Parameters:

- `world`: Effect pool to reset.

### Ovlgame_InitializeRenderDirection

```c
void Ovlgame_InitializeRenderDirection(RenderSettings *state);
```

Sets the default light direction of the render settings.

Behavior:

- The render direction is the normalised default effect direction, and the settings are marked ready.

Parameters:

- `state`: Render settings to fill.

### Match_InitParticleQuad

```c
s32 Match_InitParticleQuad(void);
```

Builds the unit quad that particles are drawn with.

Behavior:

- Four vertices form a white square facing the camera with texture coordinates over the whole texture.

Returns: Result of the build.

### Match_ResetMatchControllerState

```c
void Match_ResetMatchControllerState(char *match);
```

Resets the controller and team state of a match.

Behavior:

- Rumble and player controllers are freed, team modes are switched off, and the session targets phase 2.

Parameters:

- `match`: Game session to reset.

### Match_ResetGameClockAndSelectSpawn

```c
void Match_ResetGameClockAndSelectSpawn(GameSession *gameSession);
```

Asks Scene_FindPlacedObjectsByKey_Match about g_world_AchieveUpdateresultsscreen with a minus-one selector, clears the words of g_gameSettings.counters and puts the object at gameSession into state 0xC with byte 0x26DC1 set to two and the selector, or zero when the lookup failed, stored at 0x26DD8.

Behavior:

- The game clock restarts at zero and the session targets state 12 with the placed object found for the spawn.

Parameters:

- `gameSession`: Session to update.

### Match_StartMatchTransition

```c
void Match_StartMatchTransition(GameSession *session, s32 key);
```

Starts the fade out of the session into the match: keeps key as the session selector when Scene_FindPlacedObjectsByKey finds a placed object for it (else 0), restarts the game clock and targets mode 13 when the local player has a transition pending, otherwise mode 12.

Behavior:

- The match clock restarts and the session fades out toward the match, to mode 13 when a transition is pending and otherwise to mode 12.

Parameters:

- `session`: Session to update.
- `key`: Placed object key for the spawn.

### Hud_InitializeWorldActorPools

```c
void Hud_InitializeWorldActorPools(RibbonWorld *world);
```

Initialises the actor world: builds the two list pools (0x20 shapes of 0x54 bytes, 3 tails of 0x1C), links the 96 actors of 0xB8 bytes into the actor list, empties the record list and its 10 cells, links the 100 records of 0x50 bytes into it, clears the mode and cursor words and finishes through Fx_UpdateEffectLists.

Behavior:

- The ribbon pools, the 96 actors and the 100 projected mark records start free and ready, and the effect lists are updated once.

Parameters:

- `world`: Ribbon world to initialize.

### Hud_ResetHudCharTables

```c
void Hud_ResetHudCharTables(Hud *hud);
```

Resets the hud: clears the four words at 0x90, runs Hud_EmptyCallback and OnScreen_LoadFontTexture, then fills the two 0x100-byte tables at 0xC8 and 0x1C8 from the pair lists g_hudPrimaryByteLookupSource and g_hudSecondaryByteLookupSource (0x75 pairs each, 0x5C in de).

Behavior:

- The hud words are cleared, the font texture is loaded and both glyph lookup tables are rebuilt.

Parameters:

- `hud`: Hud to reset.

### Hud_EmptyCallback

```c
void Hud_EmptyCallback(void);
```

Does nothing.

Behavior:

- Calling it has no effect.

### Hud_StartPanelMovers

```c
void Hud_StartPanelMovers(Hud *panel);
```

Starts the HUD's two movers: each is reset to (0, -0x28) and (0, -0x14) with its enable word cleared, and given its frame table (g_hudUpperPanelMoverScript, g_hudLowerPanelMoverScript) through OnScreen_StartMoverScript.

Behavior:

- Both panel bars start disabled at their off screen positions and begin their slide scripts.

Parameters:

- `panel`: Hud whose two panel bars start moving.

---

## Related

- Uses: [effectcontribution](../Include/Common/effectcontribution.md), [level_input](../Include/Common/level_input.md), [packed](../Include/Common/packed.md), [pakqueuestate](../Include/Common/pakqueuestate.md), [player_score_table](../Include/Common/player_score_table.md), [resident_event_handler](../Include/Common/resident_event_handler.md), [Include/Common/results](../Include/Common/results.md), [rg](../Include/Common/rg.md), [runtime_declarations](../Include/Common/runtime_declarations.md), [sharedplayer](../Include/Common/sharedplayer.md), [vector4f](../Include/Common/vector4f.md), [scene_dispatchandrecyclequeuedtriggers](../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [types](../Include/types.md), [Source/Engine/session](Engine/session.md)
- Used By: none
- Related Blobs: none
