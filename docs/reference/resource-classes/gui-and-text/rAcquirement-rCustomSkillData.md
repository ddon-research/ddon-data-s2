---
status: reconstructed
---

# rAcquirement::rCustomSkillData

One job's custom skills: per skill its id, name message index, icon and a list of levels, each with its description message, the level needed and the job points it costs; one file per job (`costom_skill_data_NN`) *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.csd` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in 10 of 10 files |
| [DTI](../../glossary.md#dti) id | `0x4ee7b155` |
| [Base chain](../../glossary.md#base-chain) | `rAcquirement::rCustomSkillData : rTbl2<rAcquirement::cCustomSkillData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAcquirement.h`](/recompilation/src/DD_ONLINE/prog/rAcquirement.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 10 loose; 10 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 10 of 10 files |
| Save | own 0; derived 10 of 10 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (14 in 8 of 10 files), then the records. `loadData` (0x63deb0) reads each `cCustomSkillData`: `mId`, `mMsgNameIndex`, `mIconId` (`u16`, 0x8 to 0xc), then `mLvArray` (0x10) with `readMtArray`, a count and that many `cSkillLevelData` (`mMsgExpIndex` and `mNeedLv`, `u16`; `mNeedJp`, `u32`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/skill/custom_skill_data_01/ui/00_param/skill_ability/costom_skill_data_01.csd` (1,268 bytes): 14 records of `rAcquirement::cCustomSkillData` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mId` | `mMsgNameIndex` | `mIconId` | `mLvArray` † |
| --- | --- | --- | --- |
| 1 | 0 | 20 | [10 entries] |
| 4 | 1 | 20 | [10 entries] |
| 2 | 2 | 21 | [10 entries] |
| 3 | 3 | 20 | [10 entries] |
| 7 | 4 | 20 | [10 entries] |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 42 values compared.

## Data model

Each file lists one job's custom skills (the job number is in the file name, `costom_skill_data_01.csd` for job 1, the Fighter in `job_name.gmd`). Each record names its skill by a message index into `ui/gui_cmn/ui/00_message/skill/custom_skill_name_<job>.gmd`, and its levels in `mLvArray`, each with its own description. For job 1, message 0 is "Blink Strike". [DWARF](../../glossary.md#dwarf) has no layout record of `rAcquirement::rCustomSkillData`, so this section is written by hand from the member reads of `loadData`.

| Field | Type | Meaning |
| --- | --- | --- |
| `mId` | `u16` | The skill's number in its job. *(inferred: the name)* |
| `mMsgNameIndex` | `u16` | The skill's name, a message index into `custom_skill_name_<job>.gmd`. |
| `mIconId` | `u16` | The icon shown. *(inferred: the name)* |
| `mLvArray` | `cSkillLevelData` array | One entry per level of the skill (10 for the first records). |
| `cSkillLevelData::mMsgExpIndex` | `u16` | The level's description, a message index. *(inferred: the name)* |
| `cSkillLevelData::mNeedLv` | `u16` | The job level needed. *(inferred: the name)* |
| `cSkillLevelData::mNeedJp` | `u32` | The job points the level costs. *(inferred: the name)* |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 10 loaded by the harness |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 9 in `lng_jpn.lrc` |

Part of the [rAcquirement](rAcquirement.md) namespace.

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/skill/custom_skill_data_01/ui/00_param/skill_ability/costom_skill_data_01.csd` | 1,268 | `skill/custom_skill_data_01/ui/00_param/skill_ability` |
| `nativePC/rom/skill/custom_skill_data_07/ui/00_param/skill_ability/costom_skill_data_07.csd` | 1,268 | `skill/custom_skill_data_07/ui/00_param/skill_ability` |
| `skill/custom_skill_data_01.arc:ui\00_param\skill_ability\costom_skill_data_01` | 552 packed, 1,268 unpacked | `skill` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/skill/custom_skill_data_01/ui/00_param/skill_ability/costom_skill_data_01.csd.json`](/client/02030004-v2/skill/custom_skill_data_01/ui/00_param/skill_ability/costom_skill_data_01.csd.json).
