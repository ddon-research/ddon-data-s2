---
status: partial
---

# rCnsIK

An inverse-kinematics constraint for one limb, an arm or a leg, shared by the player model and the enemies of two- and four-legged shape *(inferred from the base `rConstraint`, the file names `human_l_arm`, `em2leg_l_leg`, `em4leg_l_arm` and its use by `rIKCtrl`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ik` |
| Version | `DATA_VERSION` 4, the XFS minor version (`u16` at 0x6) |
| DTI id | `0x5a7fea62` |
| Base chain | `rCnsIK : rConstraint : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/XFramework/rCnsIK.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC files are 32-bit XFS. After the host's translation all 12 load and round-trip through its own save.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 12 loose files; 12 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 12 of 12 files |
| Save | own 12 of 12 |
| Status | out of scope; would be whole |

## Inner workings

`rCnsIK::load` (0x120d0f0) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 4, `MODE_STATE`. `rCnsIK::save` (0x120d180) serializes it back as version 4 with the class's DTI. Both bodies are proven.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rIKCtrl](rIKCtrl.md) | four `cResPath<rCnsIK>` members (the first at 0x80); 70 DTI ids in 23 of 24 sampled `.ikctrl` |
| named by | `rLanguageResIDConverter` | 12 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of `Human.arc` and `em_common.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/ik/human_l_arm.ik` | 3,146 | `Human/obj/pl/pl000000/ik` |
| `nativePC/rom/em_common/obj/em/emParams/em4leg_l_arm.ik` | 3,146 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\em2leg_l_leg` | 728 packed, 3,146 unpacked | `nativePC/rom` |
