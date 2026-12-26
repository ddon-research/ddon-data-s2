---
status: reconstructed
---

# rSwingModel

The wind sway of an object's model: per primitive the quantization scale and offset of its vertices, its vertex range and stride, and wind and billboard flags, followed by a vertex buffer *([inferred](../../glossary.md#inferred) from the members of `PRIMITIVE_QUANT_INFO`, such as `no_wind` and `billboard_flag`, and `mSwingMode`, `mFrequencyFactor`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.swm` |
| Version | `DATA_VERSION` 3805 (`u16` at 0x4, after `HEADER_MAGIC = 0x4d5753`, `SWM\0`) |
| [DTI](../../glossary.md#dti) id | `0x257d2f7c` |
| [Base chain](../../glossary.md#base-chain) | `rSwingModel : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | [`recompilation/src/XFramework/rSwingModel.h`](/recompilation/src/XFramework/rSwingModel.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 206 loose files; 206 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 206 of 206 files |
| Save | derived 206 of 206 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSwingModel::load` (0x11e1920, a [recorded body](../../glossary.md#recorded-body)) reads straight from the stream:

1. The `HEADER`: `magic` (`u32`), `version` and a `u16` that is not used.
2. A `u32` primitive count, then that many `PRIMITIVE_QUANT_INFO` records in one block into `mpPrimQuantInfo`: `quant_scale`, `vertex_base`, `quant_offset`, and a word of bit fields (`vertex_num`, `vertex_stride`, `no_wind`, the three billboard flags).
3. A `u32` vertex buffer size and, when it is not zero, that many bytes into a new `nDraw::VertexBuffer` (`mpVertexBuffer`).

`rSwingModel::save` (0x11e1910, rendered) returns false without writing, so the [census](../../glossary.md#census) round-trips it through a derived save.

## Data model

Vertices that swing in the wind, as grass and foliage do: per primitive, the quantization of its positions, its vertex range and its billboard flags, then one vertex buffer; 206 files.

<!-- data-model:generated begin -->
The classes `rSwingModel` holds its data in: 2 types with 10 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSwingModel.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSwingModel::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rSwingModel`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpPrimQuantInfo` | `rSwingModel::PRIMITIVE_QUANT_INFO*` |  | The primitives' quantization records. *(read: `load`)* |
| 0x78 | `mpVertexBuffer` | `nDraw::VertexBuffer*` |  | The swing vertex buffer. *(read: `load`)* |
| 0x80 | `mHighPrecisionMode` | `bool` |  | High-precision vertices. *(inferred: the name)* |
| 0x81 | `mAdjustPosition` | `bool` |  | Positions are adjusted. *(inferred: the name)* |
| 0x82 | `mAdjustNormalTangent` | `bool` |  | Normals and tangents are adjusted. *(inferred: the name)* |
| 0x83 | `mUseWorldPosition` | `bool` |  | The swing uses world positions. *(inferred: the name)* |
| 0x84 | `mSwingMode` | `u32` |  | The swing's mode. *(inferred: the name)* |
| 0x88 | `mFrequencyFactor` | `f32` |  | A factor on the swing's frequency. *(inferred: the name)* |

### Nested types

#### `rSwingModel::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSwingModel::PRIMITIVE_QUANT_INFO`

A struct of 64 bytes (0x40); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `quant_scale` | `MtVector3` | 16 | The scale of the quantized positions. *(read: `load`)* |
| 0x10 | `vertex_base` | `u32` |  | The first vertex. *(read: `load`)* |
| 0x20 | `quant_offset` | `MtVector3` | 16 | The offset of the quantized positions. *(read: `load`)* |
| 0x30, bit 0 | `vertex_num` | `u32 : 16` | 16 bits | The vertex count, a bit field. *(read: `load`)* |
| 0x30, bit 16 | `vertex_stride` | `u32 : 8` | 8 bits | The bytes per vertex, a bit field. *(read: `load`)* |
| 0x30, bit 24 | `no_wind` | `u32 : 1` | 1 bits | The primitive ignores wind. *(inferred: the name)* |
| 0x30, bit 25 | `billboard_flag` | `u32 : 1` | 1 bits | The primitive is a billboard. *(inferred: the name)* |
| 0x30, bit 26 | `billboard_rotate` | `u32 : 1` | 1 bits | The billboard rotates. *(inferred: the name)* |
| 0x30, bit 27 | `billboard_fix_axis` | `u32 : 1` | 1 bits | The billboard turns about a fixed axis. *(inferred: the name)* |
| 0x30, bit 28 | `reserved` | `u32 : 3` | 3 bits | Unused bits. |

### Enums

#### `rSwingModel::SWING_MODE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SM_DEFAULT` | 0 |  |
| `SM_YAXIS` | 1 |  |
| `SM_ALL` | 2 |  |
| `SM_BILLBOARD` | 3 |  |

### Readers

- `cSwingModel::apply` (`recompilation/src/XFramework/cSwing.cpp`)
- `cSwingModel::applyWind` (`recompilation/src/XFramework/cSwing.cpp`)
- `cSwingModel::getAfterSwing` (`recompilation/src/XFramework/cSwing.cpp`)
- `cSwingModel::getSwing` (`recompilation/src/XFramework/cSwing.cpp`)
- `cSwingModel::initContext` (`recompilation/src/XFramework/cSwing.cpp`)
- `cSwingModel::setAfterSwing` (`recompilation/src/XFramework/cSwing.cpp`)
- `cSwingModel::setSwing` (`recompilation/src/XFramework/cSwing.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSwingModel`, which the export leaves out
- `uOmSwingModel::setup` (`recompilation/src/DD_ONLINE/prog/uOmSwingModel.cpp`)
- `uOmSwingModelInstancing::drawModel` (`recompilation/src/DD_ONLINE/prog/uOmInstancing.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 206 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 94 DTI ids in 2 of 2 files |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | on the [harness](../../glossary.md#harness): 25 loaded through schedulers |
| held by | [rArchive](../archive-and-container/rArchive.md) | the `om/*.arc` and `stage/edit/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om500000/obj/om/om500000/etc/om500000_s00.swm` | 16,204 | `om/om500000/obj/om/om500000/etc` |
| `nativePC/rom/om/om500240/obj/om/om500240/etc/om500240_s00.swm` | 46,352 | `om/om500240/obj/om/om500240/etc` |
| `om/om500000.arc:obj\om\om500000\etc\om500000_s00` | 928 packed, 16,204 unpacked | `nativePC/rom/om` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om500000/obj/om/om500000/etc/om500000_s00.swm.json`](/client/02030004-v2/om/om500000/obj/om/om500000/etc/om500000_s00.swm.json).
