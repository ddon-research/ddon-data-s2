# `cCraftSkillSpdData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCraftSkillSpdData : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftSkillSpd.h` |
| Reached from | [`rCraftSkillSpd`](../../resource-classes/game-data-tables/rCraftSkillSpd.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSpdRate1` | `u32` |  | The craft time rate of kind 0, per mille, at the row's level: `cCraftSkill::getSpdRate(type, Lv)` takes row `Lv`, and `cCraftSkillSpdData::getRate(type)` returns `mSpdRate1` for type 0. 1000 at level 0 falling to 400 at 120. |
| 0xc | `mSpdRate2` | `u32` |  | The rate of kind 1 (`getRate(1)`): 995 falling to 40. |

## Enums

### `cCraftSkillSpdData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 3 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCraftSkillSpdData` records: 363 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSpdRate1` | 0x8 | 363 | 121 | `400` | `1000` | `1000` (3), `400` (3), `406` (3) |
| `mSpdRate2` | 0xc | 363 | 111 | `40` | `995` | `78` (6), `79` (6), `80` (6) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftSkill::getSpdRate` (`shared/cCraftSkill.cpp`)
- `cCraftSkillSpdData::MyDTI::newInstance` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `getDataNum` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `load` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `loadCore` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `rCraftSkillSpd::loadData` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `save` (`derived/rCraftSkillSpd.save.cpp`)
- `~rTbl2` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCraftSkillSpd`](../../resource-classes/game-data-tables/rCraftSkillSpd.md)

<!-- data-model:generated end -->
