---
status: reconstructed
---

# rEnemyLocalEst

An enemy's local event settings: each record ties a status and a bit number to a control (type, index and bit command), with flags for checking the bit, playing always and switching off at set-up *(inferred from the member names; "Est" is not expanded in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ele` |
| Version | `u32` at 0x0 = 259 (`getDataVersion()`, `cEnemyLocalEstTable::DATA_VERSION`) |
| DTI id | `0x603bfc6d` |
| Base chain | `rEnemyLocalEst : rTbl2<cEnemyLocalEstTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyLocalEst.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 224 loose files; 224 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 224 of 224 files (all-roots run t649) |
| Save | own 0; derived 224 of 224 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyLocalEstTable>::load` (0x1a8ad30), the default `loadCore` (0x1a8ae40), then `rEnemyLocalEst::loadData` (0x66c220) per record, 27 bytes on disk (`em010100.ele`: 4 records, 116 bytes; `em011122.ele`: 3 records, 89 bytes). The read order differs from the member order; `mSetUpOff` comes last:

| Order | Field | Type | Offset in `cEnemyLocalEstTable` |
| --- | --- | --- | --- |
| 1 | `mIdx` | `u32` | 0x8 |
| 2 | `mBitNo` | `u32` | 0x14 |
| 3 | `mStatus` | `u32` | 0x10 |
| 4 | `mCheckBit` | `bool`, one byte | 0x18 |
| 5 | `mPlayAlways` | `bool`, from `readU8() != 0` | 0x19 |
| 6 | `mControlType` | `u32` | 0x1c |
| 7 | `mControlIndex` | `u32` | 0x20 |
| 8 | `mBitContrlCommand` | `u32` | 0x24 |
| 9 | `mSetUpOff` | `bool`, one byte | 0xc |

All but `mPlayAlways` go through `nDDOIO::readData`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.ele` (116 bytes): 4 records of `cEnemyLocalEstTable` (40 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 |
| --- | --- | --- | --- | --- |
| `mIdx` | 1 | 2 | 3 | 1 |
| `mSetUpOff` | false | false | false | false |
| `mStatus` | 6 | 6 | 6 | 9 |
| `mBitNo` | 0 | 1 | 2 | 0 |
| `mCheckBit` | true | true | true | true |
| `mPlayAlways` | true | true | true | true |
| `mControlType` | 4 | 4 | 4 | 23 |
| `mControlIndex` | 1 | 2 | 3 | 0 |

The first 8 of 9 members. ddon-extractor's JSON agrees on all 36 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 224 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 24 hits in 11 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 130 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.ele` | 116 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM011122/obj/em/em011122/params/em011122.ele` | 89 | `EM/EM011122/obj/em/em011122/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 56 packed, 116 unpacked | `EM` |
