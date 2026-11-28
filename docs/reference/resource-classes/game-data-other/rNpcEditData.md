---
status: reconstructed
---

# rNpcEditData

What an NPC wears and holds: sixteen equipment ids and one item id, one file per NPC look (`nNNNN_00`), beside its [rCharacterEdit](rCharacterEdit.md) *([inferred](../../glossary.md#inferred) from the members and the folders `obj/np/np400000/edit`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ned` |
| Version | 3: `u32` at 0x4 after the magic `NED\0` (0x44454e); 3 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x4a6a1348` |
| Base chain | `rNpcEditData : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcEditData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 585 loose; 585 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 585 of 585 |
| Save | own 585 of 585 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rNpcEditData::load` (0x6aa5a0) reads the magic and the version (either wrong returns false), then a `u32` word count and that many words into `mEquip`, then `mItem` (`u32`). `rNpcEditData::save` (0x6aa680) writes the magic, 3, the count 16, the 64 bytes of `mEquip` and `mItem`, which makes every file 80 bytes.

## Data model

<!-- data-model:generated begin -->
The classes `rNpcEditData` holds its data in, from the DWARF layout records: 1 type with 0 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rNpcEditData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rNpcEditData::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rNpcEditData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `(anonymous)` | `rNpcEditData::anonymous_type` |  |  |
| 0x70 | `(anonymous)` | `anonymous_type` |  |  |
| 0x70 | `mEquipDummy` | `u32` |  |  |
| 0x74 | `mWepMain` | `u32` |  |  |
| 0x78 | `mWepSub` | `u32` |  |  |
| 0x7c | `mArmorHelm` | `u32` |  |  |
| 0x80 | `mArmorBody` | `u32` |  |  |
| 0x84 | `mWearBody` | `u32` |  |  |
| 0x88 | `mArmorArm` | `u32` |  |  |
| 0x8c | `mArmorLeg` | `u32` |  |  |
| 0x90 | `mWearLeg` | `u32` |  |  |
| 0x94 | `mAccessory` | `u32` |  |  |
| 0x98 | `mJewelry1` | `u32` |  |  |
| 0x9c | `mJewelry2` | `u32` |  |  |
| 0xa0 | `mJewelry3` | `u32` |  |  |
| 0xa4 | `mJewelry4` | `u32` |  |  |
| 0xa8 | `mJewelry5` | `u32` |  |  |
| 0xac | `mLantern` | `u32` |  |  |
| 0x70 | `mEquip` | `u32[16]` |  |  |
| 0xb0 | `mItem` | `u32` |  |  |

### Nested types

#### `rNpcEditData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `uDDOActorModelPl::getNpcEquipRes` (`shared/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::setNpcEquipRes` (`shared/uDDOActorModelPl.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rScheduler](../event-and-camera/rScheduler.md) | inner: 100 loaded by the harness |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 585 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 53 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 291 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/n0020/obj/np/np400000/edit/n0020_00.ned` | 80 | `npc/n0020/obj/np/np400000/edit` |
| `nativePC/rom/event/st0100/st0100ev105/obj/np/np400000/edit/n0020_00.ned` | 80 | `event/st0100/st0100ev105/obj/np/np400000/edit` |
| `npc/n0002.arc:obj\np\np400000\edit\n0002_00` | 32 packed, 80 unpacked | `npc` |
