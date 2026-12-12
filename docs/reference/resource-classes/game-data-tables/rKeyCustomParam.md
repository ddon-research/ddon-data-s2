---
status: reconstructed
---

# rKeyCustomParam

Key-binding presets: each record binds one command (`mKbc`) to a keyboard key and to pad buttons, with flags for each, an overlap group and the [GMD](../../glossary.md#gmd) message id of its name. One full custom preset and one preset per job (`key_custom_preset00.kcp`, `key_job03_preset00.kcp`) *([inferred](../../glossary.md#inferred) from the member and file names; `Kbc` and `Kbm` read as keyboard command and keyboard-and-mouse)*.

## At a glance

| | |
| --- | --- |
| Extension | `.kcp` |
| Version | `u32` at 0x0 = 21 (`getDataVersion()`, `cKeyCustomParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x763b5c41` |
| [Base chain](../../glossary.md#base-chain) | `rKeyCustomParam : rTbl2<cKeyCustomParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rKeyCustomParam.h`](/recompilation/src/DD_ONLINE/prog/rKeyCustomParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 12 loose files; 12 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 12 of 12 files |
| Save | own 0; derived 12 of 12 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cKeyCustomParam>::load` (0x1a98660), the default `loadCore` (0x1a98770), then `rKeyCustomParam::loadData` (0x691440) per record, 26 bytes on disk (`key_custom_preset00.kcp`: 125 records, 3,258 bytes; `key_job03_preset00.kcp`: 13 records, 346 bytes), through `nDDOIO::readData`. The read order differs from the member order at the end:

| Order | Field | Type | Offset in `cKeyCustomParam` |
| --- | --- | --- | --- |
| 1 | `mKbc` | `u16` | 0x8 |
| 2 | `mOverlapGroup` | `u16` | 0xa |
| 3 | `mGmdId` | `u32` | 0xc |
| 4 | `mKbmFlags` | `u16` | 0x10 |
| 5 | `mKey` | `u16` | 0x12 |
| 6 | `mBtn` | `u16` | 0x14 |
| 7 | `mPadFlags` | `u16` | 0x16 |
| 8 | `mPad` | `u32` | 0x1c |
| 9 | `mPadFlags2` | `u16` | 0x18 |
| 10 | `mPad2` | `u32` | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/keycustom/key_custom/keycustom/key_custom_preset00.kcp` (3,258 bytes): 125 records of `cKeyCustomParam` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mKbc` | 28 | 29 | 30 | 31 | 1 |
| `mOverlapGroup` | 1 | 1 | 1 | 1 | 2 |
| `mGmdId` | 0 | 0 | 0 | 0 | 0 |
| `mKbmFlags` | 513 | 513 | 513 | 513 | 1 |
| `mKey` | 87 | 83 | 65 | 68 | 32 |
| `mBtn` | 0 | 0 | 0 | 0 | 0 |
| `mPadFlags` | 0 | 0 | 0 | 0 | 1 |
| `mPadFlags2` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 10 members. `mKey` 87, 83, 65, 68 and 32 read as the characters W, S, A, D and the space bar *(inferred: ASCII and Windows virtual-key codes agree on them)*.

## Data model

The [PC client](../../glossary.md#pc-client)'s key bindings: each [`cKeyCustomParam`](../../data-classes/game-data-tables/cKeyCustomParam.md) binds one command to a key, a mouse button and pad buttons, with the `KBM_FLAG_BIT_*` and `PAD_FLAG_BIT_*` flags (modifiers, long press, rebindable or not). One full preset and one preset per job. The key codes are not resolved.

<!-- data-model:generated begin -->
The classes `rKeyCustomParam` holds its data in: 2 types with 10 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rKeyCustomParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cKeyCustomParam`](../../data-classes/game-data-tables/cKeyCustomParam.md) | The bindings of one preset, one file per preset and job. | `MtObject` | 10 |
| `rKeyCustomParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rKeyCustomParam`

No data members.

### Nested types

#### `rKeyCustomParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cKeyCustomParam` | 10 | 40 | [`cKeyCustomParam`](../../data-classes/game-data-tables/cKeyCustomParam.md) |

### Readers

- `cKeyCustom::MyDTI::newInstance` (`recompilation/src/DD_ONLINE/prog/cKeyCustom.cpp`)
- `cKeyCustom::cKeyCustom` (`recompilation/src/DD_ONLINE/prog/cKeyCustom.cpp`)
- `cKeyCustomManager::setResourceKeyCustomParam` (`recompilation/src/DD_ONLINE/prog/cKeyCustom.cpp`)
- `sInputManager::loadResource` (`recompilation/src/DD_ONLINE/prog/sInputManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rKeyCustomParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 244 records of `cKeyCustomParam` in 12 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 12 | 244 | 9 | 11 | 125 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/keycustom/key_preset#/keycustom/*.kcp` | 11 | 119 |
| `nativePC/rom/keycustom/key_custom/keycustom/*.kcp` | 1 | 125 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKbc` | 0x8 | 244 | 126 | `0` | `129` | `0` (119), `1` (1), `10` (1) |
| `mOverlapGroup` | 0xa | 244 | 15 | `0` | `20` | `0` (129), `2` (26), `1` (24) |
| `mGmdId` | 0xc | 244 | 1 | `0` | `0` | `0` (244) |
| `mKbmFlags` | 0x10 | 244 | 18 | `0` | `33294` | `0` (147), `1` (20), `513` (20) |
| `mKey` | 0x12 | 244 | 51 | `0` | `123` | `0` (121), `70` (13), `81` (13) |
| `mBtn` | 0x14 | 244 | 6 | `0` | `8192` | `0` (153), `1` (40), `2` (38) |
| `mPadFlags` | 0x16 | 244 | 11 | `0` | `32775` | `0` (162), `1` (25), `7` (17) |
| `mPadFlags2` | 0x18 | 244 | 3 | `0` | `65` | `0` (239), `65` (3), `1` (2) |
| `mPad` | 0x1c | 244 | 25 | `0` | `8388608` | `0` (162), `8192` (9), `4096` (8) |
| `mPad2` | 0x20 | 244 | 4 | `0` | `16384` | `0` (239), `2048` (2), `8192` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/keycustom/key_custom/keycustom/key_custom_preset00.kcp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 12 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 9 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/keycustom/key_custom/keycustom/key_custom_preset00.kcp` | 3,258 | `keycustom/key_custom/keycustom` |
| `nativePC/rom/keycustom/key_preset00/keycustom/key_job03_preset00.kcp` | 346 | `keycustom/key_preset00/keycustom` |
| `keycustom/key_custom.arc:keycustom\key_custom_preset00` | 792 packed, 3,258 unpacked | `keycustom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/keycustom/key_custom/keycustom/key_custom_preset00.kcp.json`](/client/02030004-v2/keycustom/key_custom/keycustom/key_custom_preset00.kcp.json).
