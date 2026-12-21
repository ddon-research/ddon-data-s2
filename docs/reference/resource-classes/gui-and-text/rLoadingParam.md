---
status: reconstructed
---

# rLoadingParam

What the loading screens show per area: for each area number a list of screens, each a message index and an image id, as a serialized object *(the purpose is [inferred](../../glossary.md#inferred) from the class name, the members and the file name `LdParam`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ldp` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 4 (`DATA_VERSION = 4`); `u16` at 0x6 is 4 in the one file |
| [DTI](../../glossary.md#dti) id | `0x41094081` |
| [Base chain](../../glossary.md#base-chain) | `rLoadingParam : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rLoadingParam.h`](/recompilation/src/DD_ONLINE/prog/rLoadingParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rLoadingParam::load` (0x69e590) builds an `MtSerializer` with a 64 KiB buffer and calls `deserializeBinary(in, 4, this, MODE_STATE)`, which fills the object's properties in place ([XFS](../../formats/xfs.md)). `rLoadingParam::save` (0x69e620) is the mirror: `serializeBinary(out, 4, this, MODE_STATE, &rLoadingParam::DTI)`.

The one property, from `rLoadingParam::createProperty`, is `mArray`: the `cDataList` objects, each with `mAreaNo` (0x8, `u32`) and `mList` (0x10, `MtTypedArray<cData>`); each `cData` holds `mMsgIdx` (0x8) and `mImgId` (0xc), both `u32`. The sample file's class table names exactly these properties (`mArray`, `mAreaNo`, `mList`, `mMsgIdx`, `mImgId`, with the array's `mAutoDelete` and `mpArray`).

## Data model

The loading screens, by area: for each area number, a list of tips and pictures to show while a [stage](../../glossary.md#stage) loads. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rLoadingParam` holds its data in: 5 types with 4 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rLoadingParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rLoadingParam::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rLoadingParam::cData` | One loading screen: a tip message and an image. *(inferred)* | `MtObject` | 2 |
| `rLoadingParam::cData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rLoadingParam::cDataList` | The loading screens of one area. *(inferred)* | `MtObject` | 2 |
| `rLoadingParam::cDataList::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rLoadingParam`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rLoadingParam::cDataList>` | 32 | One list per area. |

### Nested types

#### `rLoadingParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rLoadingParam::cData`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMsgIdx` | `u32` |  | The tip's message index in the loading screen's `.gmd`. *(inferred: the name)* |
| 0xc | `mImgId` | `u32` |  | The image shown. *(inferred: the name)* |

#### `rLoadingParam::cData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rLoadingParam::cDataList`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAreaNo` | `u32` |  | The area the list is for, the area number `area_list.gmd` names as `AREA_NAME_<n>`. *(inferred: the name)* |
| 0x10 | `mList` | `MtTypedArray<rLoadingParam::cData>` | 32 | The loading screens of the area. |

#### `rLoadingParam::cDataList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `uGUILoading::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUILoading.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the [harness](../../glossary.md#harness) |

## Algorithms

The XFS family: an `MtSerializer` binary database ([XFS](../../formats/xfs.md)).

## Layout differences

The PC file is 32-bit XFS; the host rewrites it to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/LdParam.ldp` | 3,123 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\LdParam` | 880 packed, 3,123 unpacked | `ui` |

**See also:** how the game uses this class in [Login, characters, servers and the lobby](../../../explanation/features/session.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/00_param/LdParam.ldp.json`](/client/02030004-v2/ui/gui_cmn/ui/00_param/LdParam.ldp.json).
