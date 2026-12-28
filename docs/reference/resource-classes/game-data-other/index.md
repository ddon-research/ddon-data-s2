---
icon: lucide/database
---

# Game data (other)

Game rules and content that are not plain tables: abilities, items, equipment parts, [quests](../../glossary.md#quest) and tutorials, NPC data and talk, enemy parameters, shell (projectile) parameters, and object keys. 25 pages: the graph's 24 classes and [cResource](../game-data-other/cResource.md), the base through which every class named by a [DTI](../../glossary.md#dti) in the data is loaded ([resource graph](../../glossary.md#resource-graph)).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [cResource](cResource.md) | none | partial | the base of every resource, the target of loads by a DTI read from the data |
| [rAbilityList](rAbilityList.md) | `.abl` | reconstructed | what each ability does, per level |
| [rBowActParamList](rBowActParamList.md) | `.bap` | reconstructed | a bow job's action parameters |
| [rCaughtInfoParam](rCaughtInfoParam.md) | `.caip` | reconstructed | how a character is held when caught |
| [rCharParamEnemy](rCharParamEnemy.md) | `.cpe` | reconstructed | an enemy's character parameters |
| [rCharacterEdit](rCharacterEdit.md) | `.edt` | reconstructed | a character's look from the character editor |
| [rCycleQuestInfo](rCycleQuestInfo.md) | `.cqi` | reconstructed | the recurring content the quest board lists |
| [rEquipPartsInfo](rEquipPartsInfo.md) | `.epi` | reconstructed | equipment part numbers for the character editor |
| [rItemList](rItemList.md) | `.ipa` | reconstructed | the item catalogue |
| [rJobTutorialQuestList](rJobTutorialQuestList.md) | `.jtq` | reconstructed | the job tutorial quests |
| [rLinkageEnemy](rLinkageEnemy.md) | none in the [ELF](../../glossary.md#elf) | partial | three enemy archive entries the PS4 build has no class for |
| [rMagicCommandList](rMagicCommandList.md) | `.mgcc` | reconstructed | a magic job's chant inputs |
| [rNpcEditData](rNpcEditData.md) | `.ned` | reconstructed | what an NPC wears and holds |
| [rNpcLedgerList](rNpcLedgerList.md) | `.nll` | reconstructed | the NPC ledger |
| [rOmKey](rOmKey.md) | `.omk` | reconstructed | set objects' keys and the items that open them |
| [rOutlineParamList](rOutlineParamList.md) | `.olp` | reconstructed | the outline effects drawn around characters |
| [rPartnerPawnTalk](rPartnerPawnTalk.md) | `.ppt` | reconstructed | what a partner [pawn](../../glossary.md#pawn) says in the player's room |
| [rPawnQuestTalk](rPawnQuestTalk.md) | `.pqt` | reconstructed | what pawns say about a quest |
| [rPlPartsInfo](rPlPartsInfo.md) | `.psi` | reconstructed | the player model's part numbers |
| [rQuestList](rQuestList.md) | `.qst` | reconstructed | a quest's placements on one [stage](../../glossary.md#stage) |
| [rQuestMarkerInfo](rQuestMarkerInfo.md) | `.qmi` | reconstructed | where quest markers go on a stage |
| [rShlParamList](rShlParamList.md) | `.shl` | partial | shell (projectile) parameters for an enemy or job (325 of 329 files with the PS4 build's classes) |
| [rStaminaDecTbl](rStaminaDecTbl.md) | `.sdt` | reconstructed | how actions use up stamina |
| [rTutorialList](rTutorialList.md) | `.tlt` | reconstructed | the list of tutorial guides |
| [rTutorialQuestGroup](rTutorialQuestGroup.md) | `.tqg` | reconstructed | groups of tutorial quests |
