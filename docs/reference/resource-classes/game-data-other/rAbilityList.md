---
status: partial
---

# rAbilityList

What each ability does: per ability a list of parameters, each a parameter type, a correction type and a value per level *(inferred from the members and the file name `abilityinfo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.abl` |
| Version | 8 (`DATA_VERSION`): `u32` at 0x4 after the magic `abl0` (0x306c6261); 8 in the one file |
| DTI id | `0x46eafaf7` |
| Base chain | `rAbilityList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAbilityList.h` |

## Status

!!! warning "Partial"
    Out of the census's scope: the PC file declares 32-bit buffer sizes. The host translates it at staging (`pc32`), and then it loads and round-trips through the class's own save, so the class would be whole.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit declared sizes) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | out of scope (differs: 32-bit declared sizes); would be whole |

## Inner workings

`rAbilityList::load` (0x63c9a0, a recorded body) reads the magic and the version (either wrong returns false) and empties `mDataList` (0x70). It then reads the size of the buffer all the records need; 0 means an empty list. Otherwise it allocates that buffer (8-byte aligned), reads the ability count, carves that many `cAbilityData` out of the buffer and loads each with `cAbilityData::load(r, buffer)`, which carves its own arrays from the same buffer: `mParamArray` of `cAbilityParam` (`mParamType`, `mCorrectType`, and `mParamDataArray` of `cParamData`: `mLv`, `mParam`).

`rAbilityList::save` (0x63cd00) writes the magic and version, the buffer size summed from each record's `getAllocateSize()`, the count and each record's `save`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry, loaded by the harness |

## Layout differences

The declared buffer size is the PC's: its records hold 32-bit pointers, so the PS4 needs a larger buffer. The host rewrites the size at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)) *(inferred from the census's verdict, 32-bit declared sizes)*.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl000000/param/etc/abilityinfo.abl` | 37,220 | `base/obj/pl/pl000000/param/etc` |
| `base.arc:obj\pl\pl000000\param\etc\abilityinfo` | 3,336 packed, 37,220 unpacked | `.` |
