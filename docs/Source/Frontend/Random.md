<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Profilereset) | [Up](Home) | [Next](Resident)

# Random

Source: `Source/Frontend/random.c`

## Data

None.

## Functions

### Random_AddStageOpponent

```c
s32 Random_AddStageOpponent(u8 *request);
```

No docblock yet.

### Random_SetupRandomTeams

```c
void Random_SetupRandomTeams(void);
```

No docblock yet.

### Random_SetMenuChoiceResult

```c
void Random_SetMenuChoiceResult(s32 value);
```

No docblock yet.

### Random_SetSelectedStage

```c
void Random_SetSelectedStage(s32 first, s32 second);
```

No docblock yet.

### Random_ReplaceTextOccurrences

```c
void Random_ReplaceTextOccurrences(char *text, char *find, char *replacement);
```

No docblock yet.

### Random_StartFragTagMatch

```c
void Random_StartFragTagMatch(void);
```

No docblock yet.

### Random_StartCaptureTheFlagMatch

```c
void Random_StartCaptureTheFlagMatch(void);
```

No docblock yet.

### Random_StartTeamMatch

```c
void Random_StartTeamMatch(void);
```

No docblock yet.

### Random_StartIndividualMatch

```c
void Random_StartIndividualMatch(void);
```

No docblock yet.

### GameCounters

```c
static inline CGameStatus *GameCounters(void);
```

No docblock yet.

### Random_InitGameStatus

```c
void Random_InitGameStatus(f32 duration, s32 mode, s32 fragTagLimit, s32 otherLimit, s32 fragTagOn, s32 teams, s32 ctfOn);
```

No docblock yet.

### Random_GetStageTransitionResource

```c
s32 Random_GetStageTransitionResource(void);
```

No docblock yet.

### characterAvailable

```c
static inline s32 characterAvailable(s32 character, s32 firstUniqueCharacter, s32 secondUniqueCharacter);
```

No docblock yet.

### Random_ChooseRandomCharacter

```c
s32 Random_ChooseRandomCharacter(void);
```

No docblock yet.

---

## Related

- Uses: [LevelGoal](LevelGoal), [PlayerJoinRequests](PlayerJoinRequests), [Stagepreset](Stagepreset)
- Used By: none
- Related Blobs: none
