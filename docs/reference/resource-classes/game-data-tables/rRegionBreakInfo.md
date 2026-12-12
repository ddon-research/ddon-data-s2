---
status: partial
---

# rRegionBreakInfo

The break table of one body region: a lock-on joint, a lock-off joint and a sound joint per record *([inferred](../../glossary.md#inferred) from the members of `cRegionBreakInfo` and its holder's `mpBreakInfo`)*. It is not one of the 291 [roots](../../glossary.md#root): the game reaches it only through [rParentRegionStatusParam](rParentRegionStatusParam.md), inside its `.prs` files.

## At a glance

| | |
| --- | --- |
| Extension | `erb` (`getExt`) |
| Version | 2 (`getDataVersion`, compared by `rTbl2<T>::loadRoot`) |
| [Base chain](../../glossary.md#base-chain) | `rRegionBreakInfo : rTbl2<cRegionBreakInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rRegionBreakInfo.h`](/recompilation/src/DD_ONLINE/prog/rRegionBreakInfo.h) |

## Status

!!! warning "Partial"
    Not a root: the [census](../../glossary.md#census) measured no files of its own for it. It is documented here from [DWARF](../../glossary.md#dwarf) and the reconstruction's load only.

## Inner workings

Each `cParentRegionStatusParam` record of an [rParentRegionStatusParam](rParentRegionStatusParam.md) table holds one of these tables in `mpBreakInfo`: the record's constructor creates it, and the record's load calls its `loadRoot` on the same stream, so the table's own `u32` version and count sit inside the region's record. The [rTbl2](../../formats/rtbl2.md) table loads through the shared `rTbl2<cRegionBreakInfo>` machinery, which calls `rRegionBreakInfo::loadData` (0x6b99f0) once per record. It reads 12 bytes, three `s32`: `mLockOffJointID`, `mLockOnJointID` and `mSoundJointNo`. The first two are read in the reverse of their order in memory.

### The record

Offsets, types and sizes are [DWARF](../../glossary.md#dwarf)'s. The table lists the members in the order the file holds them, so the first two are out of offset order.

#### `cRegionBreakInfo`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0xc | `mLockOffJointID` | `s32` |  | A joint id for the lock-off state. *(inferred: the name)* |
| 0x8 | `mLockOnJointID` | `s32` |  | A joint id for the lock-on state. *(inferred: the name)* |
| 0x10 | `mSoundJointNo` | `s32` |  | The joint a sound plays at. *(inferred: the name)* |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rParentRegionStatusParam](rParentRegionStatusParam.md) | member `cParentRegionStatusParam::mpBreakInfo` @0x60, created by the record's constructor |

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
