---
status: reconstructed
---

# rCraftSkillSpd

The speed rates of the crafting skills: two rates per entry *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cks` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cCraftSkillSpdData::DATA_VERSION`) |
| DTI id | `0x565490c9` |
| Base chain | `rCraftSkillSpd : rTbl2<cCraftSkillSpdData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftSkillSpd.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 3 of 3 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 3 of 3 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftSkillSpdData>::load` (0x1a84560), the default `loadCore` (0x1a84670), then `rCraftSkillSpd::loadData` (0x65de80) per record, 8 bytes on disk (the samples: 121 records, 976 bytes):

| Field | Type | Offset in `cCraftSkillSpdData` |
| --- | --- | --- |
| `mSpdRate1` | `u32` | 0x8 |
| `mSpdRate2` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craftskill_spd.cks` (976 bytes): 121 records of `cCraftSkillSpdData` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mSpdRate1` | `mSpdRate2` |
| --- | --- |
| 1000 | 995 |
| 992 | 990 |
| 989 | 985 |
| 979 | 980 |
| 969 | 975 |

ddon-extractor's JSON agrees on all 242 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/craftskill_spd.cks` | 976 | `craft_common/craft` |
| `nativePC/rom/ui/uGUIWarehouseSelect/craft/craftskill_spd.cks` | 976 | `ui/uGUIWarehouseSelect/craft` |
| `craft_common.arc:craft\craftskill_spd` | 464 packed, 976 unpacked | rom root |
