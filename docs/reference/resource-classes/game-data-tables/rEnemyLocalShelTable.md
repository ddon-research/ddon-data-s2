---
status: reconstructed
---

# rEnemyLocalShelTable

An enemy's local shells: each record names a shell number to fire, a sync-flag bound, and whether the shell is skipped when the enemy dies *(inferred from the member names; "Shel" read as shell)*. One file in the game, for `em011150`.

## At a glance

| | |
| --- | --- |
| Extension | `.esh` |
| Version | `u32` at 0x0 = 260 (`getDataVersion()`, `cEnemyLocalShelTable::DATA_VERSION`) |
| DTI id | `0x670d0cda` |
| Base chain | `rEnemyLocalShelTable : rTbl2<cEnemyLocalShelTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyLocalShelTable.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyLocalShelTable>::load` (0x1a8b220), the default `loadCore` (0x1a8b330), then `rEnemyLocalShelTable::loadData` (0x66c980) per record, 13 bytes on disk (`em011150.esh`: 1 record, 21 bytes), each field through `nDDOIO::readData`. The bool is read before the last `u32`:

| Order | Field | Type | Offset in `cEnemyLocalShelTable` |
| --- | --- | --- | --- |
| 1 | `mIdx` | `u32` | 0x8 |
| 2 | `mShellNo` | `u32` | 0xc |
| 3 | `mDieIsNoCall` | `bool`, one byte | 0x14 |
| 4 | `mSyncFlagMax32` | `u32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM011150/obj/em/em011150/params/em011150.esh` (21 bytes): 1 record of `cEnemyLocalShelTable` (24 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mIdx` | 1 |
| `mShellNo` | 22 |
| `mSyncFlagMax32` | 0 |
| `mDieIsNoCall` | true |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011150/obj/em/em011150/params/em011150.esh` | 21 | `EM/EM011150/obj/em/em011150/params` |
| `EM/EM011150.arc:obj\em\em011150\params\em011150` | 24 packed, 21 unpacked | `EM` |
