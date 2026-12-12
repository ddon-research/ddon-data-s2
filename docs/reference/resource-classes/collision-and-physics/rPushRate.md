---
status: reconstructed
---

# rPushRate

How strongly one moving or fixed body pushes another: a table of rate rows, six floats each *([inferred](../../glossary.md#inferred) from the member `mRate` of `cPushRate` and the file names `fix`, `move_move`, `stop_move`)*. Three files, in `collision_common/etc/collision`.

## At a glance

| | |
| --- | --- |
| Extension | `.push_rate` |
| Version | 256 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x56bb00b0` |
| [Base chain](../../glossary.md#base-chain) | `rPushRate : rTbl2<cPushRate> : rTbl2Base : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPushRate.h`](/recompilation/src/DD_ONLINE/prog/rPushRate.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files |
| Save | derived 3 of 3 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cPushRate>::load` (0x1aaec20, rendered) and `loadCore` (0x1aaed30), which call `rPushRate::loadData` (0x6e2060, rendered) once per record: `mRate[0]` to `mRate[5]`, each an `f32`. The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/collision_common/etc/collision/fix.push_rate` (152 bytes): 6 records of `cPushRate` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mRate` † |
| --- |
| [1, 1, 1, 1, …] (6) |
| [1, 1, 1, 1, …] (6) |
| [-1, -1, 1, 1, …] (6) |
| [-1, -1, -1, 1, …] (6) |
| [1, 1, 1, 1, …] (6) |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON names none of the printed members: not compared.

## Data model

The push rate tables hold records of six rates *(inferred: how strongly characters push each other, from the name)*; what each of the six slots is is not in [DWARF](../../glossary.md#dwarf).

<!-- data-model:generated begin -->
The classes `rPushRate` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPushRate.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cPushRate`](../../data-classes/collision-and-physics/cPushRate.md) | One push-rate record: six rates. | `MtObject` | 1 |
| `rPushRate::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rPushRate`

No data members.

### Nested types

#### `rPushRate::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cPushRate` | 1 | 32 | [`cPushRate`](../../data-classes/collision-and-physics/cPushRate.md) |

### Readers

- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rPushRate`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 18 records of `cPushRate` in 3 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 0 values compared in 3 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 18 | 6 | 6 | 6 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/collision_common/etc/collision/*.push_rate` | 3 | 18 |

#### Field values

No field holds a printed value.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/collision_common/etc/collision/fix.push_rate`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `collision_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/collision_common/etc/collision/fix.push_rate` | 152 | `collision_common/etc/collision` |
| `nativePC/rom/collision_common/etc/collision/move_move.push_rate` | 152 | `collision_common/etc/collision` |
| `collision_common.arc:etc\collision\stop_move` | 48 packed, 152 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/collision_common/etc/collision/fix.push_rate.json`](/client/02030004-v2/collision_common/etc/collision/fix.push_rate.json).
