<!-- cakeunbake:generated, do not edit by hand -->

[Prev](respawn_menu_actor.md) | [Up](../../Home.md) | [Next](results.md)

# response

Source: `Include/Common/response.h`

## Data

### struct Response

```c
struct Response
```

Reply block of a debug link transfer.

Behavior:

- A transfer MUST check the handshake before using the payload.

### struct TransferScratch

```c
struct TransferScratch
```

Scratch result of one debug link transfer step.

Behavior:

- Each step MUST refill the members it reads.

### struct WriteWord

```c
struct WriteWord
```

A pending debug link write.

Behavior:

- The writer MUST send the word before the command is acknowledged.

### struct WordAndByteResult

```c
struct WordAndByteResult
```

A word read from the debug link and the byte after it.

Behavior:

- A reader MUST fill both members together.

### struct CommandState

```c
struct CommandState
```

State of the debug link command parser.

Behavior:

- The parser MUST collect every operand before it runs a command.

### struct ReadHalfword

```c
struct ReadHalfword
```

Result of a debug link halfword read.

Behavior:

- A reader MUST fill the members in the order they arrive.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: none
- Related Blobs: none
