---
status: reconstructed
---

# rEmWeakSafe

Protected weak points of an enemy: each record keeps a sphere of a radius around a parent joint, offset by a vector, and names the joint it keeps safe *([inferred](../../glossary.md#inferred) from the member names; the [extension](../../glossary.md#extension) `.wallmaria` gives no more)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wallmaria` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cEmWeakSafe::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x527c54a5` |
| [Base chain](../../glossary.md#base-chain) | `rEmWeakSafe : rTbl2<cEmWeakSafe> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmWeakSafe.h`](/recompilation/src/DD_ONLINE/prog/rEmWeakSafe.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 127 loose files; 127 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 127 of 127 files |
| Save | own 0; derived 127 of 127 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmWeakSafe>::load` (0x1a89800), the default `loadCore` (0x1a89910), then `rEmWeakSafe::loadData` (0x66a6c0) per record, 24 bytes on disk (every one of the 64 sampled files holds 1 record, 32 bytes). The read order differs from the member order: the offset comes before the safe joint.

| Order | Field | Type | Offset in `cEmWeakSafe` |
| --- | --- | --- | --- |
| 1 | `mParentJntNo` | `s32` | 0x8 |
| 2 | `mKeepSphereRad` | `f32` | 0xc |
| 3 | `mOffset.x`, `.y`, `.z` | `f32` x 3 | 0x20 (`MtVector3`) |
| 4 | `mSafeJntNo` | `s32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010508/obj/em/em010508/params/em010508.wallmaria` (32 bytes): 1 record of `cEmWeakSafe` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mParentJntNo` | 4 |
| `mKeepSphereRad` | 60 |
| `mSafeJntNo` | 0 |

1 member the dump does not print and the extractor does not name is left out.

## Data model

An `rEmWeakSafe` (`.wallmaria`, 127 files) places a sphere on an enemy's joint (a radius of 50 to 400 and an offset) *(inferred from the names; no reader beyond the load)*.

<!-- data-model:generated begin -->
The classes `rEmWeakSafe` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmWeakSafe.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmWeakSafe`](../../data-classes/game-data-tables/cEmWeakSafe.md) | A safe sphere on an enemy's joint. | `MtObject` | 4 |
| `rEmWeakSafe::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmWeakSafe`

No data members.

### Nested types

#### `rEmWeakSafe::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmWeakSafe` | 4 | 48 | [`cEmWeakSafe`](../../data-classes/game-data-tables/cEmWeakSafe.md) |

### Readers

- `cpWallMaria::setResource` (`recompilation/src/DD_ONLINE/prog/cpWallMaria.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmWeakSafe`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 127 records of `cEmWeakSafe` in 127 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 127 | 127 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.wallmaria` | 127 | 127 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mParentJntNo` | 0x8 | 127 | 4 | `2` | `145` | `4` (108), `82` (9), `145` (7) |
| `mKeepSphereRad` | 0xc | 127 | 7 | `50` | `400` | `100` (46), `150` (28), `50` (22) |
| `mSafeJntNo` | 0x10 | 127 | 1 | `0` | `0` | `0` (127) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010508/obj/em/em010508/params/em010508.wallmaria`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 127 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 16 hits in 9 of 24 sampled `.ala` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010508/obj/em/em010508/params/em010508.wallmaria` | 32 | `EM/EM010508/obj/em/em010508/params` |
| `nativePC/rom/EM/EM015604/obj/em/em015600/params/em015600.wallmaria` | 32 | `EM/EM015604/obj/em/em015600/params` |
| `EM/EM010508.arc:obj\em\em010508\params\em010508` | 24 packed, 32 unpacked | `EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010508/obj/em/em010508/params/em010508.wallmaria.json`](/client/02030004-v2/EM/EM010508/obj/em/em010508/params/em010508.wallmaria.json).
