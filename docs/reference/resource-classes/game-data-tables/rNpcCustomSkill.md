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

## Sample values

`nativePC/rom/npc/npc_common/obj/npc/npccustom.ncs` (1,064 bytes): 48 records of `cNpcCustomSkill` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mThinkId` | 100 | 101 | 102 | 103 | 104 |
| `mCustomSkill1` | 6 | 6 | 8 | 1 | 2 |
| `mCustomSkill2` | 2 | 2 | 4 | 7 | 5 |
| `mCustomSkill3` | 5 | 1 | 10 | 8 | 255 |
| `mCustomSkill4` | 1 | 7 | 255 | 4 | 255 |
| `mCustomSkillLv1` | 7 | 9 | 10 | 9 | 5 |
| `mCustomSkillLv2` | 5 | 9 | 10 | 9 | 5 |
| `mCustomSkillLv3` | 5 | 9 | 6 | 7 | 1 |

The first 8 of 10 members. ddon-extractor's JSON agrees on all 480 values compared.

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
