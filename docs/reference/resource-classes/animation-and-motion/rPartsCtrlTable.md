---
status: reconstructed
---

# rPartsCtrlTable

Which model parts an enemy shows in each state: per parts key, 16 display values *([inferred](../../glossary.md#inferred) from the record fields `mPartsKeyNo`, `mPartsDisp[16]` and the files' folder `params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ptc` |
| Version | 256 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x5362a636` |
| [Base chain](../../glossary.md#base-chain) | `rPartsCtrlTable : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPartsCtrlTable.h`](/recompilation/src/DD_ONLINE/prog/rPartsCtrlTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 85 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 1 of 1 loose files; the [harness](../../glossary.md#harness) loads 85 as archive entries |
| Save | derived 1 of 1 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cPartsCtrlTable` records, read by `rTbl2<cPartsCtrlTable>::load` (0x1aab050) and `loadCore` (0x1aab160). `rPartsCtrlTable::loadData` (0x6c9570) reads per record `mPartsKeyNo` (`s32`), then `mPartsDisp[0]` to `[15]` (`u32` each).

## Sample values

`nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.ptc` (76 bytes): 1 record of `cPartsCtrlTable` (80 bytes). Decoded by the reconstruction's load (the harness's field dump).

| Field | Record 0 |
| --- | --- |
| `mPartsKeyNo` | 0 |
| `mPartsDisp` † | [4095, 0, 64, 0, …] (16) |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 1 values compared.

## Data model

A parts control table gives, per parts key, a display value for each of 16 parts of an enemy model; the one loose file holds one record. The evidence stops at the names: which state a key stands for is not examined here.

<!-- data-model:generated begin -->
The classes `rPartsCtrlTable` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPartsCtrlTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cPartsCtrlTable`](../../data-classes/animation-and-motion/cPartsCtrlTable.md) | One parts key with the display value of each of 16 parts; the one loose file holds 1 record. | `MtObject` | 2 |
| `rPartsCtrlTable::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rPartsCtrlTable`

No data members.

### Nested types

#### `rPartsCtrlTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cPartsCtrlTable` | 2 | 80 | [`cPartsCtrlTable`](../../data-classes/animation-and-motion/cPartsCtrlTable.md) |

### Readers

- `cpPartsCtrl::setPartsBit` (`recompilation/src/DD_ONLINE/prog/cpPartsCtrl.cpp`)
- `cpPartsCtrl::setPartsCrtlTableRes` (`recompilation/src/DD_ONLINE/prog/cpPartsCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rPartsCtrlTable`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1 record of `cPartsCtrlTable` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 1 value compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.ptc` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mPartsKeyNo` | 0x8 | 1 | 1 | `0` | `0` | `0` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.ptc`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 10 and 97 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | 85 entries of the enemies' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.ptc` | 76 | `EM/EM010300/obj/em/em010300/params` |
| `EM/EM010210.arc:obj\em\em010210\params\em010210` | 32 packed, 144 unpacked | `nativePC/rom/EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010300/obj/em/em010300/params/em010300.ptc.json`](/client/02030004-v2/EM/EM010300/obj/em/em010300/params/em010300.ptc.json).
