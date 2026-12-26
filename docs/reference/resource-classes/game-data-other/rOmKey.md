---
status: reconstructed
---

# rOmKey

The keys of set objects (doors, chests and the like) and the items that open them, as a serialized object *([inferred](../../glossary.md#inferred) from the members `mOmKey` and `mItem` and the file name `omkey`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.omk` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 0 (`DATA_VERSION = 0`); `u16` at 0x6 is 0 in the one file |
| [DTI](../../glossary.md#dti) id | `0x56a4268b` |
| [Base chain](../../glossary.md#base-chain) | `rOmKey : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rOmKey.h`](/recompilation/src/DD_ONLINE/prog/rOmKey.h) |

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

`rOmKey::load` (0x6b2f50) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 0, this, MODE_STATE)`; on success it marks the two arrays it filled, `mOmKey` and `mItem`, as owning their objects (`mAutoDelete = true`). `rOmKey::save` (0x6b2ff0) is its mirror, `serializeBinary(out, 0, this, MODE_STATE, nullptr)`, which passes no DTI (as [rQuestList](rQuestList.md)'s save does).

## Sample values

`nativePC/rom/om/om_game_common/obj/om/omkey.omk` (3,591 bytes): 53 records in the extractor's `OmKeyList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Horizontal` | `KeyType` | `OmId` | `Pos` |
| --- | --- | --- | --- |
| false | 3 | 511000 | {X: 0, Y: 125, Z: 120} |
| false | 3 | 511001 | {X: 0, Y: 155, Z: -110} |
| false | 3 | 511002 | {X: -10, Y: 220, Z: 355} |
| false | 3 | 511050 | {X: 0, Y: 150, Z: 15} |
| false | 3 | 511051 | {X: 0, Y: 220, Z: 35} |

## Data model

Which objects open with a key, and where the keyhole is: 53 locked objects by their object-model id (`om511000` …), each with the lock's kind and the keyhole's position, and the 21 key items with their colours.

<!-- data-model:generated begin -->
The classes `rOmKey` holds its data in: 5 types with 6 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOmKey.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rOmKey::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rOmKey::cItem` | A key item and its colour: 21 in `omkey.omk`. | `MtObject` | 2 |
| `rOmKey::cItem::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rOmKey::cOmKey` | A locked object and where its keyhole sits: 53, by object model id (511000 …). | `MtObject` | 4 |
| `rOmKey::cOmKey::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rOmKey`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mOmKey` | `MtTypedArray<rOmKey::cOmKey>` | 32 | The 53 locked objects. |
| 0x90 | `mItem` | `MtTypedArray<rOmKey::cItem>` | 32 | The 21 key items. |

### Nested types

#### `rOmKey::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rOmKey::cItem`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemIndex` | `s32` |  | The key's item id (1027 …). *(inferred: the name and the values, item ids)* |
| 0xc | `mColor` | `u32` |  | The key's colour. *(inferred: the name)* |

#### `rOmKey::cItem::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rOmKey::cOmKey`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOmID` | `s32` |  | The object model the key opens (`om511000`, as layouts name it). *(inferred: the name)* |
| 0xc | `mKeyType` | `u32` |  | The kind of lock: 0 to 3 (24 of kind 1). *(inferred: the name)* |
| 0x10 | `mPos` | `MtVector3` | 16 | The keyhole's position on the model. *(inferred: the name)* |
| 0x20 | `mbHorizontal` | `bool` |  | The keyhole lies flat. *(inferred: the name)* |

#### `rOmKey::cOmKey::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sOmManager::loadCommonRes` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 1 record in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/om/om_game_common/obj/om/*.omk` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ItemList[].Color` |  | 21 | 2 | `0` | `2` | `2` (15), `0` (6) |
| `ItemList[].ItemIndex` |  | 21 | 20 | `1027` | `7591` | `1048` (2), `1027` (1), `1028` (1) |
| `OmKeyList[].Horizontal` |  | 53 | 2 |  |  | `false` (52), `true` (1) |
| `OmKeyList[].KeyType` |  | 53 | 4 | `0` | `3` | `1` (24), `3` (18), `0` (6) |
| `OmKeyList[].OmId` |  | 53 | 53 | `510272` | `511282` | `510272` (1), `510273` (1), `510280` (1) |
| `OmKeyList[].Pos.X` |  | 53 | 14 | `-440.0` | `232.7` | `0.0` (19), `-23.0` (8), `232.7` (7) |
| `OmKeyList[].Pos.Y` |  | 53 | 19 | `10.0` | `900.0` | `180.0` (15), `167.05` (7), `150.0` (5) |
| `OmKeyList[].Pos.Z` |  | 53 | 25 | `-535.0` | `1260.0` | `0.0` (25), `5.0` (3), `15.0` (2) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `OmKey` | 1 |
| `OmKeyItem` | 21 |
| `OmKeyOmKey` | 53 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/om/om_game_common/obj/om/omkey.omk`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC file is 32-bit XFS; the host rewrites it to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om_game_common/obj/om/omkey.omk` | 3,591 | `om/om_game_common/obj/om` |
| `om/om_game_common.arc:obj\om\omkey` | 920 packed, 3,591 unpacked | `om` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om_game_common/obj/om/omkey.omk.json`](/client/02030004-v2/om/om_game_common/obj/om/omkey.omk.json).
