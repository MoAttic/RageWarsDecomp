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

Picks the tasks the RSP and RDP run next.

Behavior:

- Hands the RSP to a waiting audio task unless the graphics head is flagged 0x10, and otherwise looks at the head graphics task. A task is skipped while its framebuffer is displayed or pending. A runnable task takes the RSP, the RDP or both by its flags and state and leaves the list when it takes its last processor. It recurses while the processor mask keeps changing.

Parameters:

- `scheduler`: Scheduler holding the audio and graphics task lists.
- `rspTaskOut`: Receives the task for the RSP, left alone when none is chosen.
- `rdpTaskOut`: Receives the task for the RDP, left alone when none is chosen.
- `processorMask`: Free processors, bit 1 for the RSP and bit 0 for the RDP.

Returns: The mask of processors still free after the choice.

### Sched_InitializeSchedulerThread

```c
void Sched_InitializeSchedulerThread(Panel *panel, s32 threadStack, s32 priority, s32 unusedVideoMode, unsigned char style);
```

Initialises the scheduler and starts its thread.

Behavior:

- Marks the scheduler active, clears its task lists and counters, creates its two eight-slot message queues, binds the retrace and RSP and RDP completion events and the video retrace event to the interrupt queue, then creates and starts the scheduler thread.

Parameters:

- `panel`: Scheduler record being initialised.
- `threadStack`: Stack top of the scheduler thread.
- `priority`: Thread priority.
- `unusedVideoMode`: Video mode, not used.
- `style`: Retrace count the video event waits for.

### Sched_GetCommandQueue

```c
void *Sched_GetCommandQueue(void *storage);
```

Gives the queue clients use to submit scheduler commands.

Behavior:

- Returns the address of the command queue inside the scheduler.

Parameters:

- `storage`: Scheduler record.

Returns: The command queue.

### Sched_StartSelectedTasks

```c
void Sched_StartSelectedTasks(OSSched *view, OSScTask *current, OSScTask *next);
```

Starts the chosen RSP and RDP tasks.

Behavior:

- Stamps the RDP start time for a new graphics task. Starts the RSP task: an audio task writes back the data cache and stamps the audio start time, and a graphics task stamps its start and, unless it was already started, its first-start time. It clears the task state bits 0x30, loads and runs it, and records it as the current RSP task. A different RDP task gets its output buffer set and is recorded as the current RDP task.

Parameters:

- `view`: Scheduler record.
- `current`: Task for the RSP, or 0.
- `next`: Task for the RDP, or 0.

### Sched_SendSchedulerTask

```c
void Sched_SendSchedulerTask(s32 schedulerAddress, s32 taskMessage);
```

Queues a task message for the scheduler.

Behavior:

- Sends taskMessage on the command queue, then posts message 6 on the interrupt queue so the scheduler thread handles the command. Both sends block when the queue is full.

Parameters:

- `schedulerAddress`: Address of the scheduler record.
- `taskMessage`: Task message to queue.

### Sched_RunEventLoopUs

```c
void Sched_RunEventLoopUs(OSSched *sc);
```

Event loop of the scheduler thread in the US build.

Behavior:

- Never returns. It waits on the interrupt queue and dispatches each message: 0x29A handles a retrace and updates the screen mode, 0x29B and 0x29C handle RSP and RDP completion, 6 handles queued task commands. Message 0x29D fades out the music, stops all audio and voices, tells every client and starts a 20 frame countdown to a black screen and a halt.

Parameters:

- `sc`: Scheduler record.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [sky_postscreenmessage](../../Include/Sched/sky_postscreenmessage.md)
- Used By: none
- Related Blobs: none
