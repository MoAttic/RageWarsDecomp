<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sn_link_records.md) | [Up](../../Home.md) | [Next](CharacterPreview/character_preview.md)

# totals_panels

Source: `Include/Data/totals_panels.h`

## Data

### struct TotalsPanelWide

```c
struct TotalsPanelWide
```

One player's totals panel: the four placing rows, then tags, frags, deaths and suicides, each "<label>:0000".

Behavior:

- The totals screen shows one player's placing rows, tags, frags, deaths and suicides from this panel.

### struct TotalsPanel

```c
struct TotalsPanel
```

The later panels keep the placing rows wide and pack tags, frags, deaths and suicides into 16 bytes each.

Behavior:

- The totals screen shows a later player's rows from this panel, with narrower stat rows.

### struct TotalsPanels

```c
struct TotalsPanels
```

The four players' totals panels that follow a "totals" title.

Behavior:

- The totals screen reads the four players' panels that follow the totals title from this record.

### struct TotalsPanelDe

```c
struct TotalsPanelDe
```

The German build's totals panel: every row 16 bytes.

Behavior:

- The German totals screen shows one player's rows from this panel.

### struct TotalsPanelFr

```c
struct TotalsPanelFr
```

The French totals panel in the eu build: every row 16 bytes.

Behavior:

- The French totals screen shows one player's rows from this panel.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
