---
status: reconstructed
---

# rCnsTinyChain

A chain constraint of a model: groups of chained nodes, the kind that swing behind a joint *(inferred from the base `rConstraint`, the members `mpChainGroup`, `mpChainNode`, `ChainGroupNum`, `ChainNodeAllNum` and the files' folder `model`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ctc` |
| Version | `DATA_VERSION` 22 (at 0x4, after the magic `CTC\0`) |
| DTI id | `0x535d969f` |
| Base chain | `rCnsTinyChain : rConstraint : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/XFramework/rCnsTinyChain.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 47 loose files; 47 archive entries |
| Load and save code | load: out of line; save: out of line, returns false |
| Load | 47 of 47 files |
| Save | own 0, derived 47 of 47 (an inverted derived save) |
| Status | whole |

## Inner workings

`rCnsTinyChain::load` (0x120fc20, a recorded body) clears the object and reads through an `MtDataReader`:

1. `mHeader`, a `Header`: `magic` must be 0x435443 (`CTC\0`) and `version` `DATA_VERSION`.
2. `rConstraint::mID`, then `mPri`.
3. `mData`, a `ChainData`, which holds the counts `ChainGroupNum` and `ChainNodeAllNum`.
4. `ChainGroupNum` `ChainGroup` records into a new `mpChainGroup` block, and `ChainNodeAllNum` `ChainNode` records into a new `mpChainNode` block, each read as raw bytes. A failed allocation clears the object and fails the load.

`rCnsTinyChain::save` (0x120fdc0) returns false; the round trip goes through an inverted derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 4 and 13 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010310/obj/em/em010310/model/em010310.ctc` | 1,068 | `EM/EM010310/obj/em/em010310/model` |
| `nativePC/rom/EM/EM015040/obj/em/em015040/model/em015040.ctc` | 604 | `EM/EM015040/obj/em/em015040/model` |
| `Human.arc:obj\pl\pl000000\model\pl000000_01` | 192 packed, 604 unpacked | `nativePC/rom` |
