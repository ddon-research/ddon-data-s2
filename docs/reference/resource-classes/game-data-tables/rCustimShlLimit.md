---
status: reconstructed
---

# rCustimShlLimit

Limits on how many shells (`shl`: projectiles and spawned attack objects) live at once: each record gives the most alive, whether it counts every shell or each owner's apart (`mLimitType`), and which shell ends when a new one passes the limit (`mKillType`). The class name's spelling "Custim" is the binary's.

## At a glance

| | |
| --- | --- |
| Extension | `.csl` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCustomShlLimit::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x65b7b85b` |
| [Base chain](../../glossary.md#base-chain) | `rCustimShlLimit : rTbl2<cCustomShlLimit> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rShlLimit.h`](/recompilation/src/DD_ONLINE/prog/rShlLimit.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCustomShlLimit>::load` (0x1aa5be0), the default `loadCore` (0x1aa5cf0), then `rCustimShlLimit::loadData` (0x6bb750) per record, 16 bytes on disk (the sample: 2 records, 40 bytes):

| Field | Type | Offset in `cCustomShlLimit` |
| --- | --- | --- |
| `mLimitId` | `s32` | 0x8 |
| `mShlMaxNum` | `u32` | 0xc |
| `mLimitType` | `u32` | 0x10 |
| `mKillType` | `u32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The header also declares rShlLimit (`.slm`).

## Sample values

`nativePC/rom/game_common/param/shl_limit.csl` (40 bytes): 2 records of `cCustomShlLimit` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mLimitId` | `mShlMaxNum` | `mLimitType` | `mKillType` |
| --- | --- | --- | --- |
| 0 | 4 | 1 | 1 |
| 0 | 12 | 0 | 1 |

## Data model

An `rCustimShlLimit` (`shl_limit.csl`) limits how many shells (the game's projectiles and spell objects, `uShlBase`) are alive at once. It has two rows: at most 4 for each owner, and at most 12 for all owners together. `sShlManager::progCustomLimit` applies a row: when a new shell passes the limit, the first other shell with the same shell id ends, and without one the first in the list. Which shells a row is for is not recovered, since `sShlManager::moveShlLimit` is a [stub](../../glossary.md#stub).

<!-- data-model:generated begin -->
The classes `rCustimShlLimit` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCustimShlLimit.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCustomShlLimit`](../../data-classes/game-data-tables/cCustomShlLimit.md) | How many shells of a kind may live at once, and what happens past the limit. | `MtObject` | 4 |
| `rCustimShlLimit::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCustimShlLimit`

No data members.

### Nested types

#### `rCustimShlLimit::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCustomShlLimit` | 4 | 24 | [`cCustomShlLimit`](../../data-classes/game-data-tables/cCustomShlLimit.md) |

### Readers

- `sShlManager::createShlLimitResource` (`recompilation/src/DD_ONLINE/prog/sShlManager.cpp`)
- `sShlManager::progCustomLimit` (`recompilation/src/DD_ONLINE/prog/sShlManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCustimShlLimit`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 2 records of `cCustomShlLimit` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 2 | 2 | 2 | 2 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.csl` | 1 | 2 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLimitId` | 0x8 | 2 | 1 | `0` | `0` | `0` (2) |
| `mShlMaxNum` | 0xc | 2 | 2 | `4` | `12` | `12` (1), `4` (1) |
| `mLimitType` | 0x10 | 2 | 2 | `0` | `1` | `0` (1), `1` (1) |
| `mKillType` | 0x14 | 2 | 1 | `1` | `1` | `1` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/shl_limit.csl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/shl_limit.csl` | 40 | `game_common/param` |
| `game_common.arc:param\shl_limit` | 32 packed, 40 unpacked | rom root |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/shl_limit.csl.json`](/client/02030004-v2/game_common/param/shl_limit.csl.json).
