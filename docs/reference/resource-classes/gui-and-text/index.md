---
icon: lucide/layout-dashboard
---

# GUI and text

The screens and what they show: GUI layouts ([rGUI](../gui-and-text/rGUI.md)), fonts, icons, messages and message sets, menu tables, loading screens, achievements, the skill and ability data the menus list (the [rAcquirement](../gui-and-text/rAcquirement.md) tables), and the help and tutorial texts ([GUI](../../../explanation/architecture/gui.md)). 31 pages: the graph's 30 classes and the [rAcquirement](../gui-and-text/rAcquirement.md) namespace ([resource graph](../../glossary.md#resource-graph)).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rAchievement](rAchievement.md) | `.acv` | reconstructed | the achievement list |
| [rAchievementHeader](rAchievementHeader.md) | `.ach` | reconstructed | achievement totals for the Arisen card |
| [rAcquirement](rAcquirement.md) | none | partial | a namespace of four skill and ability tables (out of scope) |
| [rAcquirement::rAbilityAddData](rAcquirement-rAbilityAddData.md) | `.aad` | reconstructed | the levels at which augments are learned |
| [rAcquirement::rAbilityData](rAcquirement-rAbilityData.md) | `.abd` | reconstructed | the augments |
| [rAcquirement::rCustomSkillData](rAcquirement-rCustomSkillData.md) | `.csd` | reconstructed | one job's custom skills |
| [rAcquirement::rNormalSkillData](rAcquirement-rNormalSkillData.md) | `.nsd` | reconstructed | one job's core skills |
| [rAreaMasterRankData](rAreaMasterRankData.md) | `.amr` | reconstructed | an area's Area Master ranks |
| [rAreaMasterSpotData](rAreaMasterSpotData.md) | `.ams` | reconstructed | an area's map spots |
| [rAreaMasterSpotDetailData](rAreaMasterSpotDetailData.md) | `.amsd` | reconstructed | the items and enemies at each spot |
| [rBrowserFont](rBrowserFont.md) | `.bft` | reconstructed | the launcher browser's font |
| [rCharacterEditCameraParam](rCharacterEditCameraParam.md) | `.cecp` | reconstructed | the character editor's camera presets |
| [rEmblemColorTable](rEmblemColorTable.md) | `.ect` | reconstructed | [clan](../../glossary.md#clan) emblem colours |
| [rGUI](rGUI.md) | `.gui` | reconstructed | a GUI layout and its resources |
| [rGUIDogmaOrb](rGUIDogmaOrb.md) | `.dgm` | reconstructed | a Dogma Orb board page |
| [rGUIFont](rGUIFont.md) | `.gfd` | reconstructed | a GUI bitmap font |
| [rGUIIconInfo](rGUIIconInfo.md) | `.gii` | reconstructed | button icons text can embed |
| [rGUIMessage](rGUIMessage.md) | `.gmd` | reconstructed | a message package |
| [rGUIPhotoFrame](rGUIPhotoFrame.md) | unknown | partial | a photo frame (name and [DTI](../../glossary.md#dti) only) |
| [rKeyConfigTextTable](rKeyConfigTextTable.md) | `.kctt` | reconstructed | the key configuration rows |
| [rLoadingParam](rLoadingParam.md) | `.ldp` | reconstructed | loading screen settings |
| [rMsgSet](rMsgSet.md) | `.mss` | reconstructed | a conversation script |
| [rQuestHistoryData](rQuestHistoryData.md) | `.qhd` | reconstructed | the [quest](../../glossary.md#quest) history list |
| [rQuestTextData](rQuestTextData.md) | `.qtd` | reconstructed | a quest's texts |
| [rReplaceWardGmdList](rReplaceWardGmdList.md) | `.repgmdlist` | reconstructed | a list of message packages |
| [rSituationMsgCtrl](rSituationMsgCtrl.md) | `.smc` | reconstructed | when message groups apply |
| [rTargetCursorOffset](rTargetCursorOffset.md) | `.tco` | reconstructed | the lock-on cursor's place on each enemy |
| [rTbl2ChatMacro](rTbl2ChatMacro.md) | `.tcm` | reconstructed | chat macros |
| [rTblMenuComm](rTblMenuComm.md) | `.tmc` | reconstructed | communication menu entries |
| [rTblMenuOption](rTblMenuOption.md) | `.tmo` | reconstructed | an options menu's layout |
| [rTutorialDialogMessage](rTutorialDialogMessage.md) | `.tdm` | reconstructed | a tutorial guide's dialog |
