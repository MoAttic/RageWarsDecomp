# Subsystems

This page maps source locations. Contributors MUST keep it in step with the tree.

## Source layout

- `Source/Engine/` holds the engine core: scenes, definitions, lists, lighting, geometry, graphics math, trigger links.
- `Source/Engine/Audio/` holds the audio engine.
- `Source/Engine/Cache/` holds the resource cache.
- `Source/Engine/Instance/` holds game object instances.
- `Source/Camera/` holds the camera.
- `Source/Ai/` holds AI and player logic.
- `Source/Ovlgame/` holds overlay game code.
- `Source/Data/` holds ROM data tables.
- `Source/Data/Overlays/` holds data per overlay: Credits, Portal, Playerstate, Patrol, Debug, Menu, Playerai.
- `Include/` and `Leftover/Include/` hold headers.

## Key files

- `Source/Engine/scene.c`: trigger range lookup and model resources.
- `Source/Engine/trigger_links.c`: link dispatch for objects and actors.
- `Source/Engine/defs.c`: definition resources and sorted group search.
- `Source/Engine/lists.c`: list headers and pool lists.
- `Source/Engine/Cache/cache.c`: resource flags and reference counts.
- `Source/Engine/lighting.c`: vertex lighting.
- `Source/Engine/graphics_math.c`: matrix packing.
- `Source/Engine/Instance/gobjinst.c`: actor pose and matrix words.
- `Source/Camera/camera.c`: view colors and light animation.
- `Source/frontend.c` and `Source/menu.c`: front end and menu screens.
- `Source/fx.c`: effects and scissor rectangles.
- `Source/ovlgame.c`: overlay object link words.
- `Source/Data/rsp.c` and `Source/Data/gfxdata.c`: overlay pointer tables.

## Rules

- A new subsystem MUST get a line on this page in the same commit.
- A moved file MUST be renamed here. The old path MUST NOT remain.
- Hazard sites MUST link to a pattern on [64 Bit Portability and Pointer Hazards](64-Bit-Portability-and-Pointer-Hazards).
- Build facts MUST live on [ROM Versions and Build](ROM-Versions-and-Build).

## Staging

The project works in four stages: Map, Data, Blobs, Code. The rules are in `Docs/unbake-rules.md`.

- Code MUST match the original ROM byte for byte.
- Code MUST NOT be changed to look nicer when the bytes change.
