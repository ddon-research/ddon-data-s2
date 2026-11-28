# `cPrologueHmStatus`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPrologueHmStatus : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPrologueHmStatus.h` |
| Reached from | [`rPrologueHmStatus`](../../resource-classes/game-data-tables/rPrologueHmStatus.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJob` | `u8` |  | The job: 1, 3, 4 and 5 (Fighter, Hunter, Priest, Shield Sage). *(the job numbering of [`cJobMasterCtrl`](cJobMasterCtrl.md))* |
| 0x9 | `mLv` | `u8` |  | The level: 15 for all four. *(values)* |
| 0xa | `mAtk` | `u16` |  | Physical attack. *(inferred: the field name)* |
| 0xc | `mDef` | `u16` |  | Physical defence. *(inferred: the field name)* |
| 0xe | `mMAtk` | `u16` |  | Magic attack. *(inferred: the field name)* |
| 0x10 | `mMDef` | `u16` |  | Magic defence. *(inferred: the field name)* |
| 0x12 | `mCustomId1` | `u8` |  | The first custom skill. *(inferred: the field name)* |
| 0x13 | `mCustomId2` | `u8` |  | The second custom skill. *(inferred: the field name)* |
| 0x14 | `mCustomId3` | `u8` |  | The third custom skill. *(inferred: the field name)* |
| 0x15 | `mCustomId4` | `u8` |  | The fourth custom skill. *(inferred: the field name)* |
| 0x16 | `mCustomId1Lv` | `u8` |  | The first skill's level. *(inferred: the field name)* |
| 0x17 | `mCustomId2Lv` | `u8` |  | The second skill's level. *(inferred: the field name)* |
| 0x18 | `mCustomId3Lv` | `u8` |  | The third skill's level. *(inferred: the field name)* |
| 0x19 | `mCustomId4Lv` | `u8` |  | The fourth skill's level. *(inferred: the field name)* |
| 0x1a | `mNormalId1` | `u8` |  | The first normal skill. *(inferred: the field name)* |
| 0x1b | `mNormalId2` | `u8` |  | The second normal skill. *(inferred: the field name)* |
| 0x1c | `mNormalId3` | `u8` |  | The third normal skill; 0 in all four. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cPrologueHmStatus::MyDTI::newInstance` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `getDataNum` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `load` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `loadCore` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `rPrologueHmStatus::loadData` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `save` (`derived/rPrologueHmStatus.save.cpp`)
- `~rTbl2` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rPrologueHmStatus`](../../resource-classes/game-data-tables/rPrologueHmStatus.md)

<!-- data-model:generated end -->
