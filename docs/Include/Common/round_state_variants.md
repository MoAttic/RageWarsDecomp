<!-- cakeunbake:generated, do not edit by hand -->

[Prev](round_session.md) | [Up](../../Home.md) | [Next](route_chase_records.md)

# round_state_variants

Source: `Include/Common/round_state_variants.h`

## Data

None.

## Functions

### resetRoundExtra

```c
static inline void resetRoundExtra(void);
```

Resets the artsend texture state, in the us-rev1 build only.

### clearRoundExtra

```c
static inline void clearRoundExtra(void);
```

Clears the round start word, in the us-rev1 build only.

### roundTimerConstant

```c
static inline f32 roundTimerConstant(void);
```

Returns the round transition timer constant of the build.

Returns: The round transition timer.

### stopRoundPlatform

```c
static inline void stopRoundPlatform(void);
```

Stops the round platform by initializing the frontend menus.

### gameplayTransitionEnabled

```c
static inline s32 gameplayTransitionEnabled(u8 flag);
```

Tells whether the round transition runs, taking the player flag as is.

Parameters:

- `flag`: Player gate flag.

Returns: The flag value.

### gameplayResetMessage

```c
static inline u8 *gameplayResetMessage(u8 language);
```

Returns the round reset message text.

Parameters:

- `language`: Language index, unused.

Returns: The reset message.

### gameplayReleaseMessage

```c
static inline u8 *gameplayReleaseMessage(u8 language);
```

Returns the pickup effect cleared message text.

Parameters:

- `language`: Language index, unused.

Returns: The release message.

### gameplayMessageContext

```c
static inline void *gameplayMessageContext(s32 *context);
```

Returns the message context: the frontend screen status.

Parameters:

- `context`: Caller context, unused.

Returns: Pointer to the frontend screen status.

---

## Related

- Uses: [types](../types.md)
- Used By: none
- Related Blobs: none
