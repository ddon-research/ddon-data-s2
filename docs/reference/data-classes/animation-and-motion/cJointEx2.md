# `cJointEx2`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJointEx2 : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJointEx2.h` |
| Reached from | [`rJointEx2`](../../resource-classes/animation-and-motion/rJointEx2.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `u8` |  | The helper joint, a joint number from 54 to 251. |
| 0x9 | `mRefJntNo` | `u8` |  | The joint it follows, 4 to 117. *(inferred: the name)* |
| 0xa | `mAxis` | `u8` |  | Bits of the axes it follows, 1 to 7; 7 (all three) on 410 joints. *(inferred: the name)* |
| 0xb | `mLimitAxis` | `u8` |  | Bits of the axes that are limited; 0 on all but 4 joints. *(inferred: the name)* |
| 0xc | `mRate` | `f32` |  | How much of the rotation it takes, 0.5 on all but 4 joints. *(inferred: the name)* |
| 0x10 | `mTwistRate` | `f32` |  | Its share of the twist along the bone, 0 on 1,031 joints and 0.25 on 62. *(inferred: the name)* |
| 0x20 | `mRotAdd` | `MtVector3` | 16 | A rotation added on top. *(inferred: the name)* |
| 0x30 | `mLimitMin` | `f32` |  | The lowest angle, in degrees, 0 or -180. *(inferred: the name)* |
| 0x34 | `mLimitMax` | `f32` |  | The highest angle, 0 or 180. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cJointEx2` records: 1,102 records in 120 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 1,102 | 33 | `54` | `251` | `58` (105), `54` (104), `57` (94) |
| `mRefJntNo` | 0x9 | 1,102 | 33 | `4` | `117` | `6` (116), `12` (110), `8` (110) |
| `mAxis` | 0xa | 1,102 | 6 | `1` | `7` | `7` (410), `1` (363), `2` (122) |
| `mLimitAxis` | 0xb | 1,102 | 2 | `0` | `3` | `0` (1,098), `3` (4) |
| `mRate` | 0xc | 1,102 | 2 | `0.5` | `1` | `0.5` (1,098), `1` (4) |
| `mTwistRate` | 0x10 | 1,102 | 3 | `0` | `0.8` | `0` (1,031), `0.25` (62), `0.8` (9) |
| `mLimitMin` | 0x30 | 1,102 | 2 | `-180` | `0` | `0` (1,100), `-180` (2) |
| `mLimitMax` | 0x34 | 1,102 | 2 | `0` | `180` | `0` (1,100), `180` (2) |

## Where the code reads it

- `rJointEx2::loadCore` (`recompilation/src/DD_ONLINE/prog/rJointEx2.cpp`)
- `rJointEx2::loadData` (`recompilation/src/DD_ONLINE/prog/rJointEx2.cpp`)
- `rTbl2<cJointEx2>::allocData` (`recompilation/src/DD_ONLINE/prog/rJointEx2.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJointEx2`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rJointEx2`](../../resource-classes/animation-and-motion/rJointEx2.md)

<!-- data-model:generated end -->

## Sample

A file of [`rJointEx2`](../../resource-classes/animation-and-motion/rJointEx2.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010205/obj/em/em010204/model/em010204.jex2.json`](/client/02030004-v2/EM/EM010205/obj/em/em010204/model/em010204.jex2.json).
