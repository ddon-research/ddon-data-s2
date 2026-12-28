# `cJumpParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJumpParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJumpParamTbl.h` |
| Reached from | [`rJumpParamTbl`](../../resource-classes/game-data-tables/rJumpParamTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSpeedY` | `f32` |  | The jump's starting vertical speed, added to the unit's velocity (`cJumpParamCtrl::addInitialize`). |
| 0xc | `mSpeedZ` | `f32` |  | Its starting forward speed, in the direction of the lever or of the unit's own facing (`cJumpParamCtrl::addInitialize`). |
| 0x10 | `mGravity` | `f32` |  | The vertical acceleration during the jump, negative: -2.205 in 180 of 323 records (`cJumpParamCtrl::addInitialize`). |
| 0x14 | `mDampingZ` | `f32` |  | The damping of the forward speed. *(inferred: the field name)* |
| 0x18 | `mAddMoveSpeedXZ` | `f32` |  | Ground speed added during the jump. *(inferred: the field name)* |
| 0x1c | `mIsAwakening` | `bool` |  | Whether this is an awakened jump: true in 22 of 323. *(inferred: the field name)* |
| 0x20 | `mAwakeJumpAdd` | `f32` |  | The extra height of an awakened jump: 3.95 in 306. *(inferred: the field name)* |
| 0x28 | `mComment` | `MtString` | 8 | *Not in the file:* a designer's comment, a reflected property (`MtProperty`). *(the load and save cover the other members only)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cJumpParam` records: 323 records in 14 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSpeedY` | 0x8 | 323 | 99 | `-20` | `73.36` | `0` (45), `9.92` (16), `23` (14) |
| `mSpeedZ` | 0xc | 323 | 42 | `-52.375` | `70` | `0` (217), `6` (12), `13.95` (11) |
| `mGravity` | 0x10 | 323 | 47 | `-70` | `0` | `-2.205` (180), `-3.3075` (26), `-1.65375` (13) |
| `mDampingZ` | 0x14 | 323 | 22 | `0` | `5` | `0.3` (111), `1.5` (84), `0` (52) |
| `mAddMoveSpeedXZ` | 0x18 | 323 | 14 | `0` | `13` | `4.25` (156), `2.125` (65), `0` (55) |
| `mIsAwakening` | 0x1c | 323 | 2 |  |  | `false` (301), `true` (22) |
| `mAwakeJumpAdd` | 0x20 | 323 | 6 | `0.8` | `3.95` | `3.95` (306), `2` (9), `0.8` (5) |

## Where the code reads it

- `cJob09Custom06Jump::init` (`recompilation/src/DD_ONLINE/prog/cJob09Action.cpp`)
- `cJob09Custom06Jump::move` (`recompilation/src/DD_ONLINE/prog/cJob09Action.cpp`)
- `cJumpParamCtrl::addInitialize` (`recompilation/src/DD_ONLINE/prog/cJumpParamCtrl.cpp`)
- `cJumpParamCtrl::initialize` (`recompilation/src/DD_ONLINE/prog/cJumpParamCtrl.cpp`)
- `cJumpParamCtrl::initializeMoveRad` (`recompilation/src/DD_ONLINE/prog/cJumpParamCtrl.cpp`)
- `rJumpParamTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rJumpParamTbl.cpp`)
- `rTbl2<cJumpParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rJumpParamTbl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJumpParamTbl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rJumpParamTbl`](../../resource-classes/game-data-tables/rJumpParamTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rJumpParamTbl`](../../resource-classes/game-data-tables/rJumpParamTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/jump/commonjmpparam.jmp.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/jump/commonjmpparam.jmp.json).
