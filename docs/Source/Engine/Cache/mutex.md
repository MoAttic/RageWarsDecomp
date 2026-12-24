<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loader.md) | [Up](../../../Home.md) | [Next](../Cinema/cinema.md)

# mutex

Source: `Include/Engine/Cache/mutex.h`, `Source/Engine/Cache/mutex.c`

## Data

### struct MenuRules

```c
struct MenuRules
```

Recursive lock made of a message queue, its single message slot and a depth count.

Behavior:

- A task that raises the depth above one blocks on the queue until the holder posts to it.

## Functions

### Mutex_WaitUntilReleased

```c
void Mutex_WaitUntilReleased(Object *obj);
```

Blocks the caller until the current holder of a held lock releases it, then passes the lock on.

Behavior:

- Returns at once when the nesting depth is zero. Otherwise it increments the depth with interrupts disabled and, unless the depth is then exactly one, blocks on the object's message queue. It then decrements the depth under the same protection and, when the depth is still nonzero, sends a message to wake the next waiter.

Parameters:

- `obj`: Lock object holding the nesting depth and the message queue; its queue MUST already be created.

Note: The function MAY block the calling thread, so it MUST NOT be called from an interrupt handler.

### Mutex_InitializeQueueLock

```c
void Mutex_InitializeQueueLock(MenuRules *menuRules);
```

Initializes the lock held in a menu rules block.

Behavior:

- Clears the block's locked word and creates its one-slot message queue.

Parameters:

- `menuRules`: Rules block holding the lock word, message queue and message slot; MUST NOT be null.

---

## Related

- Uses: [cartridgereadworker](../../../Include/Common/cartridgereadworker.md), [mutex_layouts](../../../Include/Engine/Cache/mutex_layouts.md), [types](../../../Include/types.md)
- Used By: [audio_context](../../../Include/Common/audio_context.md), [frag_tag_scores](../../../Include/Common/frag_tag_scores.md)
- Related Blobs: none
