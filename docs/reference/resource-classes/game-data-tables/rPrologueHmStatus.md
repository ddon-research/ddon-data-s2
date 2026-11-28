---
status: reconstructed
---

# rPrologueHmStatus

Human ("Hm") character stats for the prologue: per job and level, physical and magic attack and defence, four custom skills with their levels and three normal skills *(the purpose is inferred from the member and file names, `prologue_status`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.phs` |
| Version | `u32` at 0x0 = 0 (`getDataVersion()`, `cPrologueHmStatus::DATA_VERSION`) |
| DTI id | `0x56d164d4` |
| Base chain | `rPrologueHmStatus : rTbl2<cPrologueHmStatus> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPrologueHmStatus.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cPrologueHmStatus>::load` (0x1aa2a90), the default `loadCore` (0x1aa2ba0), then `rPrologueHmStatus::loadData` (0x6b6170, a recorded body) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 21 bytes on disk with no padding (`prologue_status.phs`: 4 records, 92 bytes). The skills are read as id and level pairs, not in member order:

| Order | Field | Type | Offset in `cPrologueHmStatus` |
| --- | --- | --- | --- |
| 1 | `mJob`, `mLv` | `u8` | 0x8, 0x9 |
| 2 | `mAtk`, `mDef`, `mMAtk`, `mMDef` | `u16` | 0xa to 0x10 |
| 3 | `mCustomId1`, `mCustomId1Lv` | `u8` | 0x12, 0x16 |
| 4 | `mCustomId2`, `mCustomId2Lv` | `u8` | 0x13, 0x17 |
| 5 | `mCustomId3`, `mCustomId3Lv` | `u8` | 0x14, 0x18 |
| 6 | `mCustomId4`, `mCustomId4Lv` | `u8` | 0x15, 0x19 |
| 7 | `mNormalId1`, `mNormalId2`, `mNormalId3` | `u8` | 0x1a to 0x1c |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/prologue_status.phs` | 92 | `game_common/param` |
| `game_common.arc:param\prologue_status` | 80 packed, 92 unpacked | rom root |
