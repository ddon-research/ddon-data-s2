# `cNpcCustomSkill`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNpcCustomSkill : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcCustomSkill.h` |
| Reached from | [`rNpcCustomSkill`](../../resource-classes/game-data-tables/rNpcCustomSkill.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mThinkId` | `u32` |  |  |
| 0xc | `mCustomSkill1` | `u16` |  |  |
| 0xe | `mCustomSkill2` | `u16` |  |  |
| 0x10 | `mCustomSkill3` | `u16` |  |  |
| 0x12 | `mCustomSkill4` | `u16` |  |  |
| 0x14 | `mCustomSkillLv1` | `u16` |  |  |
| 0x16 | `mCustomSkillLv2` | `u16` |  |  |
| 0x18 | `mCustomSkillLv3` | `u16` |  |  |
| 0x1a | `mCustomSkillLv4` | `u16` |  |  |
| 0x1c | `mNormalSkillBit` | `u16` |  |  |

## Enums

### `cNpcCustomSkill::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 5 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cNpcCustomSkill::MyDTI::newInstance` (`rNpcCustomSkill/rNpcCustomSkill.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rNpcCustomSkill/rNpcCustomSkill.cpp`)
- `getDataNum` (`rNpcCustomSkill/rNpcCustomSkill.cpp`)
- `load` (`rNpcCustomSkill/rNpcCustomSkill.cpp`)
- `loadCore` (`rNpcCustomSkill/rNpcCustomSkill.cpp`)
- `rNpcCustomSkill::loadData` (`rNpcCustomSkill/rNpcCustomSkill.cpp`)
- `sNpcManager::getNpcCustomSkill` (`rLayout/sNpcManager.cpp`)
- `save` (`derived/rNpcCustomSkill.save.cpp`)
- `~rTbl2` (`rNpcCustomSkill/rNpcCustomSkill.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNpcCustomSkill`](../../resource-classes/game-data-tables/rNpcCustomSkill.md)

<!-- data-model:generated end -->
