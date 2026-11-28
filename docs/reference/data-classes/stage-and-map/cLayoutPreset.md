# `cLayoutPreset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cLayoutPreset : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutPreset.h` |
| Reached from | [`rLayoutPreset`](../../resource-classes/stage-and-map/rLayoutPreset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKeyword` | `MtString` | 8 | The preset's keyword *(inferred: the name)*. |
| 0x10 | `mCtrlType` | `u32` |  | Its control type; 32 in all 386 records. |
| 0x14 | `mID` | `u32` |  | Its id, 65,792 (0x10100) to 1,048,836, each once *(inferred: packed fields, from the hex values)*. |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cLayoutPreset::MyDTI::newInstance` (`rLayoutPreset/rLayoutPreset.cpp`)
- `cLayoutSetEnemy::createUnitEnemy` (`shared/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::getEnemySetTblIndex` (`shared/cLayoutSetEnemy.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rLayoutPreset/rLayoutPreset.cpp`)
- `getDataNum` (`rLayoutPreset/rLayoutPreset.cpp`)
- `load` (`rLayoutPreset/rLayoutPreset.cpp`)
- `loadCore` (`rLayoutPreset/rLayoutPreset.cpp`)
- `rLayoutPreset::loadData` (`rLayoutPreset/rLayoutPreset.cpp`)
- `save` (`derived/rLayoutPreset.save.cpp`)
- `~rTbl2` (`rLayoutPreset/rLayoutPreset.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLayoutPreset`](../../resource-classes/stage-and-map/rLayoutPreset.md)

<!-- data-model:generated end -->
