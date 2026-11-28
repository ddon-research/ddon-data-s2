---
status: reconstructed
---

# rCraftSkillCost

The cost-reduction rates of the crafting skills: per skill total, four cost rates *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ckc` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cCraftSkillCostData::DATA_VERSION`) |
| DTI id | `0x7766ace5` |
| Base chain | `rCraftSkillCost : rTbl2<cCraftSkillCostData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftSkillCost.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 3 of 3 files (all-roots run t649) |
| Save | own 0; derived 3 of 3 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftSkillCostData>::load` (0x1a84090), the default `loadCore` (0x1a841a0), then `rCraftSkillCost::loadData` (0x65da20) per record, 20 bytes on disk (the samples: 182 records, 3,648 bytes):

| Field | Type | Offset in `cCraftSkillCostData` |
| --- | --- | --- |
| `mTotal` | `u32` | 0x8 |
| `mCostRate1` to `mCostRate4` | `f32` each | 0xc to 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/craftskill_cost.ckc` | 3,648 | `craft_common/craft` |
| `nativePC/rom/ui/uGUICharacter/craft/craftskill_cost.ckc` | 3,648 | `ui/uGUICharacter/craft` |
| `craft_common.arc:craft\craftskill_cost` | 1,864 packed, 3,648 unpacked | rom root |
