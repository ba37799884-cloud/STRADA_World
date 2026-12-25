# STRADA World

A world-only Unreal Engine 5.9 project foundation for the STRADA driving game.

## Scope

This repository is for the environment only:

- Landscape, natural ground, hills, and mountains
- Roads, shoulders, and road markings
- Forests, trees, grass, and rocks
- Buildings and small towns
- Rivers, lakes, and water
- Sky, sunlight, clouds, fog, and shadows

It intentionally excludes cars, vehicle physics, driving gameplay, menus, and race systems.

## Current status

This is the initial Unreal project scaffold. It contains the project descriptor, balanced renderer defaults, and an environment content layout. It does **not** yet contain a finished playable map, landscape assets, roads, buildings, or vegetation. Those must be created/imported in Unreal Editor.

## Open in Unreal Engine

1. Clone or download this repository.
2. Open `STRADA_World.uproject` with Unreal Engine 5.9.
3. Allow Unreal to create its local project files.
4. Create the first level in `Content/Maps/`.
5. Build the environment in separate, reusable folders under `Content/Environment/`.

The project enables Unreal's PCG plugin for later procedural vegetation and environment placement. Lumen global illumination/reflections and Virtual Shadow Maps are enabled as the starting rendering path. If editor performance is poor, lower scalability and vegetation density before adding more features.

## Recommended build order

1. Establish a small terrain test area and ground material.
2. Create the road network and terrain shaping around it.
3. Add distant hills and mountains.
4. Add vegetation in controlled density.
5. Add a small building cluster and roadside props.
6. Add water, sky, clouds, fog, and lighting.
7. Expand the map using World Partition and HLOD after the small test area performs well.

## OSDS reference and licensing

OSDS is used as a technical reference for real-world terrain/road generation ideas only. This repository does not copy OSDS source code, bundled map data, textures, models, or other assets. OSDS and its bundled datasets have separate license terms; check each upstream license before using any of them.

## Performance target

Initial development should prioritize a stable, scalable environment on a laptop GPU. Start with a small test region, modest foliage density, and scalable rendering settings. Do not build the entire open world at full detail before profiling.
