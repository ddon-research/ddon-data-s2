---
status: reconstructed
---

# rEnemyLocalEst

An enemy's local event settings: each record ties a status and a bit number to a control (type, index and bit command), with flags for checking the bit, playing always and switching off at set-up *([inferred](../../glossary.md#inferred) from the member names; "Est" is not expanded in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.ele` |
| Version | `u32` at 0x0 = 259 (`getDataVersion()`, `cEnemyLocalEstTable::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x603bfc6d` |
| [Base chain](../../glossary.md#base-chain) | `rEnemyLocalEst : rTbl2<cEnemyLocalEstTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEnemyLocalEst.h`](/recompilation/src/DD_ONLINE/prog/rEnemyLocalEst.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 224 loose files; 224 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 224 of 224 files |
| Save | own 0; derived 224 of 224 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyLocalEstTable>::load` (0x1a8ad30), the default `loadCore` (0x1a8ae40), then `rEnemyLocalEst::loadData` (0x66c220) per record, 27 bytes on disk (`em010100.ele`: 4 records, 116 bytes; `em011122.ele`: 3 records, 89 bytes). The read order differs from the member order; `mSetUpOff` comes last:

| Order | Field | Type | Offset in `cEnemyLocalEstTable` |
| --- | --- | --- | --- |
| 1 | `mIdx` | `u32` | 0x8 |
| 2 | `mBitNo` | `u32` | 0x14 |
| 3 | `mStatus` | `u32` | 0x10 |
| 4 | `mCheckBit` | `bool`, one byte | 0x18 |
| 5 | `mPlayAlways` | `bool`, from `readU8() != 0` | 0x19 |
| 6 | `mControlType` | `u32` | 0x1c |
| 7 | `mControlIndex` | `u32` | 0x20 |
| 8 | `mBitContrlCommand` | `u32` | 0x24 |
| 9 | `mSetUpOff` | `bool`, one byte | 0xc |

All but `mPlayAlways` go through `nDDOIO::readData`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.ele` (116 bytes): 4 records of `cEnemyLocalEstTable` (40 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 |
| --- | --- | --- | --- | --- |
| `mIdx` | 1 | 2 | 3 | 1 |
| `mSetUpOff` | false | false | false | false |
| `mStatus` | 6 | 6 | 6 | 9 |
| `mBitNo` | 0 | 1 | 2 | 0 |
| `mCheckBit` | true | true | true | true |
| `mPlayAlways` | true | true | true | true |
| `mControlType` | 4 | 4 | 4 | 23 |
| `mControlIndex` | 1 | 2 | 3 | 0 |

The first 8 of 9 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 36 values compared.

## Data model

An `rEnemyLocalEst` (`.ele`, 224 files) lists the local effects an enemy plays when a status or a visible part changes: an entry number, when it plays (`mStatus`; 10 is the parts check of `cpEnemyLocalEst::checkStatusPartsNo`), the parts bit tested, what it controls and how it changes a bit.

<!-- data-model:generated begin -->
The classes `rEnemyLocalEst` holds its data in: 2 types with 9 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEnemyLocalEst.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEnemyLocalEstTable`](../../data-classes/game-data-tables/cEnemyLocalEstTable.md) | One effect an enemy plays on a status or a part. | `MtObject` | 9 |
| `rEnemyLocalEst::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEnemyLocalEst`

No data members.

### Nested types

#### `rEnemyLocalEst::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEnemyLocalEstTable` | 9 | 40 | [`cEnemyLocalEstTable`](../../data-classes/game-data-tables/cEnemyLocalEstTable.md) |

### Readers

- `cpEnemyLocalEst::checkStatusPartsNo` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalEst.cpp`)
- `cpEnemyLocalEst::setPlay` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalEst.cpp`)
- `cpEnemyLocalEst::setResource` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalEst.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyLocalEst`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1,349 records of `cEnemyLocalEstTable` in 223 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 12,141 values compared in 223 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 223 | 1,349 | 1 | 3 | 85 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.ele` | 223 | 1,349 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 1,349 | 40 | `1` | `40` | `1` (524), `2` (229), `3` (153) |
| `mSetUpOff` | 0xc | 1,349 | 2 |  |  | `false` (767), `true` (582) |
| `mStatus` | 0x10 | 1,349 | 5 | `1` | `10` | `8` (582), `6` (547), `9` (209) |
| `mBitNo` | 0x14 | 1,349 | 22 | `0` | `102` | `0` (235), `1` (210), `2` (209) |
| `mCheckBit` | 0x18 | 1,349 | 2 |  |  | `true` (934), `false` (415) |
| `mPlayAlways` | 0x19 | 1,349 | 2 |  |  | `true` (752), `false` (597) |
| `mControlType` | 0x1c | 1,349 | 6 | `1` | `23` | `4` (533), `2` (504), `3` (249) |
| `mControlIndex` | 0x20 | 1,349 | 36 | `0` | `35` | `1` (358), `2` (270), `3` (253) |
| `mBitContrlCommand` | 0x24 | 1,349 | 4 | `0` | `4` | `4` (1,241), `0` (95), `2` (11) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.ele`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 224 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 24 hits in 11 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 130 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.ele` | 116 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM011122/obj/em/em011122/params/em011122.ele` | 89 | `EM/EM011122/obj/em/em011122/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 56 packed, 116 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.ele.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.ele.json).
