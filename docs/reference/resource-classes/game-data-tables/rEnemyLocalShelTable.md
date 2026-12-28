---
status: reconstructed
---

# rEnemyLocalShelTable

An enemy's local shells: each record names a shell number to fire, a sync-flag bound, and whether the shell is skipped when the enemy dies *([inferred](../../glossary.md#inferred) from the member names; "Shel" read as shell)*. One file in the game, for `em011150`.

## At a glance

| | |
| --- | --- |
| Extension | `.esh` |
| Version | `u32` at 0x0 = 260 (`getDataVersion()`, `cEnemyLocalShelTable::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x670d0cda` |
| [Base chain](../../glossary.md#base-chain) | `rEnemyLocalShelTable : rTbl2<cEnemyLocalShelTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEnemyLocalShelTable.h`](/recompilation/src/DD_ONLINE/prog/rEnemyLocalShelTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyLocalShelTable>::load` (0x1a8b220), the default `loadCore` (0x1a8b330), then `rEnemyLocalShelTable::loadData` (0x66c980) per record, 13 bytes on disk (`em011150.esh`: 1 record, 21 bytes), each field through `nDDOIO::readData`. The bool is read before the last `u32`:

| Order | Field | Type | Offset in `cEnemyLocalShelTable` |
| --- | --- | --- | --- |
| 1 | `mIdx` | `u32` | 0x8 |
| 2 | `mShellNo` | `u32` | 0xc |
| 3 | `mDieIsNoCall` | `bool`, one byte | 0x14 |
| 4 | `mSyncFlagMax32` | `u32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM011150/obj/em/em011150/params/em011150.esh` (21 bytes): 1 record of `cEnemyLocalShelTable` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mIdx` | 1 |
| `mShellNo` | 22 |
| `mSyncFlagMax32` | 0 |
| `mDieIsNoCall` | true |

## Data model

An `rEnemyLocalShelTable` (`em011150.esh`, one file) lists shells an enemy fires by entry number (`cpEnemyLocalShel::playResTableIdx`): shell 22, not when dead.

<!-- data-model:generated begin -->
The classes `rEnemyLocalShelTable` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEnemyLocalShelTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEnemyLocalShelTable`](../../data-classes/game-data-tables/cEnemyLocalShelTable.md) | One shell an enemy fires on its own. | `MtObject` | 4 |
| `rEnemyLocalShelTable::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEnemyLocalShelTable`

No data members.

### Nested types

#### `rEnemyLocalShelTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEnemyLocalShelTable` | 4 | 24 | [`cEnemyLocalShelTable`](../../data-classes/game-data-tables/cEnemyLocalShelTable.md) |

### Readers

- `cpEnemyLocalShel::play` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalShel.cpp`)
- `cpEnemyLocalShel::playResTableIdx` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalShel.cpp`)
- `cpEnemyLocalShel::setResource` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalShel.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyLocalShelTable`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1 record of `cEnemyLocalShelTable` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.esh` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 1 | 1 | `1` | `1` | `1` (1) |
| `mShellNo` | 0xc | 1 | 1 | `22` | `22` | `22` (1) |
| `mSyncFlagMax32` | 0x10 | 1 | 1 | `0` | `0` | `0` (1) |
| `mDieIsNoCall` | 0x14 | 1 | 1 |  |  | `true` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM011150/obj/em/em011150/params/em011150.esh`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011150/obj/em/em011150/params/em011150.esh` | 21 | `EM/EM011150/obj/em/em011150/params` |
| `EM/EM011150.arc:obj\em\em011150\params\em011150` | 24 packed, 21 unpacked | `EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011150/obj/em/em011150/params/em011150.esh.json`](/client/02030004-v2/EM/EM011150/obj/em/em011150/params/em011150.esh.json).
