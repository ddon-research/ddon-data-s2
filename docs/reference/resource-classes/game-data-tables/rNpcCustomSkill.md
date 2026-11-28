---
status: reconstructed
---

# rNpcCustomSkill

The custom skills NPCs fight with: each record gives a think (AI) id, up to four custom skills, each with its level, and a bit mask of normal skills *(the purpose is inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ncs` |
| Version | `u32` at 0x0 = 5 (`getDataVersion()`, `cNpcCustomSkill::DATA_VERSION`) |
| DTI id | `0x4758ba86` |
| Base chain | `rNpcCustomSkill : rTbl2<cNpcCustomSkill> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcCustomSkill.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNpcCustomSkill>::load` (0x1a9e920), the default `loadCore` (0x1a9ea30), then `rNpcCustomSkill::loadData` (0x6aa190) per record, which reads each field with `nDDOIO::readData` at its DWARF width in member order, 22 bytes on disk (`npccustom.ncs`: 48 records, 1,064 bytes):

| Field | Type | Offset in `cNpcCustomSkill` |
| --- | --- | --- |
| `mThinkId` | `u32` | 0x8 |
| `mCustomSkill1` to `mCustomSkill4` | `u16` | 0xc to 0x12 |
| `mCustomSkillLv1` to `mCustomSkillLv4` | `u16` | 0x14 to 0x1a |
| `mNormalSkillBit` | `u16` | 0x1c |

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
| `nativePC/rom/npc/npc_common/obj/npc/npccustom.ncs` | 1,064 | `npc/npc_common/obj/npc` |
| `npc/npc_common.arc:obj\npc\npccustom` | 400 packed, 1,064 unpacked | `npc` |
