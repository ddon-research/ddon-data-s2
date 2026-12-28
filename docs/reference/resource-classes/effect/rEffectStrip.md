---
status: reconstructed
---

# rEffectStrip

A strip (ribbon) effect's geometry: parts, joints, vertices and indices in one parameter block, used for range strips of effect lists *([inferred](../../glossary.md#inferred) from the members `mPartsNum`, `mJointNum`, `mTotalVertexNum`, `mTotalIndexNum`, its use by `rEffectList::ResourceInfo::mpRangeStrip`, and the files' folder `effect/efs`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.efs` |
| Version | 0x20080912 (`u32` at 0x4, after the magic `EFS\0`), a constant in the load |
| [DTI](../../glossary.md#dti) id | `0x02833703` |
| [Base chain](../../glossary.md#base-chain) | `rEffectStrip : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/XFramework/rEffectStrip.h`](/recompilation/src/XFramework/rEffectStrip.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 72 loose files; 72 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 72 of 72 files |
| Save | own 72 of 72 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEffectStrip::load` (0x11f4860, an [approximate body](../../glossary.md#approximate-body)) reads the whole file into a temporary buffer and checks its 32-byte `EFS_HEADER`:

1. `Magic` must be 0x534645 (`EFS\0`) and `Version` 0x20080912; a `ParamBuffSize` of 0 fails the load.
2. It frees any previous `mpParamBuff`, allocates and clears `ParamBuffSize` bytes (`mParamBuffSize`).
3. `mPartsNum`, `mJointNum`, `mTotalVertexNum` and `mTotalIndexNum` come from the header, and the data after it is copied into `mpParamBuff`.

`rEffectStrip::save` (0x11f49d0) writes the 32-byte header (magic, version, `ParamBuffSize`, a zero word, the four counts) and `mpParamBuff`, and succeeds when every byte is written.

## Data model

A strip is the geometry of a ribbon effect: parts, joints, and vertices with up to four joint weights each, so the strip bends with a model. Effect lists use a strip as the range their particles are set along or a path they move along. 72 files.

<!-- data-model:generated begin -->
The classes `rEffectStrip` holds its data in: 3 types with 18 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEffectStrip.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEffectStrip::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectStrip::PARTS_PARAM` |  |  | 2 |
| `rEffectStrip::VERTEX_PARAM` | One vertex of the strip: its position, normal and up to four joints with their weights. |  | 16 |

### Fields of `rEffectStrip`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpParamBuff` | `u8*` |  | The parameter block after the header, copied whole: parts, joints, vertices and indices. |
| 0x78 | `mParamBuffSize` | `u32` |  | Its size, the header's `ParamBuffSize`; 0 fails the load. |
| 0x7c | `mPartsNum` | `u32` |  | The number of parts, from the header. |
| 0x80 | `mJointNum` | `u32` |  | The number of joints, from the header. |
| 0x84 | `mTotalVertexNum` | `u32` |  | The number of vertices, from the header. |
| 0x88 | `mTotalIndexNum` | `u32` |  | The number of indices, from the header. |

### Nested types

#### `rEffectStrip::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectStrip::PARTS_PARAM`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `VertexNum` | `u32` |  |  |
| 0x4 | `IndexNum` | `u32` |  |  |

#### `rEffectStrip::VERTEX_PARAM`

A struct of 32 bytes (0x20); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Pos` | `MtFloat3` | 12 | The vertex's position. |
| 0xc | `(anonymous)` | `rEffectStrip::VERTEX_PARAM::anonymous_type` |  | A union: the fields after it at the same offset read the same word as one value or as its four bytes. |
| 0xc | `BlendIndices` | `u32` |  | The four joint indices as one word. |
| 0xc | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset read the same word as one value or as its four bytes. |
| 0xc, bit 0 | `BlendIndex0` | `u32 : 8` | 8 bits | The first joint index. *(inferred: the name)* |
| 0xc, bit 8 | `BlendIndex1` | `u32 : 8` | 8 bits | The second. *(inferred: the name)* |
| 0xc, bit 16 | `BlendIndex2` | `u32 : 8` | 8 bits | The third. *(inferred: the name)* |
| 0xc, bit 24 | `BlendIndex3` | `u32 : 8` | 8 bits | The fourth. *(inferred: the name)* |
| 0x10 | `Norm` | `MtFloat3` | 12 | The vertex's normal. |
| 0x1c | `(anonymous)` | `rEffectStrip::VERTEX_PARAM::anonymous_type` |  | A union: the fields after it at the same offset read the same word as one value or as its four bytes. |
| 0x1c | `BlendWeights` | `u32` |  | The four weights as one word. |
| 0x1c | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset read the same word as one value or as its four bytes. |
| 0x1c, bit 0 | `BlendWeight0` | `u32 : 8` | 8 bits | The first joint's weight. *(inferred: the name)* |
| 0x1c, bit 8 | `BlendWeight1` | `u32 : 8` | 8 bits | The second's. *(inferred: the name)* |
| 0x1c, bit 16 | `BlendWeight2` | `u32 : 8` | 8 bits | The third's. *(inferred: the name)* |
| 0x1c, bit 24 | `BlendWeight3` | `u32 : 8` | 8 bits | The fourth's. *(inferred: the name)* |

### Enums

#### `rEffectStrip::STRIP_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `STRIP_FLAG_ORDER` | 1 |  |
| `STRIP_FLAG_REVERSE` | 2 |  |
| `STRIP_FLAG_NORM_OFF` | 4 |  |
| `STRIP_FLAG_PATH_LOOP` | 8 |  |
| `STRIP_FLAG_CENTER_FIX` | 16 |  |
| `STRIP_FLAG_ALL_PARTS` | 32 |  |
| `STRIP_FLAG_SKINING` | 64 |  |

### Readers

- `cParticleGenerator::calcRangeStripOfsPathHermite` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::calcRangeStripOfsPathLinear` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::calcRangeStripOfsPathSpline` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::calcRangeStripOfsVertex` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::initRangeStripOfsModel` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::initRangeStripOfsPathCommon` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::initRangeStripOfsVertex` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::updateParticleMovePathStripDistance` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `rEffectList::ResourceInfo::createGeneratorResources` (`recompilation/src/XFramework/rEffectList.cpp`)
- `rEffectList::ResourceInfo::createMoveResources` (`recompilation/src/XFramework/rEffectList.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 72 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-effectstrip.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rEffectList](rEffectList.md) | member `ResourceInfo::mpRangeStrip` at 0x30; created in `createGeneratorResources` (0x11f2e90); 97 inner loads |
| loaded by | [rEffectProvider](rEffectProvider.md), [rStageInfo](../stage-and-map/rStageInfo.md) | inner resources (72 and 19 loads) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `job06_cs11.arc` and `SHL/SHL_job06_GR13.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/SHL/SHL_job06_GR13/effect/efs/cm/r_cm000_10.efs` | 332 | `SHL/SHL_job06_GR13/effect/efs/cm` |
| `nativePC/rom/stage/pd002/pd002_ver2_09/effect/efs/st/r_st0406_00.efs` | 300 | `stage/pd002/pd002_ver2_09/effect/efs/st` |
| `job06_cs11.arc:effect\efs\cm\r_cm000_10` | 152 packed, 332 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/SHL/SHL_job06_GR13/effect/efs/cm/r_cm000_10.efs.json`](/client/02030004-v2/SHL/SHL_job06_GR13/effect/efs/cm/r_cm000_10.efs.json).
