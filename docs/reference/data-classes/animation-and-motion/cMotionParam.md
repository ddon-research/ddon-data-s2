# `cMotionParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMotionParam : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMotionParam.h` |
| Reached from | [`rMotionParam`](../../resource-classes/animation-and-motion/rMotionParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mInterFrame` | `f32` |  | The frames of the blend into the motion, or -1 for the default (299,655 of the 302,847 records); 0 to 20 otherwise. *(inferred: the name)* |
| 0xc | `mIsContinue` | `bool` |  | Whether the motion continues from the one before instead of restarting; true on 16,300 records. *(inferred: the name)* |
| 0x10 | `mIKFlag` | `u32` |  | Bits of which IK the motion uses: 4 on nearly every record, 12 on 1,999. *(inferred: the name)* |
| 0x14 | `mIKFlagFSM` | `u32` |  | The same bits when a script plays the motion; 4 on nearly every record. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cMotionParam` records: 302,847 records in 1,183 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mInterFrame` | 0x8 | 302,847 | 8 | `-1` | `20` | `-1` (299,655), `0` (3,098), `10` (42) |
| `mIsContinue` | 0xc | 302,847 | 2 |  |  | `false` (286,547), `true` (16,300) |
| `mIKFlag` | 0x10 | 302,847 | 5 | `0` | `13` | `4` (300,652), `12` (1,999), `5` (137) |
| `mIKFlagFSM` | 0x14 | 302,847 | 7 | `4` | `15` | `4` (300,744), `12` (1,996), `7` (60) |

## Where the code reads it

- `rMotionParam::loadData` (`recompilation/src/DD_ONLINE/prog/rMotionParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionParam`, which the export leaves out
- `uCharacter::getMotionInterFrame` (`recompilation/src/DD_ONLINE/prog/uCharacter.cpp`)
- `uEnemy::updateMatrix` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::callbackPreSetMotion` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::updateArmIK` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uMockUpModel::updateArmIK` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rMotionParam`](../../resource-classes/animation-and-motion/rMotionParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rMotionParam`](../../resource-classes/animation-and-motion/rMotionParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam.json).
