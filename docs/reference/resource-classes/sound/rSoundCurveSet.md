---
status: partial
---

# rSoundCurveSet

The game's set of sound curves: lists that refer to curves, each curve a series of value pairs, used to shape volumes and effects over distance or time *(from the load's `List` and `Curve` records and the save's pairs of floats; the use is inferred from the class name and the file `sound/set/cv/snd_int_cv_set.scsr`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scsr` |
| Version | `NativeFileVersion` (`u32` at 0x4, after the magic `SCSR`); 2 in its one file |
| DTI id | `0x0ecd7df4` |
| Base chain | `rSoundCurveSet : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/XFramework/rSoundCurveSet.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC layout differs (32-bit record tables). After the host's translation it loads and round-trips through its own save.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit record tables) |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | own 1 of 1 |
| Status | out of scope; would be whole |

## Inner workings

`rSoundCurveSet::load` (0x13708b0, a recorded body) reads the whole file into one block and checks the `NATIVE_FILE_HEADER`'s `Magic` and `Version`; a mismatch frees the block and fails. The block replaces `mpRawData`, then:

1. `mpLists` follows the header: `ListNum` `List` records.
2. `mpCurveRefs` follows the lists: `CurveNum` offsets, each relocated into a `Curve*`.
3. `mpCurves` follows the references; `mCurveNum` and `mListNum` take the counts.

`rSoundCurveSet::save` (0x1370a40, a recorded body) writes the header, the lists, a label per curve reference, and per curve its `Curve` record followed by `mElementNum` pairs of `f32`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_common.arc` |

## Layout differences

The curve references are pointer-sized: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/cv/snd_int_cv_set.scsr` | 97,604 | `sound/sound_common/sound/set/cv` |
| `sound/sound_common.arc:sound\set\cv\snd_int_cv_set` | 3,936 packed, 97,604 unpacked | `nativePC/rom/sound` |
