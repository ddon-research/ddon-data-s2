---
status: reconstructed
---

# rJointOrder

Orders of joints for a character or enemy model: each record a list of joint numbers, one byte each *(inferred from the record fields `mNum`, `mpJointTable` and the class name; what each order is used for is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jnt_order` |
| Version | 3 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x4e20f443` |
| Base chain | `rJointOrder : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rJointOrder.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 243 loose files; 243 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 243 of 243 files |
| Save | derived 243 of 243 (a written derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cJointOrder` records. `rJointOrder::loadCore` (0x68fe40, a recorded body) reads the record count, destroys and frees any previous records, and constructs and reads the new ones. Each record has a variable length: `rJointOrder::loadData` (0x68fd30, an approximate body) frees any previous `mpJointTable`, reads `mNum` (`u32`), allocates and zeroes `mNum` bytes, and reads `mNum` joint numbers (`u8` each) into it. A failed allocation sets `mNum` to 0 and fails the load. Every sampled file holds 7 records (`u32` at 0x4 in 64 of 64).

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.jnt_order` (123 bytes): 7 records of `cJointOrder` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mNum` |
| --- |
| 25 |
| 22 |
| 10 |
| 11 |
| 1 |

1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON names none of the printed members: not compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 25 and 19 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.jnt_order` | 123 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015801/obj/em/em015800/params/em015800.jnt_order` | 125 | `EM/EM015801/obj/em/em015800/params` |
| `Human.arc:obj\pl\pl000000\param\etc\pl` | 296 packed, 536 unpacked | `nativePC/rom` |
