<!-- cakeunbake:generated, do not edit by hand -->

[Prev](node.md) | [Up](../../Home.md) | [Next](pak.md)

# nodepair

Source: `Source/Frontend/nodepair.c`

## Data

None.

## Functions

### Frontend_WrapNodePairUsRev1

```c
s32 Frontend_WrapNodePairUsRev1(void);
```

Menu setup handler of the US revision 1 build that makes widgets 986 and 987 selectable buttons.

Behavior:

- Wraps both widgets of the current screen in button wrappers.

Returns: always 0.

### Frontend_WrapNodePairUs

```c
int Frontend_WrapNodePairUs(void);
```

Menu setup handler of the US build that makes widgets 986 and 987 selectable buttons.

Behavior:

- Wraps both widgets of the current screen in button wrappers.

Returns: always 0.

### Frontend_WrapNodePairEuropean

```c
int Frontend_WrapNodePairEuropean(void);
```

Menu setup handler of the EU build that makes widgets 986 and 987 selectable buttons.

Behavior:

- Wraps both widgets of the current screen in button wrappers.

Returns: always 0.

### Frontend_WrapNodePairGerman

```c
int Frontend_WrapNodePairGerman(void);
```

Menu setup handler of the German and EU-X builds that makes widgets 980 and 981 selectable buttons.

Behavior:

- Wraps both widgets of the current screen in button wrappers.

Returns: always 0.

---

## Related

- Uses: [menu_model_preview](../../Include/Common/menu_model_preview.md)
- Used By: none
- Related Blobs: none
