---
status: reconstructed
---

# rObjCollision

The hit collision of a character or object: three tables in one file, the collision index ([rCollIndex](rCollIndex.md)), the collision nodes ([rCollNode](rCollNode.md)) and the attack parameters *([inferred](../../glossary.md#inferred) from the members `mpCollIndex`, `mpCollNode`, `mpAttackParam`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.col` |
| Version | `DATA_VERSION` 110 (`u16` at 0x4, after the magic `mMagic`, 0x4C4F43, `COL\0`) |
| [DTI](../../glossary.md#dti) id | `0x199c56c0` |
| [Base chain](../../glossary.md#base-chain) | `rObjCollision : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rObjCollision.h`](/recompilation/src/DD_ONLINE/prog/rObjCollision.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1,383 loose files; 1,383 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1,383 of 1,383 files |
| Save | derived 1,383 of 1,383 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rObjCollision::load` (0x6b0f20, a [recorded body](../../glossary.md#recorded-body)) releases any old tables, creates a new [rCollIndex](../collision-and-physics/rCollIndex.md), [rCollNode](../collision-and-physics/rCollNode.md) and [rAttackParam](../game-data-tables/rAttackParam.md), and reads:

1. `u32` magic, `u16` version and a `u16` that is not used.
2. When magic and version match: `mpCollIndex->loadRoot`, `mpCollNode->loadRoot`, then `mpAttackParam->loadRoot`, one [rTbl2](../../formats/rtbl2.md) table after another in the same stream.

`rObjCollision::save` (0x6b1230, rendered) writes only the magic, version 110 and a zero `u16`, not the tables, so the [census](../../glossary.md#census) round-trips the files through a derived save.

## Data model

An object collision bundles an object's collision index, collision nodes and attack parameters. The code that reads it is listed under *Readers* below: the object components' collision setup and the collision system's registration among others; `cpObjCollisionBase::setResource` keeps one resource in each of its 16 places and registers it with `sObjCollision`. What each field does beyond its name and type was not read for this page.

<!-- data-model:generated begin -->
The classes `rObjCollision` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rObjCollision.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rObjCollision::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rObjCollision`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpCollIndex` | `rCollIndex*` |  | The object's collision index (`rCollIndex`) *(inferred: the type)*. |
| 0x78 | `mpCollNode` | `rCollNode*` |  | Its collision nodes (`rCollNode`) *(inferred: the type)*. |
| 0x80 | `mpAttackParam` | `rAttackParam*` |  | Its attack parameters (`rAttackParam`): what its hit shapes do *(inferred: the type)*. |

### Nested types

#### `rObjCollision::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Other resources it names

- [`rAttackParam`](../game-data-tables/rAttackParam.md)
- [`rCollIndex`](rCollIndex.md)
- [`rCollNode`](rCollNode.md)

### Readers

- `cOmComponent::eraseObjCollision` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmComponent::initObjCollision` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmComponent::kill` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cpJobBase::setCollision` (`recompilation/src/DD_ONLINE/prog/cpJobBase.cpp`)
- `cpObjCollisionBase::callbackSequenceRelease` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cpObjCollisionBase::callbackSequenceTrigger` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cpObjCollisionBase::createNode` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cpObjCollisionBase::createNodeCore` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cpObjCollisionBase::createNodeFromIndex` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cpObjCollisionBase::killNode` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cpObjCollisionBase::setResource` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cpOmDoor::setTouchCol` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `sObjCollision::registResFromObjCol` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::releaseResFromObjCol` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sOmManager::loadCommonRes` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rObjCollision`, which the export leaves out
- `uAimCheck::initAim` (`recompilation/src/DD_ONLINE/prog/uAimCheck.cpp`)
- `uDDOModel::registShlParamList` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::resetCstmCollision` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::setCustomSkillData` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)
- `uShlArrow::after` (`recompilation/src/DD_ONLINE/prog/uShlArrow.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1,383 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-objcollision.mmd"
```

Green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| holds | [rCollIndex](rCollIndex.md) | member `mpCollIndex` @0x70 |
| holds | [rCollNode](rCollNode.md) | member `mpCollNode` @0x78 |
| holds | [rAttackParam](../game-data-tables/rAttackParam.md) | member `mpAttackParam` @0x80 |
| named by | [rShlParamList](../game-data-other/rShlParamList.md) | 166 paths in 24 of 24 sampled files |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 150 DTI ids in 2 of 2 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `Human.arc`, `game_common.arc`, the `EM/*.arc` and `SHL/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/collision/em010100.col` | 2,053 | `EM/EM010100/obj/em/em010100/collision` |
| `nativePC/rom/SHL/SHL_job10_GR4/obj/pl/pl000000/collision/job10/cs03/cs03.col` | 6,643 | `SHL/SHL_job10_GR4/obj/pl/pl000000/collision/job10/cs03` |
| `game_common.arc:obj\pl\pl000000\collision\hm_common` | 2,888 packed, 66,342 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/collision/em010100.col.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/collision/em010100.col.json).
