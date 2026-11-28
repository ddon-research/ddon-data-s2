---
status: partial
---

# rRigidBody

The rigid bodies of a breakable object: per body a joint, collision and part masks, friction, damping, mass, velocities, an inertia tensor and its collision geometries with their parameters *(inferred from the members of `RIGID_BODY` and `GEOMETRY`; the `_br` file names suggest broken pieces, also inferred)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rbd` |
| Version | 0x77de39d8, 2011052504 (`u32` at 0x4, after the magic 0x444252, `RBD\0`) |
| DTI id | `0x2a4f96a8` |
| Base chain | `rRigidBody : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | `recompilation/src/XFramework/rRigidBody.h` |

## Status

!!! warning "Partial"
    Out of the census's scope only because its PC files hold 32-bit record tables. After the host translates them (`pc32`), every file loads and round-trips.

| | |
| --- | --- |
| In scope | no: the PC layout differs (32-bit record tables) |
| Files | 83 loose files; 83 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 83 of 83 files, after translation |
| Save | 83 of 83 round-trip through its own save |
| Status | out of scope; would be whole |

## Inner workings

`rRigidBody::load` (0x1206d40, rendered) clears the object and, when the stream is not empty, calls `loadCore` (0x1206dd0, an approximate body that the harness verifies) with a 4,096-byte reader:

1. The `HEADER` in one block: `Magic`, `Version`, `NumLevel` (8 bits) and `NumRigidBody` (24 bits), `NumGeometry`, `ModelScale`, `NumParameter`, `StartShowBit[4]`.
2. One buffer of `NumRigidBody` `RIGID_BODY` records, `NumGeometry` `GEOMETRY` records and `NumParameter` floats, read in one block.
3. The pointers are rebuilt: each body's `Geometry` points at its run of geometries, and each geometry's `Parameter` at its run of floats.

`rRigidBody::save` (0x1206b10, rendered) and `saveCore` (0x1206b80, recorded) write the header and the buffer back.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | `rOmParam` | 42 DTI ids in 2 of 2 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | the `om/*.arc` archives |

## Layout differences

`RIGID_BODY::Geometry` and `GEOMETRY::Parameter` are pointers stored in the file: 4 bytes in the PC records, 8 in the PS4 ones. The host widens the records with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om502030/obj/om/om502030/etc/om502030_br.rbd` | 2,568 | `om/om502030/obj/om/om502030/etc` |
| `nativePC/rom/om/om513113/obj/om/om513110/etc/om513113_br.rbd` | 1,308 | `om/om513113/obj/om/om513110/etc` |
| `om/om502030.arc:obj\om\om502030\etc\om502030_br` | 1,184 packed, 2,568 unpacked | `nativePC/rom/om` |
