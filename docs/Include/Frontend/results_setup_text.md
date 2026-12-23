<!-- cakeunbake:generated, do not edit by hand -->

[Prev](results_player_panels.md) | [Up](../../Home.md) | [Next](screen.md)

# results_setup_text

Source: `Include/Frontend/results_setup_text.h`

## Data

None.

## Functions

### resultsUnavailable

```c
static inline char *resultsUnavailable(struct Shared_Game *game);
```

Returns the unavailable text of the results screen for the language of the game settings.

Parameters:

- `game`: Game settings record whose language picks the text.

Returns: The unavailable text.

### resultsFirstHeading

```c
static inline char *resultsFirstHeading(void);
```

Returns the team heading text of the results screen.

Returns: The heading text.

### resultsSecondHeading

```c
static inline char *resultsSecondHeading(void);
```

Returns the mode heading text of the results screen.

Returns: The heading text.

### resultsThirdHeading

```c
static inline char *resultsThirdHeading(void);
```

Returns the trial mode heading text of the results screen.

Returns: The heading text.

### resultsFourthHeading

```c
static inline char *resultsFourthHeading(void);
```

Returns the challenge mode heading text of the results screen.

Returns: The heading text.

---

## Related

- Uses: [shared_gameslot](../Common/shared_gameslot.md)
- Used By: [Source/Achieve/results](../../Source/Achieve/results.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md)
- Related Blobs: none
