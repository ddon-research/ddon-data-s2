---
status: reconstructed
---

# rShlLimit

Limits on shells (`shl`: projectiles and spawned attack objects): each record gives the maximum number alive, a limit type and the id of a custom limit in [rCustimShlLimit](rCustimShlLimit.md) *(the purpose is inferred from the member names and the sibling class)*.

## At a glance

| | |
| --- | --- |
| Extension | `.slm` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cShlLimit::DATA_VERSION`) |
| DTI id | `0x231009fd` |
| Base chain | `rShlLimit : rTbl2<cShlLimit> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rShlLimit.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cShlLimit>::load` (0x1aa5860), the default `loadCore` (0x1aa5970), then `rShlLimit::loadData` (0x6bb710) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 12 bytes on disk (`shl_limit.slm`: 34 records, 416 bytes):

| Field | Type | Offset in `cShlLimit` |
| --- | --- | --- |
| `mShlMaxNum` | `u32` | 0x8 |
| `mLimitType` | `u32` | 0xc |
| `mCustomShlLimitId` | `s32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/shl_limit.slm` (416 bytes): 34 records of `cShlLimit` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mShlMaxNum` | `mLimitType` | `mCustomShlLimitId` |
| --- | --- | --- |
| 3 | 1 | -1 |
| 2 | 1 | -1 |
| 10 | 0 | -1 |
| 12 | 1 | -1 |
| 4 | 1 | -1 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/shl_limit.slm` | 416 | `game_common/param` |
| `game_common.arc:param\shl_limit` | 64 packed, 416 unpacked | rom root |
