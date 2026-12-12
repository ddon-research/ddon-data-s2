---
status: reconstructed
---

# rAcquirement::rNormalSkillData

One job's core skills: per skill the job points and level it needs, its skill number, icon, index, message, category, the skill it follows and its slot; one file per job *([inferred](../../glossary.md#inferred) from the members and the file names `normal_skill_data_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nsd` |
| Version | 5: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 5 in 10 of 10 files |
| [DTI](../../glossary.md#dti) id | `0x77ff6b7e` |
| [Base chain](../../glossary.md#base-chain) | `rAcquirement::rNormalSkillData : rTbl2<rAcquirement::cNormalSkillData> : rTbl2Base : cResource : MtObject` |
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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count, then the records. `loadData` (0x63df00, a [recorded body](../../glossary.md#recorded-body)) reads each `cNormalSkillData` member by member: `mNeedJp` (0x8, `u32`), `mNeedLv`, `mSkillNo`, `mIconId` (`u16`), then `mIndex`, `mMsgIndex`, `mCategory`, `mPreSkillIndex`, `mSlotNo` (`u8`, 0x12 to 0x16). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/skill/normal_skill_data_01/ui/00_param/skill_ability/normal_skill_data_01.nsd` (173 bytes): 11 records of `rAcquirement::cNormalSkillData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mNeedJp` | 0 | 700 | 0 | 1200 | 0 |
| `mNeedLv` | 0 | 9 | 0 | 13 | 0 |
| `mSkillNo` | 0 | 1 | 0 | 2 | 0 |
| `mIconId` | 20 | 20 | 20 | 20 | 20 |
| `mIndex` | 1 | 2 | 3 | 4 | 8 |
| `mMsgIndex` | 0 | 1 | 2 | 3 | 4 |
| `mCategory` | 1 | 1 | 1 | 1 | 2 |
| `mPreSkillIndex` | 0 | 0 | 0 | 3 | 0 |

The first 8 of 9 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 99 values compared.

## Data model

Each file lists one job's core skills. A record names the skill by `mMsgIndex` into `ui/gui_cmn/ui/00_message/skill/normal_skill_name_<job>.gmd`: for job 1 the first are "Onslaught", "Dire Onslaught" and "Guard Break". Upgrades cost job points and a job level, and name the skill they follow: the fourth record, "Strong Guard Break", costs 1,200 points at level 13 and has `mPreSkillIndex` 3, the `mIndex` of "Guard Break". [DWARF](../../glossary.md#dwarf) has no layout record of `rAcquirement::rNormalSkillData`, so this section is written by hand from the member reads of `loadData`.

| Field | Type | Meaning |
| --- | --- | --- |
| `mNeedJp` | `u32` | The job points the skill costs, 0 for the base skills. *(inferred: the name and the values)* |
| `mNeedLv` | `u16` | The job level needed. *(inferred: the name)* |
| `mSkillNo` | `u16` | The skill's number. *(inferred: the name)* |
| `mIconId` | `u16` | The icon shown. *(inferred: the name)* |
| `mIndex` | `u8` | The record's index, which `mPreSkillIndex` names. *(inferred: the names and the values)* |
| `mMsgIndex` | `u8` | The skill's name, a message index into `normal_skill_name_<job>.gmd`. |
| `mCategory` | `u8` | The skill's category. *(inferred: the name)* |
| `mPreSkillIndex` | `u8` | The skill that must be learnt first, by `mIndex`, 0 for none. *(inferred: the name and the example above)* |
| `mSlotNo` | `u8` | The slot the skill takes. *(inferred: the name)* |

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
| `nativePC/rom/skill/normal_skill_data_01/ui/00_param/skill_ability/normal_skill_data_01.nsd` | 173 | `skill/normal_skill_data_01/ui/00_param/skill_ability` |
| `nativePC/rom/skill/normal_skill_data_04/ui/00_param/skill_ability/normal_skill_data_04.nsd` | 143 | `skill/normal_skill_data_04/ui/00_param/skill_ability` |
| `skill/normal_skill_data_01.arc:ui\00_param\skill_ability\normal_skill_data_01` | 96 packed, 173 unpacked | `skill` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/skill/normal_skill_data_01/ui/00_param/skill_ability/normal_skill_data_01.nsd.json`](/client/02030004-v2/skill/normal_skill_data_01/ui/00_param/skill_ability/normal_skill_data_01.nsd.json).
