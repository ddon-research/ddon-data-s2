# `cEmDamageDirInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmDamageDirInfo : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmDamageDirInfo.h` |
| Reached from | [`rEmDamageDirInfo`](../../resource-classes/game-data-tables/rEmDamageDirInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmCategory` | `u32` |  | The enemy's body class, `nEnemy::EM_CLASS_TYPE`: 0 two-legged, 4 four-legged, 7 floating, 10 human, ... 12 weak aggressive (`getEmDamageDirBlowInfo(emType, …)` takes that enum). |
| 0xc | `mDmReactionType` | `u32` |  | The reaction, `nObjCollision::SHRINK_BLOW_TYPE`: 0 small stagger to 6 wind, and +256 for the airborne variant (`_AIR`, 256 to 262) *(the enum: its values match)*. |
| 0x10 | `mDirJudgeType` | `u32` |  | How the reaction's direction is judged, 0, 1 or 3 *(inferred from the name)*. |
| 0x14 | `mIsAdjustDir` | `bool` |  | The enemy turns to the hit's direction *(inferred from the name)*. |
| 0x15 | `mIsWeightSpeedXZ` | `bool` |  | The horizontal speed scales with weight ([rDmVecWeightParam](../../resource-classes/game-data-tables/rDmVecWeightParam.md)'s `mWeightAdjSpeedXZ`) *(inferred: the names match)*. |
| 0x16 | `mIsWeightSpeedY` | `bool` |  | The vertical speed scales with weight (`mWeightAdjSpeedY`). |
| 0x17 | `mIsWeightAccXZ` | `bool` |  | The horizontal acceleration scales with weight (`mWeightAdjAccXZ`). |
| 0x18 | `mIsWeightAccY` | `bool` |  | The vertical acceleration scales with weight (`mWeightAdjAccY`). |

## Enums

### `cEmDamageDirInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmDamageDirInfo` records: 306 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEmCategory` | 0x8 | 306 | 11 | `0` | `12` | `0` (28), `1` (28), `2` (28) |
| `mDmReactionType` | 0xc | 306 | 14 | `0` | `262` | `0` (22), `1` (22), `2` (22) |
| `mDirJudgeType` | 0x10 | 306 | 3 | `0` | `3` | `0` (264), `1` (34), `3` (8) |
| `mIsAdjustDir` | 0x14 | 306 | 2 |  |  | `false` (202), `true` (104) |
| `mIsWeightSpeedXZ` | 0x15 | 306 | 2 |  |  | `false` (188), `true` (118) |
| `mIsWeightSpeedY` | 0x16 | 306 | 2 |  |  | `false` (188), `true` (118) |
| `mIsWeightAccXZ` | 0x17 | 306 | 2 |  |  | `false` (188), `true` (118) |
| `mIsWeightAccY` | 0x18 | 306 | 2 |  |  | `false` (188), `true` (118) |

## Where the code reads it

- `cEmActDamageBase::isAdjustDmDir` (`recompilation/src/DD_ONLINE/prog/cEnemyAction.cpp`)
- `cEmActDamageBase::setVelocityDefault` (`recompilation/src/DD_ONLINE/prog/cEnemyAction.cpp`)
- `cEmActDamageBase::setVelocityFromDamageVec` (`recompilation/src/DD_ONLINE/prog/cEnemyAction.cpp`)
- `rEmDamageDirInfo::loadData` (`recompilation/src/DD_ONLINE/prog/rEmDamageDirInfo.cpp`)
- `sObjCollision::getEmDamageDirBlowInfo` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getEmDamageDirShrinkInfo` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getEmDamageDirStormInfo` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmDamageDirInfo`, which the export leaves out
- `uEnemy::decideDamageReaction` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::isEnableStorm` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rEmDamageDirInfo`](../../resource-classes/game-data-tables/rEmDamageDirInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEmDamageDirInfo`](../../resource-classes/game-data-tables/rEmDamageDirInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/emDamageDirInfo.edv.json`](/client/02030004-v2/em_common/obj/em/emParams/emDamageDirInfo.edv.json).
