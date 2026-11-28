---
icon: lucide/database
---

# Game data (other)

Game rules and content that are not plain tables: abilities, items, equipment parts, quests and tutorials, NPC data and talk, enemy parameters, shell (projectile) parameters, and object keys. 25 pages: the graph's 24 classes and `cResource`, the base through which every class named by a DTI in the data is loaded (resource graph, 2026-11-28).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [cResource](cResource.md) | none | partial | the base of every resource, the target of loads by a DTI read from the data |
| [rAbilityList](rAbilityList.md) | `.abl` | partial | what each ability does, per level (out of scope) |
| [rBowActParamList](rBowActParamList.md) | `.bap` | partial | a bow job's action parameters (out of scope) |
| [rCaughtInfoParam](rCaughtInfoParam.md) | `.caip` | reconstructed | how a character is held when caught |
| [rCharParamEnemy](rCharParamEnemy.md) | `.cpe` | reconstructed | an enemy's character parameters |
| [rCharacterEdit](rCharacterEdit.md) | `.edt` | reconstructed | a character's look from the character editor |
| [rCycleQuestInfo](rCycleQuestInfo.md) | `.cqi` | reconstructed | the recurring content the quest board lists |
| [rEquipPartsInfo](rEquipPartsInfo.md) | `.epi` | partial | equipment part numbers for the character editor (out of scope) |
| [rItemList](rItemList.md) | `.ipa` | reconstructed | the item catalogue |
| [rJobTutorialQuestList](rJobTutorialQuestList.md) | `.jtq` | reconstructed | the job tutorial quests |
| [rLinkageEnemy](rLinkageEnemy.md) | none in the ELF | partial | three enemy archive entries the PS4 build has no class for |
| [rMagicCommandList](rMagicCommandList.md) | `.mgcc` | reconstructed | a magic job's chant inputs |
| [rNpcEditData](rNpcEditData.md) | `.ned` | reconstructed | what an NPC wears and holds |
| [rNpcLedgerList](rNpcLedgerList.md) | `.nll` | reconstructed | the NPC ledger |
| [rOmKey](rOmKey.md) | `.omk` | partial | set objects' keys and the items that open them (out of scope) |
| [rOutlineParamList](rOutlineParamList.md) | `.olp` | partial | the outline effects drawn around characters (out of scope) |
| [rPartnerPawnTalk](rPartnerPawnTalk.md) | `.ppt` | partial | what a partner pawn says in the player's room (out of scope) |
| [rPawnQuestTalk](rPawnQuestTalk.md) | `.pqt` | reconstructed | what pawns say about a quest |
| [rPlPartsInfo](rPlPartsInfo.md) | `.psi` | partial | the player model's part numbers (out of scope) |
| [rQuestList](rQuestList.md) | `.qst` | partial | a quest's placements on one stage (out of scope) |
| [rQuestMarkerInfo](rQuestMarkerInfo.md) | `.qmi` | reconstructed | where quest markers go on a stage |
| [rShlParamList](rShlParamList.md) | `.shl` | partial | shell (projectile) parameters for an enemy or job (out of scope; 325 of 329 files) |
| [rStaminaDecTbl](rStaminaDecTbl.md) | `.sdt` | reconstructed | how actions use up stamina |
| [rTutorialList](rTutorialList.md) | `.tlt` | reconstructed | the list of tutorial guides |
| [rTutorialQuestGroup](rTutorialQuestGroup.md) | `.tqg` | reconstructed | groups of tutorial quests |
