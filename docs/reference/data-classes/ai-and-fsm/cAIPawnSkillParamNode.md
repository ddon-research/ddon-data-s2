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

The names come from the game's message files (`job_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `cPawnAIAction::getActInterOcd` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::getEnableActInterRate` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::isActInterGroup` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnActInterActArrow::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActChant::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActChant::isEnableActInterTarget` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActElementArrow::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActElementArrow::isEnableActInterTarget` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActElementChange::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActEnchant::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActLight::isEnableActInterTarget` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActNo::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActNo::isComboEndCheck` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActNo::isEnableActInterPre` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterBase::getActionBtn` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterBase::isEnableSkillRange` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterMove::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPrioThkCmdRetCureAct::checkCureArrow` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkCureSpot` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkJob10AreaSupport` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `getAIPawnSkillParamNode` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `getAIPawnSkillParamNode` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `getAIPawnSkillParamNode` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `rAIPawnSkillParamTbl::loadCore` (`recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.cpp`)
- `rAIPawnSkillParamTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.cpp`)
- and 3 more

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIPawnSkillParamTbl`](../../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIPawnSkillParamTbl`](../../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/pw_skl_prm.aps.json`](/client/02030004-v2/game_common/pw/pw_skl_prm.aps.json).
