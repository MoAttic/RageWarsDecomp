<!-- cakeunbake:generated, do not edit by hand -->

[Prev](printf.md) | [Up](../../../Home.md) | [Next](../Items/batch.md)

# video

Source: `Source/Menu/Gfx/video.c`

## Data

None.

## Functions

### Gfx_BlinkVideoUnlessBypassed

```c
void Gfx_BlinkVideoUnlessBypassed(s32 bypass);
```

Blinks the video output forever, as a fatal error signal, unless bypassed.

Behavior:

- Returns at once for a bypass of 5. For any other value it never returns and toggles the video blanking in a steady rhythm.

Parameters:

- `bypass`: value 5 skips the blink and returns.

---

## Related

- Uses: [texture](../../../Include/Common/texture.md)
- Used By: none
- Related Blobs: none
