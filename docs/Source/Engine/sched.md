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

- A pending audio task takes a free RSP unless the graphics head has flag 0x10, which gets the RSP instead. Otherwise the graphics head is assigned by its flags and state, unless its framebuffer is displayed or pending. It removes taken tasks from their lists, clears doAudio when audio is chosen, and recurses while the processor mask changes.

Parameters:

- `scheduler`: Scheduler holding the task lists; its audio list MUST be non-empty when doAudio is set.
- `rspTaskOut`: Receives the task for the RSP, left alone when none is chosen.
- `rdpTaskOut`: Receives the task for the RDP, left alone when none is chosen.
- `processorMask`: Free processors, bit 1 for the RSP and bit 0 for the RDP.

Returns: The mask of processors still free after the choice.

Note: A graphics task handed only the RSP by the state 0x2 or flag 0x10 path stays at the head of its list.

### Sched_InitializeSchedulerThread

```c
void Sched_InitializeSchedulerThread(Panel *panel, s32 threadStack, s32 priority, s32 unusedVideoMode, unsigned char style);
```

Initialises the scheduler and starts its thread.

Behavior:

- Marks the scheduler active, clears its task pointers, lists and doAudio, sets mode 4 and creates two 8 slot queues. It routes the SP done, DP done, pre-NMI and VI retrace events to the first queue as messages 667, 668, 669 and 666, then creates (thread id 7) and starts the scheduler thread.

Parameters:

- `panel`: Scheduler record being initialised.
- `threadStack`: Address of the top of the scheduler thread stack.
- `priority`: Thread priority.
- `unusedVideoMode`: Video mode, not used.
- `style`: Number of retraces between VI retrace events.

### Sched_GetCommandQueue

```c
void *Sched_GetCommandQueue(void *storage);
```

Gives the queue clients use to submit scheduler commands.

Behavior:

- Returns the address of the command queue inside the scheduler; reads and writes nothing.

Parameters:

- `storage`: OSSched scheduler record.

Returns: The command queue.

### Sched_StartSelectedTasks

```c
void Sched_StartSelectedTasks(OSSched *view, OSScTask *current, OSScTask *next);
```

Starts the chosen RSP and RDP tasks.

Behavior:

- Stamps RDP, audio and graphics start times in the scheduler timing globals, clears the RSP task's state bits 0x30, loads and starts it and records it as curRSPTask. An RDP task differing from the RSP task has its output buffer set on the RDP, marks the buffer set globals and becomes curRDPTask. Audio tasks also write back the data cache.

Parameters:

- `view`: Scheduler record.
- `current`: Task for the RSP, or null.
- `next`: Task for the RDP, or null; when equal to current it is recorded as curRDPTask only.

### Sched_SendSchedulerTask

```c
void Sched_SendSchedulerTask(s32 schedulerAddress, s32 taskMessage);
```

Queues a task for the scheduler.

Behavior:

- Sends taskMessage on the scheduler command queue, then posts message 6 on its interrupt queue so the scheduler thread handles the command. Both sends block while the queue is full.

Parameters:

- `schedulerAddress`: Address of the scheduler record.
- `taskMessage`: Address of the task, sent as the message; the task MUST stay valid until the scheduler is done with it.

### Sched_RunEventLoopUs

```c
void Sched_RunEventLoopUs(OSSched *sc);
```

Event loop of the scheduler thread in the US build.

Behavior:

- Never returns. From the interrupt queue: 0x29A counts down a pending shutdown, then handles the retrace and updates the screen mode; 0x29B and 0x29C handle RSP and RDP completion; 6 handles task commands. 0x29D (pre-NMI) fades music, stops audio and voices, notifies every client and starts a 20 retrace countdown.

Parameters:

- `sc`: Scheduler record.

Note: When the countdown expires the screen is blanked and the thread spins forever.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [sky_postscreenmessage](../../Include/Sched/sky_postscreenmessage.md)
- Used By: none
- Related Blobs: none
