<!-- cakeunbake:generated, do not edit by hand -->

[Prev](alparam_s.md) | [Up](../../Home.md) | [Next](animation.md)

# alsequenceplayer

Source: `Include/Common/alsequenceplayer.h`

## Data

None.

## Functions

### postNextSeqEvent

```c
static inline void postNextSeqEvent(ALSeqPlayer *seqp);
```

Posts the next sequence reference event of a sequence player: reads the next delta, wraps the sequence back to the loop start when the loop end is reached, and queues the event delayed by delta ticks scaled by microseconds per tick.

Parameters:

- `seqp`: Sequence player to advance.

---

## Related

- Uses: [albank_s](albank_s.md), [runtime_declarations](runtime_declarations.md), [types](../types.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: none
- Related Blobs: none
