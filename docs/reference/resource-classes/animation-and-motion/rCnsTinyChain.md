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
| [Base chain](../../glossary.md#base-chain) | `rCnsTinyChain : rConstraint : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/XFramework/rCnsTinyChain.h`](/recompilation/src/XFramework/rCnsTinyChain.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 47 loose files; 47 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line, returns false |
| Load | 47 of 47 files |
| Save | own 0,; derived 47 of 47 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCnsTinyChain::load` (0x120fc20, a [recorded body](../../glossary.md#recorded-body)) clears the object and reads through an `MtDataReader`:

1. `mHeader`, a `Header`: `magic` must be 0x435443 (`CTC\0`) and `version` `DATA_VERSION`.
2. `rConstraint::mID`, then `mPri`.
3. `mData`, a `ChainData`, which holds the counts `ChainGroupNum` and `ChainNodeAllNum`.
4. `ChainGroupNum` `ChainGroup` records into a new `mpChainGroup` block, and `ChainNodeAllNum` `ChainNode` records into a new `mpChainNode` block, each read as raw bytes. A failed allocation clears the object and fails the load.

`rCnsTinyChain::save` (0x120fdc0) returns false; the [round trip](../../glossary.md#round-trip) goes through an inverted derived save.

## Data model

A chain constraint makes parts of a model swing, as hair, cloth tails or chains do: groups of nodes, each node a joint with a radius, a mass and an angle limit, each group with its gravity, damping, spring, wind and collision settings, and the solver's step and pass counts for the whole set. The file is read as raw blocks of groups and nodes after a small header. The meanings rest on the member names.

<!-- data-model:generated begin -->
The classes `rCnsTinyChain` holds its data in: 5 types with 56 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCnsTinyChain.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rCnsTinyChain::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rCnsTinyChain`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x78 | `mHeader` | `rCnsTinyChain::Header` | 8 | The file's header, its magic and version, checked by `load`. |
| 0x80 | `mData` | `rCnsTinyChain::ChainData` | 44 | The chain set's settings and counts, a `ChainData`. |
| 0xb0 | `mpChainGroup` | `rCnsTinyChain::ChainGroup*` |  | The `ChainGroupNum` chain groups, read as one block. |
| 0xb8 | `mpChainNode` | `rCnsTinyChain::ChainNode*` |  | All the groups' `ChainNodeAllNum` nodes, read as one block; each group takes its `NodeNum` in turn. *(inferred: the names)* |

### Nested types

#### `rCnsTinyChain::ChainData`

A struct of 44 bytes (0x2c); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `ChainGroupNum` | `u32` |  | The number of chain groups, which `load` reads into `mpChainGroup`. |
| 0x4 | `ChainNodeAllNum` | `u32` |  | The number of nodes over all groups, which `load` reads into `mpChainNode`. |
| 0x8 | `Attr` | `u32` |  | Attribute bits of the whole set. *(inferred: the name)* |
| 0xc | `StepTime` | `f32` |  | The simulation's time step. *(inferred: the name)* |
| 0x10 | `GravityScaling` | `f32` |  | A scale of every group's gravity. *(inferred: the name)* |
| 0x14 | `GlobalDamping` | `f32` |  | A damping of every node's motion. *(inferred: the name)* |
| 0x18 | `GlobalTransForceCoef` | `f32` |  | How much of the model's movement passes to the chains. *(inferred: the name)* |
| 0x1c | `SpringScaling` | `f32` |  | A scale of every group's spring. *(inferred: the name)* |
| 0x20 | `WindScaling` | `f32` |  | A scale of the wind's force. *(inferred: the name)* |
| 0x24 | `(anonymous)` | `rCnsTinyChain::ChainData::anonymous_type` |  | A union: the fields after it at the same offset are two readings of the same bytes, the word or its parts. |
| 0x24 | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset are two readings of the same bytes, the word or its parts. |
| 0x24 | `SolveStrNum` | `u8` |  | The solver's passes for the stretch constraint. *(inferred: the name)* |
| 0x25 | `SolveAngNum` | `u8` |  | The passes for the angle limits. *(inferred: the name)* |
| 0x26 | `SolveMdlColNum` | `u8` |  | The passes for collision with the model. *(inferred: the name)* |
| 0x27 | `SolveSelColNum` | `u8` |  | The passes for collision of the chain with itself. *(inferred: the name)* |
| 0x24 | `calcNum0` | `u32` |  | The four pass counts as one word. |
| 0x28 | `(anonymous)` | `rCnsTinyChain::ChainData::anonymous_type` |  | A union: the fields after it at the same offset are two readings of the same bytes, the word or its parts. |
| 0x28 | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset are two readings of the same bytes, the word or its parts. |
| 0x28 | `SolveScrColNum` | `u8` |  | The passes for collision with the stage. *(inferred: the name)* |
| 0x29 | `SolveChnColNum` | `u8` |  | The passes for collision between chains. *(inferred: the name)* |
| 0x2a | `Reserved` | `u8[2]` |  | Unused. |
| 0x28 | `calcNum1` | `u32` |  | The two pass counts as one word. |

#### `rCnsTinyChain::ChainGroup`

A struct of 80 bytes (0x50); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `NodeNum` | `u32` |  | The number of nodes in the group. *(inferred: the name)* |
| 0x4 | `Attr` | `u32` |  | Attribute bits of the group. *(inferred: the name)* |
| 0x8 | `ColAttribute` | `u32` |  | The collision attribute of the group. *(inferred: the name)* |
| 0xc | `ColGroup` | `u32` |  | The collision group it collides with. *(inferred: the name)* |
| 0x10 | `ColType` | `u32` |  | The collision shape kind. *(inferred: the name)* |
| 0x20 | `Gravity` | `MtVector3` | 16 | The gravity on the group, as a vector. *(inferred: the name)* |
| 0x30 | `Damping` | `f32` |  | The group's damping. *(inferred: the name)* |
| 0x34 | `TransForceCoef` | `f32` |  | How much of the model's movement passes to the group. *(inferred: the name)* |
| 0x38 | `SpringCoef` | `f32` |  | The spring pulling the nodes back to their rest pose. *(inferred: the name)* |
| 0x3c | `WindCoef` | `f32` |  | How much the wind moves the group. *(inferred: the name)* |
| 0x40 | `LimitForce` | `f32` |  | The largest force on a node. *(inferred: the name)* |
| 0x44 | `FrictionCoef` | `f32` |  | The friction on contact. *(inferred: the name)* |
| 0x48 | `ReflectCoef` | `f32` |  | The bounce on contact. *(inferred: the name)* |

#### `rCnsTinyChain::ChainNode`

A struct of 96 bytes (0x60); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `rCnsTinyChain::ChainNode::anonymous_type` |  | A union: the fields after it at the same offset are two readings of the same bytes, the word or its parts. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset are two readings of the same bytes, the word or its parts. |
| 0x0 | `JointNo` | `u8` |  | The model's joint the node moves. *(inferred: the name)* |
| 0x1 | `Attr` | `u8` |  | Attribute bits of the node. *(inferred: the name)* |
| 0x2 | `Attach` | `u8` |  | How the node is attached to its parent. *(inferred: the name)* |
| 0x3 | `RotMode` | `u8` |  | How the joint's rotation follows the node. *(inferred: the name)* |
| 0x0 | `param0` | `u32` |  | The four bytes as one word. |
| 0x4 | `(anonymous)` | `rCnsTinyChain::ChainNode::anonymous_type` |  | A union: the fields after it at the same offset are two readings of the same bytes, the word or its parts. |
| 0x4 | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset are two readings of the same bytes, the word or its parts. |
| 0x4 | `AngleMode` | `u8` |  | How the angle limit applies. *(inferred: the name)* |
| 0x5 | `RefJntNo` | `u8` |  | A reference joint. *(inferred: the name)* |
| 0x6 | `ShapeObject` | `u8` |  | The collision shape of the node. *(inferred: the name)* |
| 0x7 | `ShapeScroll` | `u8` |  | The stage-collision shape of the node. *(inferred: the name)* |
| 0x4 | `param1` | `u32` |  | The four bytes as one word. |
| 0x8 | `R` | `f32` |  | The node's radius. *(inferred: the name)* |
| 0x10 | `AngleAxis` | `MtMatrix` | 64 | The frame the angle limit is measured in. *(inferred: the name)* |
| 0x50 | `AngleLimit` | `f32` |  | The largest angle the node may swing from its rest direction. *(inferred: the name)* |
| 0x54 | `Mass` | `f32` |  | The node's mass. *(inferred: the name)* |
| 0x58 | `ElasticCoef` | `f32` |  | The node's elasticity. *(inferred: the name)* |

#### `rCnsTinyChain::Header`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The file's magic, 0x435443 (`CTC\0`). |
| 0x4 | `version` | `u32` |  | The format version, which must be `DATA_VERSION`. |

#### `rCnsTinyChain::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpCharacterEdit::updateBody` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpTinyChain::setCnsTinyChain` (`recompilation/src/DD_ONLINE/prog/cpTinyChain.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCnsTinyChain`, which the export leaves out
- `uCnsTinyChain::setCnsTinyChainRes` (`recompilation/src/XFramework/uCnsTinyChain.cpp`)
- `uCnsTinyChain::setResource` (`recompilation/src/XFramework/uCnsTinyChain.cpp`)
- `uDDOActorModelEm::initEnemy` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelEm.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 47 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 4 and 13 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010310/obj/em/em010310/model/em010310.ctc` | 1,068 | `EM/EM010310/obj/em/em010310/model` |
| `nativePC/rom/EM/EM015040/obj/em/em015040/model/em015040.ctc` | 604 | `EM/EM015040/obj/em/em015040/model` |
| `Human.arc:obj\pl\pl000000\model\pl000000_01` | 192 packed, 604 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010310/obj/em/em010310/model/em010310.ctc.json`](/client/02030004-v2/EM/EM010310/obj/em/em010310/model/em010310.ctc.json).
