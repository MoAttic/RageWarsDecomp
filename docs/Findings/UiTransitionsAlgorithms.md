<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsStrides.md) | [Up](../Home.md) | [Next](UiTransitionsElements.md)
<!-- cakeunbake:nav:end -->

# UI Transitions Algorithms

This page holds recreation code for the motions of [UiTransitionsSpec](UiTransitionsSpec.md).
Call each function once per update and hold the result until the next update.

## Panes and doors

Start `pane_open` with width 0 and height 0.05. Start `pane_close` with 1 and 1. Both return 1 when finished.

```c
typedef struct { float w, h; } Scale;

static int pane_open(Scale *s)
{
    if (s->w < 1.0f) {
        s->w += 1.0f / 3.0f;
        if (s->w > 0.999f) s->w = 1.0f;
        return 0;
    }
    if (s->h < 1.0f) {
        s->h += 1.0f / 3.0f;
        if (s->h > 1.0f) s->h = 1.2f;
        return 0;
    }
    s->h = 1.0f;
    return 1;
}

static int pane_close(Scale *s)
{
    if (s->h > 0.1f) {
        s->h -= 1.0f / 3.0f;
        if (s->h < 0.05f) s->h = 0.05f;
        return 0;
    }
    s->w -= 1.0f / 3.0f;
    if (s->w < 0.001f) s->w = 0.0f;
    return s->w == 0.0f;
}

static float about_centre(float pct, float s) { return 50.0f + (pct - 50.0f) * s; }

/* Outward door offset in percent of picture width. */
static float door_in(int update) { return update < 4 ? 9.57f * (float)(4 - update) : 0.0f; }
static float door_out(int update) { return 9.57f * (float)(update < 4 ? update : 4); }
```

## Refresh band

`y` is the band top in lines below the pane top. Start with a delay of 3.

```c
typedef struct { int y, delay; } Band;

static void band_update(Band *b, int pane_lines, int band_lines)
{
    if (--b->delay > 0) return;
    b->delay = 3;
    if (--b->y + band_lines < 0) b->y = pane_lines;
}

/* Weight 0 to 1 at height y. Both arguments are percent of picture height. */
static float band_weight(float y, float top)
{
    float up = y - top + .5f, down = top + 8.3f - y + .5f, w = up < down ? up : down;
    return w < 0 ? 0 : w > 1 ? 1 : w;
}
```

## Glass flicker

`rnd` returns a random integer that is not negative. Call `flicker_draw` once before the first update.
`flicker_update` returns the glass alpha of this update.

```c
typedef struct { int timer, active, index, count, hold[5], alpha[5]; } Flicker;

static void flicker_draw(Flicker *f, int rest, int (*rnd)(void))
{
    f->active = f->index = 0;
    f->count = rnd() % 5 + 1;
    for (int i = 0; i < f->count; i++) {
        int a = rest - (rnd() % 40 + 30);
        f->hold[i] = rnd() % 3 + 1;
        f->alpha[i] = a < 0 ? 0 : a;
    }
}

static int flicker_update(Flicker *f, int rest, int (*rnd)(void))
{
    if (!f->active) {
        if (f->timer > 0) f->timer--;
        if (f->timer > 0 || rnd() % 100 >= 2) return rest;
        f->active = 1;
        return f->alpha[f->index];
    }
    if (--f->hold[f->index] > 0 && f->index + 1 < f->count) return rest;
    if (++f->index < f->count) return f->alpha[f->index];
    flicker_draw(f, rest, rnd);
    f->timer = 50;
    return rest;
}
```

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [UiTransitionsSpec](UiTransitionsSpec.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
