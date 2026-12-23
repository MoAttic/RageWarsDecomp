<!-- cakeunbake:generated, do not edit by hand -->

[Prev](shared_optionsscreen.md) | [Up](../../Home.md) | [Next](shared_scratch.md)

# shared_particleinstance

Source: `Include/Common/shared_particleinstance.h`

## Data

### struct EffectMotion

```c
struct EffectMotion
```

No docblock yet.

Behavior:

- Motion parameters of a particle effect that encode gravity, speed, bounce energy, friction values, acceleration and speed limit as halfwords.

### struct Shared_ParticleColors

```c
struct Shared_ParticleColors
```

No docblock yet.

Behavior:

- Color settings of a particle effect that hold initial and final primitive and environment RGB values and hue, saturation and value randomization.

### struct Shared_ParticleFade

```c
struct Shared_ParticleFade
```

No docblock yet.

Behavior:

- Lifetime and emission settings of a particle effect that hold life range, spawn count, fade in and out, trail segments and spread.

### struct Shared_ParticleSineWave

```c
struct Shared_ParticleSineWave
```

No docblock yet.

Behavior:

- Sine wobble settings of a particle effect that hold random X and Y amplitude, frequency and phase ranges and the fade in frames.

### struct Shared_ParticleScaling

```c
struct Shared_ParticleScaling
```

No docblock yet.

Behavior:

- Scale settings of a particle effect that hold random X, Y and Z scale ranges plus shadow, near and far scale factors.

### struct Shared_ParticleEvents

```c
struct Shared_ParticleEvents
```

No docblock yet.

Behavior:

- Event table of a particle effect with fourteen slots that pair parameters with particle, effect and sound ids.

### struct Shared_ParticleDesc

```c
struct Shared_ParticleDesc
```

No docblock yet.

Behavior:

- ROM descriptor of one particle effect that holds flags, texture, behavior and sound ids and pointers to its events, scaling, motion, colors and fade data.

### struct EffectBlock

```c
struct EffectBlock
```

No docblock yet.

Behavior:

- Variable length block of particle effect descriptors that is preceded by an entry count.

### struct Shared_ParticleInstance

```c
struct Shared_ParticleInstance
```

No docblock yet.

Behavior:

- Base object header of a particle that holds its kind, type, position, region, definition, velocity, motion angles and floor data.

### struct ParticleKindIdEntry

```c
struct ParticleKindIdEntry
```

No docblock yet.

Behavior:

- Table entry that maps a particle kind to its id.

### struct ParticleKindEntrySets

```c
struct ParticleKindEntrySets
```

No docblock yet.

Behavior:

- Pair of three-entry lists of ParticleKindIdEntry pointers that name the first and second particle kind sets.

### struct Shared_ParticleTarget

```c
struct Shared_ParticleTarget
```

No docblock yet.

Behavior:

- Partial view of an actor that a particle attaches to, exposing kind, position, draw matrices, bones, flags, health and a hit callback.

### struct Shared_Particle

```c
struct Shared_Particle
```

No docblock yet.

Behavior:

- Live particle that holds its instance header, matrices, lighting, descriptor, owner and target links, lifetime, motion, colors and list links.

### struct EffectSystem

```c
struct EffectSystem
```

No docblock yet.

Behavior:

- Particle system that owns 128 particles together with the free list, the group list and three active lists.

### enum ParticleAlignment

```c
enum ParticleAlignment
```

No docblock yet.

### struct SteeringSound

```c
struct SteeringSound
```

No docblock yet.

Behavior:

- Sound view used by particle steering that holds a handle and an id.

### struct SteeringOwner

```c
struct SteeringOwner
```

No docblock yet.

Behavior:

- Owner view used by particle steering that exposes the owning player pointer at offset 0x1D8.

### struct SteeringTarget

```c
struct SteeringTarget
```

No docblock yet.

Behavior:

- Target view used by particle steering that exposes an anchor position and the current position.

### struct SteeringSettings

```c
struct SteeringSettings
```

No docblock yet.

Behavior:

- Motion settings view used by particle steering that holds the acceleration and speed halfwords.

### struct SteeringDescriptor

```c
struct SteeringDescriptor
```

No docblock yet.

Behavior:

- Descriptor view used by particle steering that points at the motion settings at offset 0x30.

### struct SteeringParticle

```c
struct SteeringParticle
```

No docblock yet.

Behavior:

- Particle view used by steering that exposes position, velocity, flags, descriptor, owner, target, time, direction and sound.

## Functions

None.

---

## Related

- Uses: [actor_definition](actor_definition.md), [ccollisioninfo2_t](ccollisioninfo2_t.md), [characterselectionroot](characterselectionroot.md), [particle_lighting](particle_lighting.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [runtime_declarations](runtime_declarations.md), [world](world.md), [Source/Data/Overlays/Weaponslot/constants](../../Source/Data/Overlays/Weaponslot/constants.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [simpinst](../../Source/Engine/Instance/simpinst.md), [particle](../../Source/Engine/particle.md)
- Related Blobs: none
