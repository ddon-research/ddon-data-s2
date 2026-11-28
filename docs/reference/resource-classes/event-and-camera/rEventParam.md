---
status: reconstructed
---

# rEventParam

The list of the game's cut-scene events: per event its stage and number, the script file, the quest, the fades and the sub-mixer around it, and the objects it places *(inferred from the record fields `mStage`, `mEvNo`, `mFname`, `mQuestId`, `mStartFadeType` and from the paths in `event_list.evp`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.evp` |
| Version | 18 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x3934a1ba` |
| Base chain | `rEventParam : rTbl2Base : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEventParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 files |
| Save | derived 1 of 1 (a written derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cEventParam` records. `rEventParam::load` (0x673f80, a recorded body) reads the `u32` version and compares it with `getDataVersion()`, reads the `u32` record count, allocates the records and calls `loadData` for each.

`rEventParam::loadData` (0x673bb0, a harness-verified approximate body) reads per record, in order: `mType`, `mStage`, `mEvNo`, `mFlag`, `mFname`, `mQuestId`, `mLightCtrl`, `mStartFadeType`, `mEndFadeType`, `mSubMixerBefore`, `mSubMixerAfter`, `mOmAQCScale`; then a `u32` count and that many `cEventParam::cOmList` entries, each read by `cOmList::load` and added with `addOmList`.

## Sample values

`nativePC/rom/base/event/event_list.evp` (15,479 bytes): 235 records of `cEventParam` (80 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mType` | 2 | 2 | 2 | 2 | 2 |
| `mStage` | 100 | 100 | 100 | 100 | 100 |
| `mEvNo` | 10 | 15 | 20 | 25 | 30 |
| `mFlag` | 0 | 0 | 0 | 0 | 0 |
| `mQuestId` | 0 | 0 | 0 | 0 | 0 |
| `mLightCtrl` | 0 | 0 | 0 | 0 | 0 |
| `mStartFadeType` | 0 | 0 | 0 | 0 | 0 |
| `mEndFadeType` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 13 members. 1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on all 2,585 values compared.

## References

```mermaid
--8<-- "diagrams/classes-eventparam.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rAIFSM](../ai-and-fsm/rAIFSM.md) | 187 paths (71 naming only this class) |
| names | [rCameraParamList](rCameraParamList.md) | 116 paths |
| names | [rScheduler](rScheduler.md) | 47 paths |
| held by | [rArchive](../../formats/archive.md) | an entry of `base.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/event/event_list.evp` | 15,479 | `base/event` |
| `base.arc:event\event_list` | 2,792 packed, 15,479 unpacked | `nativePC/rom` |
