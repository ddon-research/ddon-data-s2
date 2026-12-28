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
| [Base chain](../../glossary.md#base-chain) | `rNpcEditData : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNpcEditData.h`](/recompilation/src/DD_ONLINE/prog/rNpcEditData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 585 loose; 585 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 585 of 585 files |
| Save | own 585 of 585 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rNpcEditData::load` (0x6aa5a0) reads the magic and the version (either wrong returns false), then a `u32` word count and that many words into `mEquip`, then `mItem` (`u32`). `rNpcEditData::save` (0x6aa680) writes the magic, 3, the count 16, the 64 bytes of `mEquip` and `mItem`, which makes every file 80 bytes.

## Data model

An NPC's equipment: one item id per slot (main and sub weapon, helm, body armour and clothing, arms, legs, accessory, five jewellery, lantern) and an item it holds; 585 files. The slot names are the evidence; no reader is examined.

<!-- data-model:generated begin -->
The classes `rNpcEditData` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNpcEditData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rNpcEditData::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rNpcEditData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `(anonymous)` | `rNpcEditData::anonymous_type` |  | The unnamed union of the NPC's equipment: the named slots or the `mEquip` array. |
| 0x70 | `(anonymous)` | `anonymous_type` |  | The unnamed union of the NPC's equipment: the named slots or the `mEquip` array. |
| 0x70 | `mEquipDummy` | `u32` |  | Slot 0, unused. *(inferred: the name)* |
| 0x74 | `mWepMain` | `u32` |  | The main weapon's item id. *(inferred: the name)* |
| 0x78 | `mWepSub` | `u32` |  | The sub weapon's item id. *(inferred: the name)* |
| 0x7c | `mArmorHelm` | `u32` |  | The helm's item id. *(inferred: the name)* |
| 0x80 | `mArmorBody` | `u32` |  | The body armour's item id. *(inferred: the name)* |
| 0x84 | `mWearBody` | `u32` |  | The body clothing's item id. *(inferred: the name)* |
| 0x88 | `mArmorArm` | `u32` |  | The arm armour's item id. *(inferred: the name)* |
| 0x8c | `mArmorLeg` | `u32` |  | The leg armour's item id. *(inferred: the name)* |
| 0x90 | `mWearLeg` | `u32` |  | The leg clothing's item id. *(inferred: the name)* |
| 0x94 | `mAccessory` | `u32` |  | The accessory's item id. *(inferred: the name)* |
| 0x98 | `mJewelry1` | `u32` |  | The first jewellery's item id. *(inferred: the name)* |
| 0x9c | `mJewelry2` | `u32` |  | The second jewellery's item id. *(inferred: the name)* |
| 0xa0 | `mJewelry3` | `u32` |  | The third jewellery's item id. *(inferred: the name)* |
| 0xa4 | `mJewelry4` | `u32` |  | The fourth jewellery's item id. *(inferred: the name)* |
| 0xa8 | `mJewelry5` | `u32` |  | The fifth jewellery's item id. *(inferred: the name)* |
| 0xac | `mLantern` | `u32` |  | The lantern's item id. *(inferred: the name)* |
| 0x70 | `mEquip` | `u32[16]` |  | The 16 slots as an array, in the order of the named members. *(inferred: the name)* |
| 0xb0 | `mItem` | `u32` |  | An item the NPC holds. *(inferred: the name)* |

### Nested types

#### `rNpcEditData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sControlManager::createNpcModel` (`recompilation/src/DD_ONLINE/prog/sControlManager.cpp`)
- `uDDOActorModelPl::getNpcEquipRes` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::setNpcEquipRes` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::setup` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 585 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rScheduler](../event-and-camera/rScheduler.md) | inner: 100 loaded by the [harness](../../glossary.md#harness) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 585 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 53 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 291 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/n0020/obj/np/np400000/edit/n0020_00.ned` | 80 | `npc/n0020/obj/np/np400000/edit` |
| `nativePC/rom/event/st0100/st0100ev105/obj/np/np400000/edit/n0020_00.ned` | 80 | `event/st0100/st0100ev105/obj/np/np400000/edit` |
| `npc/n0002.arc:obj\np\np400000\edit\n0002_00` | 32 packed, 80 unpacked | `npc` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev105/obj/np/np400000/edit/n0020_00.ned.json`](/client/02030004-v2/event/st0100/st0100ev105/obj/np/np400000/edit/n0020_00.ned.json).
