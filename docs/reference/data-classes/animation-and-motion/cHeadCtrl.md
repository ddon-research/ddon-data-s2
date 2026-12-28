# `cHeadCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cHeadCtrl : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rHeadCtrl.h` |
| Reached from | [`rHeadCtrl`](../../resource-classes/animation-and-motion/rHeadCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `s32` |  | The joint number of the neck or head joint, 1 to 130; 4 and 2 are the commonest. |
| 0xc | `mAngleBlend` | `f32` |  | The joint's share of the sideways turn, 0 to 1. *(inferred: the name)* |
| 0x10 | `mAngleLimit` | `MtVector2` | 8 | The joint's limits to the left (`x`) and to the right (`y`), in degrees (`cpHeadCtrl::updateHeadCtrl`). |
| 0x18 | `mLocal` | `bool` |  | Whether the turn is in the joint's own frame; true on 120 of 782. *(inferred: the name)* |
| 0x1c | `mLocalAxis` | `u32` |  | The joint's axis for that turn, 1 on 726 joints and 5 on 56. *(inferred: the name)* |
| 0x20 | `mPitchBlend` | `f32` |  | The joint's share of the up-and-down turn, 0 to 1. *(inferred: the name)* |
| 0x28 | `mPitchLimit` | `MtVector2` | 8 | The joint's limits upwards (`x`) and downwards (`y`), in degrees (`cpHeadCtrl::updateHeadCtrl`). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cHeadCtrl` records: 782 records in 266 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 782 | 11 | `1` | `130` | `4` (257), `2` (187), `81` (61) |
| `mAngleBlend` | 0xc | 782 | 14 | `0` | `1` | `0` (136), `0.15` (132), `0.5` (130) |
| `mLocal` | 0x18 | 782 | 2 |  |  | `false` (662), `true` (120) |
| `mLocalAxis` | 0x1c | 782 | 2 | `1` | `5` | `1` (726), `5` (56) |
| `mPitchBlend` | 0x20 | 782 | 10 | `0` | `1` | `1` (287), `0` (227), `0.15` (112) |

## Where the code reads it

- `cpHeadCtrl::initHeadCtrl` (`recompilation/src/DD_ONLINE/prog/cpHeadCtrl.cpp`)
- `cpHeadCtrl::updateHeadCtrl` (`recompilation/src/DD_ONLINE/prog/cpHeadCtrl.cpp`)
- `rHeadCtrl::loadCore` (`recompilation/src/DD_ONLINE/prog/rHeadCtrl.cpp`)
- `rHeadCtrl::loadData` (`recompilation/src/DD_ONLINE/prog/rHeadCtrl.cpp`)
- `rTbl2<cHeadCtrl>::allocData` (`recompilation/src/DD_ONLINE/prog/rHeadCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHeadCtrl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rHeadCtrl`](../../resource-classes/animation-and-motion/rHeadCtrl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rHeadCtrl`](../../resource-classes/animation-and-motion/rHeadCtrl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl.json).
