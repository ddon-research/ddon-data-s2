# `cCatchInfoParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCatchInfoParam : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCatchInfoParam.h` |
| Reached from | [`rCatchInfoParam`](../../resource-classes/game-data-tables/rCatchInfoParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCatchType` | `u32` |  | The catch, `nCatch::CATCH_TYPE` (1 `HUMAN_BEARDOWN` to 21 `BLACK_KNIGHT`); 2 `CYCLOPS` in 19 of 83 records. |
| 0xc | `mCatchActionTblNo` | `u32` |  | The number of the catch's action table, 1 to 9 *(inferred from the name)*. |
| 0x10 | `mIsConst` | `bool` |  | The caught unit is held fixed at the joint (`mConstJointNo`) *(inferred from the name)*. |
| 0x11 | `mRevAdjust` | `bool` |  | The hold's orientation is reversed *(inferred from the name)*. |
| 0x12 | `mConstScaleOff` | `bool` |  | The hold ignores the catcher's scale *(inferred from the name)*. |
| 0x13 | `mIsCheckSlaveDist` | `bool` |  | The catch checks the distance to the caught unit (`mCheckSlaveDist`) *(inferred from the name)*. |
| 0x14 | `mCheckSlaveDist` | `f32` |  | That distance; 200 in every record *(inferred from the name)*. |
| 0x18 | `mConstJointNo` | `u32` |  | The catcher's joint that holds the caught unit; 255 for none (39 records) *(inferred from the name)*. |
| 0x1c | `mLoopTimer` | `f32` |  | How long the hold loops, in frames; 0 to 452 *(inferred from the name)*. |
| 0x20 | `mLeverGachaPoint` | `s32` |  | The struggle points the caught player must mash to escape; 50 to 999,999 (an unescapable hold) *(inferred: the name, "gacha" the Japanese word for mashing a lever)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCatchInfoParam` records: 83 records in 80 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCatchType` | 0x8 | 83 | 20 | `1` | `21` | `2` (19), `3` (10), `13` (9) |
| `mCatchActionTblNo` | 0xc | 83 | 9 | `1` | `9` | `2` (56), `3` (11), `5` (6) |
| `mIsConst` | 0x10 | 83 | 2 |  |  | `true` (72), `false` (11) |
| `mRevAdjust` | 0x11 | 83 | 2 |  |  | `false` (71), `true` (12) |
| `mConstScaleOff` | 0x12 | 83 | 2 |  |  | `false` (69), `true` (14) |
| `mIsCheckSlaveDist` | 0x13 | 83 | 2 |  |  | `false` (64), `true` (19) |
| `mCheckSlaveDist` | 0x14 | 83 | 1 | `200` | `200` | `200` (83) |
| `mConstJointNo` | 0x18 | 83 | 5 | `2` | `255` | `255` (39), `8` (32), `12` (10) |
| `mLoopTimer` | 0x1c | 83 | 10 | `0` | `452` | `150` (39), `90` (12), `120` (9) |
| `mLeverGachaPoint` | 0x20 | 83 | 12 | `50` | `999999` | `150` (23), `220` (10), `100` (9) |

## Where the code reads it

- `cpCatchCtrl::catchHitGroupOther` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::catchHitGroupPlayer` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::checkClutched` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::getActNoRelease` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::getCatchLoopTimer` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setCancel` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setCatch` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setConstrain` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setLeverGachaPoint` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `rCatchInfoParam::loadData` (`recompilation/src/DD_ONLINE/prog/rCatchInfoParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCatchInfoParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCatchInfoParam`](../../resource-classes/game-data-tables/rCatchInfoParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCatchInfoParam`](../../resource-classes/game-data-tables/rCatchInfoParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010310/obj/catchparam/em010310.cip.json`](/client/02030004-v2/EM/EM010310/obj/catchparam/em010310.cip.json).
