# `cAIPawnEmNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnEmNode : cAIResource : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.h` |
| Reached from | [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmStatusNo` | `u32` |  | The enemy status this entry is for, the key the pawn looks up when it meets the enemy. *(inferred: the name)* |
| 0xc | `mWeakAttrFlag` | `cAIPawnActionGroupFlag` | 16 | The pawn action groups the enemy is weak to (`cAIPawnActionGroupFlag`, 128 bits). *(inferred: the name)* |
| 0x1c | `mDisableAttrFlag` | `cAIPawnActionGroupFlag` | 16 | The pawn action groups that do not work on the enemy. *(inferred: the name)* |
| 0x2c | `mTargetPosFlag` | `cAIPawnTargetPosFlag` | 8 | The parts a pawn may aim at (`cAIPawnTargetPosFlag`). *(inferred: the name)* |
| 0x34 | `mActiveCoreRegionNo` | `s32` |  | The region number of the enemy's active core (weak point), -1 for none. *(inferred: the name)* |
| 0x38 | `mAddPrio` | `s32` |  | A priority added to the enemy as a target. *(inferred: the name)* |
| 0x3c | `mAIPawnEmParamFlag` | `cAIPawnEmParamFlag` | 4 | Flags of the entry (`cAIPawnEmParamFlag`). *(inferred)* |
| 0x40 | `mFlgDefaultAttr` | `bool` |  | Whether the default attribute settings apply. *(inferred: the name)* |
| 0x41 | `mAttackNoInterval` | `bool` |  | Whether pawns attack without a pause between attacks. *(inferred: the name)* |
| 0x44 | `mLayer` | `s32` |  | A layer number the entry belongs to. *(inferred: the name)* |
| 0x48 | `mActiveMaskEffectResionNo` | `s32` |  | The region number of a masking effect (the spelling `Resion` is the game's). *(inferred: the name)* |
| 0x4c | `mEmSpStatus` | `s32` |  | A special enemy status (ddon-extractor's `AIPawnEnemySpStatusType`). *(inferred)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAIPawnEmNode` records: 4430 records in 357 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEmStatusNo` | 0x8 | 4430 | 8 | `0` | `4294967295` | `4294967295` (1628), `2` (1344), `4` (679) |
| `mActiveCoreRegionNo` | 0x34 | 4430 | 32 | `-1` | `160` | `-1` (3978), `11` (56), `5` (52) |
| `mAddPrio` | 0x38 | 4430 | 29 | `-2` | `37` | `13` (548), `14` (486), `3` (415) |
| `mFlgDefaultAttr` | 0x40 | 4430 | 2 |  |  | `false` (3280), `true` (1150) |
| `mAttackNoInterval` | 0x41 | 4430 | 2 |  |  | `false` (3109), `true` (1321) |
| `mLayer` | 0x44 | 4430 | 31 | `-1` | `56` | `-1` (4123), `5` (24), `56` (24) |
| `mActiveMaskEffectResionNo` | 0x48 | 4430 | 4 | `-1` | `6` | `-1` (4424), `1` (2), `4` (2) |
| `mEmSpStatus` | 0x4c | 4430 | 2 | `0` | `3` | `0` (4292), `3` (138) |

## Where the code reads it

- `allocData` (`shared/rAIPawnEmParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAIPawnEmNode::MyDTI::newInstance` (`shared/rAIPawnEmParam.cpp`)
- `cpAIPawnEmChecker::getActiveAIPawnEmPrmNode` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `cpAIPawnEmChecker::getActivePrmNode` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAIPawnEmParam.cpp`)
- `getDataNum` (`shared/rAIPawnEmParam.cpp`)
- `load` (`shared/rAIPawnEmParam.cpp`)
- `loadCore` (`shared/rAIPawnEmParam.cpp`)
- `rAIPawnEmParam::loadCore` (`shared/rAIPawnEmParam.cpp`)
- `rAIPawnEmParam::loadData` (`shared/rAIPawnEmParam.cpp`)
- `save` (`derived/rAIPawnEmParam.save.cpp`)
- `~MtTypedArray` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `~rTbl2` (`shared/rAIPawnEmParam.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Pawns](../../../explanation/features/pawns.md).
