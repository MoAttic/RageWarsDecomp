<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scene.md) | [Up](../../Home.md) | [Next](session.md)

# sched

Source: `Source/Engine/sched.c`

## Data

None.

## Functions

### Sched_SelectRunnableTasks

```c
s32 Sched_SelectRunnableTasks(OSSched *scheduler, OSScTask **rspTaskOut, OSScTask **rdpTaskOut, s32 processorMask);
```

No docblock yet.

### Sched_InitializeSchedulerThread

```c
void Sched_InitializeSchedulerThread(Panel *panel, s32 threadStack, s32 priority, s32 unusedVideoMode, unsigned char style);
```

No docblock yet.

### Sched_GetCommandQueue

```c
void *Sched_GetCommandQueue(void *storage);
```

Return the scheduler command queue.

### Sched_StartSelectedTasks

```c
void Sched_StartSelectedTasks(OSSched *view, OSScTask *current, OSScTask *next);
```

No docblock yet.

### Sched_SendSchedulerTask

```c
void Sched_SendSchedulerTask(s32 schedulerAddress, s32 taskMessage);
```

No docblock yet.

### Sched_RunEventLoopUs

```c
void Sched_RunEventLoopUs(OSSched *sc);
```

No docblock yet.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [sky_postscreenmessage](../../Include/Sched/sky_postscreenmessage.md)
- Used By: none
- Related Blobs: none
