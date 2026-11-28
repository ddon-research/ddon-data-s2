---
status: reconstructed
---

# rEffect2D

A screen-space (2D) effect drawn to render targets: a parameter block with a frame rate and a list of the resources it uses, textures, effect animations and models *(from the load and `setupResourceInfo`; the screen-space use is inferred from the class name and the files' folder `effect/rtt`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.e2d` |
| Version | 0x20120306 (`u32` at 0x4, after the magic `E2D\0`), a constant in the load |
| DTI id | `0x276de8b7` |
| Base chain | `rEffect2D : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/XFramework/rEffect2D.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 92 loose files; 92 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 92 of 92 files |
| Save | own 92 of 92 |
| Status | whole |

## Inner workings

`rEffect2D::load` (0x11f1d60, a recorded body) reads the whole file into a temporary buffer and checks its 32-byte `E2D_HEADER`:

1. `Magic` must be 0x443245 (`E2D\0`) and `Version` 0x20120306.
2. `mBaseFps` and `mListNum` come from `BaseFps` and `ListNum`; a `ParamBuffSize` of 0 fails the load.
3. It frees the previous data, allocates `mListNum` cleared `ResourceInfo` entries into `mResourceInfo` (`mResourceInfoNum`), and copies the `ParamBuffSize` bytes after the header into a new `mpParamBuff` (`mParamBuffSize`).
4. `setupResourceInfo` (0x11f1f50) then creates the resources the parameters name: render-target textures into `mpRTTexture[3]`, textures into `mpBackTexture[3]`, and through `ResourceInfo::checkCreate` (0x11f1b50) the [rEffectAnim](../effect/rEffectAnim.md) and [rModel](../model-and-mesh/rModel.md) entries.

`rEffect2D::save` (0x11f2290) writes a 32-byte header (magic, version, `ParamBuffSize`, `ListNum`, `BaseFps`, three zero words) followed by `mpParamBuff`, and succeeds when every byte is written.

## References

```mermaid
--8<-- "diagrams/classes-effect2d.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rEffectAnim](rEffectAnim.md) | load-call in `ResourceInfo::checkCreate`; 126 paths in 24 of 24 sampled files |
| loads | [rTexture](../texture-and-material/rTexture.md) | member `mpBackTexture[3]` at 0xb8; load-call in `setupResourceInfo`; 126 paths |
| loads | [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md) | member `mpRTTexture[3]` at 0x98; load-call in `setupResourceInfo` |
| loads | [rModel](../model-and-mesh/rModel.md), [rMaterial](../texture-and-material/rMaterial.md) | load-call in `checkCreate`; 22 paths in 11 of 24 sampled files |
| held by | [rEffectProvider](rEffectProvider.md) | member `EffectElement::mpEffect2D` at 0x48; created in its load (0x663650) |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (3 loads) |
| held by | [rArchive](../../formats/archive.md) | entries such as `effect_common.arc` and `em_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/SHL/SHL_common_GR0/effect/rtt/cm/e_cm000_00.e2d` | 3,456 | `SHL/SHL_common_GR0/effect/rtt/cm` |
| `nativePC/rom/effect_common/effect/rtt/cm/e_cm000_11.e2d` | 5,120 | `effect_common/effect/rtt/cm` |
| `effect_common.arc:effect\rtt\cm\e_cm000_00` | 456 packed, 3,456 unpacked | `nativePC/rom` |
