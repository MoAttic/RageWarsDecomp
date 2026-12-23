<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loader.md) | [Up](../../../Home.md) | [Next](../Cinema/cinema.md)

# mutex

Source: `Include/Engine/Cache/mutex.h`, `Source/Engine/Cache/mutex.c`

## Data

### struct MenuRules

```c
struct MenuRules
```

Lock queue view for the resource heap mutex.

Behavior:

- Skips 0x18 bytes of queue header, then holds the single-message backing store pointer and the locked flag that Mutex_InitializeQueueLock initializes.

## Functions

### Mutex_WaitUntilReleased

```c
void Mutex_WaitUntilReleased(Object *obj);
```

Waits for a mutex-like object to be released.

Behavior:

- Returns at once when the nesting depth is zero. Otherwise it raises the depth with interrupts disabled and blocks on the object's message queue when the depth passes one. It then lowers the depth the same way and posts a message when the depth is not back at zero.

Parameters:

- `obj`: Object holding the nesting depth and its message queue.

### Mutex_InitializeQueueLock

```c
void Mutex_InitializeQueueLock(MenuRules *menuRules);
```

Prepares the lock of a menu rules block.

Behavior:

- Clears the locked flag and creates the block's one-slot message queue.

Parameters:

- `menuRules`: Rules block holding the lock flag and message queue.

---

## Related

- Uses: [cartridgereadworker](../../../Include/Common/cartridgereadworker.md), [mutex_layouts](../../../Include/Engine/Cache/mutex_layouts.md), [types](../../../Include/types.md)
- Used By: [audio_context](../../../Include/Common/audio_context.md), [frag_tag_scores](../../../Include/Common/frag_tag_scores.md)
- Related Blobs: none
