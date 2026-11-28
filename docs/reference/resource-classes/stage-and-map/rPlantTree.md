---
status: partial
---

# rPlantTree

Where a field stage places its trees: per tree object id, a list of points with position, angle and scale *(inferred from the members `mOmId` and `Tree::Point`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.plt` |
| Version | `DATA_VERSION` 2 (`u32` at 0x4, after the magic `plt\0`) |
| DTI id | `0x3efa7724` |
| Base chain | `rPlantTree : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPlantTree.h` |

## Status

!!! warning "Partial"
    Out of the census's scope only because its PC files declare 32-bit sizes. After the host translates them (`pc32`), every file loads and round-trips.

| | |
| --- | --- |
| In scope | no: the PC layout differs (32-bit declared sizes) |
| Files | 34 loose files; 34 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 34 of 34 files, after translation |
| Save | 34 of 34 round-trip through its own save |
| Status | out of scope; would be whole |

## Inner workings

`rPlantTree::load` (0x6cb910, a harness-verified body) reads through an `MtDataReader`:

1. `u32` magic, 0x746c70 (`plt\0`).
2. `u32` version, 2.
3. `u32` tree count and `u32` size: the bytes of one buffer that holds every `Tree` and every `Tree::Point`.
4. Per tree: `mOmId`, a `u32` point count, then per point `mPosition`, `mAngle` and `mScale` (three floats each).

`rPlantTree::save` (0x6cbc80, a recorded body) writes the same, computing the size as trees × `sizeof(Tree)` plus points × `sizeof(Tree::Point)`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rStageJoint](rStageJoint.md) | 28 paths in 3 of 8 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/st0100/*.arc` archives |

## Layout differences

The size at 0x0c is the PS4's buffer size, built from the PS4 sizes of `Tree` and `Tree::Point`; the PC files hold the PC's 32-bit sizes. The host recomputes it for the PS4 (`pc32`) when it stages the files ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100_00/scr/st0100/etc/st0100_ma000.plt` | 120,580 | `stage/st0100/st0100_00/scr/st0100/etc` |
| `nativePC/rom/stage/st0100/st0100_22/scr/st0100/etc/st0100_ja011.plt` | 5,172 | `stage/st0100/st0100_22/scr/st0100/etc` |
| `stage/st0100/st0100_00.arc:scr\st0100\etc\st0100_ma000` | 55,736 packed, 120,580 unpacked | `nativePC/rom/stage/st0100` |
