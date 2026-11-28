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
| Base chain | `rVibration : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/XFramework/rVibration.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 165 loose files; 165 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 165 of 165 files |
| Save | own 165 of 165 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rVibration::load` (0x1205b20, an [approximate body](../../glossary.md#body)) reads the whole file into a temporary buffer and checks its 16-byte `VIB_HEADER`:

1. `Magic` must be 0x424956 (`VIB\0`) and `Version` 0x20110824.
2. `mBaseFps` (stored as an integer, read as a float) and `mListNum` come from the header; a `ParamBuffSize` of 0 fails the load.
3. It frees any previous `mpParamBuff`, allocates and clears `ParamBuffSize` bytes (`mParamBuffSize`) and copies the data after the header into it.

`rVibration::save` (0x1205ca0, an approximate body) writes the 16-byte header (magic, version, `ParamBuffSize`, `BaseFps` as an integer, `ListNum`) and the buffer, and succeeds when every byte is written.

## Data model

<!-- data-model:generated begin -->
The classes `rVibration` holds its data in, from the DWARF layout records: 1 type with 0 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rVibration.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rVibration::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rVibration`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpParamBuff` | `u8*` |  |  |
| 0x78 | `mParamBuffSize` | `u32` |  |  |
| 0x7c | `mBaseFps` | `f32` |  |  |
| 0x80 | `mListNum` | `u32` |  |  |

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

- `cpVibration::setVibration` (`shared/cpVibration.cpp`)
- `rEffectList::ResourceInfo::createGeneratorResources` (`shared/rEffectList.cpp`)
- `sEventManager::loadCmnResource` (`shared/sEventManager.cpp`)
- `sVibration::VibControl::start` (`shared/sVibration.cpp`)
- `sVibration::reqVib` (`shared/sVibration.cpp`)
- `sVibration::setVibration` (`shared/sVibration.cpp`)
- `sVibrationExt::reqVibration` (`shared/sVibrationExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rEffectList](rEffectList.md) | member `ResourceInfo::mpExtVibration` at 0x50; created in `createGeneratorResources` (0x11f2e90) |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (33 loads); a path in its files |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 17 and 4 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries such as `em_common.arc` and `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010302/obj/em/emParams/em_common.vib` | 1,808 | `EM/EM010302/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\em_common` | 392 packed, 1,808 unpacked | `nativePC/rom` |
| `game_common.arc:event\event` | 136 packed, 480 unpacked | `nativePC/rom` |
