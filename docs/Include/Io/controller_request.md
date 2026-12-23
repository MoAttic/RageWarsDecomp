<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Gfx/player_updatefragtagselection_data.md) | [Up](../../Home.md) | [Next](debug_memory.md)

# controller_request

Source: `Include/Io/controller_request.h`

## Data

### struct ControllerRequest

```c
struct ControllerRequest
```

Queue protocol used by the controller filesystem wrappers.

Behavior:

- A controller file request carries its command, arguments and the queue that receives the reply.

### struct ControllerResponse

```c
struct ControllerResponse
```

Reply of a controller request.

Behavior:

- A controller reply is read as a message pointer or as a status code.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](../Common/resident_event_handler.md), [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md)
- Used By: none
- Related Blobs: none
