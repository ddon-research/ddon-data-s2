---
status: reconstructed
---

# rCharacterEditPresetPalette

The character editor's face-part presets (eyes, mouth, nose): each entry names a facial joint preset to apply *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_pset_pal` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditPresetPalette::DATA_VERSION`) |
| DTI id | `0x5b5257e6` |
| Base chain | `rCharacterEditPresetPalette : rTbl2<cCharacterEditPresetPalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditPresetPalette.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x654010, recorded), the default one written out in the unit. `rCharacterEditPresetPalette::loadData` (0x653fd0) reads each record, 24 bytes on disk (`preset_eye`: 36 records, 872 bytes):

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUID` | `u32` | 0x14 |
| 3 | `mPath` | `cResPath<rFacialEditJointPreset>`, 8 bytes on disk with the preset class's DTI id | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal` (872 bytes): 36 records of `cCharacterEditPresetPalette` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mUID` |
| --- |
| 0 |
| 1 |
| 2 |
| 3 |
| 4 |

1 member the dump does not print and the extractor does not name is left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rFacialEditJointPreset](../animation-and-motion/rFacialEditJointPreset.md) | DTI in files: 84 hits in 3 of 3 files (`mPath`) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal` | 872 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_mouth.edt_pset_pal` | 584 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\common\preset_nose` | 232 packed, 584 unpacked | rom root |
