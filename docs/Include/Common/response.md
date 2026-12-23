<!-- cakeunbake:generated, do not edit by hand -->

[Prev](respawn_menu_actor.md) | [Up](../../Home.md) | [Next](results.md)

# response

Source: `Include/Common/response.h`

## Data

### struct Response

```c
struct Response
```

No docblock yet.

Behavior:

- Reply block of the debug link transfer that holds the handshake byte, a 32-bit output word and a data byte.

### struct TransferScratch

```c
struct TransferScratch
```

No docblock yet.

Behavior:

- Scratch result of one debug link transfer step that stores the response byte, the status byte and an output word.

### struct WriteWord

```c
struct WriteWord
```

No docblock yet.

Behavior:

- Pending debug link write that holds a 32-bit word together with a byte and a value byte.

### struct WordAndByteResult

```c
struct WordAndByteResult
```

No docblock yet.

Behavior:

- Result pair of the debug link that returns a 32-bit word and the byte that followed it.

### struct CommandState

```c
struct CommandState
```

No docblock yet.

Behavior:

- State of the debug link command parser that holds the command byte, the address and callback results and the pending output write.

### struct ReadHalfword

```c
struct ReadHalfword
```

No docblock yet.

Behavior:

- Result of a debug link halfword read that stores the word, the byte, the 16-bit value and the next byte.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: none
- Related Blobs: none
