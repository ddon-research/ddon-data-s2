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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyBloodStain` records: 4 records in 4 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mBloodStainType` | 0x8 | 4 | 2 | `1` | `2` | `1` (3), `2` (1) |
| `mHpRateLv1` | 0xc | 4 | 1 | `0.7` | `0.7` | `0.7` (4) |
| `mHpRateLv2` | 0x10 | 4 | 1 | `0.5` | `0.5` | `0.5` (4) |
| `mHpRateLv3` | 0x14 | 4 | 1 | `0.3` | `0.3` | `0.3` (4) |
| `mRegionNoLv1` | 0x18 | 4 | 1 | `7` | `7` | `7` (4) |
| `mRegionNoLv2` | 0x1c | 4 | 1 | `8` | `8` | `8` (4) |
| `mRegionNoLv3` | 0x20 | 4 | 1 | `9` | `9` | `9` (4) |

## Where the code reads it

- `cpEnemyBloodStain::setBloodStainRes` (`recompilation/src/DD_ONLINE/prog/cpEnemyBloodStain.cpp`)
- `rEnemyBloodStain::loadData` (`recompilation/src/DD_ONLINE/prog/rEnemyBloodStain.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyBloodStain`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEnemyBloodStain`](../../resource-classes/game-data-tables/rEnemyBloodStain.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEnemyBloodStain`](../../resource-classes/game-data-tables/rEnemyBloodStain.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs.json`](/client/02030004-v2/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs.json).
