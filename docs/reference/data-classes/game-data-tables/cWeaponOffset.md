# `cWeaponOffset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeaponOffset : MtObject` |
| Size | 208 bytes (0xd0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeaponOffset.h` |
| Reached from | [`rWeaponOffset`](../../resource-classes/game-data-tables/rWeaponOffset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mConstType` | `u32` |  | How the weapon is fixed, `CONST_OFFSET` 0 or `CONST_SKIN` 1. *(names: the enum through ddon-extractor)* |
| 0xc | `mJntNo` | `s32` |  | The joint in the normal pose. *(inferred: the field name)* |
| 0x10 | `mRot` | `MtVector3` | 16 | The rotation in the normal pose, in degrees. *(inferred: the field name and values)* |
| 0x20 | `mOfs` | `MtVector3` | 16 | The offset in the normal pose. *(inferred: the field name)* |
| 0x30 | `mFat` | `f32` |  | The body-fat value the offset is for: 1 or 0.5. *(inferred: the field name)* |
| 0x34 | `mJntNoHold` | `s32` |  | The joint while held. *(inferred: the field name)* |
| 0x40 | `mRotHold` | `MtVector3` | 16 | The rotation while held. *(inferred: the field name)* |
| 0x50 | `mOfsHold` | `MtVector3` | 16 | The offset while held. *(inferred: the field name)* |
| 0x60 | `mFatHold` | `f32` |  | The fat value while held. *(inferred: the field name)* |
| 0x64 | `mJntNoDamage` | `s32` |  | The joint while damaged. *(inferred: the field name)* |
| 0x70 | `mRotDamage` | `MtVector3` | 16 | The rotation while damaged. *(inferred: the field name)* |
| 0x80 | `mOfsDamage` | `MtVector3` | 16 | The offset while damaged. *(inferred: the field name)* |
| 0x90 | `mFatDamage` | `f32` |  | The fat value while damaged. *(inferred: the field name)* |
| 0x94 | `mJntNoSpecial` | `s32` |  | The joint in the special pose. *(inferred: the field name)* |
| 0xa0 | `mRotSpecial` | `MtVector3` | 16 | The rotation in the special pose. *(inferred: the field name)* |
| 0xb0 | `mOfsSpecial` | `MtVector3` | 16 | The offset in the special pose. *(inferred: the field name)* |
| 0xc0 | `mFatSpecial` | `f32` |  | The fat value in the special pose. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cWeaponOffset::MyDTI::newInstance` (`rWeaponOffset/rWeaponOffset.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rWeaponOffset/rWeaponOffset.cpp`)
- `getDataNum` (`rWeaponOffset/rWeaponOffset.cpp`)
- `load` (`rWeaponOffset/rWeaponOffset.cpp`)
- `loadCore` (`rWeaponOffset/rWeaponOffset.cpp`)
- `rWeaponOffset::loadData` (`rWeaponOffset/rWeaponOffset.cpp`)
- `save` (`derived/rWeaponOffset.save.cpp`)
- `~rTbl2` (`rWeaponOffset/rWeaponOffset.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rWeaponOffset`](../../resource-classes/game-data-tables/rWeaponOffset.md)

<!-- data-model:generated end -->
