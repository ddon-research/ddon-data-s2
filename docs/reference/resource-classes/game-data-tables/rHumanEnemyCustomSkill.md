---
status: reconstructed
---

# rHumanEnemyCustomSkill

The custom-skill lists of human enemies: each list has an id and four custom skills, each with its level *(inferred from the member and file names)*. A [rHumanEnemyPreset](rHumanEnemyPreset.md) names a list by `mCustomSkillListId`. One file, `game_common/param/hmem/customlist.hmcs`.

## At a glance

| | |
| --- | --- |
| Extension | `.hmcs` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cHumanEnemyCustomSkill::DATA_VERSION`) |
| DTI id | `0x6c98b385` |
| Base chain | `rHumanEnemyCustomSkill : rTbl2<cHumanEnemyCustomSkill> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyCustomSkill.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cHumanEnemyCustomSkill>::load` (0x1a93e20), the default `loadCore` (0x1a93f30), then `rHumanEnemyCustomSkill::loadData` (0x67e5b0) per record, 36 bytes on disk (the one file: 56 records, 2,024 bytes): nine `u32` through `nDDOIO::readData`, in member order:

| Field | Offset in `cHumanEnemyCustomSkill` |
| --- | --- |
| `mId` | 0x8 |
| `mCustomSkill0` to `mCustomSkill3` | 0xc to 0x18 |
| `mCustomLevel0` to `mCustomLevel3` | 0x1c to 0x28 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/hmem/customlist.hmcs` (2,024 bytes): 56 records of `cHumanEnemyCustomSkill` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mId` | 1 | 2 | 4 | 5 | 6 |
| `mCustomSkill0` | 2 | 2 | 2 | 0 | 1 |
| `mCustomSkill1` | 1 | 4 | 1 | 0 | 0 |
| `mCustomSkill2` | 8 | 0 | 0 | 0 | 5 |
| `mCustomSkill3` | 0 | 0 | 0 | 0 | 4 |
| `mCustomLevel0` | 3 | 3 | 3 | 0 | 3 |
| `mCustomLevel1` | 3 | 3 | 3 | 0 | 0 |
| `mCustomLevel2` | 3 | 0 | 0 | 0 | 3 |

The first 8 of 9 members. ddon-extractor's JSON agrees on all 504 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/hmem/customlist.hmcs` | 2,024 | `game_common/param/hmem` |
| `game_common.arc:param\hmem\customlist` | 368 packed, 2,024 unpacked | `.` |
