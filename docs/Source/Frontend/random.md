<!-- cakeunbake:generated, do not edit by hand -->

[Prev](profilereset.md) | [Up](../../Home.md) | [Next](resident.md)

# random

Source: `Source/Frontend/random.c`

## Data

None.

## Functions

### Random_AddStageOpponent

```c
s32 Random_AddStageOpponent(u8 *request);
```

Original bug: When slots 1 to 7 are all enabled the search ends at slot 0 and overwrites it, so the -1 result is never returned.

Seats a preset opponent in the highest player slot that is not already enabled.

Behavior:

- Sets the slot locked, enabled and numbered, resolves the character (a random one for byte value 20) and team (random for 3, capped at 2), copies the rank and writes the character's display name into the slot.

Parameters:

- `request`: three bytes: character index plus one, team (0 to 3) and rank.

Returns: the slot used.

### Random_SetupRandomTeams

```c
void Random_SetupRandomTeams(void);
```

Sets up a random attract mode match of two to four players.

Behavior:

- Disables all eight slots, then fills slots from 4 with characters shuffled from a set of four, random variants and names; one, two or four seats are left unlocked and the rest locked. Sets the game mode fields and a level goal of kind 2 with a random arena.

### Random_SetMenuChoiceResult

```c
void Random_SetMenuChoiceResult(s32 value);
```

Posts a menu choice for whoever is waiting on the selection reply.

Behavior:

- Sets g_selectionMessageReply.ready to 1 and writes the value to the word before it.

Parameters:

- `value`: choice code to post.

### Random_SetSelectedStage

```c
void Random_SetSelectedStage(s32 first, s32 second);
```

Records the stage chosen for the next match.

Behavior:

- Writes second to g_selectedLevelId and first to the word immediately before it.

Parameters:

- `first`: companion value, such as the cup or category of the stage.
- `second`: level id of the stage.

### Random_ReplaceTextOccurrences

```c
void Random_ReplaceTextOccurrences(char *text, char *find, char *replacement);
```

Pointer hazard: Neither buffer is bounds checked: a result of 200 bytes or more overruns the stack, and a replacement that contains find never terminates.

Replaces every occurrence of a string within a text, in place.

Behavior:

- Repeatedly finds the search string, rebuilds the text in a 200-byte stack buffer with the replacement and copies it back over the original, until no occurrence remains.

Parameters:

- `text`: NUL-terminated text to edit; MUST have room for the expanded result.
- `find`: NUL-terminated string to search for; SHOULD NOT be empty.
- `replacement`: NUL-terminated string written in place of each match; MUST NOT contain find.

### Random_StartFragTagMatch

```c
void Random_StartFragTagMatch(void);
```

Starts a frag tag match with its limits taken from the stage preset or from the menu settings.

Behavior:

- Uses g_currentStagePreset when controllerMode is nonzero and the menu settings otherwise, initialises the match status with frag tag on and teams and capture the flag off, then starts the match transition with the stage transition resource.

### Random_StartCaptureTheFlagMatch

```c
void Random_StartCaptureTheFlagMatch(void);
```

Starts a capture the flag match with its limits taken from the stage preset or from the menu settings.

Behavior:

- Uses g_currentStagePreset when controllerMode is nonzero and the menu settings otherwise, initialises the match status with teams and capture the flag on, then starts the match transition with the stage transition resource.

### Random_StartTeamMatch

```c
void Random_StartTeamMatch(void);
```

Starts a team match with its limits taken from the stage preset or from the menu settings.

Behavior:

- Uses g_currentStagePreset when controllerMode is nonzero and the menu settings otherwise, initialises the match status with team play on, then starts the match transition with the stage transition resource.

### Random_StartIndividualMatch

```c
void Random_StartIndividualMatch(void);
```

Starts an individual match with its limits taken from the stage preset or from the menu settings.

Behavior:

- Uses g_currentStagePreset when controllerMode is nonzero and the menu settings otherwise, initialises the match status with frag tag, teams and capture the flag off, then starts the match transition with the stage transition resource.

### GameCounters

```c
static inline CGameStatus *GameCounters(void);
```

Gives the match status block held in the game settings.

Behavior:

- Returns the address of g_gameSettings.counters. Changes no state.

Returns: the match status block.

### Random_InitGameStatus

```c
void Random_InitGameStatus(f32 duration, s32 mode, s32 fragTagLimit, s32 otherLimit, s32 fragTagOn, s32 teams, s32 ctfOn);
```

Resets the match status block to the given limits and mode switches.

Behavior:

- Writes the limits and switches to g_gameSettings.counters, sets the time limit to duration times 900 (15 in controller modes 2 and 3, -1 for zero), sets mask to 0xA00 and clears the elapsed time, round, flag carrier, scores and counts.

Parameters:

- `duration`: time limit before scaling; 0 means no limit.
- `mode`: value stored in the status mode field.
- `fragTagLimit`: frag tag limit.
- `otherLimit`: second score limit.
- `fragTagOn`: nonzero switches frag tag on.
- `teams`: nonzero switches team play on.
- `ctfOn`: nonzero switches capture the flag on.

### Random_GetStageTransitionResource

```c
s32 Random_GetStageTransitionResource(void);
```

Computes the resource id of the transition into the selected stage.

Behavior:

- Returns 3010 plus ten times an index: the second halfword of the selected level's data in controller mode 1, and g_selectedLevelId otherwise. Changes no state.

Returns: the transition resource id.

### characterAvailable

```c
static inline s32 characterAvailable(s32 character, s32 firstUniqueCharacter, s32 secondUniqueCharacter);
```

Tells whether a character can be assigned without duplicating one of the two exclusive characters.

Behavior:

- Scans the eight player slots only for an exclusive character; every other character is always available.

Parameters:

- `character`: character to test.
- `firstUniqueCharacter`: first character that only one enabled player may use.
- `secondUniqueCharacter`: second character that only one enabled player may use.

Returns: 1 when the character is available, otherwise 0.

### Random_ChooseRandomCharacter

```c
s32 Random_ChooseRandomCharacter(void);
```

Picks a random character from the first eleven.

Behavior:

- Draws random indices 0 to 10 until one is available. Characters 0 and 5 are rejected while an enabled player uses them; others may repeat.

Returns: the chosen character index.

---

## Related

- Uses: [level_goal](../../Include/Common/level_goal.md), [player_join_requests](../../Include/Common/player_join_requests.md), [stagepreset](../../Include/Common/stagepreset.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
