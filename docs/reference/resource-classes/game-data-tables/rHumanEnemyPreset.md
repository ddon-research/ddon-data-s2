---
status: reconstructed
---

# rHumanEnemyPreset

The presets of human enemies: each preset has an id, names a custom-skill list ([rHumanEnemyCustomSkill](rHumanEnemyCustomSkill.md)) and an equipment list ([rHumanEnemyEquip](rHumanEnemyEquip.md)), an edit type, and three flags: no random montage, no battle-start voice, and its own custom-skill archive *(inferred from the member and file names; `Randam` is DWARF's spelling)*. One file, `game_common/param/hmem/preset.hmpre`.

## At a glance

| | |
| --- | --- |
| Extension | `.hmpre` |
| Version | `u32` at 0x0 = 7 (`getDataVersion()`, `cHumanEnemyPreset::DATA_VERSION`) |
| DTI id | `0x11e53b6b` |
| Base chain | `rHumanEnemyPreset : rTbl2<cHumanEnemyPreset> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyPreset.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cHumanEnemyPreset>::load` (0x1a94d40), the default `loadCore` (0x1a94e50), then `rHumanEnemyPreset::loadData` (0x67f490) per record, 19 bytes on disk (the one file: 57 records, 1,091 bytes), in member order:

| Field | Type | Offset in `cHumanEnemyPreset` |
| --- | --- | --- |
| `mId` | `u32` | 0x8 |
| `mCustomSkillListId` | `u32` | 0xc |
| `mEquipListId` | `u32` | 0x10 |
| `mEditType` | `u32` | 0x14 |
| `mIsDisableMontageRandam` | `bool`, one byte | 0x18 |
| `mIsDisableBeginBattleVoice` | `bool`, from `readU8() != 0` | 0x19 |
| `mIsOriginalCustomSkillArc` | `bool`, from `readU8() != 0` | 0x1a |

The first five go through `nDDOIO::readData`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

The two list ids are names only; no edge in the graph links the three `hmem` tables.

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/hmem/preset.hmpre` | 1,091 | `game_common/param/hmem` |
| `game_common.arc:param\hmem\preset` | 336 packed, 1,091 unpacked | `.` |
