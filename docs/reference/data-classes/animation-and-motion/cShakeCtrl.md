# `cShakeCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShakeCtrl : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShakeCtrl.h` |
| Reached from | [`rShakeCtrl`](../../resource-classes/animation-and-motion/rShakeCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `s32` |  | The joint that shakes, 0 to 105. |
| 0xc | `mShakeRot` | `f32` |  | How far the joint turns, 0 to 60, most often 5 or 10. *(inferred: the name)* |
| 0x10 | `mShakeAxis` | `f32` |  | The turn about the shake's axis, 0 to 30. *(inferred: the name)* |
| 0x14 | `mShakeTrans` | `f32` |  | How far the joint moves, 0 to 100. *(inferred: the name)* |
| 0x18 | `mJntNoChild` | `s32` |  | The index of the record the shake passes to, or -1; 0 to 4. *(inferred: the name)* |
| 0x1c | `mChildRate` | `f32` |  | The share that passes to it, 0.1 to 2. *(inferred: the name)* |
| 0x20 | `mAxis` | `u32` |  | The axis of the shake, 0 to 5. *(inferred: the name)* |
| 0x24 | `mFlag` | `u32` |  | An option bit, set on 992 of 1,793. *(inferred: the name)* |
| 0x28 | `mIK` | `u32` |  | Bits of the IK left on during the shake, 12 or 15 (0 on 14). *(inferred: the name, as `cMotionParam::mIKFlag`)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cShakeCtrl` records: 1,793 records in 405 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 1,793 | 18 | `0` | `105` | `0` (404), `4` (191), `10` (174) |
| `mShakeRot` | 0xc | 1,793 | 16 | `0` | `60` | `5` (442), `10` (440), `20` (298) |
| `mShakeAxis` | 0x10 | 1,793 | 10 | `0` | `30` | `10` (621), `5` (466), `0` (312) |
| `mShakeTrans` | 0x14 | 1,793 | 15 | `0` | `100` | `0` (714), `5` (335), `10` (303) |
| `mJntNoChild` | 0x18 | 1,793 | 4 | `-1` | `4` | `0` (1,356), `-1` (387), `1` (32) |
| `mChildRate` | 0x1c | 1,793 | 9 | `0.1` | `2` | `1` (660), `0.5` (462), `0.2` (358) |
| `mAxis` | 0x20 | 1,793 | 6 | `0` | `5` | `1` (610), `4` (596), `3` (194) |
| `mFlag` | 0x24 | 1,793 | 2 | `0` | `1` | `1` (992), `0` (801) |
| `mIK` | 0x28 | 1,793 | 3 | `0` | `15` | `12` (1,042), `15` (737), `0` (14) |

## Where the code reads it

- `cpShakeCtrl::findNearestCnsShakeCtrl` (`recompilation/src/DD_ONLINE/prog/cpShakeCtrl.cpp`)
- `cpShakeCtrl::initShakeCtrl` (`recompilation/src/DD_ONLINE/prog/cpShakeCtrl.cpp`)
- `cpShakeCtrl::updateShakeCtrl` (`recompilation/src/DD_ONLINE/prog/cpShakeCtrl.cpp`)
- `rShakeCtrl::loadCore` (`recompilation/src/DD_ONLINE/prog/rShakeCtrl.cpp`)
- `rShakeCtrl::loadData` (`recompilation/src/DD_ONLINE/prog/rShakeCtrl.cpp`)
- `rTbl2<cShakeCtrl>::allocData` (`recompilation/src/DD_ONLINE/prog/rShakeCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rShakeCtrl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rShakeCtrl`](../../resource-classes/animation-and-motion/rShakeCtrl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rShakeCtrl`](../../resource-classes/animation-and-motion/rShakeCtrl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl.json).
