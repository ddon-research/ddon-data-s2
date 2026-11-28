---
status: reconstructed
---

# rCharacterEditTexturePalette

The character editor's texture palettes (eyebrows, scars, and so on, for players and NPCs): each entry names the texture to apply, its id and a random-pick weight *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_tex_pal` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditTexturePalette::DATA_VERSION`) |
| DTI id | `0x02c13f1d` |
| Base chain | `rCharacterEditTexturePalette : rTbl2<cCharacterEditTexturePalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditTexturePalette.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 7 loose files; 7 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 7 of 7 files (all-roots run t649) |
| Save | own 0; derived 7 of 7 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x654800, recorded), the default one written out in the unit. `rCharacterEditTexturePalette::loadData` (0x6547b0) reads each record, 28 bytes on disk (`eyebrow`: 28 records, 792 bytes):

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUID` | `u32` | 0x14 |
| 3 | `mPath` | `cResPath<rTexture>`, 8 bytes on disk with rTexture's DTI id | 0x18 |
| 4 | `mRandom` | `u32` | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The model counterpart is [rCharacterEditModelPalette](rCharacterEditModelPalette.md), with the same record shape.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal` (792 bytes): 28 records of `cCharacterEditTexturePalette` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mUID` | `mRandom` |
| --- | --- |
| 0 | 0 |
| 1 | 0 |
| 2 | 0 |
| 3 | 0 |
| 4 | 0 |

1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on all 56 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rTexture](../texture-and-material/rTexture.md) | DTI in files: 186 hits in 7 of 7 files (`mPath`) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 7 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 7 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal` | 792 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_scar.edt_tex_pal` | 792 | `character_edit_common/obj/pl/pl000000/edit/palette/np` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\common\eyebrow` | 272 packed, 792 unpacked | rom root |
