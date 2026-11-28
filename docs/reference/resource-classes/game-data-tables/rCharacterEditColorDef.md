---
status: reconstructed
---

# rCharacterEditColorDef

The colour palettes of the character editor: one file each for hair, make-up and skin colours, each entry a colour, its UI swatch colour and the palette entry's icon and release version *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_color_def` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditColorDef::DATA_VERSION`) |
| DTI id | `0x19581ab6` |
| Base chain | `rCharacterEditColorDef : rTbl2<cCharacterEditColorDef> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditColorDef.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 3 of 3 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 3 of 3 round trips (written route) |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCharacterEditColorDef>::load` (0x1a7d410), the default `loadCore` (0x1a7d520), then `rCharacterEditColorDef::loadData` (0x652e40, approximate) per record, 45 bytes on disk (`color_hair`: 130 records, 5,858 bytes):

| Order | Field | Type on disk | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, read by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUse` | `bool` | 0x14 |
| 3 | `mColor` | four `f32` (x, y, z, w) | `MtVector4` at 0x20 |
| 4 | `mUIColor` | four `u32` (r, g, b, a), packed into `rgba`: r in bits 0-7, g in 8-15, b in 16-23, a in 24-31 | `MtColor` at 0x30 |

No `save` of its own; the reconstruction's derived save writes the same fields back (the written route).

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def` (5,858 bytes): 130 records of `cCharacterEditColorDef` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mUse` | `mUIColor` † |
| --- | --- |
| true | {A: 255, B: 192, G: 199, R: 255} |
| true | {A: 255, B: 187, G: 205, R: 255} |
| true | {A: 255, B: 179, G: 210, R: 255} |
| true | {A: 255, B: 192, G: 229, R: 255} |
| true | {A: 255, B: 189, G: 238, R: 255} |

† ddon-extractor's value: the dump does not print this member's type. 1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on all 130 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def` | 5,858 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/color_skin.edt_color_def` | 4,283 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\common\color_hair` | 2,328 packed, 5,858 unpacked | rom root |
