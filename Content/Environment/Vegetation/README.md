# STRADA World — Real Tree Asset Setup

This project is intended to use real scanned vegetation assets rather than the current placeholder tree meshes.

## Recommended free Unreal tree packs

Import these from your own Fab account into this Unreal project:

- [Norway Maple](https://www.fab.com/listings/1f65d477-f44e-4ccb-95c1-788c99e33b56) — 15 tree assets: forest trees, field trees, saplings, and seedlings.
- [European Beech](https://www.fab.com/listings/d11cc01d-9422-41b7-950f-416c9ce79caf) — 17 tree assets with forest and field variants.
- [Common Hazel](https://www.fab.com/listings/81bc7ba6-4686-4f94-9d2b-83eb1fdc4079) — 15 tree assets including forest trees and smaller growth stages.

These listings are currently marked free and include Unreal Engine assets. Review the current Fab Standard License and each listing before use. The asset files are not copied into this GitHub repository: acquire them through Fab under the applicable license.

## Import into STRADA_World

1. Open Fab in Unreal Engine (or use the Fab website) and add the chosen tree pack to your library.
2. In the Unreal project, use Fab / Vault to add the pack to STRADA_World.
3. Keep the imported content in its vendor folder. Avoid renaming or moving source assets until the project is stable.
4. Keep project-specific foliage setup and PCG graphs under:
   - Content/Environment/Vegetation/Trees/
   - Content/Environment/Vegetation/PCG/
5. Create foliage types from the imported tree meshes and use PCG to distribute them on suitable terrain areas.
6. Keep LODs and wind settings enabled. Profile foliage density on the target laptop before scaling up.

## Important status

This guide does not mean the scanned trees are already installed. They must be added from Fab in Unreal Editor. The current procedural generator still uses placeholder trees until the imported meshes are connected to the foliage / PCG setup and tested in-editor.
