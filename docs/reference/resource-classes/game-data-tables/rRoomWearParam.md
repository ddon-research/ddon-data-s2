---
status: reconstructed
---

# rRoomWearParam

The clothes worn in the player's room: each record gives an item and a type, then seven equipment-slot values for the male (`_M`) and seven for the female (`_W`) body *(the purpose is [inferred](../../glossary.md#inferred) from the member and file names, `MyRoom/etc/npc/roomwear`; what the slot codes `AH`, `AB`, `WB`, `AA`, `AL`, `WL` and `AC` stand for is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.rwr` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cRoomWearParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x376aa0c6` |
| [Base chain](../../glossary.md#base-chain) | `rRoomWearParam : rTbl2<cRoomWearParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rRoomWearParam.h`](/recompilation/src/DD_ONLINE/prog/rRoomWearParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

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

`nativePC/rom/MyRoom/etc/npc/roomwear.rwr` (512 bytes): 14 records of `cRoomWearParam` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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

The first 8 of 16 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 210 values compared.

## Data model

What the player and [pawns](../../glossary.md#pawn) wear in the room, the bath and bed: 14 [`cRoomWearParam`](../../data-classes/game-data-tables/cRoomWearParam.md) outfits, each a room-wear item ("Arisen's Loungewear (Type 1)", "Servant's Sleepwear (Type 1)") and the equipment it shows on a male and a female body, slot by slot, as item ids. The slot codes are the item list's equipment categories (`AB` body armour, `WB` clothing top, `AL` leg armour, ...). See [My room data](../../../explanation/resources/my-room-data.md).

<!-- data-model:generated begin -->
The classes `rRoomWearParam` holds its data in, from the DWARF layout records: 2 types with 16 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rRoomWearParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cRoomWearParam`](../../data-classes/game-data-tables/cRoomWearParam.md) | 14 room outfits. | `MtObject` | 16 |
| `rRoomWearParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rRoomWearParam`

No data members.

### Nested types

#### `rRoomWearParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cRoomWearParam` | 16 | 48 | [`cRoomWearParam`](../../data-classes/game-data-tables/cRoomWearParam.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cRoomWearParam::MyDTI::newInstance` (`rRoomWearParam/rRoomWearParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rRoomWearParam/rRoomWearParam.cpp`)
- `getDataNum` (`rRoomWearParam/rRoomWearParam.cpp`)
- `load` (`rRoomWearParam/rRoomWearParam.cpp`)
- `loadCore` (`rRoomWearParam/rRoomWearParam.cpp`)
- `sMyRoom::setRoomWearResource` (`shared/sMyRoom.cpp`)
- `save` (`derived/rRoomWearParam.save.cpp`)
- `~rTbl2` (`rRoomWearParam/rRoomWearParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 14 records of `cRoomWearParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 210 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 14 | 14 | 14 | 14 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/*.rwr` | 1 | 14 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItem` | 0x8 | 14 | 13 | `0` | `16133` | `0` (2), `16122` (1), `16123` (1) |
| `mType` | 0xc | 14 | 4 | `0` | `3` | `2` (4), `3` (4), `0` (3) |
| `mAH_M` | 0x10 | 14 | 1 | `0` | `0` | `0` (14) |
| `mAB_M` | 0x12 | 14 | 10 | `0` | `12741` (Scholarly Coat) | `0` (5), `12691` (Jacket of Integrity) (1), `12741` (Scholarly Coat) (1) |
| `mWB_M` | 0x14 | 14 | 9 | `0` | `13098` | `0` (5), `988` (2), `13078` (1) |
| `mAA_M` | 0x16 | 14 | 2 | `0` | `815` | `0` (13), `815` (1) |
| `mAL_M` | 0x18 | 14 | 11 | `0` | `12948` | `0` (2), `446` (2), `465` (2) |
| `mWL_M` | 0x1a | 14 | 11 | `0` | `15524` | `0` (2), `1006` (2), `13128` (2) |
| `mAC_M` | 0x1c | 14 | 1 | `0` | `0` | `0` (14) |
| `mAH_W` | 0x1e | 14 | 1 | `0` | `0` | `0` (14) |
| `mAB_W` | 0x20 | 14 | 10 | `0` | `10421` | `0` (5), `10421` (1), `492` (1) |
| `mWB_W` | 0x22 | 14 | 12 | `0` | `13083` | `0` (3), `13083` (1), `499` (1) |
| `mAA_W` | 0x24 | 14 | 3 | `0` | `813` | `0` (12), `812` (1), `813` (1) |
| `mAL_W` | 0x26 | 14 | 7 | `0` | `9714` | `0` (7), `465` (2), `809` (1) |
| `mWL_W` | 0x28 | 14 | 7 | `0` | `8763` | `0` (4), `1005` (2), `8723` (2) |
| `mAC_W` | 0x2a | 14 | 1 | `0` | `0` | `0` (14) |

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/item_name.gmd` (`ITEM_NAME_9052`, `ITEM_NAME_9102`).

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/etc/npc/roomwear.rwr`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/roomwear.rwr` | 512 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\roomwear` | 288 packed, 512 unpacked | rom root |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).
