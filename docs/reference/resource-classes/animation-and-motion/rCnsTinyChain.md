---
status: reconstructed
---

# rCnsTinyChain

A chain constraint of a model: groups of chained nodes, the kind that swing behind a joint *([inferred](../../glossary.md#inferred) from the base `rConstraint`, the members `mpChainGroup`, `mpChainNode`, `ChainGroupNum`, `ChainNodeAllNum` and the files' folder `model`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ctc` |
| Version | `DATA_VERSION` 22 (at 0x4, after the magic `CTC\0`) |
| [DTI](../../glossary.md#dti) id | `0x535d969f` |
| Base chain | `rCnsTinyChain : rConstraint : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/XFramework/rCnsTinyChain.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 47 loose files; 47 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line, returns false |
| Load | 47 of 47 files |
| Save | own 0, derived 47 of 47 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCnsTinyChain::load` (0x120fc20, a [recorded body](../../glossary.md#body)) clears the object and reads through an `MtDataReader`:

1. `mHeader`, a `Header`: `magic` must be 0x435443 (`CTC\0`) and `version` `DATA_VERSION`.
2. `rConstraint::mID`, then `mPri`.
3. `mData`, a `ChainData`, which holds the counts `ChainGroupNum` and `ChainNodeAllNum`.
4. `ChainGroupNum` `ChainGroup` records into a new `mpChainGroup` block, and `ChainNodeAllNum` `ChainNode` records into a new `mpChainNode` block, each read as raw bytes. A failed allocation clears the object and fails the load.

`rCnsTinyChain::save` (0x120fdc0) returns false; the round trip goes through an inverted derived save.

## Data model

<!-- data-model:generated begin -->
The classes `rCnsTinyChain` holds its data in, from the DWARF layout records: 5 types with 56 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rCnsTinyChain.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rCnsTinyChain::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rCnsTinyChain`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x78 | `mHeader` | `rCnsTinyChain::Header` | 8 |  |
| 0x80 | `mData` | `rCnsTinyChain::ChainData` | 44 |  |
| 0xb0 | `mpChainGroup` | `rCnsTinyChain::ChainGroup*` |  |  |
| 0xb8 | `mpChainNode` | `rCnsTinyChain::ChainNode*` |  |  |

### Nested types

#### `rCnsTinyChain::ChainData`

A struct of 44 bytes (0x2c); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `ChainGroupNum` | `u32` |  |  |
| 0x4 | `ChainNodeAllNum` | `u32` |  |  |
| 0x8 | `Attr` | `u32` |  |  |
| 0xc | `StepTime` | `f32` |  |  |
| 0x10 | `GravityScaling` | `f32` |  |  |
| 0x14 | `GlobalDamping` | `f32` |  |  |
| 0x18 | `GlobalTransForceCoef` | `f32` |  |  |
| 0x1c | `SpringScaling` | `f32` |  |  |
| 0x20 | `WindScaling` | `f32` |  |  |
| 0x24 | `(anonymous)` | `rCnsTinyChain::ChainData::anonymous_type` |  |  |
| 0x24 | `(anonymous)` | `anonymous_type` |  |  |
| 0x24 | `SolveStrNum` | `u8` |  |  |
| 0x25 | `SolveAngNum` | `u8` |  |  |
| 0x26 | `SolveMdlColNum` | `u8` |  |  |
| 0x27 | `SolveSelColNum` | `u8` |  |  |
| 0x24 | `calcNum0` | `u32` |  |  |
| 0x28 | `(anonymous)` | `rCnsTinyChain::ChainData::anonymous_type` |  |  |
| 0x28 | `(anonymous)` | `anonymous_type` |  |  |
| 0x28 | `SolveScrColNum` | `u8` |  |  |
| 0x29 | `SolveChnColNum` | `u8` |  |  |
| 0x2a | `Reserved` | `u8[2]` |  |  |
| 0x28 | `calcNum1` | `u32` |  |  |

#### `rCnsTinyChain::ChainGroup`

A struct of 80 bytes (0x50); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `NodeNum` | `u32` |  |  |
| 0x4 | `Attr` | `u32` |  |  |
| 0x8 | `ColAttribute` | `u32` |  |  |
| 0xc | `ColGroup` | `u32` |  |  |
| 0x10 | `ColType` | `u32` |  |  |
| 0x20 | `Gravity` | `MtVector3` | 16 |  |
| 0x30 | `Damping` | `f32` |  |  |
| 0x34 | `TransForceCoef` | `f32` |  |  |
| 0x38 | `SpringCoef` | `f32` |  |  |
| 0x3c | `WindCoef` | `f32` |  |  |
| 0x40 | `LimitForce` | `f32` |  |  |
| 0x44 | `FrictionCoef` | `f32` |  |  |
| 0x48 | `ReflectCoef` | `f32` |  |  |

#### `rCnsTinyChain::ChainNode`

A struct of 96 bytes (0x60); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `rCnsTinyChain::ChainNode::anonymous_type` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `JointNo` | `u8` |  |  |
| 0x1 | `Attr` | `u8` |  |  |
| 0x2 | `Attach` | `u8` |  |  |
| 0x3 | `RotMode` | `u8` |  |  |
| 0x0 | `param0` | `u32` |  |  |
| 0x4 | `(anonymous)` | `rCnsTinyChain::ChainNode::anonymous_type` |  |  |
| 0x4 | `(anonymous)` | `anonymous_type` |  |  |
| 0x4 | `AngleMode` | `u8` |  |  |
| 0x5 | `RefJntNo` | `u8` |  |  |
| 0x6 | `ShapeObject` | `u8` |  |  |
| 0x7 | `ShapeScroll` | `u8` |  |  |
| 0x4 | `param1` | `u32` |  |  |
| 0x8 | `R` | `f32` |  |  |
| 0x10 | `AngleAxis` | `MtMatrix` | 64 |  |
| 0x50 | `AngleLimit` | `f32` |  |  |
| 0x54 | `Mass` | `f32` |  |  |
| 0x58 | `ElasticCoef` | `f32` |  |  |

#### `rCnsTinyChain::Header`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  |  |
| 0x4 | `version` | `u32` |  |  |

#### `rCnsTinyChain::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpTinyChain::setCnsTinyChain` (`shared/cpTinyChain.cpp`)
- `save` (`derived/rCnsTinyChain.save.cpp`)
- `uCnsTinyChain::setCnsTinyChainRes` (`shared/uCnsTinyChain.cpp`)
- `uCnsTinyChain::setResource` (`shared/uCnsTinyChain.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 4 and 13 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010310/obj/em/em010310/model/em010310.ctc` | 1,068 | `EM/EM010310/obj/em/em010310/model` |
| `nativePC/rom/EM/EM015040/obj/em/em015040/model/em015040.ctc` | 604 | `EM/EM015040/obj/em/em015040/model` |
| `Human.arc:obj\pl\pl000000\model\pl000000_01` | 192 packed, 604 unpacked | `nativePC/rom` |
