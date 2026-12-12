---
status: reconstructed
---

# rShlLimit

Limits on shells (`shl`: projectiles and spawned attack objects): each record gives the maximum number alive, a limit type and the id of a custom limit in [rCustimShlLimit](rCustimShlLimit.md) *(the purpose is [inferred](../../glossary.md#inferred) from the member names and the sibling class)*.

## At a glance

| | |
| --- | --- |
| Extension | `.slm` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cShlLimit::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x231009fd` |
| [Base chain](../../glossary.md#base-chain) | `rShlLimit : rTbl2<cShlLimit> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rShlLimit.h`](/recompilation/src/DD_ONLINE/prog/rShlLimit.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cShlLimit>::load` (0x1aa5860), the default `loadCore` (0x1aa5970), then `rShlLimit::loadData` (0x6bb710) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width, 12 bytes on disk (`shl_limit.slm`: 34 records, 416 bytes):

| Field | Type | Offset in `cShlLimit` |
| --- | --- | --- |
| `mShlMaxNum` | `u32` | 0x8 |
| `mLimitType` | `u32` | 0xc |
| `mCustomShlLimitId` | `s32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/shl_limit.slm` (416 bytes): 34 records of `cShlLimit` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mShlMaxNum` | `mLimitType` | `mCustomShlLimitId` |
| --- | --- | --- |
| 3 | 1 | -1 |
| 2 | 1 | -1 |
| 10 | 0 | -1 |
| 12 | 1 | -1 |
| 4 | 1 | -1 |

## Data model

Limits on shells (attack objects): 34 [`cShlLimit`](../../data-classes/game-data-tables/cShlLimit.md) records of the most alive at once, a limit type and a custom limit ([rCustimShlLimit](rCustimShlLimit.md)).

<!-- data-model:generated begin -->
The classes `rShlLimit` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rShlLimit.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cShlLimit`](../../data-classes/game-data-tables/cShlLimit.md) | 34 shell limits. | `MtObject` | 3 |
| `rShlLimit::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rShlLimit`

No data members.

### Nested types

#### `rShlLimit::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cShlLimit` | 3 | 24 | [`cShlLimit`](../../data-classes/game-data-tables/cShlLimit.md) |

### Readers

- `sShlManager::createShlLimitResource` (`recompilation/src/DD_ONLINE/prog/sShlManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rShlLimit`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 34 records of `cShlLimit` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 34 | 34 | 34 | 34 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.slm` | 1 | 34 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mShlMaxNum` | 0x8 | 34 | 8 | `1` | `12` | `1` (24), `3` (3), `2` (2) |
| `mLimitType` | 0xc | 34 | 2 | `0` | `1` | `1` (32), `0` (2) |
| `mCustomShlLimitId` | 0x10 | 34 | 2 | `-1` | `0` | `-1` (28), `0` (6) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/shl_limit.slm`.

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
| `nativePC/rom/game_common/param/shl_limit.slm` | 416 | `game_common/param` |
| `game_common.arc:param\shl_limit` | 64 packed, 416 unpacked | rom root |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/shl_limit.slm.json`](/client/02030004-v2/game_common/param/shl_limit.slm.json).
