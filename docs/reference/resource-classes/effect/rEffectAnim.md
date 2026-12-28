---
status: reconstructed
---

# rEffectAnim

A texture animation for effects: a parameter block of sequences that the effect lists and 2D effects play on their particles *([inferred](../../glossary.md#inferred) from the members `mSeqNum`, `mOptionFlag`, its use by `rEffectList::ResourceInfo::mpAnim`, and the files' folder `effect/tex`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ean` |
| Version | 0x20120224 (`u32` at 0x4, after the magic `EAN\0`), a constant in the load |
| [DTI](../../glossary.md#dti) id | `0x4e397417` |
| [Base chain](../../glossary.md#base-chain) | `rEffectAnim : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/XFramework/rEffectAnim.h`](/recompilation/src/XFramework/rEffectAnim.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 11,125 loose files; 11,125 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 11,125 of 11,125 files |
| Save | own 11,125 of 11,125 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEffectAnim::load` (0x11f29e0, an [approximate body](../../glossary.md#approximate-body)) reads the whole file into a temporary buffer and checks its 16-byte `EAN_HEADER`:

1. `Magic` must be 0x4e4145 (`EAN\0`) and `Version` 0x20120224; a `ParamBuffSize` of 0 fails the load.
2. It frees any previous parameter buffer, allocates and clears `ParamBuffSize` bytes and copies the data after the header into them (`mParamBuffSize`).
3. `mSeqNum` takes the header's `SeqNum` (`u32` at 0xc); the low 24 bits of the sequence count and a flag for a non-zero `OptionFlag` are packed into the word at 0x74.

The approximate body reaches the buffer pointer at 0x78 and the packed word at 0x74 by offset. `rEffectAnim::save` (0x11f2b70, an approximate body) writes the 16-byte header (magic, version, `ParamBuffSize`, `SeqNum`, `OptionFlag`) and the buffer, and succeeds when every byte is written.

### The file's header

The class keeps none of the header whole: `load` checks it and copies its values into the members the *Meaning* column names. Offsets, types and sizes are [DWARF](../../glossary.md#dwarf)'s.

#### `rEffectAnim::EAN_HEADER`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  | 0x4e4145, `EAN\0`; the load checks it. |
| 0x4 | `Version` | `u32` |  | 0x20120224; the load checks it. |
| 0x8 | `ParamBuffSize` | `u32` |  | The size of the parameter block after the header; the load allocates that many bytes and keeps the size in `mParamBuffSize`. |
| 0xc, bit 0 | `SeqNum` | `u32 : 24` | 24 bits | The number of sequences, kept in `mSeqNum`. |
| 0xc, bit 24 | `OptionFlag` | `u32 : 8` | 8 bits | Option bits; the load keeps only whether they are non-zero, in `mOptionFlag`. |

## Data model

An effect animation is a texture animation for particles: sequences of patterns, each pattern a frame of a texture, either listed one by one or laid out in a grid of columns. The parameter block starts with one `SEQ_INDEX` per sequence. Effect lists and 2D effects play them on their particles, and the timelines create them too ([rScheduler](../event-and-camera/rScheduler.md) creates 5,868). 11,125 files.

<!-- data-model:generated begin -->
The classes `rEffectAnim` holds its data in: 2 types with 9 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEffectAnim.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEffectAnim::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rEffectAnim`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParamBuffSize` | `u32` |  | The size of the parameter block, the header's `ParamBuffSize`; 0 fails the load. |
| 0x74, bit 0 | `mSeqNum` | `u32 : 24` | 24 bits | The number of sequences, 24 bits of the word. |
| 0x74, bit 24 | `mOptionFlag` | `u32 : 8` | 8 bits | A flag set when the header's `OptionFlag` is not 0, the word's top 8 bits. |
| 0x78 | `(anonymous)` | `rEffectAnim::anonymous_type` |  | A union: the parameter block, read as bytes or as its sequence index. |
| 0x78 | `mpParamBuff` | `u8*` |  | The parameter block after the header, copied whole. |
| 0x78 | `mSeqIndexArray` | `rEffectAnim::SEQ_INDEX*` |  | The same block read as its first records, one `SEQ_INDEX` per sequence. *(inferred: the union and the names)* |

### Nested types

#### `rEffectAnim::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectAnim::SEQ_INDEX`

A struct of 32 bytes (0x20); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `SeqPatTopOffset` | `u32` |  | Where the sequence's patterns start in the block. *(inferred: the name)* |
| 0x4, bit 0 | `SeqPatNum` | `u32 : 16` | 16 bits | The number of patterns (frames) in the sequence, 16 bits. |
| 0x4, bit 16 | `DefaultAnimFlag` | `u32 : 16` | 16 bits | The sequence's default animation flags, 16 bits. *(inferred: the name)* |
| 0x8 | `DefaultPatCenter` | `MtPoint` | 8 | The default centre of a pattern. *(inferred: the name)* |
| 0x10 | `ConPatBasePoint` | `MtPoint` | 8 | The corner of the first pattern on the texture, for patterns laid out in a grid. *(inferred: the name)* |
| 0x18, bit 0 | `ConPatColNum` | `u32 : 16` | 16 bits | The number of columns of that grid. *(inferred: the name)* |
| 0x18, bit 16 | `ConPatTotalNum` | `u32 : 16` | 16 bits | The number of patterns in the grid. *(inferred: the name)* |
| 0x1c, bit 0 | `ConPatSizeW` | `u32 : 16` | 16 bits | A pattern's width. *(inferred: the name)* |
| 0x1c, bit 16 | `ConPatSizeH` | `u32 : 16` | 16 bits | A pattern's height. *(inferred: the name)* |

### Enums

#### `rEffectAnim::ANIM_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ANIM_FLAG_MOVE` | 1 |  |
| `ANIM_FLAG_LOOP` | 2 |  |
| `ANIM_FLAG_REVERSE` | 4 |  |
| `ANIM_FLAG_FINISH` | 8 |  |
| `ANIM_FLAG_BASE` | 15 |  |
| `ANIM_FLAG_REVERSE_RAND` | 16 |  |
| `ANIM_FLAG_HFLIP` | 256 |  |
| `ANIM_FLAG_VFLIP` | 512 |  |
| `ANIM_FLAG_HFLIP_RAND` | 1024 |  |
| `ANIM_FLAG_VFLIP_RAND` | 2048 |  |
| `ANIM_FLAG_ROT` | 4096 |  |
| `ANIM_FLAG_NO_INP` | 8192 |  |
| `ANIM_FLAG_EXTEND` | 16144 |  |
| `ANIM_FLAG_MODEL_EXCL` | 7952 |  |
| `ANIM_FLAG_KEYFRAME` | 32768 |  |

### Readers

- `cBillboard::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cBillboardStrip::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cLightShaft::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cMassBillboard::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cModelParticle::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cModelParticle::interpolateModelTexUVOffset` (`recompilation/src/XFramework/cParticle.cpp`)
- `cParticleGeneratorBillboardStrip::drawParticleBillboardStripLoop` (`recompilation/src/XFramework/cParticleGeneratorBillboard.cpp`)
- `cParticleGeneratorLensFlare::draw` (`recompilation/src/XFramework/cParticleGeneratorLensFlare.cpp`)
- `cParticleGeneratorLightShaft::drawParticleLightShaftLoop` (`recompilation/src/XFramework/cParticleGeneratorLightShaft.cpp`)
- `cParticleNode::initParam` (`recompilation/src/XFramework/cParticleNode.cpp`)
- `cParticleNodeInfinite::initParam` (`recompilation/src/XFramework/cParticleNode.cpp`)
- `cPolygon::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cPolygonStrip::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cPolyline::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cPrimModel::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cSizeBillboard::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cTexline::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `cTrail::initAnim` (`recompilation/src/XFramework/cParticle.cpp`)
- `rEffect2D::ResourceInfo::getAnim` (`recompilation/src/XFramework/rEffect2D.cpp`)
- `rEffectList::ResourceInfo::createParticleResources` (`recompilation/src/XFramework/rEffectList.cpp`)
- `uSimpleEffect::drawParticleBillboard` (`recompilation/src/XFramework/uSimpleEffect.cpp`)
- `uSimpleEffect::drawParticleBillboardCenter` (`recompilation/src/XFramework/uSimpleEffect.cpp`)
- `uSimpleEffect::drawParticleCullingBillboard` (`recompilation/src/XFramework/uSimpleEffect.cpp`)
- `uSimpleEffect::drawParticleCullingBillboardCenter` (`recompilation/src/XFramework/uSimpleEffect.cpp`)
- `uSimpleEffect::drawParticleCullingPolygon` (`recompilation/src/XFramework/uSimpleEffect.cpp`)
- and 5 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 11,125 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-effectanim.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rEffectList](rEffectList.md) | member `ResourceInfo::mpAnim` at 0x20; created in `createParticleResources` (0x11f2fa0); 161 paths in 23 of 24 sampled files; 52,480 inner loads |
| loaded by | [rEffect2D](rEffect2D.md) | load-call in `ResourceInfo::checkCreate`; 126 paths |
| loaded by | [rEffectProvider](rEffectProvider.md), [rScheduler](../event-and-camera/rScheduler.md), [rStageInfo](../stage-and-map/rStageInfo.md) | inner resources (13,506, 318 and 529 loads) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `Human.arc` and `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/tex/cm/t_cm00_00.ean` | 2,424 | `EM/EM010100/effect/tex/cm` |
| `nativePC/rom/EM/EM018401/effect/tex/cm/t_cm09_00.ean` | 1,616 | `EM/EM018401/effect/tex/cm` |
| `Human.arc:effect\tex\cm\t_cm00_00` | 608 packed, 2,424 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/effect/tex/cm/t_cm00_00.ean.json`](/client/02030004-v2/EM/EM010100/effect/tex/cm/t_cm00_00.ean.json).
