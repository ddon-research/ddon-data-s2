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
| Base chain | `rRigidBody : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | `recompilation/src/XFramework/rRigidBody.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 83 loose files; 83 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 83 of 83 files, after translation |
| Save | 83 of 83 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rRigidBody::load` (0x1206d40, rendered) clears the object and, when the stream is not empty, calls `loadCore` (0x1206dd0, an [approximate body](../../glossary.md#body) that the harness verifies) with a 4,096-byte reader:

1. The `HEADER` in one block: `Magic`, `Version`, `NumLevel` (8 bits) and `NumRigidBody` (24 bits), `NumGeometry`, `ModelScale`, `NumParameter`, `StartShowBit[4]`.
2. One buffer of `NumRigidBody` `RIGID_BODY` records, `NumGeometry` `GEOMETRY` records and `NumParameter` floats, read in one block.
3. The pointers are rebuilt: each body's `Geometry` points at its run of geometries, and each geometry's `Parameter` at its run of floats.

`rRigidBody::save` (0x1206b10, rendered) and `saveCore` (0x1206b80, recorded) write the header and the buffer back.

## Data model

<!-- data-model:generated begin -->
The classes `rRigidBody` holds its data in, from the DWARF layout records: 4 types with 42 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rRigidBody.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rRigidBody::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rRigidBody`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rRigidBody::HEADER` | 48 |  |
| 0xa0 | `mBuffer` | `BYTE*` |  |  |
| 0xa8 | `mRigidBody` | `rRigidBody::RIGID_BODY*` |  |  |

### Nested types

#### `rRigidBody::GEOMETRY`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Type` | `s32` |  |  |
| 0x0 | `MaterialNo` | `s32` |  |  |
| 0x4 | `padding` | `u32` |  |  |
| 0x8 | `Parameter` | `f32*` |  |  |
| 0x10 | `UseBit` | `u32` |  |  |
| 0x14 | `Density` | `f32` |  |  |

#### `rRigidBody::HEADER`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  |  |
| 0x4 | `Version` | `u32` |  |  |
| 0x8 | `NumLevel` | `u32` |  |  |
| 0x8 | `NumRigidBody` | `u32` |  |  |
| 0xc | `NumGeometry` | `u32` |  |  |
| 0x10 | `ModelScale` | `MtFloat3A` | 12 |  |
| 0x1c | `NumParameter` | `u32` |  |  |
| 0x20 | `StartShowBit` | `u32[4]` |  |  |

#### `rRigidBody::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rRigidBody::RIGID_BODY`

A struct of 184 bytes (0xb8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `JointNo` | `s32` |  |  |
| 0x4 | `StateBit` | `u32` |  |  |
| 0x8 | `CollisionID` | `u32` |  |  |
| 0xc | `CollisionBit` | `u32` |  |  |
| 0x10 | `PartBit` | `u32[4]` |  |  |
| 0x20 | `CenterOffset` | `MtFloat3A` | 12 |  |
| 0x2c | `Restitution` | `f32` |  |  |
| 0x30 | `StaticFriction` | `f32` |  |  |
| 0x34 | `KineticFriction` | `f32` |  |  |
| 0x38 | `LinearDamping` | `f32` |  |  |
| 0x3c | `AngularDamping` | `f32` |  |  |
| 0x40 | `InertiaTensor` | `MtFloat3x3` | 36 |  |
| 0x64 | `padding` | `u32` |  |  |
| 0x68 | `Geometry` | `rRigidBody::GEOMETRY*` |  |  |
| 0x70 | `NumGeometry` | `u32` |  |  |
| 0x74 | `Mass` | `f32` |  |  |
| 0x78 | `LinearVelocity` | `MtFloat3A` | 12 |  |
| 0x84 | `MaxLinearVelocity` | `f32` |  |  |
| 0x88 | `AngularVelocity` | `MtFloat3A` | 12 |  |
| 0x94 | `MaxAngularVelocity` | `f32` |  |  |
| 0x98 | `reserve` | `u32` |  |  |
| 0x9c | `LevelBit` | `u32` |  |  |
| 0xa0 | `PrimaryFilter` | `u32` |  |  |
| 0xa4 | `PrimaryAttribute` | `u32` |  |  |
| 0xa8 | `SecondaryFilter` | `u32` |  |  |
| 0xac | `SecondaryAttribute` | `u32` |  |  |
| 0xb0 | `ScrollType` | `u32` |  |  |
| 0xb4 | `ScrollFilter` | `u32` |  |  |

### Readers

No function outside these classes' own methods names them.

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
