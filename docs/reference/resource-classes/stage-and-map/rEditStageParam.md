---
status: reconstructed
---

# rEditStageParam

The settings of the character editor's stage: weather and time of day per entry, and the schedulers and weather tables the stage uses *(inferred from the member names `mWeatherID`, `mHour`, `mMinite` and from the paths in its file)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esp` |
| Version | `DATA_VERSION` 12 (`u32` at 0x4, after the magic `esp\0`) |
| DTI id | `0x20ba8e3c` |
| Base chain | `rEditStageParam : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEditStageParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | 1 of 1 round-trip through its own save |
| Status | whole |

## Inner workings

`rEditStageParam::load` (0x6618e0, a harness-verified body) reads through an `MtDataReader`:

1. `u32` magic, 0x707365 (`esp\0`).
2. `u32` version, equal to `DATA_VERSION`, 12.
3. A `u32` count and that many `Info` records, each read by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`.
4. A `u32` count and that many `List` records, each read by `List::load`, into `mpArrayList` and `mArrayListNum`.

`rEditStageParam::save` (0x661c70, a recorded body) writes the same, with `Info::save` and `List::save`.

## References

```mermaid
--8<-- "diagrams/classes-editstageparam.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rScheduler](../event-and-camera/rScheduler.md) | 19 paths in its 1 file |
| names | [rWeatherParamInfoTbl](rWeatherParamInfoTbl.md) | 5 paths |
| names | [rWeatherStageInfo](rWeatherStageInfo.md) | 5 paths |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/scr/ce/edit_stage.esp` | 1,171 | `character_edit_select/scr/ce` |
| `character_edit_select.arc:scr\ce\edit_stage` | 384 packed, 1,171 unpacked | `nativePC/rom` |
