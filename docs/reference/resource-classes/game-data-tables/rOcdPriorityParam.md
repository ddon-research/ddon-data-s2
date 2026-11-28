---
status: reconstructed
---

# rOcdPriorityParam

The rules between "Ocd" states: each record gives an Ocd id, its class and rank, whether and how often it can apply more than once, and which good, bad, enchant, human and enemy Ocd states it annihilates *(the purpose is inferred from the member names; what "Ocd" stands for is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.opp` |
| Version | `u32` at 0x0 = 23 (`getDataVersion()`) |
| DTI id | `0x2c526da6` |
| Base chain | `rOcdPriorityParam : rTbl2<cOcdPriorityParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdPriority.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdPriorityParam>::load` (0x1aaa420), the default `loadCore` (0x1aaa530), then `rOcdPriorityParam::loadData` (0x6c5ed0, a recorded body) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 93 bytes on disk (`ocdPriority.opp`: 75 records, 6,983 bytes). The read order is not the member order: the two flags and the apply count come before the class and rank.

| Order | Field | Type | Offset in `cOcdPriorityParam` |
| --- | --- | --- | --- |
| 1 | `mOcdUID` | `u32` | 0x8 |
| 2 | `mIsMultiApply` | `bool` | 0x14 |
| 3 | `mIsMultiNumLimit` | `bool` | 0x15 |
| 4 | `mMultiApplyNum` | `u32` | 0x18 |
| 5 | `mOcdClass` | `u32` | 0xc |
| 6 | `mOcdLank` | `u32` | 0x10 |
| 7 | `mIsAnnihilateGoodOcd[27]` | `bool`, one byte each | 0x1c |
| 8 | `mIsAnnihilateBadOcd[31]` | `bool` | 0x37 |
| 9 | `mIsAnnihilateEnchantOcd[5]` | `bool` | 0x56 |
| 10 | `mIsAnnihilateHumanOcd[9]` | `bool` | 0x5b |
| 11 | `mIsAnnihilateEnemyOcd[3]` | `bool` | 0x64 |

Each array is read element by element in its own loop. `mOcdLank` is DWARF's spelling. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/ocdPriority.opp` (6,983 bytes): 75 records of `cOcdPriorityParam` (104 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mOcdUID` | `mOcdClass` | `mOcdLank` | `mIsMultiApply` | `mIsMultiNumLimit` | `mMultiApplyNum` |
| --- | --- | --- | --- | --- | --- |
| 1 | 4 | 0 | true | true | 4 |
| 2 | 4 | 0 | true | true | 4 |
| 3 | 4 | 0 | true | true | 4 |
| 4 | 4 | 0 | true | true | 4 |
| 5 | 4 | 0 | true | true | 4 |

5 members the dump does not print and the extractor does not name are left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/ocdPriority.opp` | 6,983 | `game_common/etc` |
| `game_common.arc:etc\ocdPriority` | 424 packed, 6,983 unpacked | rom root |
