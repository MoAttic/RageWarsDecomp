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

Operands of a host request to write one byte into memory.

Behavior:

- The parser MUST receive the address and the value before it writes.

### struct WordAndByteResult

```c
struct WordAndByteResult
```

A word assembled from the debug link, with the byte buffer that receives it.

Behavior:

- A reader MUST assemble the word from four bytes, high byte first.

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

Operands of a host request to write one halfword into memory.

Behavior:

- A reader MUST fill the members in the order they arrive.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: none
- Related Blobs: none
