<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rest_source_records.md) | [Up](../../Home.md) | [Next](sn_link_records.md)

# rom_callback_word

Source: `Include/Data/rom_callback_word.h`

## Data

### struct RomCallbackWord

```c
struct RomCallbackWord
```

Stored 32-bit callback/state word, including null (zero). Callback words are virtual addresses, called unchanged: Vhandler_MapBootstrapAddressRange maps 0x00200000 through the TLB. They are not handler indices or offsets to which a caller adds 0x80000000. Data links retain their full address.

Behavior:

- A stored callback or state word is called by its full virtual address, and zero means no callback.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [ai_behaviour_types](../Common/ai_behaviour_types.md), [runtime_declarations](../Common/runtime_declarations.md), [rest_source_records](rest_source_records.md)
- Related Blobs: none
