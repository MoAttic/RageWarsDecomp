<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu.md) | [Up](../Home.md) | [Next](object.md)

# multi

Source: `Source/multi.c`

## Data

None.

## Functions

### Multi_CompleteGameOverDelay

```c
s32 Multi_CompleteGameOverDelay(void);
```

When the timer m_GameOverTimer has run out, calls Match_ResetMatchControllerState on g_gameSession and returns one; otherwise returns zero.

Behavior:

- When the game over timer has run out, the match controller resets and the caller is told the delay is over.

Returns: 1 when the delay ended, else 0.

### Multi_DecreaseGameOverTimer

```c
s32 Multi_DecreaseGameOverTimer(void);
```

Counts the game-over timer down by g_frameElapsedTime, stopping at zero, and returns zero.

Behavior:

- The game over timer runs down by the frame time and stops at zero.

Returns: Always 0.

---

## Related

- Uses: [navigation_graph](../Include/Common/navigation_graph.md), [particle_lighting](../Include/Common/particle_lighting.md), [sharedplayer](../Include/Common/sharedplayer.md), [types](../Include/types.md)
- Used By: none
- Related Blobs: none
