---
status: reconstructed
---

# rRigidBody

The rigid bodies of a breakable object: per body a joint, collision and part masks, friction, damping, mass, velocities, an inertia tensor and its collision geometries with their parameters *([inferred](../../glossary.md#inferred) from the members of `RIGID_BODY` and `GEOMETRY`; the `_br` file names suggest broken pieces, also inferred)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rbd` |
| Version | 0x77de39d8, 2011052504 (`u32` at 0x4, after the magic 0x444252, `RBD\0`) |
| [DTI](../../glossary.md#dti) id | `0x2a4f96a8` |
| [Base chain](../../glossary.md#base-chain) | `rRigidBody : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | [`recompilation/src/XFramework/rRigidBody.h`](/recompilation/src/XFramework/rRigidBody.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 83 loose files; 83 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 83 of 83 files, after translation |
| Save | own 83 of 83 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rRigidBody::load` (0x1206d40, rendered) clears the object and, when the stream is not empty, calls `loadCore` (0x1206dd0, an [approximate body](../../glossary.md#approximate-body) that the [harness](../../glossary.md#harness) verifies) with a 4,096-byte reader:

1. The `HEADER` in one block: `Magic`, `Version`, `NumLevel` (8 bits) and `NumRigidBody` (24 bits), `NumGeometry`, `ModelScale`, `NumParameter`, `StartShowBit[4]`.
2. One buffer of `NumRigidBody` `RIGID_BODY` records, `NumGeometry` `GEOMETRY` records and `NumParameter` floats, read in one block.
3. The pointers are rebuilt: each body's `Geometry` points at its run of geometries, and each geometry's `Parameter` at its run of floats.

`rRigidBody::save` (0x1206b10, rendered) and `saveCore` (0x1206b80, recorded) write the header and the buffer back.

## Data model

A rigid body file describes an object's physics: bodies attached to model joints, each with mass, friction, bounciness, damping, an inertia tensor, collision filters and one or more geometries. The names show this much; the class keeps the file's data whole and points into it, and no reader of the fields is in the export.

<!-- data-model:generated begin -->
The classes `rRigidBody` holds its data in: 4 types with 42 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rRigidBody.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rRigidBody::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rRigidBody`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rRigidBody::HEADER` | 48 | The file header: counts, the model's scale and the bodies shown at start. |
| 0xa0 | `mBuffer` | `BYTE*` |  | The file's data, kept whole: the bodies, geometries and parameters point into it *(inferred: the types)*. |
| 0xa8 | `mRigidBody` | `rRigidBody::RIGID_BODY*` |  | The rigid bodies, `NumRigidBody` of them. |

### Nested types

#### `rRigidBody::GEOMETRY`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `Type` | `s32 : 16` | 16 bits | The geometry's shape kind *(inferred: the name)*. |
| 0x0, bit 16 | `MaterialNo` | `s32 : 16` | 16 bits | Its physics material *(inferred: the name)*. |
| 0x4 | `padding` | `u32` |  | Padding. |
| 0x8 | `Parameter` | `f32*` |  | The shape's parameters, `f32` values in the file's parameter block *(inferred: the name and `NumParameter`)*. |
| 0x10 | `UseBit` | `u32` |  | Which levels or parts use it, as bits *(inferred: the name)*. |
| 0x14 | `Density` | `f32` |  | Its density, for the body's mass *(inferred: the name)*. |

#### `rRigidBody::HEADER`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  | The file's magic. |
| 0x4 | `Version` | `u32` |  | The file's version. |
| 0x8, bit 0 | `NumLevel` | `u32 : 8` | 8 bits | How many levels *(inferred: break stages, from `LevelBit`)*. |
| 0x8, bit 8 | `NumRigidBody` | `u32 : 24` | 24 bits | How many bodies. |
| 0xc | `NumGeometry` | `u32` |  | How many geometries in the file. |
| 0x10 | `ModelScale` | `MtFloat3A` | 12 | The model's scale. |
| 0x1c | `NumParameter` | `u32` |  | How many shape parameters. |
| 0x20 | `StartShowBit` | `u32[4]` |  | The parts shown at start, 128 bits *(inferred: the name)*. |

#### `rRigidBody::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rRigidBody::RIGID_BODY`

A struct of 184 bytes (0xb8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `JointNo` | `s32` |  | The model joint the body moves *(inferred: the name)*. |
| 0x4 | `StateBit` | `u32` |  | The body's state flags *(inferred: the name)*. |
| 0x8 | `CollisionID` | `u32` |  | Its collision id *(inferred: the name)*. |
| 0xc | `CollisionBit` | `u32` |  | What it collides with, as bits *(inferred: the name)*. |
| 0x10 | `PartBit` | `u32[4]` |  | The model parts it carries, 128 bits *(inferred: the name)*. |
| 0x20 | `CenterOffset` | `MtFloat3A` | 12 | Its centre of mass from the joint *(inferred: the name)*. |
| 0x2c | `Restitution` | `f32` |  | Its bounciness. |
| 0x30 | `StaticFriction` | `f32` |  | Its static friction. |
| 0x34 | `KineticFriction` | `f32` |  | Its sliding friction. |
| 0x38 | `LinearDamping` | `f32` |  | How fast it loses speed. |
| 0x3c | `AngularDamping` | `f32` |  | How fast it loses spin. |
| 0x40 | `InertiaTensor` | `MtFloat3x3` | 36 | Its inertia tensor. |
| 0x64 | `padding` | `u32` |  | Padding. |
| 0x68 | `Geometry` | `rRigidBody::GEOMETRY*` |  | Its geometries, in the file's block. |
| 0x70 | `NumGeometry` | `u32` |  | How many geometries the body has. |
| 0x74 | `Mass` | `f32` |  | Its mass. |
| 0x78 | `LinearVelocity` | `MtFloat3A` | 12 | Its velocity at start. |
| 0x84 | `MaxLinearVelocity` | `f32` |  | The fastest it may move. |
| 0x88 | `AngularVelocity` | `MtFloat3A` | 12 | Its spin at start. |
| 0x94 | `MaxAngularVelocity` | `f32` |  | The fastest it may spin. |
| 0x98 | `reserve` | `u32` |  | Reserved. |
| 0x9c | `LevelBit` | `u32` |  | The levels it is in, as bits *(inferred: the name)*. |
| 0xa0 | `PrimaryFilter` | `u32` |  | The collision filter's first word *(inferred: the name)*. |
| 0xa4 | `PrimaryAttribute` | `u32` |  | The first attribute word *(inferred: the name)*. |
| 0xa8 | `SecondaryFilter` | `u32` |  | The filter's second word *(inferred: the name)*. |
| 0xac | `SecondaryAttribute` | `u32` |  | The second attribute word *(inferred: the name)*. |
| 0xb0 | `ScrollType` | `u32` |  | How it reacts to scenery *(inferred: `Scr` as in the scenery collisions)*. |
| 0xb4 | `ScrollFilter` | `u32` |  | Which scenery it collides with *(inferred: the name)*. |

### Readers

- `cpOmCarrying::ActDrop::init` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmCarrying::ActThrow::init` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpRigidBody::setRigidBody` (`recompilation/src/DD_ONLINE/prog/cpRigidBody.cpp`)
- `uRigidBody::processSoundCallback` (`recompilation/src/XFramework/uRigidBody.cpp`)
- `uRigidBody::relocateToMotion` (`recompilation/src/XFramework/uRigidBody.cpp`)
- `uRigidBody::setRigidBodyResource` (`recompilation/src/XFramework/uRigidBody.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 83 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 42 DTI ids in 2 of 2 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | the `om/*.arc` archives |

## Layout differences

`RIGID_BODY::Geometry` and `GEOMETRY::Parameter` are pointers stored in the file: 4 bytes in the PC records, 8 in the PS4 ones. The host widens the records with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om502030/obj/om/om502030/etc/om502030_br.rbd` | 2,568 | `om/om502030/obj/om/om502030/etc` |
| `nativePC/rom/om/om513113/obj/om/om513110/etc/om513113_br.rbd` | 1,308 | `om/om513113/obj/om/om513110/etc` |
| `om/om502030.arc:obj\om\om502030\etc\om502030_br` | 1,184 packed, 2,568 unpacked | `nativePC/rom/om` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502030/obj/om/om502030/etc/om502030_br.rbd.json`](/client/02030004-v2/om/om502030/obj/om/om502030/etc/om502030_br.rbd.json).
