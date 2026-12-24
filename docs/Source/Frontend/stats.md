<!-- cakeunbake:generated, do not edit by hand -->

[Prev](results.md) | [Up](../../Home.md) | [Next](timed.md)

# stats

Source: `Source/Frontend/stats.c`

## Data

None.

## Functions

### Frontend_AccumulatePlayerStatistics

```c
void Frontend_AccumulatePlayerStatistics(void);
```

Folds the finished match's kills and deaths into the running totals of players who have a profile.

Behavior:

- For each of the four players with a nonnegative profile slot, adds the match score and death counts to that player's accumulated kills and deaths, capping each total at 99999.

Note: The caps apply only to totals rising above 99999; negative results are stored unchanged.

---

## Related

- Uses: [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md)
- Used By: none
- Related Blobs: none
