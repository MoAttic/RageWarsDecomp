<!-- cakeunbake:generated, do not edit by hand -->

[Prev](resident_texture_menu_views.md) | [Up](../../Home.md) | [Next](shared_reactioninteraction.md)

# sequence_prompt_state_views

Source: `Include/Render/sequence_prompt_state_views.h`

## Data

### struct SequencePromptRequestView

```c
struct SequencePromptRequestView
```

Field that suppresses the sequence prompt.

Behavior:

- The sequence code reads the suppress flag through this layout.

### struct Prompt

```c
struct Prompt
```

Prompt with its opened flag.

Behavior:

- The sequence code reads whether the prompt opened through this layout.

### struct SequencePromptStateView

```c
struct SequencePromptStateView
```

Sequence fields that hold the prompt.

Behavior:

- The sequence code reaches the prompt through this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [resident_texture_menu_views](resident_texture_menu_views.md)
- Related Blobs: none
