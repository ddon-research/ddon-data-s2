---
status: reconstructed
---

# rMagicCommandWord

The command words of chanted magic: each record is a fixed array of 32 integers, one word sequence for a chant. The one file belongs to job 6 (`job06/.../chantcommand/magicword.mcw`), beside its [rMagicChantParam](rMagicChantParam.md) *(inferred from the member and file names; what each integer stands for is not traced)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mcw` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cMagicCommandWord::DATA_VERSION`) |
| DTI id | `0x5d5d3fb6` |
| Base chain | `rMagicCommandWord : rTbl2<cMagicCommandWord> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMagicCommandWord.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cMagicCommandWord>::load` (0x1a9c5a0), the default `loadCore` (0x1a9c6b0), then `rMagicCommandWord::loadData` (0x6a3920, recorded) per record, 128 bytes on disk (the one file: 15 records, 1,928 bytes): a loop of 32 `nDDOIO::readData` into `mWord.elems[i]`. `mWord` (0x8) is an `nDDOUtility::cArray<int, 32>` (the class's `unsignedArray` alias), so each element is a 4-byte `int`.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw` (1,928 bytes): 15 records of `cMagicCommandWord` (136 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

Every member (1) is a type the dump does not print, and no extractor JSON names them: no value to show.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw` | 1,928 | `job06/obj/pl/pl000000/param/chantcommand` |
| `job06.arc:obj\pl\pl000000\param\chantcommand\magicword` | 320 packed, 1,928 unpacked | `.` |
