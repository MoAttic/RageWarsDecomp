<!-- cakeunbake:generated, do not edit by hand -->

[Prev](trigger_links.md) | [Up](../../Home.md) | [Next](visdata_decoderegiongrid.md)

# visdata

Source: `Include/Engine/visdata.h`, `Source/Engine/visdata.c`

## Data

### struct PlaneEquation

```c
struct PlaneEquation
```

Equation of a plane.

Behavior:

- Holds a unit normal and the plane's distance along it.

### struct Frustum

```c
struct Frustum
```

Six clip planes of a view volume.

Behavior:

- Holds six planes as normal x, y, z and distance.

## Functions

### Visdata_EmptyInitializeHookUs

```c
void Visdata_EmptyInitializeHookUs(void);
```

Visibility data initialize hook of the US build, which has no work to do.

Behavior:

- Returns at once and touches no state.

### Visdata_EmptyInitializeHookSecondUs

```c
void Visdata_EmptyInitializeHookSecondUs(void);
```

Second visibility data initialize hook of the US build, which has no work to do.

Behavior:

- Returns at once and touches no state.

### Visdata_EmptyHookEu

```c
void Visdata_EmptyHookEu(void);
```

Visibility data hook of the EU build, which has no work to do.

Behavior:

- Returns at once and touches no state.

### Visdata_EmptyHookEuX

```c
void Visdata_EmptyHookEuX(void);
```

Visibility data hook of the EU X build, which has no work to do.

Behavior:

- Returns at once and touches no state.

### Visdata_EmptyReleaseHookUs

```c
void Visdata_EmptyReleaseHookUs(void);
```

Visibility data release hook of the US build, which has no work to do.

Behavior:

- Returns at once and touches no state.

### Visdata_EmptyReleaseHookSecondUs

```c
void Visdata_EmptyReleaseHookSecondUs(void);
```

Second visibility data release hook of the US build, which has no work to do.

Behavior:

- Returns at once and touches no state.

---

## Related

- Uses: [vector](../../Include/Common/vector.md), [types](../../Include/types.md)
- Used By: [visdata_decoderegiongrid](visdata_decoderegiongrid.md), [x_math](../Ui/XFiles/x_math.md)
- Related Blobs: none
