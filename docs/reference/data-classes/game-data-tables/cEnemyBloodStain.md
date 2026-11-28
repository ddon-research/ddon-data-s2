# `cEnemyBloodStain`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyBloodStain : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyBloodStain.h` |
| Reached from | [`rEnemyBloodStain`](../../resource-classes/game-data-tables/rEnemyBloodStain.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBloodStainType` | `s32` |  | The kind of blood stain, 1 or 2 *(inferred from the name)*. |
| 0xc | `mHpRateLv1` | `f32` |  | The HP fraction below which stain level 1 shows; 0.7 *(inferred from the name)*. |
| 0x10 | `mHpRateLv2` | `f32` |  | The HP fraction for level 2; 0.5. |
| 0x14 | `mHpRateLv3` | `f32` |  | The HP fraction for level 3; 0.3. |
| 0x18 | `mRegionNoLv1` | `s32` |  | The body region that shows level 1; 7 *(inferred from the name)*. |
| 0x1c | `mRegionNoLv2` | `s32` |  | The region for level 2; 8. |
| 0x20 | `mRegionNoLv3` | `s32` |  | The region for level 3; 9. |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyBloodStain::MyDTI::newInstance` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `getDataNum` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `load` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `loadCore` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `rEnemyBloodStain::loadData` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `save` (`derived/rEnemyBloodStain.save.cpp`)
- `~rTbl2` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyBloodStain`](../../resource-classes/game-data-tables/rEnemyBloodStain.md)

<!-- data-model:generated end -->
