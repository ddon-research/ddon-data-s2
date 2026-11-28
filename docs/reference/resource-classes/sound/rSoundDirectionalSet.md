---
status: partial
---

# rSoundDirectionalSet

The game's set of directional sound curves: per id a curve that gives a value from the angle to the listener, with its values at zero and at pi radians and its elements *(from the load's `List` and `DirectionalCurve` records and the fields `mZeroRadianValue`, `mPiRadianValue`; the use is inferred from the class name and the file `snd_int_di_set.sdsr`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sdsr` |
| Version | `NativeFileVersion` (`u32` at 0x4, after the magic `SDSR`); 2 in its one file |
| DTI id | `0x0315e81f` |
| Base chain | `rSoundDirectionalSet : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/XFramework/rSoundDirectionalSet.h` |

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

`rSoundDirectionalSet::load` (0x11fa990, a recorded body) reads the whole file into one block and checks `Magic` and `Version` as [rSoundCurveSet](rSoundCurveSet.md) does. The block replaces `mpRawData`; `mListNum` `List` records follow the header and `mCurveNum` `DirectionalCurve` records follow the lists. Each list's `mpCurve` and each curve's `mpElementData` offset is relocated into the block, an all-ones offset becoming null. `createIdToIndexTbl` then builds the id lookup.

`rSoundDirectionalSet::save` (0x11fb280, a recorded body) writes the header; per list `mID`, `mPadding` and a label for its curve (or -1); per curve `mElementNum`, `mZeroRadianValue`, `mPiRadianValue`, `mPadding` and a label for its elements (or -1); then the element arrays.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_common.arc` |

## Layout differences

The list and curve offsets are pointer-sized: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/cv/snd_int_di_set.sdsr` | 344 | `sound/sound_common/sound/set/cv` |
| `sound/sound_common.arc:sound\set\cv\snd_int_di_set` | 152 packed, 344 unpacked | `nativePC/rom/sound` |
