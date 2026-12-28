---
status: reconstructed
---

# rJointOrder

Orders of joints for a character or enemy model: each record a list of joint numbers, one byte each *([inferred](../../glossary.md#inferred) from the record fields `mNum`, `mpJointTable` and the class name; what each order is used for is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jnt_order` |
| Version | 3 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x4e20f443` |
| [Base chain](../../glossary.md#base-chain) | `rJointOrder : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rJointOrder.h`](/recompilation/src/DD_ONLINE/prog/rJointOrder.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 243 loose files; 243 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 243 of 243 files |
| Save | derived 243 of 243 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cJointOrder` records. `rJointOrder::loadCore` (0x68fe40, a [recorded body](../../glossary.md#recorded-body)) reads the record count, destroys and frees any previous records, and constructs and reads the new ones. Each record has a variable length: `rJointOrder::loadData` (0x68fd30, an [approximate body](../../glossary.md#approximate-body)) frees any previous `mpJointTable`, reads `mNum` (`u32`), allocates and zeroes `mNum` bytes, and reads `mNum` joint numbers (`u8` each) into it. A failed allocation sets `mNum` to 0 and fails the load. Every sampled file holds 7 records (`u32` at 0x4 in 64 of 64).

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.jnt_order` (123 bytes): 7 records of `cJointOrder` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mNum` |
| --- |
| 25 |
| 22 |
| 10 |
| 11 |
| 1 |

1 member the dump does not print and the extractor does not name is left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON names none of the printed members: not compared.

## Data model

A joint order file holds ordered lists of joint numbers for one model, seven in nearly every file (1,705 over 243 files), each list a count and that many one-byte joint numbers. The evidence stops at the shape: no reader examined here says what each list orders.

<!-- data-model:generated begin -->
The classes `rJointOrder` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rJointOrder.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cJointOrder`](../../data-classes/animation-and-motion/cJointOrder.md) | One ordered list of joint numbers; 1,705 lists over 243 files. | `MtObject` | 2 |
| `rJointOrder::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rJointOrder`

No data members.

### Nested types

#### `rJointOrder::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cJointOrder` | 2 | 24 | [`cJointOrder`](../../data-classes/animation-and-motion/cJointOrder.md) |

### Readers

- `cpJointOrder::setResource` (`recompilation/src/DD_ONLINE/prog/cpJointOrder.cpp`)
- `rTbl2<cJointOrder>::allocData` (`recompilation/src/DD_ONLINE/prog/rJointOrder.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJointOrder`, which the export leaves out
- `uDDOActorModelPl::updateWorldMatrix` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uEnemy::calcWorldMatrix` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::calcWorldMatrix` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1,705 records of `cJointOrder` in 243 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 0 values compared in 243 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 243 | 1,705 | 7 | 7 | 11 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.jnt_order` | 242 | 1,694 |
| `nativePC/rom/Human/obj/pl/pl#/param/etc/*.jnt_order` | 1 | 11 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNum` | 0x8 | 1,705 | 34 | `0` | `196` | `1` (243), `11` (198), `10` (167) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.jnt_order`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 25 and 19 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.jnt_order` | 123 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015801/obj/em/em015800/params/em015800.jnt_order` | 125 | `EM/EM015801/obj/em/em015800/params` |
| `Human.arc:obj\pl\pl000000\param\etc\pl` | 296 packed, 536 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.jnt_order.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.jnt_order.json).
