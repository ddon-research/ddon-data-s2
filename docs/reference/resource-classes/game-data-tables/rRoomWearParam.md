---
status: reconstructed
---

# rRoomWearParam

The clothes worn in the player's room: each record gives an item and a type, then seven equipment-slot values for the male (`_M`) and seven for the female (`_W`) body *(the purpose is inferred from the member and file names, `MyRoom/etc/npc/roomwear`; what the slot codes `AH`, `AB`, `WB`, `AA`, `AL`, `WL` and `AC` stand for is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rwr` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cRoomWearParam::DATA_VERSION`) |
| DTI id | `0x376aa0c6` |
| Base chain | `rRoomWearParam : rTbl2<cRoomWearParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rRoomWearParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cRoomWearParam>::load` (0x1aa4e60), the default `loadCore` (0x1aa4f70), then `rRoomWearParam::loadData` (0x6bac90) per record, which reads each field with `nDDOIO::readData` at its DWARF width in member order, 36 bytes on disk (`roomwear.rwr`: 14 records, 512 bytes):

| Field | Type | Offset in `cRoomWearParam` |
| --- | --- | --- |
| `mItem` | `u32` | 0x8 |
| `mType` | `u32` | 0xc |
| `mAH_M`, `mAB_M`, `mWB_M`, `mAA_M`, `mAL_M`, `mWL_M`, `mAC_M` | `u16` | 0x10 to 0x1c |
| `mAH_W`, `mAB_W`, `mWB_W`, `mAA_W`, `mAL_W`, `mWL_W`, `mAC_W` | `u16` | 0x1e to 0x2a |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/etc/npc/roomwear.rwr` (512 bytes): 14 records of `cRoomWearParam` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mItem` | 0 | 0 | 16122 | 16124 | 16128 |
| `mType` | 2 | 3 | 0 | 0 | 2 |
| `mAH_M` | 0 | 0 | 0 | 0 | 0 |
| `mAB_M` | 0 | 0 | 656 | 12741 | 0 |
| `mWB_M` | 9819 | 499 | 13078 | 8643 | 0 |
| `mAA_M` | 0 | 0 | 0 | 0 | 0 |
| `mAL_M` | 0 | 963 | 446 | 479 | 785 |
| `mWL_M` | 0 | 0 | 13128 | 1006 | 15524 |

The first 8 of 16 members. ddon-extractor's JSON agrees on all 210 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/roomwear.rwr` | 512 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\roomwear` | 288 packed, 512 unpacked | rom root |
