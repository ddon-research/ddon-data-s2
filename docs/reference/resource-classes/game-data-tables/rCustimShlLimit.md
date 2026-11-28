---
status: reconstructed
---

# rCustimShlLimit

Custom limits on shells (`shl`: projectiles and spawned attack objects): per limit id, the maximum number alive, the limit type and what happens to the excess (`mKillType`) *(inferred from the member names; the class name's spelling "Custim" is the binary's)*.

## At a glance

| | |
| --- | --- |
| Extension | `.csl` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCustomShlLimit::DATA_VERSION`) |
| DTI id | `0x65b7b85b` |
| Base chain | `rCustimShlLimit : rTbl2<cCustomShlLimit> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rShlLimit.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCustomShlLimit>::load` (0x1aa5be0), the default `loadCore` (0x1aa5cf0), then `rCustimShlLimit::loadData` (0x6bb750) per record, 16 bytes on disk (the sample: 2 records, 40 bytes):

| Field | Type | Offset in `cCustomShlLimit` |
| --- | --- | --- |
| `mLimitId` | `s32` | 0x8 |
| `mShlMaxNum` | `u32` | 0xc |
| `mLimitType` | `u32` | 0x10 |
| `mKillType` | `u32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The header also declares rShlLimit (`.slm`).

## Sample values

`nativePC/rom/game_common/param/shl_limit.csl` (40 bytes): 2 records of `cCustomShlLimit` (24 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mLimitId` | `mShlMaxNum` | `mLimitType` | `mKillType` |
| --- | --- | --- | --- |
| 0 | 4 | 1 | 1 |
| 0 | 12 | 0 | 1 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/shl_limit.csl` | 40 | `game_common/param` |
| `game_common.arc:param\shl_limit` | 32 packed, 40 unpacked | rom root |
