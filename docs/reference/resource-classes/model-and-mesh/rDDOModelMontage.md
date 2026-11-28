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
| Base chain | `rDDOModelMontage : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rDDOModelMontage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit montage offsets, `pc32`) |
| Files | 2,038 loose files; 2,038 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 2,038 of 2,038 files, after translation |
| Save | 2,038 of 2,038 round-trip through a derived save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rDDOModelMontage::load` (0x65edb0, a [recorded body](../../glossary.md#body)) reads the whole file into one buffer, `mpHeader`, checks the magic and the version, and turns every stored offset into a pointer by adding the buffer's address:

1. The header's table offsets: `parts`, `mindex`, `montage`, `color`, `hide`, `se`, `body`, `expression`.
2. Each of the `montage_max` entries of `mindex` that is not zero, and the offsets inside the tables.

A `PARTS` record holds `no`, `type` (`u16`), `group` and `flg` (`u32`). The game cannot write these files; the derived save is written by hand.

## Data model

<!-- data-model:generated begin -->
The classes `rDDOModelMontage` holds its data in, from the DWARF layout records: 13 types with 111 fields, 4 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rDDOModelMontage.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cBakeModel`](../../data-classes/shared/cBakeModel.md) |  | `MtObject` | 20 |
| `rDDOModelMontage::COLOR_INFO` |  |  | 7 |
| `rDDOModelMontage::MONTAGE` |  |  | 4 |
| `rDDOModelMontage::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rDDOModelMontage`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rDDOModelMontage::HEADER*` |  |  |

### Nested types

#### `rDDOModelMontage::BODY_INFO`

A struct of 1 bytes (0x1); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `shakeBust` | `u8` |  |  |
| 0x0 | `dummy` | `u8` |  |  |

#### `rDDOModelMontage::COLOR_INFO`

A struct of 96 bytes (0x60); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `specular` | `MtVector3` | 16 |  |
| 0x10 | `reflective` | `MtVector3` | 16 |  |
| 0x20 | `colormask1` | `MtVector4` | 16 |  |
| 0x30 | `colormask2` | `MtVector4` | 16 |  |
| 0x40 | `colormask3` | `MtVector4` | 16 |  |
| 0x50 | `index` | `u32` |  |  |
| 0x54 | `padding` | `u32[3]` |  |  |

#### `rDDOModelMontage::EXPRESSION_INFO`

A struct of 1 bytes (0x1); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `playExpression` | `u8` |  |  |
| 0x0 | `dummy` | `u8` |  |  |

#### `rDDOModelMontage::HEADER`

A struct of 104 bytes (0x68); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  |  |
| 0x4 | `version` | `u32` |  |  |
| 0x8 | `modelType` | `u32` |  |  |
| 0xc | `parts_num` | `u32` |  |  |
| 0x10 | `montage_num` | `u32` |  |  |
| 0x14 | `montage_max` | `u32` |  |  |
| 0x18 | `color_num` | `u32` |  |  |
| 0x1c | `material_num` | `u32` |  |  |
| 0x20 | `other` | `rDDOModelMontage::OTHER_INFO` | 4 |  |
| 0x28 | `parts` | `rDDOModelMontage::PARTS*` |  |  |
| 0x30 | `mindex` | `rDDOModelMontage::MONTAGE* *` |  |  |
| 0x38 | `montage` | `rDDOModelMontage::MONTAGE*` |  |  |
| 0x40 | `color` | `rDDOModelMontage::COLOR_INFO*` |  |  |
| 0x48 | `hide` | `rDDOModelMontage::HIDE_INFO*` |  |  |
| 0x50 | `se` | `rDDOModelMontage::SE_INFO*` |  |  |
| 0x58 | `body` | `rDDOModelMontage::BODY_INFO*` |  |  |
| 0x60 | `expression` | `rDDOModelMontage::EXPRESSION_INFO*` |  |  |

#### `rDDOModelMontage::HIDE_INFO`

A struct of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mustacheOut` | `u32` |  |  |
| 0x0 | `mustacheIn` | `u32` |  |  |
| 0x0 | `hair` | `u32` |  |  |
| 0x0 | `face` | `u32` |  |  |
| 0x0 | `head` | `u32` |  |  |
| 0x0 | `ear` | `u32` |  |  |
| 0x0 | `neck` | `u32` |  |  |
| 0x0 | `collar` | `u32` |  |  |
| 0x0 | `body` | `u32` |  |  |
| 0x0 | `arm` | `u32` |  |  |
| 0x0 | `hand` | `u32` |  |  |
| 0x0 | `shoulderPad` | `u32` |  |  |
| 0x0 | `shoulderPlate` | `u32` |  |  |
| 0x0 | `exceptWBHand` | `u32` |  |  |
| 0x0 | `WBHand` | `u32` |  |  |
| 0x0 | `waist` | `u32` |  |  |
| 0x0 | `leg` | `u32` |  |  |
| 0x0 | `foot` | `u32` |  |  |
| 0x0 | `exceptWLFoot` | `u32` |  |  |
| 0x0 | `WLFoot` | `u32` |  |  |
| 0x0 | `dummy` | `u32` |  |  |

#### `rDDOModelMontage::MONTAGE`

A struct of 40 bytes (0x28); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `kind` | `u32[8]` |  |  |
| 0x20 | `id` | `u32` |  |  |
| 0x24 | `modelColor` | `s8` |  |  |
| 0x25 | `dummy` | `s8[3]` |  |  |

#### `rDDOModelMontage::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rDDOModelMontage::OTHER_INFO`

A struct of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `swing` | `u32` |  |  |
| 0x0 | `dummy` | `u32` |  |  |

#### `rDDOModelMontage::PARTS`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `no` | `u16` |  |  |
| 0x2 | `type` | `u16` |  |  |
| 0x4 | `group` | `u32` |  |  |
| 0x8 | `flg` | `u32` |  |  |

#### `rDDOModelMontage::SE_INFO`

A struct of 1 bytes (0x1); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `soundType` | `u8` |  |  |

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

- `cBakeModel::MyDTI::newInstance` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::drawIndexedPolymorphic` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::setTransparencySortPolymorphic` (`shared/cBakeModel.cpp`)
- `cDDMaterialCtrl::cShaderData::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDead::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataErosion::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFire::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFreeze::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataGeneral::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataGold::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterial::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialDead::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialElementEnemy::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialOldData::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialOmBlink::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataSdl::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStatusAilments::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStone::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWaterColor::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWetOil::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cInstancingCulling::drawInstance` (`shared/cInstancing.cpp`)
- and 12 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rWeaponResTable](../game-data-tables/rWeaponResTable.md) | 566 DTI ids in 2 of 2 files |
| named by | [rScheduler](../event-and-camera/rScheduler.md) | 4 paths in 1 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `character_edit.arc`, `equip_preset_*.arc`, the `armor/*.arc` and `event/*.arc` archives |

## Layout differences

The offsets in the file are pointer-sized slots: 4 bytes in the PC files, 8 in the PS4 layout. The host widens them with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/armor/aa200000_00/obj/aa/aa200000/model/aa200000_00.dmt` | 6,341 | `armor/aa200000_00/obj/aa/aa200000/model` |
| `nativePC/rom/armor/al230008_01/obj/al/al230008/model/al230008_01.dmt` | 3,365 | `armor/al230008_01/obj/al/al230008/model` |
| `character_edit.arc:obj\al\al230033\model\al230033_01` | 616 packed, 4,199 unpacked | `nativePC/rom` |
