---
status: reconstructed
---

# rStatusCheck

Per-enemy status checks: each record gives a group, a check type with three system parameters, a result value, and whether the result overrides or adds and the type is reversed *(the purpose is [inferred](../../glossary.md#inferred) from the member names only: which checks the types name is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.sck` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`; `cStatusCheck::DATA_VERSION` is a `u16` 4) |
| [DTI](../../glossary.md#dti) id | `0x392c4658` |
| [Base chain](../../glossary.md#base-chain) | `rStatusCheck : rTbl2<cStatusCheck> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStatusCheck.h`](/recompilation/src/DD_ONLINE/prog/rStatusCheck.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 41 loose files; 41 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 41 of 41 files |
| Save | own 0; derived 41 of 41 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cStatusCheck>::load` (0x1aa97c0), the default `loadCore` (0x1aa98d0), then `rStatusCheck::loadData` (0x6c5580) per record, 27 bytes on disk with no padding (`em010509.sck`: 2 records, 62 bytes; `em015700.sck`: 9 records, 251 bytes; an empty table is 8 bytes). The read order is not the member order:

| Order | Field | On disk | Offset in `cStatusCheck` |
| --- | --- | --- | --- |
| 1 | `mGroup` | `s32` | 0x8 |
| 2 | `mResult` | `s32` | 0x20 |
| 3 | `mType` | `u32` | 0xc |
| 4 | `mSystemParam[3]` | `f32` each | 0x10 |
| 5 | `mResultAdd` | `bool` (1 byte) | 0x1d |
| 6 | `mResultOver` | `u8`, nonzero is true | 0x1c |
| 7 | `mTypeReverse` | `u8`, nonzero is true | 0x24 |

Fields 1 to 5 go through `nDDOIO::readData`, the last two through `readU8`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010509/obj/em/em010509/params/em010509.sck` (62 bytes): 2 records of `cStatusCheck` (40 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mGroup` | `mType` | `mSystemParam` † | `mResultOver` | `mResultAdd` | `mResult` | `mTypeReverse` |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 9 | [4108, 0, 0] | false | false | 16 | true |
| 2 | 9 | [4108, 0, 0] | false | false | 16 | false |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 12 values compared.

## Data model

An enemy's status checks: [`cStatusCheck`](../../data-classes/game-data-tables/cStatusCheck.md) records of a group, a check type with three parameters and a result. 41 enemies carry a file; which checks the types name is not traced. See [Enemy behaviour tables](../../../explanation/resources/enemy-behaviour-tables.md).

<!-- data-model:generated begin -->
The classes `rStatusCheck` holds its data in: 2 types with 7 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStatusCheck.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cStatusCheck`](../../data-classes/game-data-tables/cStatusCheck.md) | The checks of one enemy, 41 files. | `MtObject` | 7 |
| `rStatusCheck::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rStatusCheck`

No data members.

### Nested types

#### `rStatusCheck::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cStatusCheck` | 7 | 40 | [`cStatusCheck`](../../data-classes/game-data-tables/cStatusCheck.md) |

### Readers

- `cpStatusCheck::checkSelectGroupType` (`recompilation/src/DD_ONLINE/prog/cpStatusCheck.cpp`)
- `cpStatusCheck::checkType` (`recompilation/src/DD_ONLINE/prog/cpStatusCheck.cpp`)
- `cpStatusCheck::setResource` (`recompilation/src/DD_ONLINE/prog/cpStatusCheck.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStatusCheck`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 394 records of `cStatusCheck` in 37 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 2,364 values compared in 37 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 37 | 394 | 1 | 8 | 42 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.sck` | 37 | 394 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mGroup` | 0x8 | 394 | 30 | `-1` | `40` | `-1` (85), `1` (41), `2` (36) |
| `mType` | 0xc | 394 | 4 | `3` | `16` | `3` (256), `12` (92), `16` (42) |
| `mResultOver` | 0x1c | 394 | 2 |  |  | `false` (341), `true` (53) |
| `mResultAdd` | 0x1d | 394 | 1 |  |  | `false` (394) |
| `mResult` | 0x20 | 394 | 44 | `-1` | `48` | `-1` (88), `6` (17), `10` (16) |
| `mTypeReverse` | 0x24 | 394 | 2 |  |  | `false` (278), `true` (116) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010509/obj/em/em010509/params/em010509.sck`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 41 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 4 hits in 3 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 6 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010509/obj/em/em010509/params/em010509.sck` | 62 | `EM/EM010509/obj/em/em010509/params` |
| `nativePC/rom/EM/EM015700/obj/em/em015700/params/em015700.sck` | 251 | `EM/EM015700/obj/em/em015700/params` |
| `EM/EM010509.arc:obj\em\em010509\params\em010509` | 40 packed, 62 unpacked | `EM` |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010509/obj/em/em010509/params/em010509.sck.json`](/client/02030004-v2/EM/EM010509/obj/em/em010509/params/em010509.sck.json).
