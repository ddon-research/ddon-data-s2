---
status: reconstructed
---

# rCharacterEditVoicePalette

The character editor's voice choices, one file per kind and sex (`hm_f`, `hm_m` for players, `pw_f`, `pw_m` for pawns): each entry a voice id, its flags and the index of its display name *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_voice_pal` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditVoicePalette::DATA_VERSION`) |
| DTI id | `0x3642de00` |
| Base chain | `rCharacterEditVoicePalette : rTbl2<cCharacterEditVoicePalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditVoicePalette.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 4 loose files; 4 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 4 of 4 files (all-roots run t649) |
| Save | own 0; derived 4 of 4 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x654c20, recorded), the default one written out in the unit. `rCharacterEditVoicePalette::loadData` (0x654bd0) reads each record, 22 bytes on disk (`hm_f`: 12 records, 272 bytes):

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUID` | `u32` | 0x14 |
| 3 | `mVoiceFlag` | `u32` | 0x18 |
| 4 | `mNameIndex` | `u16` | 0x1c |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal` (272 bytes): 12 records of `cCharacterEditVoicePalette` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mUID` | `mVoiceFlag` | `mNameIndex` |
| --- | --- | --- |
| 1 | 0 | 0 |
| 2 | 0 | 0 |
| 3 | 0 | 0 |
| 4 | 0 | 0 |
| 5 | 0 | 0 |

ddon-extractor's JSON agrees on all 36 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 4 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal` | 272 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/pw_f.edt_voice_pal` | 206 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\common\pw_m` | 64 packed, 206 unpacked | rom root |
