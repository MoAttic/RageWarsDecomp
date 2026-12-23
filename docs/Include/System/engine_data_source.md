<!-- cakeunbake:generated, do not edit by hand -->

[Prev](contact_effect.md) | [Up](../../Home.md) | [Next](polytrak2_decodescalarsamples_data.md)

# engine_data_source

Source: `Include/System/engine_data_source.h`

## Data

### struct EngineSessionHandlers

```c
struct EngineSessionHandlers
```

Handlers of an engine session.

Behavior:

- A session is started, updated and drawn through these three callbacks.

### struct EngineVoiceScaleEntry

```c
struct EngineVoiceScaleEntry
```

Voice scale of one sound.

Behavior:

- The engine reads the scale of a sound by its sound id from this record.

### struct EngineSchedulerState

```c
struct EngineSchedulerState
```

State of the engine scheduler.

Behavior:

- The scheduler keeps its task and audio durations, frame timing, task buffer and intro and credits flags in this record.

### struct EngineRenderState

```c
struct EngineRenderState
```

State of the engine render settings.

Behavior:

- The render code keeps the display list limit, texture cache resource and palette override flag in this record.

### struct EnginePreviewRenderState

```c
struct EnginePreviewRenderState
```

State of the texture preview render.

Behavior:

- The preview keeps the display list limit, the held buttons, the texture cache resource and the palette override flag in this record.

### struct EngineGeometryState

```c
struct EngineGeometryState
```

State of the geometry settings.

Behavior:

- The render code keeps its mode presets, filter overrides, fog, render modes, menu model fill and primitive color overrides in this record.

### struct EngineStdioCarriageReturn

```c
struct EngineStdioCarriageReturn
```

Carriage return text of the standard output.

Behavior:

- The standard output code reads the carriage return string from this record.

### struct EngineMenuModelDefinition

```c
struct EngineMenuModelDefinition
```

PakModelDefinition consumed by Menu_DrawMenuModel.

Behavior:

- A menu model is drawn from its kind, model, variant, offset, scale and rotation speed.

## Functions

None.

---

## Related

- Uses: [box_contact](../Common/box_contact.md), [lightdata](../Common/lightdata.md), [memory_stream_buffer](../Common/memory_stream_buffer.md), [osviscale](../Common/osviscale.md), [runtime_declarations](../Common/runtime_declarations.md), [vector](../Common/vector.md), [types](../types.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [camera](../../Source/Camera/camera.md), [channel](../../Source/Engine/Audio/channel.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [instcol](../../Source/Engine/Unicol/instcol.md), [geometry](../../Source/Engine/geometry.md), [ghot](../../Source/Engine/ghot.md), [particle](../../Source/Engine/particle.md), [Source/Engine/scene](../../Source/Engine/scene.md), [Source/Engine/session](../../Source/Engine/session.md), [N64_Eng](../../Source/Ui/Quag/N64_Eng.md), [x_stdio](../../Source/Ui/XFiles/x_stdio.md), [fx](../../Source/fx.md), [onscrn](../../Source/onscrn.md)
- Related Blobs: none
