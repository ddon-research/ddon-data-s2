# `cErosionRegionRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionRegionRes : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |
| Reached from | [`rErosionRegion`](../../resource-classes/game-data-tables/rErosionRegion.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRegionCategory` | `s32` |  | The erosion region's category, 1 to 4 over the 27 records of 8 files; [`cErosionSuperInfoRes`](cErosionSuperInfoRes.md)`::mRegionCategory` takes the same four values. *(inferred: the field name and the shared values)* |
| 0xc | `mRegeneratePriority` | `s32` |  | *Not in the file:* `rErosionRegion::loadData` does not read it, and the constructor sets 0. The order in which regions regrow. *(inferred: the field name)* |
| 0x10 | `mJointNo` | `s32` |  | The joint the region sits on (a joint number of the enemy's model), 68 to 156. *(inferred: the field name)* |
| 0x14 | `mBreakShlIndex` | `s32` |  | The shell (attack object) fired when the region breaks, as an index into the enemy's shell list; 0 in every record. *(inferred: the field name)* |
| 0x18 | `mGenerateShlIndex` | `s32` |  | The shell fired when the region regrows; 0, and 11 in one record. *(inferred: the field name)* |
| 0x1c | `mJointNo2` | `s32` |  | A second joint of the region; -1 (none) in 19 of 27. *(inferred: the field name and values)* |
| 0x20 | `mBreakShlIndex2` | `s32` |  | The break shell of the second joint; 0 in every record. *(inferred: the field name)* |
| 0x24 | `mGenerateShlIndex2` | `s32` |  | The regrow shell of the second joint; 0 in every record. *(inferred: the field name)* |
| 0x28 | `mJointNo3` | `s32` |  | A third joint of the region; -1 (none) in every record. *(inferred: the field name and values)* |
| 0x2c | `mBreakShlIndex3` | `s32` |  | The break shell of the third joint; 0 in every record. *(inferred: the field name)* |
| 0x30 | `mGenerateShlIndex3` | `s32` |  | The regrow shell of the third joint; 0 in every record. *(inferred: the field name)* |
| 0x34 | `mScaleJointNo` | `s32` |  | The joint whose scale changes with the region (see [`cErosionRegionScaleChange`](cErosionRegionScaleChange.md)). *(inferred: the field name)* |
| 0x38 | `mScaleJointNo2` | `s32` |  | A second scaled joint; -1 (none) in 16 of 27. *(inferred: the field name and values)* |
| 0x3c | `mScaleChangeType` | `s32` |  | How the scale changes, 1 or 2. *(inferred: the field name; what the two values select is not traced)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cErosionRegionRes` records: 27 records in 8 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mRegionCategory` | 0x8 | 27 | 4 | `1` | `4` | `1` (8), `2` (8), `3` (8) |
| `mRegeneratePriority` | 0xc | 27 | 1 | `0` | `0` | `0` (27) |
| `mJointNo` | 0x10 | 27 | 11 | `68` | `156` | `101` (4), `149` (4), `156` (4) |
| `mBreakShlIndex` | 0x14 | 27 | 1 | `0` | `0` | `0` (27) |
| `mGenerateShlIndex` | 0x18 | 27 | 2 | `0` | `11` | `0` (26), `11` (1) |
| `mJointNo2` | 0x1c | 27 | 4 | `-1` | `106` | `-1` (19), `106` (4), `71` (2) |
| `mBreakShlIndex2` | 0x20 | 27 | 1 | `0` | `0` | `0` (27) |
| `mGenerateShlIndex2` | 0x24 | 27 | 1 | `0` | `0` | `0` (27) |
| `mJointNo3` | 0x28 | 27 | 1 | `-1` | `-1` | `-1` (27) |
| `mBreakShlIndex3` | 0x2c | 27 | 1 | `0` | `0` | `0` (27) |
| `mGenerateShlIndex3` | 0x30 | 27 | 1 | `0` | `0` | `0` (27) |
| `mScaleJointNo` | 0x34 | 27 | 9 | `68` | `159` | `68` (8), `156` (4), `159` (4) |
| `mScaleJointNo2` | 0x38 | 27 | 6 | `-1` | `75` | `-1` (16), `69` (4), `71` (3) |
| `mScaleChangeType` | 0x3c | 27 | 2 | `1` | `2` | `2` (15), `1` (12) |

## Where the code reads it

- `cErosionRegion::setErosionRes` (`recompilation/src/DD_ONLINE/prog/cErosionRegion.cpp`)
- `cpErosionEnemy::setErosionRegionRes` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `rErosionRegion::loadData` (`recompilation/src/DD_ONLINE/prog/rErosionRegion.cpp`)
- `rTbl2<cErosionRegionRes>::allocData` (`recompilation/src/DD_ONLINE/prog/rErosionRegion.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionRegion`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rErosionRegion`](../../resource-classes/game-data-tables/rErosionRegion.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

A file of [`rErosionRegion`](../../resource-classes/game-data-tables/rErosionRegion.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion.json`](/client/02030004-v2/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion.json).
