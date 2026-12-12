---
status: reconstructed
---

# rDDOModelMontage

How a piece of equipment is assembled on a character model: its parts, the montages that show or hide them, colours, hidden parts, sound effects, body and expression settings *([inferred](../../glossary.md#inferred) from the header's tables `parts`, `montage`, `color`, `hide`, `se`, `body`, `expression`)*. Every armour and many weapons have one; 2,038 files.

## At a glance

| | |
| --- | --- |
| Extension | `.dmt` |
| Version | `DATA_VERSION` 10 (at 0x4, after the magic 0x544d44, `DMT\0`) |
| [DTI](../../glossary.md#dti) id | `0x2de19f3e` |
| [Base chain](../../glossary.md#base-chain) | `rDDOModelMontage : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rDDOModelMontage.h`](/recompilation/src/DD_ONLINE/prog/rDDOModelMontage.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit montage offsets, `pc32`) |
| Files | 2,038 loose files; 2,038 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 2,038 of 2,038 files, after translation |
| Save | derived 2,038 of 2,038 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rDDOModelMontage::load` (0x65edb0, a [recorded body](../../glossary.md#recorded-body)) reads the whole file into one buffer, `mpHeader`, checks the magic and the version, and turns every stored offset into a pointer by adding the buffer's address:

1. The header's table offsets: `parts`, `mindex`, `montage`, `color`, `hide`, `se`, `body`, `expression`.
2. Each of the `montage_max` entries of `mindex` that is not zero, and the offsets inside the tables.

A `PARTS` record holds `no`, `type` (`u16`), `group` and `flg` (`u32`). The game cannot write these files; the derived save is written by hand.

## Data model

A montage puts a piece of equipment or a body together from parts: each montage, by id, lists eight part kinds and a colour set, and the file adds for each montage what it hides on the wearer (the hide bits: the hair under a helm, the hands under gloves), its sounds, the bust physics and the facial expressions. `getHideInfo` masks the hide bits by the file's `modelType`, so a leg piece can hide only the waist to the feet. `uArmor::createArmorModel` reads these when it builds an armour model ([Equipment parts](../../../explanation/resources/equipment-parts.md)).

<!-- data-model:generated begin -->
The classes `rDDOModelMontage` holds its data in: 13 types with 111 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rDDOModelMontage.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cBakeModel`](../../data-classes/shared/cBakeModel.md) | A model baked together from the montage's parts (the shared class). | `MtObject` | 20 |
| `rDDOModelMontage::COLOR_INFO` | One colour set of a part: specular, reflective and three colour masks. |  | 7 |
| `rDDOModelMontage::MONTAGE` | One look: the eight part kinds that make a piece of equipment or a body, with an id and a colour. |  | 4 |
| `rDDOModelMontage::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rDDOModelMontage`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rDDOModelMontage::HEADER*` |  | The whole file as one block: the header, then its tables. *(read: `load`)* |

### Nested types

#### `rDDOModelMontage::BODY_INFO`

A struct of 1 bytes (0x1); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `shakeBust` | `u8 : 1` | 1 bits | The bust physics is on. *(inferred: the name)* |
| 0x0, bit 1 | `dummy` | `u8 : 7` | 7 bits | Unused. |

#### `rDDOModelMontage::COLOR_INFO`

A struct of 96 bytes (0x60); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `specular` | `MtVector3` | 16 | The specular colour. *(inferred: the name)* |
| 0x10 | `reflective` | `MtVector3` | 16 | The reflection colour. *(inferred: the name)* |
| 0x20 | `colormask1` | `MtVector4` | 16 | The first colour mask. *(inferred: the name)* |
| 0x30 | `colormask2` | `MtVector4` | 16 | The second colour mask. *(inferred: the name)* |
| 0x40 | `colormask3` | `MtVector4` | 16 | The third colour mask. *(inferred: the name)* |
| 0x50 | `index` | `u32` |  | The material the colour applies to. *(inferred: the name)* |
| 0x54 | `padding` | `u32[3]` |  | Unused. |

#### `rDDOModelMontage::EXPRESSION_INFO`

A struct of 1 bytes (0x1); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `playExpression` | `u8 : 1` | 1 bits | The face plays expressions. *(inferred: the name)* |
| 0x0, bit 1 | `dummy` | `u8 : 7` | 7 bits | Unused. |

#### `rDDOModelMontage::HEADER`

A struct of 104 bytes (0x68); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The magic the load checks. *(read: `load`)* |
| 0x4 | `version` | `u32` |  | The version the load checks. *(read: `load`)* |
| 0x8 | `modelType` | `u32` |  | The kind of piece the file dresses, which `getHideInfo` turns into the hide bits it may use: 0 all of them, 1 neck, body, arms, shoulder plates and the hands-unless-body-wear bit (0x3340), 2 the waist to the feet (0xf8000), 3 arms and hands (0x4600), 4 neck, body, arms and waist (0x8340), 5 waist, legs and feet (0x38000), 6 collar and shoulders (0x1880), 7 and 9 the head, body and legs (0x3877f). *(read: `getHideInfo`)* |
| 0xc | `parts_num` | `u32` |  | The number of `PARTS`. *(read: `load`)* |
| 0x10 | `montage_num` | `u32` |  | The number of montages. *(read: `load`)* |
| 0x14 | `montage_max` | `u32` |  | The size of `mindex`, the largest montage id + 1. *(read: `load`)* |
| 0x18 | `color_num` | `u32` |  | The number of colour sets. *(read: `load`)* |
| 0x1c | `material_num` | `u32` |  | The number of materials. *(inferred: the name)* |
| 0x20 | `other` | `rDDOModelMontage::OTHER_INFO` | 4 | The swing setting. *(inferred: the name)* |
| 0x28 | `parts` | `rDDOModelMontage::PARTS*` |  | The part table, stored as an offset. *(read: `load`)* |
| 0x30 | `mindex` | `rDDOModelMontage::MONTAGE* *` |  | Montage id → montage, null where no montage has the id. *(read: `load`)* |
| 0x38 | `montage` | `rDDOModelMontage::MONTAGE*` |  | The montages. *(read: `load`)* |
| 0x40 | `color` | `rDDOModelMontage::COLOR_INFO*` |  | The colour sets. *(read: `load`)* |
| 0x48 | `hide` | `rDDOModelMontage::HIDE_INFO*` |  | What each montage hides. *(read: `load`)* |
| 0x50 | `se` | `rDDOModelMontage::SE_INFO*` |  | The sounds of each montage. *(read: `load`)* |
| 0x58 | `body` | `rDDOModelMontage::BODY_INFO*` |  | The body settings. *(read: `load`)* |
| 0x60 | `expression` | `rDDOModelMontage::EXPRESSION_INFO*` |  | The expression settings. *(read: `load`)* |

#### `rDDOModelMontage::HIDE_INFO`

A struct of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `mustacheOut` | `u32 : 1` | 1 bits | Bit 0 of the montage's hide word: the piece hides the outer moustache. *(read: `getHideInfo`, which returns the word masked by `modelType`)* |
| 0x0, bit 1 | `mustacheIn` | `u32 : 1` | 1 bits | Bit 1: hides the inner moustache. |
| 0x0, bit 2 | `hair` | `u32 : 1` | 1 bits | Bit 2: hides the hair. |
| 0x0, bit 3 | `face` | `u32 : 1` | 1 bits | Bit 3: hides the face. |
| 0x0, bit 4 | `head` | `u32 : 1` | 1 bits | Bit 4: hides the head. |
| 0x0, bit 5 | `ear` | `u32 : 1` | 1 bits | Bit 5: hides the ears. |
| 0x0, bit 6 | `neck` | `u32 : 1` | 1 bits | Bit 6: hides the neck. |
| 0x0, bit 7 | `collar` | `u32 : 1` | 1 bits | Bit 7: hides the collar. |
| 0x0, bit 8 | `body` | `u32 : 1` | 1 bits | Bit 8: hides the body. |
| 0x0, bit 9 | `arm` | `u32 : 1` | 1 bits | Bit 9: hides the arms. |
| 0x0, bit 10 | `hand` | `u32 : 1` | 1 bits | Bit 10: hides the hands. |
| 0x0, bit 11 | `shoulderPad` | `u32 : 1` | 1 bits | Bit 11: hides the shoulder pads. |
| 0x0, bit 12 | `shoulderPlate` | `u32 : 1` | 1 bits | Bit 12: hides the shoulder plates. |
| 0x0, bit 13 | `exceptWBHand` | `u32 : 1` | 1 bits | Bit 13: hides the hands unless a body wear covers them. *(inferred: the name)* |
| 0x0, bit 14 | `WBHand` | `u32 : 1` | 1 bits | Bit 14: hides the hands under a body wear. *(inferred: the name)* |
| 0x0, bit 15 | `waist` | `u32 : 1` | 1 bits | Bit 15: hides the waist. |
| 0x0, bit 16 | `leg` | `u32 : 1` | 1 bits | Bit 16: hides the legs. |
| 0x0, bit 17 | `foot` | `u32 : 1` | 1 bits | Bit 17: hides the feet. |
| 0x0, bit 18 | `exceptWLFoot` | `u32 : 1` | 1 bits | Bit 18: hides the feet unless a leg wear covers them. *(inferred: the name)* |
| 0x0, bit 19 | `WLFoot` | `u32 : 1` | 1 bits | Bit 19: hides the feet under a leg wear. *(inferred: the name)* |
| 0x0, bit 20 | `dummy` | `u32 : 12` | 12 bits | Bits 20 to 31, unused. |

#### `rDDOModelMontage::MONTAGE`

A struct of 40 bytes (0x28); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `kind` | `u32[8]` |  | The eight part kinds of the look, indices into the part table. *(inferred: the name)* |
| 0x20 | `id` | `u32` |  | The montage's id (the key of `mindex`). *(read: `load`)* |
| 0x24 | `modelColor` | `s8` |  | The colour set it uses. *(inferred: the name)* |
| 0x25 | `dummy` | `s8[3]` |  | Unused. |

#### `rDDOModelMontage::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rDDOModelMontage::OTHER_INFO`

A struct of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `swing` | `u32 : 1` | 1 bits | Bit 0: the piece has swinging (cloth) parts. *(inferred: the name)* |
| 0x0, bit 1 | `dummy` | `u32 : 31` | 31 bits | Bits 1 to 31, unused. |

#### `rDDOModelMontage::PARTS`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `no` | `u16` |  | The part's model number. *(inferred: the name)* |
| 0x2 | `type` | `u16` |  | The part's kind. *(inferred: the name)* |
| 0x4 | `group` | `u32` |  | The part's group. *(inferred: the name)* |
| 0x8 | `flg` | `u32` |  | The part's flags. *(inferred: the name)* |

#### `rDDOModelMontage::SE_INFO`

A struct of 1 bytes (0x1); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `soundType` | `u8` |  | The sound set of the equipment. *(inferred: the name)* |

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cBakeModel` | 20 | 2992 | [`cBakeModel`](../../data-classes/shared/cBakeModel.md) |
| `rModel::BOUNDARY_INFO` | 5 | 144 | [`rModel::BOUNDARY_INFO`](rModel.md) |
| `rModel::PRIMITIVE_INFO` | 26 | 56 | [`rModel::PRIMITIVE_INFO`](rModel.md) |

### Enums

#### `rDDOModelMontage::MODEL_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MODEL_TYPE_AH` | 0 |  |
| `MODEL_TYPE_AB` | 1 |  |
| `MODEL_TYPE_AL` | 2 |  |
| `MODEL_TYPE_AA` | 3 |  |
| `MODEL_TYPE_WB` | 4 |  |
| `MODEL_TYPE_WL` | 5 |  |
| `MODEL_TYPE_AC` | 6 |  |
| `MODEL_TYPE_AO` | 7 |  |
| `MODEL_TYPE_WP` | 8 |  |
| `MODEL_TYPE_NP` | 9 |  |
| `MODEL_TYPE_OTHER` | 10 |  |
| `MODEL_TYPE_NUM` | 11 |  |

#### `rDDOModelMontage::PL_PARTS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PL_PARTS_MUSTACHE_OUT` | 0 |  |
| `PL_PARTS_MUSTACHE_IN` | 1 |  |
| `PL_PARTS_HAIR` | 2 |  |
| `PL_PARTS_FACE` | 3 |  |
| `PL_PARTS_HEAD` | 4 |  |
| `PL_PARTS_EAR` | 5 |  |
| `PL_PARTS_NECK` | 6 |  |
| `PL_PARTS_COLLAR` | 7 |  |
| `PL_PARTS_BODY` | 8 |  |
| `PL_PARTS_ARM` | 9 |  |
| `PL_PARTS_HAND` | 10 |  |
| `PL_PARTS_SOULDER_PAD` | 11 |  |
| `PL_PARTS_SOULDER_PLATE` | 12 |  |
| `PL_PARTS_EXCEPT_WB_HAND` | 13 |  |
| `PL_PARTS_WB_HAND` | 14 |  |
| `PL_PARTS_WAIST` | 15 |  |
| `PL_PARTS_LEG` | 16 |  |
| `PL_PARTS_FOOT` | 17 |  |
| `PL_PARTS_EXCEPT_WL_FOOT` | 18 |  |
| `PL_PARTS_WL_FOOT` | 19 |  |
| `PL_PARTS_AA_HAND` | 20 |  |
| `PL_PARTS_NUM` | 21 |  |

#### `rDDOModelMontage::SE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SE_TYPE_NONE` | 0 |  |
| `SE_TYPE_CLOTH_HEAVY` | 1 |  |
| `SE_TYPE_CLOTH_LIGHT` | 2 |  |
| `SE_TYPE_METAL_HEAVY` | 3 |  |
| `SE_TYPE_METAL_LIGHT` | 4 |  |
| `SE_TYPE_LEATHER_HEAVY` | 5 |  |
| `SE_TYPE_LEATHER_LIGHT` | 6 |  |
| `SE_TYPE_SPECIAL` | 7 |  |
| `SE_TYPE_NUM` | 8 |  |

### Other resources it names

- [`rModel`](rModel.md)

### Readers

- `cBakeModelEx::drawIndexedPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::setTransparencySortPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cDDMaterialCtrl::cShaderData::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDead::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataErosion::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFire::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFreeze::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataGeneral::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataGold::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterial::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialDead::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialElementEnemy::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialOldData::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialOmBlink::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataSdl::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStatusAilments::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStone::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWaterColor::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWetOil::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cInstancingCulling::drawInstance` (`recompilation/src/XFramework/cInstancing.cpp`)
- `cpEquip::cEquipInfo::getBakeModel` (`recompilation/src/DD_ONLINE/prog/cpEquip.cpp`)
- and 11 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 2,038 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rWeaponResTable](../game-data-tables/rWeaponResTable.md) | 566 DTI ids in 2 of 2 files |
| named by | [rScheduler](../event-and-camera/rScheduler.md) | 4 paths in 1 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `character_edit.arc`, `equip_preset_*.arc`, the `armor/*.arc` and `event/*.arc` archives |

## Layout differences

The offsets in the file are pointer-sized slots: 4 bytes in the PC files, 8 in the PS4 layout. The host widens them with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

The records that hold these slots differ in size between the two layouts; the PS4 sizes are [DWARF](../../glossary.md#dwarf)'s:

| Record | PC | PS4 |
| --- | --- | --- |
| `HEADER` | 68 bytes (0x44) | 104 bytes (0x68) |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/armor/aa200000_00/obj/aa/aa200000/model/aa200000_00.dmt` | 6,341 | `armor/aa200000_00/obj/aa/aa200000/model` |
| `nativePC/rom/armor/al230008_01/obj/al/al230008/model/al230008_01.dmt` | 3,365 | `armor/al230008_01/obj/al/al230008/model` |
| `character_edit.arc:obj\al\al230033\model\al230033_01` | 616 packed, 4,199 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/armor/aa200000_00/obj/aa/aa200000/model/aa200000_00.dmt.json`](/client/02030004-v2/armor/aa200000_00/obj/aa/aa200000/model/aa200000_00.dmt.json).
