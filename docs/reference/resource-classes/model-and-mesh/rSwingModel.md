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
| Base chain | `rSwingModel : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | `recompilation/src/XFramework/rSwingModel.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 206 loose files; 206 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 206 of 206 files |
| Save | 206 of 206 round-trip through a derived save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSwingModel::load` (0x11e1920, a [recorded body](../../glossary.md#body)) reads straight from the stream:

1. The `HEADER`: `magic` (`u32`), `version` and a `u16` that is not used.
2. A `u32` primitive count, then that many `PRIMITIVE_QUANT_INFO` records in one block into `mpPrimQuantInfo`: `quant_scale`, `vertex_base`, `quant_offset`, and a word of bit fields (`vertex_num`, `vertex_stride`, `no_wind`, the three billboard flags).
3. A `u32` vertex buffer size and, when it is not zero, that many bytes into a new `nDraw::VertexBuffer` (`mpVertexBuffer`).

`rSwingModel::save` (0x11e1910, rendered) returns false without writing, so the census round-trips it through a derived save.

## Data model

<!-- data-model:generated begin -->
The classes `rSwingModel` holds its data in, from the DWARF layout records: 2 types with 10 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rSwingModel.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSwingModel::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rSwingModel`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpPrimQuantInfo` | `rSwingModel::PRIMITIVE_QUANT_INFO*` |  |  |
| 0x78 | `mpVertexBuffer` | `nDraw::VertexBuffer*` |  |  |
| 0x80 | `mHighPrecisionMode` | `bool` |  |  |
| 0x81 | `mAdjustPosition` | `bool` |  |  |
| 0x82 | `mAdjustNormalTangent` | `bool` |  |  |
| 0x83 | `mUseWorldPosition` | `bool` |  |  |
| 0x84 | `mSwingMode` | `u32` |  |  |
| 0x88 | `mFrequencyFactor` | `f32` |  |  |

### Nested types

#### `rSwingModel::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSwingModel::PRIMITIVE_QUANT_INFO`

A struct of 64 bytes (0x40); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `quant_scale` | `MtVector3` | 16 |  |
| 0x10 | `vertex_base` | `u32` |  |  |
| 0x20 | `quant_offset` | `MtVector3` | 16 |  |
| 0x30 | `vertex_num` | `u32` |  |  |
| 0x30 | `vertex_stride` | `u32` |  |  |
| 0x30 | `no_wind` | `u32` |  |  |
| 0x30 | `billboard_flag` | `u32` |  |  |
| 0x30 | `billboard_rotate` | `u32` |  |  |
| 0x30 | `billboard_fix_axis` | `u32` |  |  |
| 0x30 | `reserved` | `u32` |  |  |

### Enums

#### `rSwingModel::SWING_MODE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SM_DEFAULT` | 0 |  |
| `SM_YAXIS` | 1 |  |
| `SM_ALL` | 2 |  |
| `SM_BILLBOARD` | 3 |  |

### Readers

- `cSwingModel::getAfterSwing` (`shared/cSwing.cpp`)
- `cSwingModel::getSwing` (`shared/cSwing.cpp`)
- `cSwingModel::initContext` (`shared/cSwing.cpp`)
- `cSwingModel::setAfterSwing` (`shared/cSwing.cpp`)
- `cSwingModel::setSwing` (`shared/cSwing.cpp`)
- `save` (`derived/rSwingModel.save.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 94 DTI ids in 2 of 2 files |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | on the harness: 25 loaded through schedulers |
| held by | [rArchive](../archive-and-container/rArchive.md) | the `om/*.arc` and `stage/edit/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om500000/obj/om/om500000/etc/om500000_s00.swm` | 16,204 | `om/om500000/obj/om/om500000/etc` |
| `nativePC/rom/om/om500240/obj/om/om500240/etc/om500240_s00.swm` | 46,352 | `om/om500240/obj/om/om500240/etc` |
| `om/om500000.arc:obj\om\om500000\etc\om500000_s00` | 928 packed, 16,204 unpacked | `nativePC/rom/om` |
