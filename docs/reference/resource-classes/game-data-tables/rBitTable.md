---
status: reconstructed
---

# rBitTable

Small per-enemy bit sets keyed by a command type (`collisionBit`, `scaleBit`, `montageBit` under each enemy's `params` folder): which collisions, scales or montage parts a command switches *([inferred](../../glossary.md#inferred) from the file names and the two-field record)*.

## At a glance

| | |
| --- | --- |
| Extension | `.btb` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cBitTable::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x534cd42c` |
| [Base chain](../../glossary.md#base-chain) | `rBitTable : rTbl2<cBitTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rBitTable.h`](/recompilation/src/DD_ONLINE/prog/rBitTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1,237 loose files; 1,237 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1,237 of 1,237 files |
| Save | own 0; derived 1,237 of 1,237 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cBitTable>::load` (0x1a76e70), the default `loadCore` (0x1a76f80), then `rBitTable::loadData` (0x6485a0) per record:

| Field | Type | Offset in `cBitTable` |
| --- | --- | --- |
| `mBitData` | `BitData`, read whole by `nDDOIO::readData` | 0x8 |
| `mCommandType` | `u32` | 0x10 |

An empty table is 8 bytes (version and a zero count: `scaleBit.btb`). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/collisionBit.btb` (68 bytes): 5 records of `cBitTable` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mBitData` | `mCommandType` |
| --- | --- |
| 1 | 0 |
| 3 | 0 |
| 7 | 0 |
| 9 | 0 |
| 8 | 2 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 10 values compared.

## Data model

An `rBitTable` is a list of bit commands, each a mask (`mBitData`, up to 64 bits) and the way to apply it (`mCommandType`, 0 to 4). 1,237 files, mostly per enemy, named for the bit set they drive: `collisionBit`, `montageBit`, `syncBit`, `workrateBit`, `localBit`, `scaleBit` and `partsBit` *(the targets: inferred from the file names; the commands' numbering matches `cEnemyStatusChange::BIT_COMMAND_TYPE`)*. The enemy status scripts ([rEnemyStatusChange](rEnemyStatusChange.md)) switch an enemy's parts, collisions and models through such bits; [Enemy behaviour tables](../../../explanation/resources/enemy-tables.md).

<!-- data-model:generated begin -->
The classes `rBitTable` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rBitTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cBitTable`](../../data-classes/game-data-tables/cBitTable.md) | One bit command: a mask and how to apply it. | `MtObject` | 2 |
| `rBitTable::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rBitTable`

No data members.

### Nested types

#### `rBitTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cBitTable` | 2 | 24 | [`cBitTable`](../../data-classes/game-data-tables/cBitTable.md) |

### Readers

- `cBitCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cBitCtrl.cpp`)
- `cpObjCollisionBase::setBitTableRes` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cpPartsCtrl::setBitTableRes` (`recompilation/src/DD_ONLINE/prog/cpPartsCtrl.cpp`)
- `cpStatusChange::setEmMotageBit` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `cpStatusChange::setLocalBit` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `cpStatusChange::setLocalBit2` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `cpStatusChange::setScaleBit` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `cpStatusChange::setSyncBit` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rBitTable`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 2,930 records of `cBitTable` in 1,189 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 5,860 values compared in 1,189 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1,189 | 2,930 | 1 | 2 | 19 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.btb` | 1,189 | 2,930 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mBitData` | 0x8 | 2,930 | 143 | `0` | `2234207627640863` | `1` (635), `2` (431), `0` (300) |
| `mCommandType` | 0x10 | 2,930 | 4 | `0` | `4` | `0` (1,678), `1` (707), `2` (520) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/collisionBit.btb`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1,237 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 140 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 852 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row: `u32` version, `u32` record count, then the records ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/collisionBit.btb` | 68 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015001/obj/em/em015001/params/scaleBit.btb` | 8 | `EM/EM015001/obj/em/em015001/params` |
| `EM/EM010100.arc:obj\em\em010100\params\collisionBit` | 32 packed, 68 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/collisionBit.btb.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/collisionBit.btb.json).
