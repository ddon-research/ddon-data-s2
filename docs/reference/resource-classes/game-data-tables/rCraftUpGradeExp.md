---
status: reconstructed
---

# rCraftUpGradeExp

The experience needed per equipment upgrade level in crafting: one `u64` maximum per level *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cuex` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCraftUpGradeExpData::DATA_VERSION`) |
| DTI id | `0x5495ecfb` |
| Base chain | `rCraftUpGradeExp : rTbl2<cCraftUpGradeExpData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftUpGradeExp.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftUpGradeExpData>::load` (0x1a82030), the default `loadCore` (0x1a82140), then `rCraftUpGradeExp::loadData` (0x659ee0) per record, 8 bytes on disk (the samples: 6 records, 56 bytes):

| Field | Type | Offset in `cCraftUpGradeExpData` |
| --- | --- | --- |
| `mExpMax` | `u64` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craft_upgrade_exp.cuex` (56 bytes): 6 records of `cCraftUpGradeExpData` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mExpMax` |
| --- |
| 0 |
| 350 |
| 700 |
| 1000 |
| 1500 |

ddon-extractor's JSON agrees on all 6 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/craft_upgrade_exp.cuex` | 56 | `craft_common/craft` |
| `nativePC/rom/ui/uGUICharacter/craft/craft_upgrade_exp.cuex` | 56 | `ui/uGUICharacter/craft` |
| `craft_common.arc:craft\craft_upgrade_exp` | 40 packed, 56 unpacked | rom root |
