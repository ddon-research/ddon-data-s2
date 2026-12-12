---
status: reconstructed
---

# rTexDetailEdit

Per-texture detail settings: a list of texture paths, each with a form, a type and whether it ignores the detail limit *([inferred](../../glossary.md#inferred) from the members `mPath`, `mForm`, `mType`, `mIgnoreLimit`)*. The scene's texture detail feeds the mip bias of [rTexture](rTexture.md) (`sScene::getTextureDetail`). One file, `base/etc/ddo_texture_detail.tde`.

## At a glance

| | |
| --- | --- |
| Extension | `.tde` |
| Version | `DATA_VERSION` 6, as the [XFS](../../formats/xfs.md) minor version (`u16` at 0x6); the PC file is [XFS](../../glossary.md#xfs) 15.6 |
| [DTI](../../glossary.md#dti) id | `0x6f62d575` |
| [Base chain](../../glossary.md#base-chain) | `rTexDetailEdit : cResource : MtObject` |
| Category | [Texture and material](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rTexDetailEdit.h`](/recompilation/src/DD_ONLINE/prog/rTexDetailEdit.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file, after translation |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rTexDetailEdit::load` (0x70d660, rendered) is one call: `MtSerializer::deserializeBinary` with version 6 and `MODE_STATE`, into the object itself ([XFS](../../formats/xfs.md)). `rTexDetailEdit::save` (0x70d5d0, rendered) is `serializeBinary` with the same version and mode and the class's DTI.

## Sample values

`nativePC/rom/base/etc/ddo_texture_detail.tde` (1,475 bytes): 20 records in the extractor's `EditList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Form` | `Path` | `Type` | `TypeName` |
| --- | --- | --- | --- |
| 1 | "obj\em\em021000\model" | 0 | "DETAIL_TYPE_HIGHEST" |
| 1 | "obj\em\em015030\model\em015030_body_00_…" | 0 | "DETAIL_TYPE_HIGHEST" |
| 1 | "effect\tex\cm\t_cm00_00_BM" | 0 | "DETAIL_TYPE_HIGHEST" |
| 1 | "effect\tex\cm\t_cm02_00_BM" | 0 | "DETAIL_TYPE_HIGHEST" |
| 1 | "effect\tex\cm\t_cm02_04_BM" | 0 | "DETAIL_TYPE_HIGHEST" |

## Data model

Rules that change a texture's detail level by its path, read as one XFS object; one file.

<!-- data-model:generated begin -->
The classes `rTexDetailEdit` holds its data in: 3 types with 4 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rTexDetailEdit.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rTexDetailEdit::DetailParam` | One texture's detail rule: its path and how its mip bias may change. | `MtObject` | 4 |
| `rTexDetailEdit::DetailParam::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rTexDetailEdit::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rTexDetailEdit`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mEditList` | `MtArray` | 32 | The rules, read by `MtSerializer` from the XFS file. *(read: `load`)* |

### Nested types

#### `rTexDetailEdit::DetailParam`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPath` | `MtString` | 8 | The texture's path. *(inferred: the name)* |
| 0x10 | `mForm` | `u32` |  | The form of the rule. *(inferred: the name)* |
| 0x14 | `mType` | `u32` |  | The kind of rule. *(inferred: the name)* |
| 0x18 | `mIgnoreLimit` | `u32` |  | The rule ignores the detail limit. *(inferred: the name)* |

#### `rTexDetailEdit::DetailParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTexDetailEdit::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rTexDetailEdit::DETAIL_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DETAIL_TYPE_HIGHEST` | 0 |  |
| `DETAIL_TYPE_HIGH` | 1 |  |
| `DETAIL_TYPE_MEDIUM` | 2 |  |
| `DETAIL_TYPE_LOW` | 3 |  |
| `DETAIL_TYPE_LOWEST` | 4 |  |

#### `rTexDetailEdit::TEX_LIMIT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TEX_LIMIT_ON` | 0 |  |
| `TEX_LIMIT_OFF` | 1 |  |
| `TEX_LIMIT_NUM` | 2 |  |

### Readers

- `sSceneExt::loadTxd` (`recompilation/src/DD_ONLINE/prog/sSceneExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 20 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 20 | 20 | 20 | 20 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/etc/*.tde` | 1 | 20 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Form` |  | 20 | 3 | `1` | `4` | `1` (15), `4` (3), `2` (2) |
| `Path` |  | 20 | 18 |  |  | `"effect\tex\cm\t_cm05_01_BM"` (2), `"effect\tex\cm\t_cm05_04_BM"` (2), `"effect\tex\cm\t_cm00_00_BM"` (1) |
| `Type` |  | 20 | 1 | `0` | `0` | `0` (20) |
| `TypeName` |  | 20 | 1 |  |  | `"DETAIL_TYPE_HIGHEST"` (20) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `TexDetailEditParam` | 20 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/etc/ddo_texture_detail.tde`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rTexture](rTexture.md) | 18 paths in its one file |
| held by | [rArchive](../archive-and-container/rArchive.md) | `base.arc` |

## Layout differences

The PC file is 32-bit XFS: 4-byte offsets and smaller property records. The host converts it to the PS4 layout with `xfs::to_ps4` before the PS4 load reads it ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/etc/ddo_texture_detail.tde` | 1,475 | `base/etc` |
| `base.arc:etc\ddo_texture_detail` | 408 packed, 1,475 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/etc/ddo_texture_detail.tde.json`](/client/02030004-v2/base/etc/ddo_texture_detail.tde.json).
