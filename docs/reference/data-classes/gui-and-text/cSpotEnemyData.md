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

The reconstruction's own `load` ran over 17 files of the resource classes that hold `cSpotEnemyData`; no value of `cSpotEnemyData` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAreaMasterSpotDetailData`, which the export leaves out

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

## Sample

A file of [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd.json`](/client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd.json).
