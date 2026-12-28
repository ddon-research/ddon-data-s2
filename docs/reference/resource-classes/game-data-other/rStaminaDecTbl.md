---
status: reconstructed
---

# rStaminaDecTbl

How actions use up stamina for one job or for every job: a table of lists, each with its stamina type, how the value is given, whether it is spent once or continuously and when it is applied, and the amounts *([inferred](../../glossary.md#inferred) from the members, their enum types in `nStamina` and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sdt` |
| Version | 5: `u32` at 0x4 after the magic `sdt\0` (0x746473); 5 in 11 of 11 files |
| [DTI](../../glossary.md#dti) id | `0x0f985e6b` |
| [Base chain](../../glossary.md#base-chain) | `rStaminaDecTbl : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.h`](/recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 11 loose; 11 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 11 of 11 files |
| Save | own 11 of 11 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStaminaDecTbl::load` (0x707210) reads the magic and the version, then a count and that many `cStaminaDecList` by their `importBinary` into `mDecTbl` (0x70). Each `cStaminaDecList` holds `mStaminaDecList` (0x8, `cStaminaDecParam` entries, each with `mStamina` as an `f32` at 0x8), `mStaminaType` (0x28), `mValueType` (0x2c, `nStamina::VALUE_TYPE`), `mCType` (0x30, `nStamina::CONTINUATION_TYPE`) and `mExecuteType` (0x34, `nStamina::UPDATE_TYPE`). `rStaminaDecTbl::save` (0x707560) is the mirror, through each list's `exportBinary`. Both reconstructed bodies are approximate (the body oracle finds a different loop prefix), and the [harness](../../glossary.md#harness) shows them exact: all 11 files load and [round-trip](../../glossary.md#round-trip).

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/stamina/common.sdt` (988 bytes): 29 records in the extractor's `StaminaDecTbl` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `ContinuationType` | `ContinuationTypeName` | `StaminaDecList` | `StaminaType` | `UpdateType` | `UpdateTypeName` | `ValueType` | `ValueTypeName` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | "TYPE_ALWAYS" | [] | 0 | 0 | "TYPE_DECREASE" | 0 | "TYPE_REAL" |
| 0 | "TYPE_ALWAYS" | [2 entries] | 0 | 1050253722 | "" | 0 | "TYPE_REAL" |
| 0 | "TYPE_ALWAYS" | [2 entries] | 0 | 1069547520 | "" | 0 | "TYPE_REAL" |
| 1073741824 | "" | [11 entries] | 1073741824 | 1073741824 | "" | 1073741824 | "" |
| 1065353216 | "" | [11 entries] | 1065353216 | 1065353216 | "" | 1065353216 | "" |

*Inferred:* from record 1 on, the extractor's reading slips: record 1's and 2's `UpdateType` (1050253722, 1069547520) are the bits of the `f32` 0.3 and 1.5, records 3 and 4 hold the bits of 2.0 and 1.0 (1073741824, 1065353216) in every integer column, and record 1's first `Stamina` is 5.6e-45, the `f32` whose bits are 4. The harness loads and round-trips this file but prints no field dump for it, so these values are the extractor's and are not confirmed.

## Data model

The stamina an action costs or restores: rows by action, each a list of values with how they apply (a real value or a rate, always or once, a decrease or a recovery); 11 files, as the common one with 29 rows.

<!-- data-model:generated begin -->
The classes `rStaminaDecTbl` holds its data in: 3 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStaminaDecTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cStaminaDecList`](../../data-classes/game-data-other/cStaminaDecList.md) | The stamina cost of one action: 29 rows in `common.sdt`, 11 files. | `MtObject` | 5 |
| `rStaminaDecTbl::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rStaminaDecTbl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mDecTbl` | `MtTypedArray<cStaminaDecList>` | 32 | The rows, by stamina type. |

### Nested types

#### `rStaminaDecTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cStaminaDecList` | 5 | 56 | [`cStaminaDecList`](../../data-classes/game-data-other/cStaminaDecList.md) |
| `cStaminaDecParam` | 1 | 16 | [`cStaminaDecParam`](../../data-classes/game-data-other/cStaminaDecParam.md) |

### Enums

#### `nStamina::CONTINUATION_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_ALWAYS` | 0 |  |
| `TYPE_ONE_TIME` | 1 |  |

#### `nStamina::UPDATE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_DECREASE` | 0 |  |
| `TYPE_RECOVERY` | 1 |  |

#### `nStamina::VALUE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_REAL` | 0 |  |
| `TYPE_RATE` | 1 |  |

### Readers

- `cStaminaCtrl::stProcParam::convertFromSequence` (`recompilation/src/DD_ONLINE/prog/cStaminaCtrl.cpp`)
- `cpJobBase::setStaminaParam` (`recompilation/src/DD_ONLINE/prog/cpJobBase.cpp`)
- `uHuman::callbackWinTarget` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::getStaminaDecList` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::requestStaminaUpdate` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::setStaminaDecTbl` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 218 records in 11 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 11 | 218 | 13 | 20 | 29 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/job#/obj/pl/pl#/param/stamina/*.sdt` | 10 | 189 |
| `nativePC/rom/Human/obj/pl/pl#/param/stamina/*.sdt` | 1 | 29 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ContinuationType` |  | 218 | 43 | `0` | `1145569280` | `0` (51), `1125515264` (31), `1132068864` (22) |
| `ContinuationTypeName` |  | 51 | 1 |  |  | `"TYPE_ALWAYS"` (51) |
| `StaminaDecList` |  | 23 | 1 |  |  | `[]` (23) |
| `StaminaType` |  | 218 | 43 | `0` | `1145569280` | `0` (38), `1125515264` (29), `1132068864` (23) |
| `UpdateType` |  | 218 | 49 | `0` | `1145569280` | `1125515264` (30), `0` (25), `1120403456` (24) |
| `UpdateTypeName` |  | 25 | 1 |  |  | `"TYPE_DECREASE"` (25) |
| `ValueType` |  | 218 | 47 | `0` | `1145569280` | `0` (54), `1125515264` (29), `1132068864` (22) |
| `ValueTypeName` |  | 56 | 2 |  |  | `"TYPE_REAL"` (54), `"TYPE_RATE"` (2) |
| `StaminaDecList[].Stamina` |  | 1,808 | 79 | `0.0` | `800.0` | `0.0` (544), `150.0` (179), `1.4e-45` (165) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `StaminaDecList` | 218 |
| `StaminaDecParam` | 1,808 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/Human/obj/pl/pl000000/param/stamina/common.sdt`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 11 loaded by the harness |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 10 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/stamina/common.sdt` | 988 | `Human/obj/pl/pl000000/param/stamina` |
| `nativePC/rom/job03/obj/pl/pl000000/param/stamina/job03.sdt` | 1,004 | `job03/obj/pl/pl000000/param/stamina` |
| `job01.arc:obj\pl\pl000000\param\stamina\job01` | 152 packed, 1,216 unpacked | `.` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/stamina/common.sdt.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/stamina/common.sdt.json).
