---
status: reconstructed
---

# rEquipPresetPalette

The character editor's palette of equipment presets: each entry is a palette item with a preset tag, an option and an icon, one palette each for the player, the pawn and the salon (`pl_`, `pw_`, `salon_equipPresetPalette.epp`) *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.epp` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cEquipPresetPalette::DATA_VERSION`) |
| DTI id | `0x39283cc0` |
| Base chain | `rEquipPresetPalette : rTbl2<cEquipPresetPalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEquipPresetPalette.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEquipPresetPalette>::load` (0x1a8d010), the default `loadCore` (0x1a8d120), then `rEquipPresetPalette::loadData` (0x671610) per record, 24 bytes on disk (`pl_equipPresetPalette.epp`: 3 records, 80 bytes; `salon_equipPresetPalette.epp`: 1 record, 32 bytes). `cEquipPresetPalette` derives from `cCharacterEditPaletteBase`:

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mPresetTagID` | `u32` | 0x14 |
| 3 | `mPresetOption` | `u32` | 0x18 |
| 4 | `mIconID` | `u32` | 0x1c |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit/obj/pl/pl000000/edit/palette/common/pl_equipPresetPalette.epp` (80 bytes): 3 records of `cEquipPresetPalette` (32 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mPresetTagID` | `mPresetOption` | `mIconID` |
| --- | --- | --- |
| 1716648674 | 1 | 1 |
| 2287967182 | 0 | 2 |
| 372969069 | 0 | 3 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/palette/common/pl_equipPresetPalette.epp` | 80 | `character_edit/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/palette/common/salon_equipPresetPalette.epp` | 32 | `character_edit/obj/pl/pl000000/edit/palette/common` |
| `character_edit.arc:obj\pl\pl000000\edit\palette\common\salon_equipPresetPalette` | 24 packed, 32 unpacked | `.` |
