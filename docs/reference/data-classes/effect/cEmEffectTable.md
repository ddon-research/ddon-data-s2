# `cEmEffectTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmEffectTable : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmEffectTable.h` |
| Reached from | [`rEmEffectTable`](../../resource-classes/effect/rEmEffectTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIdx` | `u32` |  | The record's index in the enemy's table. *(inferred: the name)* |
| 0xc | `mEffectSyncBitNo` | `u32` |  | The sync bit that sets the effect. *(inferred: the name)* |
| 0x10 | `mEffectResNo` | `u32` |  | Which of the enemy's effect providers holds the effect. *(inferred: the name)* |
| 0x14 | `mEffectEndType` | `s32` |  | How the effect ends. *(inferred: the name)* |
| 0x18 | `mEffectIndexNo` | `s32` |  | The effect group in the provider ([rEffectProvider](../../resource-classes/effect/rEffectProvider.md)'s `EffectIndex`). *(inferred: the name)* |
| 0x1c | `mEffectElementNo` | `s32` |  | The element in that group. *(inferred: the name)* |
| 0x20 | `mDieNoCall` | `bool` |  | Whether the effect is not shown once the enemy has died. *(inferred: the name, as `cEmSoundTable::mDieIsNoCall`)* |
| 0x24 | `mBoneNo` | `u32` |  | The joint the effect is set on. *(inferred: the name)* |
| 0x30 | `mOffsetPos` | `MtVector3` | 16 | An offset from that joint. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 141 files of the resource classes that hold `cEmEffectTable`; no value of `cEmEffectTable` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpEnemyEffect::playEffect` (`recompilation/src/DD_ONLINE/prog/cpEnemyEffect.cpp`)
- `cpEnemyEffect::playEffectResTableIdx` (`recompilation/src/DD_ONLINE/prog/cpEnemyEffect.cpp`)
- `rEmEffectTable::loadData` (`recompilation/src/DD_ONLINE/prog/rEmEffectTable.cpp`)
- `rEmEffectTable::saveData` (`recompilation/src/DD_ONLINE/prog/rEmEffectTable.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rEmEffectTable`](../../resource-classes/effect/rEmEffectTable.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEmEffectTable`](../../resource-classes/effect/rEmEffectTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010105/obj/em/em010105/params/em010105.eef.json`](/client/02030004-v2/EM/EM010105/obj/em/em010105/params/em010105.eef.json).
