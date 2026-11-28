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
| 0x8 | `mThinkId` | `u32` |  | The NPC's think (AI) id; `sNpcManager::getNpcCustomSkill` finds the record whose `mThinkId` equals the think index it is asked for. *(read in the code)* |
| 0xc | `mCustomSkill1` | `u16` |  | The first custom skill, a skill number of the job. *(inferred: the field name)* |
| 0xe | `mCustomSkill2` | `u16` |  | The second; 255 none. *(inferred: the field name and values)* |
| 0x10 | `mCustomSkill3` | `u16` |  | The third; 255 in 21 of 48. *(inferred: the field name and values)* |
| 0x12 | `mCustomSkill4` | `u16` |  | The fourth; 255 in 28. *(inferred: the field name and values)* |
| 0x14 | `mCustomSkillLv1` | `u16` |  | The first skill's level, 0 to 10. *(inferred: the field name)* |
| 0x16 | `mCustomSkillLv2` | `u16` |  | The second skill's level. *(inferred: the field name)* |
| 0x18 | `mCustomSkillLv3` | `u16` |  | The third skill's level. *(inferred: the field name)* |
| 0x1a | `mCustomSkillLv4` | `u16` |  | The fourth skill's level. *(inferred: the field name)* |
| 0x1c | `mNormalSkillBit` | `u16` |  | The normal skills it may use, a bit mask (0, 2, 4, 6, 10, 14). *(inferred: the field name)* |

## Enums

### `cNpcCustomSkill::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 5 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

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
