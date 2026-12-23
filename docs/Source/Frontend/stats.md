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

Adds the match kills and deaths of each player who owns a profile slot to the running totals, capping each at 99999.

Behavior:

- Adds this match's kills and deaths to the lifetime totals of each player with a profile. Each total stops growing at 99999.

---

## Related

- Uses: [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md)
- Used By: none
- Related Blobs: none
