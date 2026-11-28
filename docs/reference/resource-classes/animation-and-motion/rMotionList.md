---
status: partial
---

# rMotionList

A set of animations (motions) for a character, enemy, object or cut scene: per motion its curve parameters, sequence pages and key frames *(from the load's `nMotion::MOTION_INFO`, `MOTION_PARAM`, `SEQUENCE_INFO` and `KEYFRAME_INFO` records; the uses are inferred from the files' folders `motion` and `event/.../list/motion`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lmt` |
| Version | `DATA_VERSION` 67 (`u16` at 0x4, after the magic `LMT\0`) |
| DTI id | `0x76820d81` |
| Base chain | `rMotionList : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/XFramework/rMotionList.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC layout differs (32-bit motion offsets). The host translates every file, and all 1,818 then load and round-trip.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit motion offsets) |
| Files | 1,818 loose files; 1,818 archive entries, each with a loose twin |
| Load and save code | load: out of line; save: out of line, returns false |
| Load | 1,818 of 1,818 files |
| Save | own 0, derived 1,818 of 1,818 (a written derived save) |
| Status | out of scope; would be whole |

## Inner workings

`rMotionList::load` (0x11d8af0, a recorded body) clears the object, reads the whole stream into one block and relocates it:

1. An empty stream fails. The block becomes `mpHdr`, a `MOTION_LIST_HDR`; `magic` must be 0x544d4c (`LMT\0`) and `version` `DATA_VERSION`.
2. For each of `motion_num` slots, a non-null `pmotion[i]` offset becomes a pointer to an `nMotion::MOTION_INFO`, and its `param` offset a pointer to its `MOTION_PARAM` array.
3. Unless the motion shares its parameters (`duplicate & D_MOTION`), each of `param_num` parameters has `pparam` relocated, and `pparamex` too for every type other than `T_UNKNOWN`, `T_VECTOR3_CONST`, `T_QUATERNION3_CONST`, `T_LINEARKEY`, `T_POLAR3KEY`, `T_VECTOR3` and `T_QUATERNION4`.
4. `seq_info` is relocated, and unless `D_SEQUENCE` each of the `MAX_SEQPAGE` pages' `seq` arrays.
5. With `kf_num` key frames, `kf_info` is relocated, and unless `D_KEYFRAME` each key frame's `key`.

`rMotionList::save` (0x11d8ce0) returns false; the round trip goes through a derived save that writes the block back with every pointer turned into its offset.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (429 loads); 26 paths and 10 DTI ids in its files |
| named by | `rOmParam` | 56 DTI ids in 2 of 2 `.omp` |
| named by | `rArchiveListArray`, `rLanguageResIDConverter` | 135 and 296 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc`, `MyRoom.arc` and the enemies' and events' `.arc` |

## Layout differences

The offsets in the PC file are 4 bytes; the PS4 relocates 8-byte `size_t` slots. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt` | 55,324 | `EM/EM010100/obj/em/em010100/motion/em010100_at` |
| `nativePC/rom/event/st0120/st0120ev000/event/st0120/ev000/list/motion/npc0013_000.lmt` | 80,724 | `event/st0120/st0120ev000/event/st0120/ev000/list/motion` |
| `Human.arc:obj\pl\pl000000\motion\m0000\m0000_co\m0000_co` | 436,328 packed, 581,036 unpacked | `nativePC/rom` |
