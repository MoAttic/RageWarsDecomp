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

No docblock yet.

### Ovlgame_InitializeControllerSession

```c
s16 Ovlgame_InitializeControllerSession(void);
```

No docblock yet.

### Ovlgame_ResetControllerProfile

```c
s32 Ovlgame_ResetControllerProfile(ControllerProfile *profile, s32 port);
```

No docblock yet.

### Effect_InitEffectPool

```c
void Effect_InitEffectPool(EffectSlotPool *world);
```

No docblock yet.

### Ovlgame_InitializeRenderDirection

```c
void Ovlgame_InitializeRenderDirection(RenderSettings *state);
```

No docblock yet.

### Match_InitParticleQuad

```c
s32 Match_InitParticleQuad(void);
```

No docblock yet.

### Match_ResetMatchControllerState

```c
void Match_ResetMatchControllerState(char *match);
```

No docblock yet.

### Match_ResetGameClockAndSelectSpawn

```c
void Match_ResetGameClockAndSelectSpawn(GameSession *gameSession);
```

No docblock yet.

### Match_StartMatchTransition

```c
void Match_StartMatchTransition(GameSession *session, s32 key);
```

No docblock yet.

### Hud_InitializeWorldActorPools

```c
void Hud_InitializeWorldActorPools(RibbonWorld *world);
```

No docblock yet.

### Hud_ResetHudCharTables

```c
void Hud_ResetHudCharTables(Hud *hud);
```

No docblock yet.

### Hud_EmptyCallback

```c
void Hud_EmptyCallback(void);
```

No docblock yet.

### Hud_StartPanelMovers

```c
void Hud_StartPanelMovers(Hud *panel);
```

No docblock yet.

---

## Related

- Uses: [effectcontribution](../Include/Common/effectcontribution.md), [pakqueuestate](../Include/Common/pakqueuestate.md), [rg](../Include/Common/rg.md), [runtime_declarations](../Include/Common/runtime_declarations.md), [scene_dispatchandrecyclequeuedtriggers](../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [types](../Include/types.md), [Source/Engine/session](Engine/session.md)
- Used By: none
- Related Blobs: none
