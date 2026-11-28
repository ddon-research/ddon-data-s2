---
status: reconstructed
---

# rVibration

Controller vibration patterns that effects and cut scenes play: a frame rate, a list count and a parameter block *(inferred from the class name, its use by `rEffectList::ResourceInfo::mpExtVibration` and by schedulers, and the members `mBaseFps`, `mListNum`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.vib` |
| Version | 0x20110824 (`u32` at 0x4, after the magic `VIB\0`), a constant in the load |
| DTI id | `0x358012e8` |
| Base chain | `rVibration : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/XFramework/rVibration.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 165 loose files; 165 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 165 of 165 files |
| Save | own 165 of 165 |
| Status | whole |

## Inner workings

`rVibration::load` (0x1205b20, an approximate body) reads the whole file into a temporary buffer and checks its 16-byte `VIB_HEADER`:

1. `Magic` must be 0x424956 (`VIB\0`) and `Version` 0x20110824.
2. `mBaseFps` (stored as an integer, read as a float) and `mListNum` come from the header; a `ParamBuffSize` of 0 fails the load.
3. It frees any previous `mpParamBuff`, allocates and clears `ParamBuffSize` bytes (`mParamBuffSize`) and copies the data after the header into it.

`rVibration::save` (0x1205ca0, an approximate body) writes the 16-byte header (magic, version, `ParamBuffSize`, `BaseFps` as an integer, `ListNum`) and the buffer, and succeeds when every byte is written.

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
