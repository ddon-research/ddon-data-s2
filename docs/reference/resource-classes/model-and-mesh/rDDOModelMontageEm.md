---
status: reconstructed
---

# rDDOModelMontageEm

The enemy form of [rDDOModelMontage](rDDOModelMontage.md): which parts of an enemy model a montage shows, and their colours (specular and albedo) *([inferred](../../glossary.md#inferred) from the header's tables `parts`, `montage`, `cindex` and the colour record's members)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dme` |
| Version | `DATA_VERSION` 2 (at 0x4, after the magic 0x454d44, `DME\0`) |
| [DTI](../../glossary.md#dti) id | `0x1f789eec` |
| [Base chain](../../glossary.md#base-chain) | `rDDOModelMontageEm : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rDDOModelMontageEm.h`](/recompilation/src/DD_ONLINE/prog/rDDOModelMontageEm.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit montage offsets, `pc32`) |
| Files | 336 loose files; 336 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 336 of 336 files, after translation |
| Save | derived 336 of 336 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rDDOModelMontageEm::load` (0x65f730, a [recorded body](../../glossary.md#recorded-body)) reads the whole file into `mpHeader`, checks the magic and the version, and adds the buffer's address to each stored offset: `parts`, `mindex`, `montage`, `cindex`, then each `mindex` entry that is not zero.

The header holds `magic`, `version`, `parts_num`, `montage_num`, `montage_max`, `color_num`, `material_num` and the four table offsets. A montage holds `kind[8]`, an `id` and `modelColor`; a colour record holds `specular`, `albedo` and an `index`. `applyMontage` and `applyMontageFirstSet` apply a montage to a `uModel`. The game cannot write these files; the derived save is written by hand.

## Data model

The enemies' montages: the same idea as [rDDOModelMontage](rDDOModelMontage.md), each montage eight part kinds and a colour set (specular and albedo), without the hide, sound and body tables; 336 files. The names and the load are the evidence.

<!-- data-model:generated begin -->
The classes `rDDOModelMontageEm` holds its data in: 5 types with 23 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rDDOModelMontageEm.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rDDOModelMontageEm::MONTAGE` | One look of an enemy: eight part kinds, an id and a colour. |  | 4 |
| `rDDOModelMontageEm::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rDDOModelMontageEm`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rDDOModelMontageEm::HEADER*` |  | The whole file as one block. *(read: `load`)* |

### Nested types

#### `rDDOModelMontageEm::COLOR_INFO`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `specular` | `MtVector3` | 16 | The specular colour. *(inferred: the name)* |
| 0x10 | `albedo` | `MtVector3` | 16 | The albedo colour. *(inferred: the name)* |
| 0x20 | `index` | `u32` |  | The material the colour applies to. *(inferred: the name)* |
| 0x24 | `padding` | `u32[3]` |  | Unused. |

#### `rDDOModelMontageEm::HEADER`

A struct of 64 bytes (0x40); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The magic the load checks. *(read: `load`)* |
| 0x4 | `version` | `u32` |  | The version the load checks. *(read: `load`)* |
| 0x8 | `parts_num` | `u32` |  | The number of parts. *(read: `load`)* |
| 0xc | `montage_num` | `u32` |  | The number of montages. *(read: `load`)* |
| 0x10 | `montage_max` | `u32` |  | The size of `mindex`. *(read: `load`)* |
| 0x14 | `color_num` | `u32` |  | The number of colour sets. *(read: `load`)* |
| 0x18 | `material_num` | `u32` |  | The number of materials. *(inferred: the name)* |
| 0x20 | `parts` | `rDDOModelMontageEm::PARTS*` |  | The part table. *(read: `load`)* |
| 0x28 | `mindex` | `rDDOModelMontageEm::MONTAGE* *` |  | Montage id → montage. *(read: `load`)* |
| 0x30 | `montage` | `rDDOModelMontageEm::MONTAGE*` |  | The montages. *(read: `load`)* |
| 0x38 | `cindex` | `rDDOModelMontageEm::COLOR_INFO*` |  | The colour sets. *(read: `load`)* |

#### `rDDOModelMontageEm::MONTAGE`

A struct of 40 bytes (0x28); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `kind` | `u32[8]` |  | The eight part kinds. *(inferred: the name)* |
| 0x20 | `id` | `u32` |  | The montage's id. *(read: `load`)* |
| 0x24 | `modelColor` | `s8` |  | The colour set it uses. *(inferred: the name)* |
| 0x25 | `dummy` | `s8[3]` |  | Unused. |

#### `rDDOModelMontageEm::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rDDOModelMontageEm::PARTS`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `no` | `u16` |  | The part's model number. *(inferred: the name)* |
| 0x2 | `type` | `u16` |  | The part's kind. *(inferred: the name)* |
| 0x4 | `group` | `u32` |  | The part's group. *(inferred: the name)* |
| 0x8 | `flg` | `u32` |  | The part's flags. *(inferred: the name)* |

### Enums

#### `rDDOModelMontageEm::PARTS_DISP`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PARTS_SET` | 0 |  |
| `PARTS_ON` | 1 |  |
| `PARTS_OFF` | 2 |  |

### Readers

- `cpEmMontageCtrl::setEmMontage` (`recompilation/src/DD_ONLINE/prog/cpEmMontageCtrl.cpp`)
- `cpStatusChange::setChangeStatusBit` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `cpStatusChange::setEmMotageResource` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rDDOModelMontageEm`, which the export leaves out
- `uDDOActorModelEm::setDDOMontage` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelEm.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 336 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | on the [harness](../../glossary.md#harness): 20 loaded through event schedulers |
| held by | [rArchive](../archive-and-container/rArchive.md) | the `EM/*.arc` and `event/*.arc` archives |

## Layout differences

The four table offsets and the `mindex` entries are pointer-sized slots: 4 bytes in the PC files, 8 in the PS4 layout. The host widens them with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/model/em010100.dme` | 6,352 | `EM/EM010100/obj/em/em010100/model` |
| `nativePC/rom/EM/EM018602/obj/em/em018602/model/em018602.dme` | 1,248 | `EM/EM018602/obj/em/em018602/model` |
| `event/st0100/st0100ev125.arc:event\montage\em0161\em010161` | 440 packed, 4,176 unpacked | `nativePC/rom/event/st0100` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/model/em010100.dme.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/model/em010100.dme.json).
