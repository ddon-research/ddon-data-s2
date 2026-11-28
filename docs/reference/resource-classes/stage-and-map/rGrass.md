---
status: reconstructed
---

# rGrass

A stage's grass: a vertex buffer of grass blades split into clusters with bounding boxes, and the settings that give each kind its textures and wind response *(the framework's class; inferred from the members `mClusters`, `mWindDirection` and `cSetting::mpAlbedoMap`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.grs` |
| Version | `DATA_VERSION` 4048 (`u16` at 0x4, after a `u32` magic) |
| DTI id | `0x2739b57c` |
| Base chain | `rGrass : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rGrass.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 429 loose files; 429 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 429 of 429 files |
| Save | 429 of 429 round-trip through its own save |
| Status | whole |

## Inner workings

`rGrass::load` (0x11c7fe0, a harness-verified body) reads through an `MtDataReader` whose buffer is the smaller of the file and `sResource::getRGrassDataReaderBufferSizeByte()`:

1. `HEADER`: `u32` `magic`, `u16` `version`, `u16` `dummy`. The load continues only when magic and version equal the class's own.
2. `mUseComp` (`bool`), `mGrassType`, `mVertexCount`, `mVertexStride` (`u32`), `mMaxLength` (`f32`).
3. `mVertexCount × mVertexStride` bytes of vertices, copied into an `nDraw::VertexBuffer`.
4. A `u32` cluster count, then each `cCluster` by its own `load`: index and vertex counts, distance, dequantization scale and offset, wind directions (`mWindDirection[2][8]`). Each cluster is entered into a spatial tree (`mCluster`, built with 128) with its box grown by `mMaxLength`.
5. A `u32` count, then that many `cSetting` records, each by `cSetting::load`, which creates its textures by DTI id (`mpAlbedoMap` and others).

`rGrass::save` (0x11c7d60, a recorded body) writes the file back.

## References

```mermaid
--8<-- "diagrams/classes-grass.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rTexture](../texture-and-material/rTexture.md) | `cSetting::load` creates it (0x11c87d0); member `cSetting::mpAlbedoMap`; 63 paths and 8 DTI ids in 24 of 24 sampled files |
| held by | [rStageInfo](rStageInfo.md) | inner resource (69 loaded on the harness) |
| held by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (429 loaded on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100_22/scr/fd/model/grass/ja011_00.grs` | 43,850 | `stage/st0100/st0100_22/scr/fd/model/grass` |
| `nativePC/rom/stage/pd002/pd002_ver2_14/scr/pd/pd002/model/grass/pd002_01_00.grs` | 93,355 | `stage/pd002/pd002_ver2_14/scr/pd/pd002/model/grass` |
| `stage/edit/character_edit_000.arc:scr\lb\lb001\model\grass\lb001_00` | 4,040 packed, 14,171 unpacked | `nativePC/rom/stage/edit` |
