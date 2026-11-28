---
status: reconstructed
---

# rStageCustomPartsEx

The extended form of [rStageCustomParts](rStageCustomParts.md), used by most customizable stages: the same parameter, part and filter lists, with extended part and filter records (`InfoEx`, `FilterEx`) *(the `_ver2` file names suggest a second version of the format; inferred)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scpx` |
| Version | `DATA_VERSION` 5 (`u32` at 0x4, after the magic `scpx`) |
| DTI id | `0x685cfabf` |
| Base chain | `rStageCustomPartsEx : rStageCustomParts : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageCustomPartsEx.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 154 loose files; 154 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 154 of 154 files |
| Save | 154 of 154 round-trip through its own save |
| Status | whole |

## Inner workings

`rStageCustomPartsEx::load` (0x6c1390, a harness-verified body) reads through an `MtDataReader` of 4,096 bytes:

1. `u32` magic, 0x78706373 (`scpx`), and `u32` version, 5.
2. `mParam` by `Param::load`, as in the base.
3. A `u32` count, then that many `InfoEx` records by `InfoEx::load`, stored in the base's `mpArrayInfo` and `mArrayInfoNum`.
4. A `u32` count, then that many `FilterEx` records by `FilterEx::load`.

`rStageCustomPartsEx::save` (0x6c1b20, a recorded body) writes the same.

## Sample values

`nativePC/rom/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx` (7,429 bytes): 24 records in the extractor's `ArrayInfo` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `AddVersion` | 0 | 0 | 0 | 0 | 0 |
| `AreaNo` | 0 | 1 | 2 | 3 | 4 |
| `AreaParamList` | [] | [] | [] | [] | [] |
| `Color` | {A: 255, B: 54, G: 0, R: 255} | {A: 255, B: 96, G: 139, R: 255} | {A: 255, B: 96, G: 180, R: 255} | {A: 255, B: 136, G: 176, R: 255} | {A: 255, B: 32, G: 128, R: 60} |
| `Comment` | "行き止まり部屋" | "行き止まり部屋" | "行き止まり通路" | "行き止まり部屋" | "つなぎ通路1" |
| `EfcColorZone` | 0 | 0 | 0 | 0 | 0 |
| `EfcCtrlZone` | 0 | 0 | 0 | 0 | 0 |
| `EffSbc1` | "scr\pd\pd000\collision\pd000_00e_00" | "scr\pd\pd000\collision\pd000_01e_00" | "scr\pd\pd000\collision\pd000_02e_00" | "scr\pd\pd000\collision\pd000_03e_00" | "scr\pd\pd000\collision\pd000_04e_00" |

The first 8 of 31 members.

## References

```mermaid
--8<-- "diagrams/classes-stagecustompartsex.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rScheduler](../event-and-camera/rScheduler.md) | 1,274 paths in 24 of 24 sampled files |
| names | [rCollision](../collision-and-physics/rCollision.md) | 1,230 paths in 24 of 24 files |
| names | [rNavigationMesh](rNavigationMesh.md) | 616 paths in 24 of 24 files |
| names | [rEffectProvider](../effect/rEffectProvider.md) | 615 paths in 24 of 24 files |
| names | [rZone](rZone.md) | 562 DTI ids in 24 of 24 files |
| names | [rSoundAreaInfo](../sound/rSoundAreaInfo.md) | 194 DTI ids in 24 of 24 files |
| loaded by | [rStageCustom](rStageCustom.md) | 23 paths in 23 of 24 of its sampled files; inner resource (154 on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx` | 7,429 | `stage/st0500/st0500/scr/pd/pd000/etc` |
| `nativePC/rom/stage/st0812/st0812/scr/pd/pd001/etc/pd001_ver2.scpx` | 17,282 | `stage/st0812/st0812/scr/pd/pd001/etc` |
| `stage/st0500/st0500.arc:scr\pd\pd000\etc\pd000_ver2` | 1,336 packed, 7,429 unpacked | `nativePC/rom/stage/st0500` |
