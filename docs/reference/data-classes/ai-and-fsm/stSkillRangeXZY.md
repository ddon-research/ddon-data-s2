# `stSkillRangeXZY`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `stSkillRangeXZY` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.h` |
| Held by | `cAIPawnSkillParamNode::mSkillRange` |
| Reached from | [`rAIPawnSkillParamTbl`](../../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `MaxRangeXZ` | `f32` |  | The largest horizontal distance to the target at which the skill is used. *(inferred: the name)* |
| 0x4 | `MinRangeXZ` | `f32` |  | The smallest horizontal distance. *(inferred: the name)* |
| 0x8 | `MaxRangeY` | `f32` |  | The largest height difference. *(inferred: the name)* |
| 0xc | `MinRangeY` | `f32` |  | The smallest height difference. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `stSkillRangeXZY`; no value of `stSkillRangeXZY` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIPawnSkillParamNode::calcSkillRange` (`recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.cpp`)

## Related

- The resource class: [`rAIPawnSkillParamTbl`](../../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md)

<!-- data-model:generated end -->
