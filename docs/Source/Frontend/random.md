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

Seats a joining opponent in the highest free player slot, choosing a random character for kind 20 and a random team for team 3, and copies its name.

Behavior:

- Seats a joining opponent in the highest free player slot, with a random character or team when the request asks for one, and copies the opponent's name.

Parameters:

- `request`: three bytes: character kind plus one, team and rank.

Returns: the slot used, or -1 when no slot is free.

### Random_SetupRandomTeams

```c
void Random_SetupRandomTeams(void);
```

Sets up the attract mode match: shuffles characters, seats two to four random players with random costumes and names, and picks the level goal.

Behavior:

- Fills the attract mode match with two to four random players, each with a random costume and name, and picks the level goal.

### Random_SetMenuChoiceResult

```c
void Random_SetMenuChoiceResult(s32 value);
```

Stores a menu choice value and marks the reply as ready.

Behavior:

- Stores the menu choice for the caller to read and flags that a reply is ready.

Parameters:

- `value`: choice value to store.

### Random_SetSelectedStage

```c
void Random_SetSelectedStage(s32 first, s32 second);
```

Stores a pair of values, the second as the selected level id and the first in the word before it.

Behavior:

- Records the stage chosen for the next match, with its companion value stored beside it.

Parameters:

- `first`: value stored before the level id.
- `second`: selected level id.

### Random_ReplaceTextOccurrences

```c
void Random_ReplaceTextOccurrences(char *text, char *find, char *replacement);
```

Replaces every occurrence of one string in a text with another, in place, through a 200-byte buffer.

Behavior:

- Rewrites the text so every copy of the search string becomes the replacement. The result is limited to a 200 byte buffer.

Parameters:

- `text`: text to edit.
- `find`: string to search for.
- `replacement`: string written in place of each match.

### Random_StartFragTagMatch

```c
void Random_StartFragTagMatch(void);
```

Starts the match status for a frag tag game from the stage preset or the menu settings and begins the match transition.

Behavior:

- Sets up a frag tag game from the stage preset or the menu settings and starts the transition into the match.

### Random_StartCaptureTheFlagMatch

```c
void Random_StartCaptureTheFlagMatch(void);
```

Starts the match status for a capture the flag game from the stage preset or the menu settings and begins the match transition.

Behavior:

- Sets up a capture the flag game from the stage preset or the menu settings and starts the transition into the match.

### Random_StartTeamMatch

```c
void Random_StartTeamMatch(void);
```

Starts the match status for a team game from the stage preset or the menu settings and begins the match transition.

Behavior:

- Sets up a team game from the stage preset or the menu settings and starts the transition into the match.

### Random_StartIndividualMatch

```c
void Random_StartIndividualMatch(void);
```

Starts the match status for an individual game from the stage preset or the menu settings and begins the match transition.

Behavior:

- Sets up an individual game from the stage preset or the menu settings and starts the transition into the match.

### GameCounters

```c
static inline CGameStatus *GameCounters(void);
```

Gives the game status counters held in the game settings.

Returns: the counters block.

### Random_InitGameStatus

```c
void Random_InitGameStatus(f32 duration, s32 mode, s32 fragTagLimit, s32 otherLimit, s32 fragTagOn, s32 teams, s32 ctfOn);
```

Starts the match status block with the limits and mode switches given, scales the time limit by 900 (15 in controller modes 2 and 3, -1 when zero) and clears the score and count rows.

Behavior:

- Starts a fresh match status with the given time and score limits and mode switches. Scores and counts begin at zero.

Parameters:

- `duration`: time limit before scaling.
- `mode`: mode value stored in the status.
- `fragTagLimit`: frag tag limit.
- `otherLimit`: second score limit.
- `fragTagOn`: nonzero switches frag tag on.
- `teams`: nonzero switches team play on.
- `ctfOn`: nonzero switches capture the flag on.

### Random_GetStageTransitionResource

```c
s32 Random_GetStageTransitionResource(void);
```

Gives the resource used for the stage transition: the level data's second value in controller mode 1, otherwise the selected level id.

Behavior:

- Returns the resource the stage transition loads. It comes from the level data in controller mode 1 and from the selected level otherwise.

Returns: the transition resource id.

### characterAvailable

```c
static inline s32 characterAvailable(s32 character, s32 firstUniqueCharacter, s32 secondUniqueCharacter);
```

Tells whether a character may still be picked: the two unique characters are refused when an enabled player already uses them.

Parameters:

- `character`: character to test.
- `firstUniqueCharacter`: first character that may appear only once.
- `secondUniqueCharacter`: second character that may appear only once.

Returns: 1 when the character is available, otherwise 0.

### Random_ChooseRandomCharacter

```c
s32 Random_ChooseRandomCharacter(void);
```

Picks a random character from 0 to 10 that is still available.

Behavior:

- Returns a random character index that no other player has taken yet.

Returns: the chosen character.

---

## Related

- Uses: [level_goal](../../Include/Common/level_goal.md), [player_join_requests](../../Include/Common/player_join_requests.md), [stagepreset](../../Include/Common/stagepreset.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
