---
status: reconstructed
---

# rStageCustomParts

The parts a customizable stage is built from: per part, the names of its model, scroll and effect collisions, light, navigation mesh, effect provider and occluder, its area number, type, size and offsets, and the zone resources it uses, plus a list of filters *(inferred from the members of `rStageCustomParts::Info`, such as `mModel`, `mScrSbc[3]`, `mNaviMesh`, `mEpv`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scp` |
| Version | `DATA_VERSION` 17 (`u32` at 0x4, after the magic `scp\0`) |
| DTI id | `0x204334c9` |
| Base chain | `rStageCustomParts : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageCustomParts.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 5 loose files; 5 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 5 of 5 files |
| Save | 5 of 5 round-trip through its own save |
| Status | whole |

## Inner workings

`rStageCustomParts::load` (0x6f4d20, a harness-verified body) reads through an `MtDataReader`:

1. `u32` magic, 0x706373 (`scp\0`), and `u32` version, 17.
2. `mParam` by `Param::load`: `mDelta` and `mOffsetY` (`f32`).
3. A `u32` count, then that many `Info` records by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`. A record holds the 64-character names `mModel`, `mScrSbc[3]`, `mEffSbc[3]`, `mLight`, `mNaviMesh`, `mEpv`, `mOccluder`, then `mAreaNo`, `mType`, `mSize`, `mOffsetZ`, the effect-provider indices for always, day and night, `mColor`, `mComment`, and zone paths (`mEfcColorZone`, `mIndoorZoneScr`, `mLightAndFogZone`, `mSoundAreaInfo`, `mZoneUnitCtrl[3]`, `mZoneStatus` and more).
4. A `u32` count, then that many `Filter` records by `Filter::load` (a 64-character `mFilter`).

`rStageCustomParts::save` (0x6f4ff0, an approximate body) writes the same, with version 17.

## Sample values

`nativePC/rom/stage/st0550/st0550/scr/pd/pd005/etc/pd005.scp` (1,307 bytes): 4 records in the extractor's `ArrayInfo` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 |
| --- | --- | --- | --- | --- |
| `AreaNo` | 0 | 1 | 2 | 3 |
| `Color` | {A: 255, B: 255, G: 0, R: 6} | {A: 255, B: 0, G: 0, R: 255} | {A: 255, B: 255, G: 255, R: 115} | {A: 255, B: 255, G: 255, R: 112} |
| `Comment` | "入口" | "行き止まり" | "つなぎ部屋1" | "つなぎ部屋2" |
| `EfcColorZone` | 0 | 0 | 0 | 0 |
| `EfcCtrlZone` | 0 | 0 | 0 | 0 |
| `EffSbc1` | "scr\pd\pd005\collision\pd005_00_e00" | "scr\pd\pd005\collision\pd005_01_e00" | "scr\pd\pd005\collision\pd005_02_e00" | "scr\pd\pd005\collision\pd005_03_e00" |
| `EffSbc2` | "" | "" | "" | "" |
| `EffSbc3` | "" | "" | "" | "" |

The first 8 of 29 members.

## References

```mermaid
--8<-- "diagrams/classes-stagecustomparts.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rScheduler](../event-and-camera/rScheduler.md) | 45 paths in 5 of 5 files |
| names | [rCollision](../collision-and-physics/rCollision.md) | 40 paths in 5 of 5 files |
| names | [rZone](rZone.md) | 30 DTI ids in 5 of 5 files |
| names | [rEffectProvider](../effect/rEffectProvider.md) | 20 paths in 5 of 5 files |
| names | [rNavigationMesh](rNavigationMesh.md) | 20 paths in 5 of 5 files |
| names | [rSoundAreaInfo](../sound/rSoundAreaInfo.md) | 15 DTI ids in 5 of 5 files |
| loaded by | [rStageCustom](rStageCustom.md) | member `rStageCustom::mprParts`, created in `rStageCustom::load` |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/st055*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0550/st0550/scr/pd/pd005/etc/pd005.scp` | 1,307 | `stage/st0550/st0550/scr/pd/pd005/etc` |
| `nativePC/rom/stage/st0553/st0553/scr/pd/pd005/etc/pd005.scp` | 1,307 | `stage/st0553/st0553/scr/pd/pd005/etc` |
| `stage/st0550/st0550.arc:scr\pd\pd005\etc\pd005` | 344 packed, 1,307 unpacked | `nativePC/rom/stage/st0550` |
