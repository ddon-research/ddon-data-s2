---
status: reconstructed
---

# rVibration

Controller vibration patterns that effects and cut scenes play: a frame rate, a list count and a parameter block *([inferred](../../glossary.md#inferred) from the class name, its use by `rEffectList::ResourceInfo::mpExtVibration` and by schedulers, and the members `mBaseFps`, `mListNum`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.vib` |
| Version | 0x20110824 (`u32` at 0x4, after the magic `VIB\0`), a constant in the load |
| [DTI](../../glossary.md#dti) id | `0x358012e8` |
| [Base chain](../../glossary.md#base-chain) | `rVibration : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/XFramework/rVibration.h`](/recompilation/src/XFramework/rVibration.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 165 loose files; 165 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 165 of 165 files |
| Save | own 165 of 165 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rVibration::load` (0x1205b20, an [approximate body](../../glossary.md#approximate-body)) reads the whole file into a temporary buffer and checks its 16-byte `VIB_HEADER`:

1. `Magic` must be 0x424956 (`VIB\0`) and `Version` 0x20110824.
2. `mBaseFps` (stored as an integer, read as a float) and `mListNum` come from the header; a `ParamBuffSize` of 0 fails the load.
3. It frees any previous `mpParamBuff`, allocates and clears `ParamBuffSize` bytes (`mParamBuffSize`) and copies the data after the header into it.

`rVibration::save` (0x1205ca0, an approximate body) writes the 16-byte header (magic, version, `ParamBuffSize`, `BaseFps` as an integer, `ListNum`) and the buffer, and succeeds when every byte is written.

## Data model

A vibration file holds controller vibration patterns at a frame rate: a header with the frame rate and the number of patterns, then one parameter block. Effect lists play a pattern by number (`EFL_GENERATOR::VibListNo`), and events carry one for their cut scenes (`event\event.vib`). What a pattern holds inside the block is not in the evidence. 165 files.

<!-- data-model:generated begin -->
The classes `rVibration` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rVibration.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rVibration::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rVibration`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpParamBuff` | `u8*` |  | The parameter block after the header, copied whole: the vibration patterns. |
| 0x78 | `mParamBuffSize` | `u32` |  | Its size; 0 fails the load. |
| 0x7c | `mBaseFps` | `f32` |  | The frame rate of the patterns, stored as an integer in the header and read as a float. |
| 0x80 | `mListNum` | `u32` |  | The number of patterns, which `VibListNo` and the schedulers pick from. *(the use is inferred from the names)* |

### Nested types

#### `rVibration::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rVibration::VIB_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `VIB_OPTION_FLAG_RESERVED0` | 1 |  |
| `VIB_OPTION_FLAG_RESERVED1` | 2 |  |
| `VIB_OPTION_FLAG_RESERVED2` | 4 |  |
| `VIB_OPTION_FLAG_RESERVED3` | 8 |  |
| `VIB_OPTION_FLAG_FADE` | -2147483648 |  |

#### `rVibration::VIB_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `VIB_TYPE_NONE` | 0 |  |
| `VIB_TYPE_SINGLE` | 1 |  |
| `VIB_TYPE_NUM` | 2 |  |

### Readers

- `cpVibration::reqVibration` (`recompilation/src/DD_ONLINE/prog/cpVibration.cpp`)
- `cpVibration::reqVibrationDistance` (`recompilation/src/DD_ONLINE/prog/cpVibration.cpp`)
- `cpVibration::reqVibrationPos` (`recompilation/src/DD_ONLINE/prog/cpVibration.cpp`)
- `cpVibration::setVibration` (`recompilation/src/DD_ONLINE/prog/cpVibration.cpp`)
- `cpVibration::setVibrationByArc` (`recompilation/src/DD_ONLINE/prog/cpVibration.cpp`)
- `rEffectList::ResourceInfo::createGeneratorResources` (`recompilation/src/XFramework/rEffectList.cpp`)
- `sEventManager::loadCmnResource` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sVibration::VibControl::start` (`recompilation/src/XFramework/sVibration.cpp`)
- `sVibration::openVibControl` (`recompilation/src/XFramework/sVibration.cpp`)
- `sVibration::reqVib` (`recompilation/src/XFramework/sVibration.cpp`)
- `sVibration::setVibration` (`recompilation/src/XFramework/sVibration.cpp`)
- `sVibrationExt::reqVibration` (`recompilation/src/DD_ONLINE/prog/sVibrationExt.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 165 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rEffectList](rEffectList.md) | member `ResourceInfo::mpExtVibration` at 0x50; created in `createGeneratorResources` (0x11f2e90) |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (33 loads); a path in its files |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 17 and 4 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `em_common.arc` and `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010302/obj/em/emParams/em_common.vib` | 1,808 | `EM/EM010302/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\em_common` | 392 packed, 1,808 unpacked | `nativePC/rom` |
| `game_common.arc:event\event` | 136 packed, 480 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010302/obj/em/emParams/em_common.vib.json`](/client/02030004-v2/EM/EM010302/obj/em/emParams/em_common.vib.json).
