---
status: partial
---

# rDDOModelMontage

How a piece of equipment is assembled on a character model: its parts, the montages that show or hide them, colours, hidden parts, sound effects, body and expression settings *(inferred from the header's tables `parts`, `montage`, `color`, `hide`, `se`, `body`, `expression`)*. Every armour and many weapons have one; 2,038 files.

## At a glance

| | |
| --- | --- |
| Extension | `.dmt` |
| Version | `DATA_VERSION` 10 (at 0x4, after the magic 0x544d44, `DMT\0`) |
| DTI id | `0x2de19f3e` |
| Base chain | `rDDOModelMontage : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rDDOModelMontage.h` |

## Status

!!! warning "Partial"
    Out of the census's scope only because its PC files hold 32-bit offsets. After the host translates them (`pc32`), every file loads and round-trips.

| | |
| --- | --- |
| In scope | no: the PC layout differs (32-bit montage offsets) |
| Files | 2,038 loose files; 2,038 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 2,038 of 2,038 files, after translation |
| Save | 2,038 of 2,038 round-trip through a derived save |
| Status | out of scope; would be whole |

## Inner workings

`rDDOModelMontage::load` (0x65edb0, a recorded body) reads the whole file into one buffer, `mpHeader`, checks the magic and the version, and turns every stored offset into a pointer by adding the buffer's address:

1. The header's table offsets: `parts`, `mindex`, `montage`, `color`, `hide`, `se`, `body`, `expression`.
2. Each of the `montage_max` entries of `mindex` that is not zero, and the offsets inside the tables.

A `PARTS` record holds `no`, `type` (`u16`), `group` and `flg` (`u32`). The game cannot write these files; the derived save is written by hand.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | `rWeaponResTable` | 566 DTI ids in 2 of 2 files |
| named by | `rScheduler` | 4 paths in 1 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `character_edit.arc`, `equip_preset_*.arc`, the `armor/*.arc` and `event/*.arc` archives |

## Layout differences

The offsets in the file are pointer-sized slots: 4 bytes in the PC files, 8 in the PS4 layout. The host widens them with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/armor/aa200000_00/obj/aa/aa200000/model/aa200000_00.dmt` | 6,341 | `armor/aa200000_00/obj/aa/aa200000/model` |
| `nativePC/rom/armor/al230008_01/obj/al/al230008/model/al230008_01.dmt` | 3,365 | `armor/al230008_01/obj/al/al230008/model` |
| `character_edit.arc:obj\al\al230033\model\al230033_01` | 616 packed, 4,199 unpacked | `nativePC/rom` |
