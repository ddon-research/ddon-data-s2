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
| 0x8 | `mJob` | `u8` |  |  |
| 0x9 | `mLv` | `u8` |  |  |
| 0xa | `mAtk` | `u16` |  |  |
| 0xc | `mDef` | `u16` |  |  |
| 0xe | `mMAtk` | `u16` |  |  |
| 0x10 | `mMDef` | `u16` |  |  |
| 0x12 | `mCustomId1` | `u8` |  |  |
| 0x13 | `mCustomId2` | `u8` |  |  |
| 0x14 | `mCustomId3` | `u8` |  |  |
| 0x15 | `mCustomId4` | `u8` |  |  |
| 0x16 | `mCustomId1Lv` | `u8` |  |  |
| 0x17 | `mCustomId2Lv` | `u8` |  |  |
| 0x18 | `mCustomId3Lv` | `u8` |  |  |
| 0x19 | `mCustomId4Lv` | `u8` |  |  |
| 0x1a | `mNormalId1` | `u8` |  |  |
| 0x1b | `mNormalId2` | `u8` |  |  |
| 0x1c | `mNormalId3` | `u8` |  |  |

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
