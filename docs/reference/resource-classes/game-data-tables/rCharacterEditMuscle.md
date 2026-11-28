---
status: reconstructed
---

# rCharacterEditMuscle

The body-shape vectors of the character editor, one file per sex (`human_f_muscle`, `human_m_muscle`): per entry, the fat-plus, fat-minus and muscle offsets *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_muscle` |
| Version | `u32` at 0x0 = 256 (`getDataVersion()`, `cCharacterEditMuscle::DATA_VERSION`) |
| DTI id | `0x4b0c7373` |
| Base chain | `rCharacterEditMuscle : rTbl2<cCharacterEditMuscle> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditMuscle.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 2 of 2 files (all-roots run t649) |
| Save | own 0; derived 2 of 2 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCharacterEditMuscle>::load` (0x1a7de60), the default `loadCore` (0x1a7df70), then `rCharacterEditMuscle::loadData` (0x653850) per record, 36 bytes on disk (both samples: 22 records, 800 bytes):

| Field | Type | Offset in `cCharacterEditMuscle` |
| --- | --- | --- |
| `mFatP` | `MtVector3` (`readV3`) | 0x10 |
| `mFatM` | `MtVector3` | 0x20 |
| `mMuscle` | `MtVector3` | 0x30 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle` (800 bytes): 22 records of `cCharacterEditMuscle` (64 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

Every member (3) is a type the dump does not print, and no extractor JSON names them: no value to show.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle` | 800 | `character_edit_common/obj/pl/pl000000/edit/preset/body` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/human_m_muscle.edt_muscle` | 800 | `character_edit_common/obj/pl/pl000000/edit/preset/body` |
| `character_edit_common.arc:obj\pl\pl000000\edit\preset\body\human_m_muscle` | 240 packed, 800 unpacked | rom root |
