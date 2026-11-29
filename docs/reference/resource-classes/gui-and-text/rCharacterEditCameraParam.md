---
status: reconstructed
---

# rCharacterEditCameraParam

The camera presets of the character editor: per preset a name, its near and far settings, a default distance and the limits of rotation and zoom *([inferred](../../glossary.md#inferred) from the members and the folder `character_edit_select/ui/05_edit`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cecp` |
| Version | 4: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 4 in the one file |
| [DTI](../../glossary.md#dti) id | `0x37dbf969` |
| [Base chain](../../glossary.md#base-chain) | `rCharacterEditCameraParam : rTbl2<cCharacterEditCameraParam> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharacterEditCameraParam.h`](/recompilation/src/DD_ONLINE/prog/rCharacterEditCameraParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (20), then the records. `loadData` (0x6527f0, a [recorded body](../../glossary.md#recorded-body)) reads each `cCharacterEditCameraParam`: `mName`, `mUseFarParam`, `mNearFarParcent` and `mDefaultLength` with `nDDOIO::readData`; the limits `mLimitRotateX`, `mLimitRotateY` and `mLimitLength` by their own `load`; and the two camera settings `mNear` and `mFar` with `nDDOIO::readClass`. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/character_edit_select/ui/05_edit/camera_param.cecp` (2,403 bytes): 20 records of `cCharacterEditCameraParam` (208 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mUseFarParam` | `mNearFarParcent` | `mDefaultLength` |
| --- | --- | --- |
| false | 0.5 | 310 |
| true | 0.5 | 370 |
| true | 0.5 | 200 |
| true | 0.5 | 200 |
| true | 0.5 | 200 |

6 members the dump does not print and the extractor does not name are left out.

## Data model

The character editor's cameras: each one's limits for turning and zooming and its near and far placements relative to a joint of the character. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rCharacterEditCameraParam` holds its data in, from the DWARF layout records: 4 types with 15 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharacterEditCameraParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharacterEditCameraParam`](../../data-classes/gui-and-text/cCharacterEditCameraParam.md) | One camera of the character editor: its limits and its near and far placements. *(inferred)* | `MtObject` | 9 |
| `rCharacterEditCameraParam::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rCharacterEditCameraParam`

No data members.

### Nested types

#### `rCharacterEditCameraParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharacterEditCameraParam` | 9 | 208 | [`cCharacterEditCameraParam`](../../data-classes/gui-and-text/cCharacterEditCameraParam.md) |
| `cCharacterEditCameraParam::cCameraParam` | 4 | 64 | [`cCharacterEditCameraParam::cCameraParam`](../../data-classes/gui-and-text/cCharacterEditCameraParam.cCameraParam.md) |
| `uCharacterEditCameraBase::cLimit` | 2 | 16 | [`uCharacterEditCameraBase::cLimit`](../../data-classes/gui-and-text/uCharacterEditCameraBase.cLimit.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cCharacterEditCameraParam::MyDTI::newInstance` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `cCharacterEditCameraParam::cCameraParam::MyDTI::newInstance` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `getDataNum` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `load` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `loadCore` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `save` (`derived/rCharacterEditCameraParam.save.cpp`)
- `uCharacterEditCameraBase::cLimit::MyDTI::newInstance` (`shared/uCharacterEdit.cpp`)
- `uCharacterEditCameraBase::getCameraParam` (`shared/uCharacterEdit.cpp`)
- `uCharacterSelectCamera::updateCameraParam` (`shared/uCharacterSelect.cpp`)
- `~rTbl2` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 20 records of `cCharacterEditCameraParam` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 20 | 20 | 20 | 20 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/ui/#_edit/*.cecp` | 1 | 20 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUseFarParam` | 0x10 | 20 | 2 |  |  | `true` (19), `false` (1) |
| `mNearFarParcent` | 0x14 | 20 | 1 | `0.5` | `0.5` | `0.5` (20) |
| `mDefaultLength` | 0x18 | 20 | 4 | `70` | `370` | `70` (9), `200` (6), `370` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_select/ui/05_edit/camera_param.cecp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/ui/05_edit/camera_param.cecp` | 2,403 | `character_edit_select/ui/05_edit` |
| `character_edit_select.arc:ui\05_edit\camera_param` | 272 packed, 2,403 unpacked | `.` |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).
