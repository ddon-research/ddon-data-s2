---
status: reconstructed
---

# rHumanEnemyParam

The stats of a human enemy (an enemy built like a player character, under `obj/hmem`), one record per level: level, HP, attack and defence with their weapon parts, strength, stun power, constitution, the elemental and ailment resistances, guard values and a territory timer *(inferred from the member and file names)*. NPC job files in `npc_common.arc` use the class too.

## At a glance

| | |
| --- | --- |
| Extension | `.hmeparam` |
| Version | `u32` at 0x0 = 10 (`getDataVersion()`, `cHumanEnemyParam::DATA_VERSION`) |
| DTI id | `0x49da82ca` |
| Base chain | `rHumanEnemyParam : rTbl2<cHumanEnemyParam> : rTbl2Base : cResource : MtObject`; the record `cHumanEnemyParam : nJobParam::cJobInfo` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 76 loose files; 76 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 76 of 76 files (all-roots run t649) |
| Save | own 0; derived 76 of 76 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cHumanEnemyParam>::load` (0x1a947e0), the default `loadCore` (0x1a948f0), then `rHumanEnemyParam::loadData` (0x67ec00, approximate: its one-byte reads are inlined buffer reads, rendered as such) per record, 92 bytes on disk (`em011000.hmeparam`: 14 records, 1,296 bytes; `em011033`: 12 records, 1,112 bytes; `em011001`: 17 records, 1,572 bytes). It fills part of the inherited `nJobParam::cJobInfo` and then the class's own fields, interleaved:

1. `mLv_pri` (`u16`, 0x8);
2. ten `u32`: `mMaxHp` (0x70), `mAtk_pri` (0x18), `mWepAtk` (0x78), `mDef_pri` (0x1c), `mMAtk_pri` (0x20), `mWepMAtk` (0x7c), `mMDef_pri` (0x24), `mStrength_pri` (0x28), `mStanPower_pri` (0x34), `mConstitution_pri` (0x38);
3. five `s16` elemental resistances, `mFireResist_pri` to `mDarkResist_pri` (0x48 to 0x50);
4. twenty-five `u8` resistances, `mSpreadResist_pri` to `mMDefDownResist_pri` (0x52 to 0x6a), in member order;
5. `mGuardDef` (`u32`, 0x74), `mReturnTerritoryContTime` (`f32`, 0x84), `mBeardownEffective` (`u8`, 0x88), `mGuardCounterCnt` (`u32`, 0x80);
6. `mErosionResist_pri` and `mItemSealResist_pri` (`u8`, 0x6b, 0x6c).

`cJobInfo`'s `mExp_pri`, `mDownPower_pri`, `mShakePower_pri`, `mGuts_pri` and `mJobPoint_pri` are not read: [rJobBaseParam](rJobBaseParam.md) reads the whole `cJobInfo`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam` (1,296 bytes): 14 records of `cHumanEnemyParam` (144 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mMaxHp` | `mGuardDef` | `mWepAtk` | `mWepMAtk` | `mGuardCounterCnt` | `mReturnTerritoryContTime` | `mBeardownEffective` |
| --- | --- | --- | --- | --- | --- | --- |
| 330 | 5000 | 120 | 120 | 0 | 5400 | 0 |
| 495 | 5000 | 168 | 168 | 0 | 5400 | 0 |
| 660 | 5000 | 231 | 231 | 0 | 5400 | 0 |
| 990 | 5000 | 372 | 372 | 0 | 5400 | 0 |
| 1320 | 5000 | 533 | 533 | 0 | 5400 | 0 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 76 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 4 hits in 4 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 50 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam` | 1,296 | `EM/EM011000/obj/hmem/em011000/params` |
| `nativePC/rom/EM/EM011071/obj/hmem/em011001/params/em011001.hmeparam` | 1,572 | `EM/EM011071/obj/hmem/em011001/params` |
| `npc/npc_common.arc:obj\npc\npcjob01` | 448 packed, 1,480 unpacked | `npc` |
