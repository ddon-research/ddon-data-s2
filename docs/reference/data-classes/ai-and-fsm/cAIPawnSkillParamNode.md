# `cAIPawnSkillParamNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnSkillParamNode : cAIResource : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.h` |
| Reached from | [`rAIPawnSkillParamTbl`](../../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJob` | `s32` |  | The job (vocation) the skill belongs to, the job id `job_name.gmd` keys. *(inferred: the name)* |
| 0xc | `mActNo` | `s32` |  | The pawn action number that uses the skill. *(inferred: the name)* |
| 0x10 | `mNormalSkillId` | `s32` |  | The core skill's number in its job, the `NORMAL_SKILL_NAME_<job>_<n>` key of `normal_skill_name_<job>.gmd` (ddon-extractor's `getSkillName`). *(inferred)* |
| 0x14 | `mSkillRange` | `stSkillRangeXZY` | 16 | The skill's range box: horizontal and vertical minimum and maximum (`stSkillRangeXZY`). |
| 0x24 | `mInputInfo` | `u32` |  | The button input that fires the skill (ddon-extractor's `AIPawnSkillParamInputInfoType`). *(inferred)* |
| 0x28 | `mInputInfoReady` | `u32` |  | The input that readies it, for a skill that is charged or aimed first. *(inferred: the name)* |
| 0x2c | `mAIPawnSkillParamFlag` | `cAIPawnSkillParamFlag` | 4 | Flags of the entry (ddon-extractor's `AIPawnSkillParamFlagType`). *(inferred)* |
| 0x30 | `mSkillOcd` | `cAIPawnOcdArray` |  | The conditions under which a pawn uses the skill (`cAIPawnOcdArray`). *(inferred: the name, `Ocd` read as occasion)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAIPawnSkillParamNode` records: 230 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJob` | 0x8 | 230 | 11 | `1` (Fighter) | `255` | `2` (Seeker) (27), `9` (Alchemist) (26), `1` (Fighter) (24) |
| `mActNo` | 0xc | 230 | 86 | `-1` | `8231` | `4096` (11), `8192` (8), `8193` (8) |
| `mNormalSkillId` | 0x10 | 230 | 2 | `1` | `255` | `255` (223), `1` (7) |
| `mInputInfo` | 0x24 | 230 | 13 | `0` | `13` | `3` (133), `1` (48), `2` (18) |
| `mInputInfoReady` | 0x28 | 230 | 3 | `0` | `6` | `0` (193), `6` (32), `5` (5) |

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/job_name.gmd` (`JOB_NAME_1`, `JOB_NAME_2`, `JOB_NAME_9`).

## Where the code reads it

- `allocData` (`shared/rAIPawnSkillParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAIPawnSkillParamNode::MyDTI::newInstance` (`shared/rAIPawnSkillParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAIPawnSkillParam.cpp`)
- `getDataNum` (`shared/rAIPawnSkillParam.cpp`)
- `load` (`shared/rAIPawnSkillParam.cpp`)
- `loadCore` (`shared/rAIPawnSkillParam.cpp`)
- `rAIPawnSkillParamTbl::loadCore` (`shared/rAIPawnSkillParam.cpp`)
- `rAIPawnSkillParamTbl::loadData` (`shared/rAIPawnSkillParam.cpp`)
- `sAIPawnSys::findAIPawnSkillParamNode` (`shared/sAIPawnSys.cpp`)
- `table_rAIPawnSkillParamTbl` (`derived/rAIPawnSkillParamTbl.save.cpp`)
- `~rTbl2` (`shared/rAIPawnSkillParam.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIPawnSkillParamTbl`](../../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md)

<!-- data-model:generated end -->
