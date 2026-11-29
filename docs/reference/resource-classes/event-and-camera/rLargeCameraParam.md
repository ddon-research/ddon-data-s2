---
status: reconstructed
---

# rLargeCameraParam

The camera settings for large enemies: per enemy id two ranges, a camera and a group *([inferred](../../glossary.md#inferred) from the record fields `mEmId`, `mRange1`, `mRange2`, `mCamera`, `mGroup` and the file name `em_large_camera.lcp`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lcp` |
| Version | 3 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x639f3ad8` |
| [Base chain](../../glossary.md#base-chain) | `rLargeCameraParam : rTbl2Base : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rLargeCameraParam.h`](/recompilation/src/DD_ONLINE/prog/rLargeCameraParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 1 of 1 file |
| Save | derived 1 of 1 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cLargeCameraParam` records, read by `rTbl2<cLargeCameraParam>::load` (0x1a995d0) and `loadCore` (0x1a996e0). `rLargeCameraParam::loadData` (0x693120) reads per record `mEmId`, `mRange1`, `mRange2`, `mCamera` and `mGroup`.

## Sample values

`nativePC/rom/camera/param/em_large_camera.lcp` (2,337 bytes): 137 records of `cLargeCameraParam` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mEmId` | `mRange1` | `mRange2` | `mCamera` | `mGroup` |
| --- | --- | --- | --- | --- |
| 86016 | 1000 | 1400 | 1 | false |
| 86017 | 1000 | 1400 | 1 | false |
| 86018 | 1000 | 1400 | 1 | false |
| 86019 | 1000 | 1400 | 1 | false |
| 86048 | 1000 | 1400 | 1 | false |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 685 values compared.

## Data model

`em_large_camera.lcp` tells the camera how to frame large enemies: per enemy id two distances, a camera kind and a group flag. Its 137 ids resolve through the enemy names for 132 of them, such as the Cyclops and its armoured kind (both 1,000 and 1,400), the Grand Ent (1,800 and 2,500) and the Troll.

<!-- data-model:generated begin -->
The classes `rLargeCameraParam` holds its data in, from the DWARF layout records: 2 types with 5 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rLargeCameraParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cLargeCameraParam`](../../data-classes/event-and-camera/cLargeCameraParam.md) | The camera setting for one large enemy: its enemy id, two distances, the camera kind and a group flag; 137 enemies, such as the Cyclops, the Ent and the Troll. | `MtObject` | 5 |
| `rLargeCameraParam::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rLargeCameraParam`

No data members.

### Nested types

#### `rLargeCameraParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cLargeCameraParam` | 5 | 32 | [`cLargeCameraParam`](../../data-classes/event-and-camera/cLargeCameraParam.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cLargeCameraParam::MyDTI::newInstance` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `getDataNum` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `load` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `loadCore` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `sCameraExt::createParamList` (`shared/sCameraExt.cpp`)
- `save` (`derived/rLargeCameraParam.save.cpp`)
- `~rTbl2` (`rLargeCameraParam/rLargeCameraParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 137 records of `cLargeCameraParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 685 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 137 | 137 | 137 | 137 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/camera/param/*.lcp` | 1 | 137 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEmId` | 0x8 | 137 | 137 | `66310` (Living Armor) | `545044` (Cyclops) | `132098` (Zuhl) (1), `132099` (Altered Zuhl) (1), `132352` (Diamantes) (1) |
| `mRange1` | 0xc | 137 | 7 | `800` | `8000` | `800` (47), `1000` (37), `1200` (22) |
| `mRange2` | 0x10 | 137 | 8 | `1000` | `10000` | `1000` (46), `1400` (37), `1600` (22) |
| `mCamera` | 0x14 | 137 | 6 | `0` | `5` | `1` (49), `0` (44), `2` (27) |
| `mGroup` | 0x18 | 137 | 2 |  |  | `false` (119), `true` (18) |

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/enemy/enemy_name.gmd` (`ENEMY_NAME_105`, `ENEMY_NAME_106`, `ENEMY_NAME_154`, `ENEMY_NAME_271`, `ENEMY_NAME_70`).

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/camera/param/em_large_camera.lcp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `camera.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/camera/param/em_large_camera.lcp` | 2,337 | `camera/param` |
| `camera.arc:param\em_large_camera` | 440 packed, 2,337 unpacked | `nativePC/rom` |
