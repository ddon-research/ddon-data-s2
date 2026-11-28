---
status: partial
---

# rFullbodyIKHuman2

A full-body inverse-kinematics setup for a humanoid skeleton, used by the player model and by two-legged enemies *(inferred from the class name, the file names `human` and `em2leg` and its use by `rIKCtrl`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fbik_human2` |
| Version | `DATA_VERSION` 0, the XFS minor version (`u16` at 0x6) |
| DTI id | `0x6e931118` |
| Base chain | `rFullbodyIKHuman2 : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/XFramework/rFullbodyIKHuman2.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC files are 32-bit XFS. After the host's translation both load and round-trip through its own save.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 2 loose files; 2 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 2 of 2 files |
| Save | own 2 of 2 |
| Status | out of scope; would be whole |

## Inner workings

`rFullbodyIKHuman2::load` (0xe43ef0) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 0, `MODE_STATE`. `rFullbodyIKHuman2::save` (0xe43f70) serializes it back as version 0 with the class's DTI. Both bodies are proven.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rIKCtrl](rIKCtrl.md) | member `mFullbodyIKResPath` at 0xa0 |
| held by | [rArchive](../../formats/archive.md) | entries of `Human.arc` and `em_common.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/ik/human.fbik_human2` | 2,824 | `Human/obj/pl/pl000000/ik` |
| `nativePC/rom/em_common/obj/em/emParams/em2leg.fbik_human2` | 2,824 | `em_common/obj/em/emParams` |
| `Human.arc:obj\pl\pl000000\ik\human` | 680 packed, 2,824 unpacked | `nativePC/rom` |
