# `cAIPawnAutoWordNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnAutoWordNode : cAIResource : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h` |
| Reached from | [`rAIPawnAutoWordTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAutoWordSituationID` | `u32` |  | The situation in which a pawn speaks unprompted (ddon-extractor's `AIPawnAutoWordSituationType`). *(inferred)* |
| 0xc | `mAutoCommonSituationID` | `u32` |  | A shared situation id the word also answers to. *(inferred: the name)* |
| 0x10 | `mLinkAutoMotionType` | `u32` |  | The gesture (`cAIPawnAutoMotionNode::mMotType`) played with the words. *(inferred: the name)* |
| 0x14 | `mPersonalityMsgNos` | `cAIPawnAutoWordNode::cPersonalityMsgNos` |  | One message number per pawn personality: the line the pawn says, chosen by its personality. *(inferred: the name and the type `cPersonalityMsgNos`)* |
| 0x38 | `mPersonalitySndNos` | `cAIPawnAutoWordNode::cPersonalityMsgNos` |  | One voice (sound) number per personality, beside the message numbers. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAIPawnAutoWordNode` records: 106 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mAutoWordSituationID` | 0x8 | 106 | 106 | `1` | `106` | `1` (1), `10` (1), `100` (1) |
| `mAutoCommonSituationID` | 0xc | 106 | 44 | `0` | `47` | `0` (34), `1` (6), `15` (3) |
| `mLinkAutoMotionType` | 0x10 | 106 | 5 | `0` | `4` | `0` (94), `2` (4), `4` (4) |

## Where the code reads it

- `rAIPawnAutoWordTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.cpp`)
- `rTbl2<cAIPawnAutoWordNode>::allocData` (`recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.cpp`)
- `sAIPawnTalkMgr::lotAIPawnTalkWord` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::searchAIPawnTalkWordNode` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAIPawnAutoWordTbl`, which the export leaves out

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIPawnAutoWordTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIPawnAutoWordTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/talk_w.paw.json`](/client/02030004-v2/game_common/pw/talk_w.paw.json).
