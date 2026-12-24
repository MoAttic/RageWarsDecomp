<!-- cakeunbake:generated, do not edit by hand -->

[Prev](characterselectionroot.md) | [Up](../../Home.md) | [Next](colorentry.md)

# cheatcode

Source: `Include/Common/cheatcode.h`

## Data

### struct CheatCode

```c
struct CheatCode
```

One cheat code with its label, flags and sound.

Behavior:

- An entered code MUST apply the flags and play the sound.

### struct MenuPointerEntry

```c
struct MenuPointerEntry
```

A cheat record seen from its label: the records are offset by one word.

Behavior:

- Label lookups MUST step by the record size.

### struct EncodedTextEntry

```c
struct EncodedTextEntry
```

State of the encoded text entry editor, followed by its text table.

Behavior:

- The editor MUST keep the count within the buffer.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md)
- Related Blobs: none
