---
status: partial
---

# rDDOModelMontageEm

The enemy form of [rDDOModelMontage](rDDOModelMontage.md): which parts of an enemy model a montage shows, and their colours (specular and albedo) *(inferred from the header's tables `parts`, `montage`, `cindex` and the colour record's members)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dme` |
| Version | `DATA_VERSION` 2 (at 0x4, after the magic 0x454d44, `DME\0`) |
| DTI id | `0x1f789eec` |
| Base chain | `rDDOModelMontageEm : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rDDOModelMontageEm.h` |

## Status

!!! warning "Partial"
    Out of the census's scope only because its PC files hold 32-bit offsets. After the host translates them (`pc32`), every file loads and round-trips.

| | |
| --- | --- |
| In scope | no: the PC layout differs (32-bit montage offsets) |
| Files | 336 loose files; 336 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 336 of 336 files, after translation |
| Save | 336 of 336 round-trip through a derived save |
| Status | out of scope; would be whole |

## Inner workings

`rDDOModelMontageEm::load` (0x65f730, a recorded body) reads the whole file into `mpHeader`, checks the magic and the version, and adds the buffer's address to each stored offset: `parts`, `mindex`, `montage`, `cindex`, then each `mindex` entry that is not zero.

The header holds `magic`, `version`, `parts_num`, `montage_num`, `montage_max`, `color_num`, `material_num` and the four table offsets. A montage holds `kind[8]`, an `id` and `modelColor`; a colour record holds `specular`, `albedo` and an `index`. `applyMontage` and `applyMontageFirstSet` apply a montage to a `uModel`. The game cannot write these files; the derived save is written by hand.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | `rScheduler` | on the harness: 20 loaded through event schedulers |
| held by | [rArchive](../archive-and-container/rArchive.md) | the `EM/*.arc` and `event/*.arc` archives |

## Layout differences

The four table offsets and the `mindex` entries are pointer-sized slots: 4 bytes in the PC files, 8 in the PS4 layout. The host widens them with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/model/em010100.dme` | 6,352 | `EM/EM010100/obj/em/em010100/model` |
| `nativePC/rom/EM/EM018602/obj/em/em018602/model/em018602.dme` | 1,248 | `EM/EM018602/obj/em/em018602/model` |
| `event/st0100/st0100ev125.arc:event\montage\em0161\em010161` | 440 packed, 4,176 unpacked | `nativePC/rom/event/st0100` |
