# `cSpotEnemyData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cSpotEnemyData : cUIResource : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |
| Held by | `cAreaMasterSpotDetailData::mEnemyArray` |
| Reached from | [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEnemyGroupId` | `u32` |  | The enemy, an id of the enemy group list (1 is "Goblin"). *(inferred: the extractor's lookup)* |
| 0xc | `mEnemyNamedId` | `u32` |  | A named variant, the `namedparam_<id>` key of `named_param.gmd`, 0 for none. *(inferred: the extractor's lookup)* |
| 0x10 | `mLevel` | `u16` |  | The enemy's level. *(inferred: the name)* |
| 0x12 | `mRank` | `u8` |  | The enemy's rank. *(inferred: the name)* |

## Values

No `cSpotEnemyData` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cSpotEnemyData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `nDDOIO::readMtArray` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterSpotDetailData.save.cpp`)
- `~MtTypedArray` (`shared/rAreaMasterSpotData.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).
