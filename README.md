# STRADA World

A standalone Unreal Engine 5.9 environment project for the STRADA driving game.

## Included in this first procedural world pass

When Play begins, the C++ game mode spawns a procedural environment containing:

- A generated 10 km x 10 km rolling-hill terrain mesh
- One long winding road ribbon
- One winding river ribbon
- Instanced low-poly placeholder trees
- Lumen and Virtual Shadow Maps starting settings

This is a procedural first pass, **not a finished AAA world**. The geometry uses simple placeholder shapes. Real scanned materials, detailed road assets, optimized trees, buildings, towns, bridges, coastlines, weather, and a tested World Partition streaming setup still need to be produced in Unreal Editor.

## Open it

1. Clone or download this repository.
2. Open `STRADA_World.uproject` with Unreal Engine 5.9.
3. Let Unreal build the C++ project when prompted. Visual Studio 2022 with the Desktop development with C++ workload and the matching Unreal toolchain may be required.
4. Open an empty level and press Play. The default game mode spawns the procedural world generator automatically.

If Unreal reports a missing ProceduralMeshComponent plugin, enable it in Edit > Plugins, restart, and regenerate project files.

## Performance

The initial terrain uses a 161 x 161 grid and up to 1,800 attempted tree placements. This is a prototype scale, not a finished 100 km² streaming world. Profile on the target laptop before increasing density.

## Next stages

1. Replace placeholder terrain colors with layered landscape materials.
2. Build a proper road network with shoulders, markings, barriers, and junctions.
3. Replace primitive trees with optimized foliage assets and PCG distribution.
4. Add towns, buildings, bridges, and roadside details.
5. Add authored water materials, sky, clouds, weather, and day/night.
6. Convert the world into partitioned streaming cells with HLOD and test long-distance traversal.

## OSDS reference and licensing

OSDS is a technical reference only. No OSDS code, map data, textures, models, or other bundled assets are copied here. Review each upstream dataset license before using third-party data or assets.
