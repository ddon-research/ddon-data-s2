# `cCaughtInfoParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCaughtInfoParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCaughtInfoParam.h` |
| Reached from | [`rCaughtInfoParam`](../../resource-classes/game-data-other/rCaughtInfoParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCatchType` | `u32` |  | A bit set of the catch kinds the row covers; ddon-extractor names its bits (`CATCH_TYPE_HUMAN_BEARDOWN`, `CATCH_TYPE_CYCLOPS`, `CATCH_TYPE_ORC`, …). |
| 0xc | `mCaughtActionTblNo` | `u32` |  | The row of the caught-action table that gives the caught unit's action, below 8 (`cpCatchCtrl::setCaught`). |
| 0x10 | `mConstOffsetPos` | `MtVector3` | 16 | The caught unit's position relative to the catcher's joint (`cpCatchCtrl::setConstrain`). |
| 0x20 | `mConstOffsetAngle` | `MtVector3` | 16 | Its rotation there, in degrees. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCaughtInfoParam` records: 549 records in 197 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCatchType` | 0x8 | 549 | 20 | `1` | `21` | `10` (169), `1` (168), `17` (168) |
| `mCaughtActionTblNo` | 0xc | 549 | 8 | `0` | `7` | `2` (232), `3` (168), `6` (104) |

## Where the code reads it

- `cpCatchCtrl::setCaught` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setClutched` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setConstrain` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setEscape` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `rCaughtInfoParam::loadData` (`recompilation/src/DD_ONLINE/prog/rCaughtInfoParam.cpp`)
- `rTbl2<cCaughtInfoParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rCaughtInfoParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCaughtInfoParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCaughtInfoParam`](../../resource-classes/game-data-other/rCaughtInfoParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

## Sample

A file of [`rCaughtInfoParam`](../../resource-classes/game-data-other/rCaughtInfoParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/catchparam/em_goblin_s.caip.json`](/client/02030004-v2/EM/EM010100/obj/catchparam/em_goblin_s.caip.json).
