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
| Header | `recompilation/src/DD_ONLINE/prog/rLargeCameraParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 files |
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
The classes `rLargeCameraParam` holds its data in, from the DWARF layout records: 2 types with 5 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `camera.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/camera/param/em_large_camera.lcp` | 2,337 | `camera/param` |
| `camera.arc:param\em_large_camera` | 440 packed, 2,337 unpacked | `nativePC/rom` |
