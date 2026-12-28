---
status: reconstructed
---

# rSoundAttributeSe

The base table of ground-material sound effects, as an [XFS](../../glossary.md#xfs) object database *([inferred](../../glossary.md#inferred) from the class name, the file name `mt_atribase.aser` and its folder `sound/se/mt`; the objects' contents are in the XFS data, not traced here)*.

## At a glance

| | |
| --- | --- |
| Extension | `.aser` |
| Version | 3, the XFS minor version (`u16` at 0x6); the load passes 3 as a literal |
| [DTI](../../glossary.md#dti) id | `0x07437cce` |
| [Base chain](../../glossary.md#base-chain) | `rSoundAttributeSe : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundAttributeSe.h`](/recompilation/src/DD_ONLINE/prog/rSoundAttributeSe.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 2 loose files; 2 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line, returns true without writing |
| Load | 2 of 2 files |
| Save | own 0,; derived 2 of 2 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundAttributeSe::load` (0x6f8b10) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 3, `MODE_STATE`. `rSoundAttributeSe::save` (0x6f8ba0) returns true and writes nothing, so the [round trip](../../glossary.md#round-trip) goes through a derived save that serializes the object again.

## Data model

A ground-attribute sound table gives, for each kind of contact sound, the request to play on each of 32 ground attributes, such as grass, stone or water *(the examples are inferred from the use of attributes elsewhere)*. It is stored as an XFS object; the motion sounds that depend on the ground look it up ([rSoundMotionSe](rSoundMotionSe.md)). 2 files.

<!-- data-model:generated begin -->
The classes `rSoundAttributeSe` holds its data in: 3 types with 34 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundAttributeSe.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundAttributeSe::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundAttributeSe::cSoundAttributeSeData` | One kind of contact sound: its request kind and the sound request number for each of 32 ground attributes. | `MtObject` | 34 |
| `rSoundAttributeSe::cSoundAttributeSeData::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundAttributeSe`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mAttributeSeDataNum` | `s32` |  | The number of records at `mpAttributeSeData`. |
| 0x78 | `mpAttributeSeData` | `rSoundAttributeSe::cSoundAttributeSeData*` |  | The records, deserialized from the XFS data. |

### Nested types

#### `rSoundAttributeSe::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundAttributeSe::cSoundAttributeSeData`

A class of 144 bytes (0x90); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mReqType` | `u32` |  | The kind of request the record answers, such as a footstep or a landing. *(inferred: the name)* |
| 0xc | `mSeReqID_00` | `u32` |  | The sound request for ground attribute 0. *(inferred: the name)* |
| 0x10 | `mSeReqID_01` | `u32` |  | The sound request for ground attribute 1. |
| 0x14 | `mSeReqID_02` | `u32` |  | The sound request for ground attribute 2. |
| 0x18 | `mSeReqID_03` | `u32` |  | The sound request for ground attribute 3. |
| 0x1c | `mSeReqID_04` | `u32` |  | The sound request for ground attribute 4. |
| 0x20 | `mSeReqID_05` | `u32` |  | The sound request for ground attribute 5. |
| 0x24 | `mSeReqID_06` | `u32` |  | The sound request for ground attribute 6. |
| 0x28 | `mSeReqID_07` | `u32` |  | The sound request for ground attribute 7. |
| 0x2c | `mSeReqID_08` | `u32` |  | The sound request for ground attribute 8. |
| 0x30 | `mSeReqID_09` | `u32` |  | The sound request for ground attribute 9. |
| 0x34 | `mSeReqID_10` | `u32` |  | The sound request for ground attribute 10. |
| 0x38 | `mSeReqID_11` | `u32` |  | The sound request for ground attribute 11. |
| 0x3c | `mSeReqID_12` | `u32` |  | The sound request for ground attribute 12. |
| 0x40 | `mSeReqID_13` | `u32` |  | The sound request for ground attribute 13. |
| 0x44 | `mSeReqID_14` | `u32` |  | The sound request for ground attribute 14. |
| 0x48 | `mSeReqID_15` | `u32` |  | The sound request for ground attribute 15. |
| 0x4c | `mSeReqID_16` | `u32` |  | The sound request for ground attribute 16. |
| 0x50 | `mSeReqID_17` | `u32` |  | The sound request for ground attribute 17. |
| 0x54 | `mSeReqID_18` | `u32` |  | The sound request for ground attribute 18. |
| 0x58 | `mSeReqID_19` | `u32` |  | The sound request for ground attribute 19. |
| 0x5c | `mSeReqID_20` | `u32` |  | The sound request for ground attribute 20. |
| 0x60 | `mSeReqID_21` | `u32` |  | The sound request for ground attribute 21. |
| 0x64 | `mSeReqID_22` | `u32` |  | The sound request for ground attribute 22. |
| 0x68 | `mSeReqID_23` | `u32` |  | The sound request for ground attribute 23. |
| 0x6c | `mSeReqID_24` | `u32` |  | The sound request for ground attribute 24. |
| 0x70 | `mSeReqID_25` | `u32` |  | The sound request for ground attribute 25. |
| 0x74 | `mSeReqID_26` | `u32` |  | The sound request for ground attribute 26. |
| 0x78 | `mSeReqID_27` | `u32` |  | The sound request for ground attribute 27. |
| 0x7c | `mSeReqID_28` | `u32` |  | The sound request for ground attribute 28. |
| 0x80 | `mSeReqID_29` | `u32` |  | The sound request for ground attribute 29. |
| 0x84 | `mSeReqID_30` | `u32` |  | The sound request for ground attribute 30. |
| 0x88 | `mSeReqID_31` | `u32` |  | The sound request for ground attribute 31. |
| 0x8c | `mUseFindIntersect` | `bool` |  | Whether the ground under the sound is found by a ray test. *(inferred: the name)* |

#### `rSoundAttributeSe::cSoundAttributeSeData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rSoundAttributeSe::ATTRIBUTE_SE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ATTRIBUTE_SE_TYPE_ATTRIBUTE` | 0 |  |
| `ATTRIBUTE_SE_TYPE_0` | 1 |  |
| `ATTRIBUTE_SE_TYPE_1` | 2 |  |
| `ATTRIBUTE_SE_TYPE_2` | 3 |  |
| `ATTRIBUTE_SE_TYPE_3` | 4 |  |
| `ATTRIBUTE_SE_TYPE_4` | 5 |  |
| `ATTRIBUTE_SE_TYPE_5` | 6 |  |
| `ATTRIBUTE_SE_TYPE_6` | 7 |  |
| `ATTRIBUTE_SE_TYPE_7` | 8 |  |
| `ATTRIBUTE_SE_TYPE_8` | 9 |  |
| `ATTRIBUTE_SE_TYPE_9` | 10 |  |
| `ATTRIBUTE_SE_TYPE_10` | 11 |  |

### Readers

- `aStage::getSoundAttributeRequestSeNo` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::loadResStageSound` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cpMotionSe::setAttributeSe` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- `sSoundExt::loadAttributeSeResource` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSoundAttributeSe`, which the export leaves out
- `uSoundMotionSe::setAttributeSe` (`recompilation/src/DD_ONLINE/prog/uSoundMotionSe.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 2 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `sound/sound_game_common.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/mt/mt_attri/sound/se/mt/mt_atribase.aser` | 8,036 | `sound/mt/mt_attri/sound/se/mt` |
| `nativePC/rom/sound/sound_game_common/sound/se/mt/mt_atribase.aser` | 8,036 | `sound/sound_game_common/sound/se/mt` |
| `sound/sound_game_common.arc:sound\se\mt\mt_atribase` | 528 packed, 8,036 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/mt/mt_attri/sound/se/mt/mt_atribase.aser.json`](/client/02030004-v2/sound/mt/mt_attri/sound/se/mt/mt_atribase.aser.json).
