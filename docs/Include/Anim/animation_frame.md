<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Ai/Weapon/weapon.md) | [Up](../../Home.md) | [Next](collision_ray.md)

# animation_frame

Source: `Include/Anim/animation_frame.h`

## Data

### struct Shared_AnimFrame

```c
struct Shared_AnimFrame
```

Published animation descriptor prefix; callers receive a frame pointer.

Behavior:

- A caller reads the frame kind, duration, texture shifts and material settings at the start of an animation frame.

### struct Shared_AnimInfo

```c
struct Shared_AnimInfo
```

Animation descriptor with its frames.

Behavior:

- A caller learns the frame count, the variation count and the first frame of an animation.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [residentstate](../Common/residentstate.md), [sky](../../Source/Camera/sky.md), [particle](../../Source/Engine/particle.md)
- Related Blobs: none
