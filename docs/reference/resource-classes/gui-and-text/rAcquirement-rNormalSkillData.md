---
status: reconstructed
---

# rAcquirement::rNormalSkillData

One job's core skills: per skill the job points and level it needs, its skill number, icon, index, message, category, the skill it follows and its slot; one file per job *(inferred from the members and the file names `normal_skill_data_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nsd` |
| Version | 5: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 5 in 10 of 10 files |
| DTI id | `0x77ff6b7e` |
| Base chain | `rAcquirement::rNormalSkillData : rTbl2<rAcquirement::cNormalSkillData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAcquirement.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 10 loose; 10 archive entries, each with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 10 of 10 |
| Save | own 0; derived 10 of 10 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count, then the records. `loadData` (0x63df00, a recorded body) reads each `cNormalSkillData` member by member: `mNeedJp` (0x8, `u32`), `mNeedLv`, `mSkillNo`, `mIconId` (`u16`), then `mIndex`, `mMsgIndex`, `mCategory`, `mPreSkillIndex`, `mSlotNo` (`u8`, 0x12 to 0x16). The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 10 loaded by the harness |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 9 in `lng_jpn.lrc` |

Part of the [rAcquirement](rAcquirement.md) namespace.

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/skill/normal_skill_data_01/ui/00_param/skill_ability/normal_skill_data_01.nsd` | 173 | `skill/normal_skill_data_01/ui/00_param/skill_ability` |
| `nativePC/rom/skill/normal_skill_data_04/ui/00_param/skill_ability/normal_skill_data_04.nsd` | 143 | `skill/normal_skill_data_04/ui/00_param/skill_ability` |
| `skill/normal_skill_data_01.arc:ui\00_param\skill_ability\normal_skill_data_01` | 96 packed, 173 unpacked | `skill` |
