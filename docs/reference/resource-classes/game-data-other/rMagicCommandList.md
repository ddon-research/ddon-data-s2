---
status: reconstructed
---

# rMagicCommandList

The chant commands of one magic job: per spell, three lists of stick directions (angles) for the easy, normal and hard input *(inferred from the members and the file `job06/.../chantcommand.mgcc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mgcc` |
| Version | none; client build 02020005 (the file starts with the list's count) |
| DTI id | `0x5a64b2bf` |
| Base chain | `rMagicCommandList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMagicCommand.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rMagicCommandList::load` (0x6a17e0, a recorded body) reads a `u32` count, empties and reserves `mMagicCommandList` (0x70), and for each entry creates a `cMagicCommandList` and calls its `importBinary`, which fills `mMagicCommandListEasy`, `mMagicCommandListNormal` and `mMagicCommandListHard` (0x8, 0x28, 0x48), each a list of `cMagicCommand` (`mDegree`, `f32`). `rMagicCommandList::save` (0x6a1b20) writes the count and each entry's `exportBinary`.

## Sample values

`nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc` (1,900 bytes): 27 records in the extractor's `MagicCommandListTbl` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Easy` | `Hard` | `Normal` |
| --- | --- | --- |
| [1 entries] | [1 entries] | [1 entries] |
| [3 entries] | [7 entries] | [5 entries] |
| [3 entries] | [7 entries] | [5 entries] |
| [3 entries] | [7 entries] | [5 entries] |
| [3 entries] | [7 entries] | [5 entries] |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc` | 1,900 | `job06/obj/pl/pl000000/param/chantcommand` |
| `job06.arc:obj\pl\pl000000\param\chantcommand\chantcommand` | 496 packed, 1,900 unpacked | `.` |
