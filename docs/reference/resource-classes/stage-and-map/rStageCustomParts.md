---
status: reconstructed
---

# rStageCustomParts

The parts a customizable [stage](../../glossary.md#stage) is built from: per part, the names of its model, scroll and effect collisions, light, navigation mesh, effect provider and occluder, its area number, type, size and offsets, and the zone resources it uses, plus a list of filters *([inferred](../../glossary.md#inferred) from the members of `rStageCustomParts::Info`, such as `mModel`, `mScrSbc[3]`, `mNaviMesh`, `mEpv`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scp` |
| Version | `DATA_VERSION` 17 (`u32` at 0x4, after the magic `scp\0`) |
| [DTI](../../glossary.md#dti) id | `0x204334c9` |
| [Base chain](../../glossary.md#base-chain) | `rStageCustomParts : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageCustomParts.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 5 loose files; 5 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 5 of 5 files |
| Save | 5 of 5 [round-trip](../../glossary.md#round-trip) through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageCustomParts::load` (0x6f4d20, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader`:

1. `u32` magic, 0x706373 (`scp\0`), and `u32` version, 17.
2. `mParam` by `Param::load`: `mDelta` and `mOffsetY` (`f32`).
3. A `u32` count, then that many `Info` records by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`. A record holds the 64-character names `mModel`, `mScrSbc[3]`, `mEffSbc[3]`, `mLight`, `mNaviMesh`, `mEpv`, `mOccluder`, then `mAreaNo`, `mType`, `mSize`, `mOffsetZ`, the effect-provider indices for always, day and night, `mColor`, `mComment`, and zone paths (`mEfcColorZone`, `mIndoorZoneScr`, `mLightAndFogZone`, `mSoundAreaInfo`, `mZoneUnitCtrl[3]`, `mZoneStatus` and more).
4. A `u32` count, then that many `Filter` records by `Filter::load` (a 64-character `mFilter`).

`rStageCustomParts::save` (0x6f4ff0, an approximate body) writes the same, with version 17.

## Sample values

`nativePC/rom/stage/st0550/st0550/scr/pd/pd005/etc/pd005.scp` (1,307 bytes): 4 records in the extractor's `ArrayInfo` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

## Data model

The parts of a customizable stage: each part names the files that make it up (model, scenery and effect collisions, light, navigation mesh, effect provider, occluder) and the zones it uses, as [rStageInfo](rStageInfo.md) does for a whole stage, plus its area number, size and offset so the parts can be laid end to end. A list of filters follows. Only 5 stages still use this form; the rest use [rStageCustomPartsEx](rStageCustomPartsEx.md).

<!-- data-model:generated begin -->
The classes `rStageCustomParts` holds its data in, from the DWARF layout records: 9 types with 28 fields, 7 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rStageCustomParts.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageCustomParts::Filter` | A filter scheduler by name. | `MtObject` | 1 |
| `rStageCustomParts::Filter::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomParts::Info` | One part: the files of its model, collisions, light, navigation mesh, effects and occluder, and its zones. | `MtObject` | 24 |
| `rStageCustomParts::Info::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomParts::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomParts::Param` | The parts' layout: the step between parts and a vertical offset. | `MtObject` | 2 |
| `rStageCustomParts::Param::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageCustomParts`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParam` | `rStageCustomParts::Param` | 16 | The layout parameter, read first. |
| 0x80 | `mpArrayInfo` | `rStageCustomParts::Info*` |  | The parts. |
| 0x88 | `mArrayInfoNum` | `u32` |  | Their count. |
| 0x90 | `mpArrayFilter` | `rStageCustomParts::Filter*` |  | The filters. |
| 0x98 | `mArrayFilterNum` | `u32` |  | Their count. |

### Nested types

#### `rStageCustomParts::Filter`

A class of 72 bytes (0x48); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mFilter` | `MT_CHAR[64]` |  | The filter scheduler's path, up to 64 characters. |

#### `rStageCustomParts::Filter::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomParts::Info`

A class of 832 bytes (0x340); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModel` | `MT_CHAR[64]` |  | The part's model scheduler path (as `rStageInfo::mprModel`). |
| 0x48 | `mScrSbc` | `MT_CHAR[3][64]` |  | Up to three scenery collision paths (`rCollision`, the `_h` files). |
| 0x108 | `mEffSbc` | `MT_CHAR[3][64]` |  | Up to three effect collision paths (the `_e` files). |
| 0x1c8 | `mLight` | `MT_CHAR[64]` |  | The part's light scheduler path. |
| 0x208 | `mNaviMesh` | `MT_CHAR[64]` |  | The part's navigation mesh path. |
| 0x248 | `mEpv` | `MT_CHAR[64]` |  | The part's effect provider path. |
| 0x288 | `mOccluder` | `MT_CHAR[64]` |  | The part's occluder path. |
| 0x2c8 | `mAreaNo` | `u16` |  | The part's area number, which `rStageCustom::Area::mAreaNo` picks *(inferred: the names)*. |
| 0x2ca | `mType` | `u16` |  | The part's type *(inferred: the name)*. |
| 0x2cc | `mSize` | `u32` |  | The part's size *(inferred: the name)*. |
| 0x2d0 | `mOffsetZ` | `f32` |  | The part's offset along Z, where it joins the previous one *(inferred: the name and `Param::mDelta`)*. |
| 0x2d4 | `mEpvIndexAlways` | `s32` |  | The effect provider's entry played always (as `rStageInfo`). |
| 0x2d8 | `mEpvIndexDay` | `s32` |  | Its entry played by day. |
| 0x2dc | `mEpvIndexNight` | `s32` |  | Its entry played by night. |
| 0x2e0 | `mColor` | `MtColor` | 4 | A colour of the part *(inferred: an editor colour, from the name beside `mComment`)*. |
| 0x2e8 | `mComment` | `MtString` | 8 | The designer's comment. |
| 0x2f0 | `mEfcColorZone` | `cResPathEx` | 8 | The effect colour zone (`rZone`), a class and a path. |
| 0x2f8 | `mEfcCtrlZone` | `cResPathEx` | 8 | The effect control zone. |
| 0x300 | `mIndoorZoneScr` | `cResPathEx` | 8 | The scenery's indoor zone (as `rStageInfo::mpZoneIndoorScr`). |
| 0x308 | `mIndoorZoneEfc` | `cResPathEx` | 8 | The effects' indoor zone. |
| 0x310 | `mLightAndFogZone` | `cResPathEx` | 8 | The light and fog zone. |
| 0x318 | `mSoundAreaInfo` | `cResPathEx` | 8 | The sound area info (`rSoundAreaInfo`). |
| 0x320 | `mZoneUnitCtrl` | `cResPathEx[3]` | 24 | Up to three unit control zones (as `rStageInfo::mpZoneUnitCtrl`). |
| 0x338 | `mZoneStatus` | `cResPathEx` | 8 | The status zone (as `rStageInfo::mpZoneStatus`). |

#### `rStageCustomParts::Info::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomParts::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomParts::Param`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDelta` | `f32` |  | The step between parts *(inferred: the name)*. |
| 0xc | `mOffsetY` | `f32` |  | The parts' vertical offset *(inferred: the name)*. |

#### `rStageCustomParts::Param::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cResPathBase` | 1 | 8 | [`cResPathBase`](../../data-classes/stage-and-map/cResPathBase.md) |
| `cResPathEx` | 0 | 8 | [`cResPathEx`](../../data-classes/stage-and-map/cResPathEx.md) |

### Readers

- `rStageCustom::getAreaInfo` (`rStageCustom/rStageCustom.cpp`)
- `rStageCustom::load` (`rStageCustom/rStageCustom.cpp`)
- `rStageCustomPartsEx::getFilter` (`shared/rStageCustomPartsEx.cpp`)
- `rStageCustomPartsEx::getInfo` (`shared/rStageCustomPartsEx.cpp`)
- `rStageCustomPartsEx::searchInfo` (`shared/rStageCustomPartsEx.cpp`)
- `rStageJoint::Info::hasInfo` (`shared/rStageJoint.cpp`)
- `uStagePartsCtrl::getAreaSize` (`rStageConnect/uStageParts.cpp`)
- `uStagePartsCtrl::getMdlSdlPath` (`rStageConnect/uStageParts.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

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
