---
status: reconstructed
---

# rCharacterEditModelPalette

The character editor's model palettes: for each choice (beards, hair, and so on, for players and NPCs), the model to load, its id and a random-pick weight *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_mod_pal` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditModelPalette::DATA_VERSION`) |
| DTI id | `0x52637ee3` |
| Base chain | `rCharacterEditModelPalette : rTbl2<cCharacterEditModelPalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditModelPalette.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 6 loose files; 6 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 6 of 6 files (all-roots run t649) |
| Save | own 0; derived 6 of 6 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x6532f0, recorded), the default one written out in the unit: the `u32` count, `new (16u) cCharacterEditModelPalette[count]`, then `rCharacterEditModelPalette::loadData` (0x6532a0) per record:

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUID` | `u32` | 0x14 |
| 3 | `mPath` | `cResPath<rModel>`: a model path with rModel's DTI id beside it | 0x18 |
| 4 | `mRandom` | `u32` | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal` (708 bytes): 25 records of `cCharacterEditModelPalette` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mUID` | `mRandom` |
| --- | --- |
| 0 | 0 |
| 1 | 0 |
| 2 | 0 |
| 3 | 0 |
| 4 | 0 |

1 member the dump does not print and the extractor does not name is left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rModel](../model-and-mesh/rModel.md) | DTI in files: 268 hits in 6 of 6 files (`mPath`) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 6 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 6 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); resource paths in files are rom-relative game paths beside the DTI id that picks the class.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal` | 708 | `character_edit_common/obj/pl/pl000000/edit/palette/np` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/pl/pl_beard.edt_mod_pal` | 708 | `character_edit_common/obj/pl/pl000000/edit/palette/pl` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\np\npc_hair` | 264 packed, 708 unpacked | rom root |
