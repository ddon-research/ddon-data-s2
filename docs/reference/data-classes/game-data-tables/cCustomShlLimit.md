# `cCustomShlLimit`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCustomShlLimit : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShlLimit.h` |
| Reached from | [`rCustimShlLimit`](../../resource-classes/game-data-tables/rCustimShlLimit.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLimitId` | `s32` |  | The limit's id; 0 in both rows. Read by `sShlManager::progCustomLimit` (a stub). |
| 0xc | `mShlMaxNum` | `u32` |  | The most shells (projectiles) of the kind alive at once; 4 and 12 *(inferred: "shl" is the game's word for shell, `uShlBase`)*. |
| 0x10 | `mLimitType` | `u32` |  | What the limit counts, 0 or 1 *(inferred from the name)*. |
| 0x14 | `mKillType` | `u32` |  | What happens to the oldest shell past the limit; 1 in both rows *(inferred: the stub's local `pTmpKillShl`)*. |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCustomShlLimit::MyDTI::newInstance` (`shared/rShlLimit.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rShlLimit.cpp`)
- `getDataNum` (`shared/rShlLimit.cpp`)
- `load` (`shared/rShlLimit.cpp`)
- `loadCore` (`shared/rShlLimit.cpp`)
- `rCustimShlLimit::loadData` (`shared/rShlLimit.cpp`)
- `sShlManager::progCustomLimit` (`rPriorityThink/sShlManager.cpp`)
- `save` (`derived/rCustimShlLimit.save.cpp`)
- `~rTbl2` (`shared/rShlLimit.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCustimShlLimit`](../../resource-classes/game-data-tables/rCustimShlLimit.md)

<!-- data-model:generated end -->
