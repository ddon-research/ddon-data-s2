# Tutorials and guides

As a player meets new parts of the game, the client opens tutorial guides: illustrated help pages that the player collects and can read again in the menu. This page explains what opens each guide, the files the guides read, how they are named, and what the client keeps against what the server holds. The tutorial *[quests](../../reference/glossary.md#quest)* are quests and have their own section in [Quests](quests.md#types-and-categories); this page links them rather than repeating them. It assumes the [game logic](../architecture/game-logic.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The guide units (`sTutorialGuide`, `sGuideExt`, `rTutorialList`, `rTutorialDialogMessage`, `rSituationMsgCtrl`, `uGUIMenuTutorial`, `uGUITutorialAnnounce`, `uGUITutorialPop`) hold 134 methods with code: 103 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 31 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). The drivers `sTutorialGuide::move`, `openGuide`, `addOpenGuideNo`, `loadGuideArc` and `registerGuideFromSavedata` are stubs; where this page tells what they do, it cites [IDA](../../reference/glossary.md#ida)'s decompilation of the ELF (corroboration only), and says so.

## At a glance

| | Client side (files) | Server side ([packets](../../reference/glossary.md#packet)) |
| --- | --- | --- |
| Which guides exist, their category, order and opening quest | `tutorial_guide_list.tlt` (rTutorialList), 174 guides | |
| A guide's pages, images and texts | `tguide/tutorial_guide_<n>.arc`: `.tdm` (rTutorialDialogMessage) and `.gmd` | |
| Which guides a character has opened | the character's data, `cCharacterData::stTutorialGuide` (`mFinishTutorial[16]`, `mLatestTutorial[5]`) | where it is stored is not read *(below)* |
| When a guide opens | the clear of its opening quest; a quest's `resultTutorialDialog` | the quests' clears and their commands ([Quests](quests.md)) |
| What an NPC says at a point of the story | `npc/n<4>/ui/00_message/npc/base/n<4>.smc` (rSituationMsgCtrl), 577 files | |

## The construction

One system holds the guides, and a few GUI units show them. A class whose name sounds similar belongs elsewhere, as the last item explains.

The guides are held by one singleton, **`sTutorialGuide : cSystem`** ([`DD_ONLINE/prog/sTutorialGuide.h`](/recompilation/src/DD_ONLINE/prog/sTutorialGuide.h)). At start it loads what every guide shares: the list of guides (`mpTutorialList : rTutorialList*`) and their names (`mpTutorialName : rGUIMessage*`), which `createResouce` reads as `RES_ID_TUTO_GUIDE_LIST` and `RES_ID_TUTO_GUIDE_NAME` from the archive `tutorial_guide` (a rendered body proven equivalent to the ELF's code), keeping the archive's ticket (`mArcTicketTGuide`). It then tracks what the player has: the guides opened so far (`mOpenGuideList : MtTypedArray<cOpenGuideNo>`), the one on screen (`mpTutorialDetail`, `mDispGuideNo`) and the system message box that announces them (`mpGUISystemMsg`).

The list says only which guides exist. Each entry is a **`cTutorialNode`** of the [rTutorialList](../../reference/resource-classes/game-data-other/rTutorialList.md): its id and sort order (`mId`, `mSortNo`), its name's index in `RES_ID_TUTO_GUIDE_NAME` (`mTitleGmdIdx`), its category (`mCategory`) and the quest that opens it (`mOpenQuestId`).

A guide's pages are loaded only when the player opens it, and so each opened guide is an object of its own, a **`sTutorialGuide::cOpenGuideNo : MtObject`**. It knows its number and order (`mGuideNo`, `mSortNo`) and holds its pages (`mpDialogMsg : rTutorialDialogMessage*`) and texts (`mpMessage : rGUIMessage*`). Because those sit in an archive of their own, it keeps that archive's ticket (`mArcTicket`) and a two-state wait for it (`mRno`: `RNO_ARC_LOAD_WAIT`, `RNO_WAIT`); `requestArchive` starts the load, `isArcLoadFinish` tells when it is done, and then `getMessage(PageIdx)` and `getImageId(PageIdx)` answer a page.

The pages are an **[rTutorialDialogMessage](../../reference/resource-classes/gui-and-text/rTutorialDialogMessage.md)** (`.tdm`): the guide's title and category (`mTitleGmdIdx`, `mCategoryGmdIdx`) and its pages (`mPageInfo : cDialogPage[]`), each a text (`mTextGmdIdx`) and an image (`mImageId`). The texts are a separate package, which `createGuideData(GuideNo)` loads from the archive `tutorial_guide_%d` as `RES_ID_TGUIDE_GMD` (a rendered body proven equivalent to the ELF's code).

Three GUI units put the guides on screen. `uGUIMenuTutorial` is the menu that lists the open guides by category (`RES_ID_TUTORIAL_LIST_GUI`, `RES_ID_TUTORIAL_GMD`, `RES_ID_TUTORIAL_GUIDE_CATEGORY_GMD`). `uGUITutorialPop` shows one guide's pages, with its page and image numbers (`mGuideNo`, `mPageNo`, `mImgNo`), a pager and the ticket of the image's archive (`mImgArcTicket`). `uGUITutorialAnnounce` tells the player a new guide has opened.

**`sGuideExt : sGuideBase` is not a tutorial**, despite its name. It holds the platform's navigation and rich presence (`mpNav : MtNetCom::INative*`, `mpRichPresence : MtNetCom::IRichPresence*`, `setRichPresence(user_index)`), so it is the "guide" of the platform's own menus *([inferred](../../reference/glossary.md#inferred) from the members' types)*. Only its name groups it here.

## How a guide opens

This section follows a guide from the event that opens it to the page on the screen.

```mermaid
--8<-- "diagrams/feature-tutorials-open.mmd"
```

1. **The list.** At start `createResouce` loads the 174 nodes and their names.
2. **By a quest's clear.** Each frame `sTutorialGuide::move` walks the nodes; a node not yet open whose `mOpenQuestId` the quest manager reports cleared (`sQuestManagerExt::isClearedMainQuest`, `isClearedEndContents` or `isClearedTutorialQuest`) is opened (IDA's decompilation of `move`; DWARF's locals: two `u32 i`).
3. **By a quest's command.** The result command `resultTutorialDialog(guideNo, ...)` opens the guide it names (a rendered body proven equivalent to the ELF's code: `sTutorialGuide::getInstance()->openGuide(guideNo)`).
4. **Opening.** `openGuide(guideNo)` acts once per character: when the guide's bit in `mFinishTutorial[guideNo >> 5]` is off, it adds a `cOpenGuideNo` (`addOpenGuideNo`, with the node's `mSortNo`), sorts the list (`guideSort`: by `mSortNo`), sets the bit, puts the guide first in `mLatestTutorial[5]`, and asks the GUI for an information line with the guide's name (`sGUIExt::requestInfomation(INFO_FLAG_TUTORIAL, ...)`) and the tutorial announcement (`setReqTutorialAnnounce(ANNOUNCE_TYPE_TUTORIAL, true)`) (IDA's decompilation).
5. **Reading.** In the menu, a guide's archive `tguide/tutorial_guide_<n>.arc` loads on demand (`loadGuideArc`, `isFinishLoadGuideData`), and its pages show text and image by page.

## The resources

| Class | Files | Path | Who loads it |
| --- | --- | --- | --- |
| [rTutorialList](../../reference/resource-classes/game-data-other/rTutorialList.md) | 1 | `tutorial_guide/ui/00_param/tutorial_guide/tutorial_guide_list.tlt` | `createResouce` (`RES_ID_TUTO_GUIDE_LIST`) |
| [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) | 1, and one per guide | the names (`RES_ID_TUTO_GUIDE_NAME`); `tguide/tutorial_guide_<n>/ui/00_message/tutorial_guide/steps/tutorial_guide_step<n>.gmd` | `createResouce`; `createGuideData` (`RES_ID_TGUIDE_GMD`) |
| [rTutorialDialogMessage](../../reference/resource-classes/gui-and-text/rTutorialDialogMessage.md) | 174 | `tguide/tutorial_guide_<n>/ui/00_param/tutorial_guide/tutorial_guide_<n>.tdm` | `cOpenGuideNo` (`mpDialogMsg`) |
| [rSituationMsgCtrl](../../reference/resource-classes/gui-and-text/rSituationMsgCtrl.md) | 577 | `npc/n<4>/ui/00_message/npc/base/n<4>.smc` (553), `clankyoten/ui/00_message/pawn/clan/ppm<3>.smc`, `ppo<3>.smc` (8 each), `npc/npc_common/ui/00_message/pawn/p<4>.smc` (8) | the NPC's talk (`cpTalk::mpSituation`, `cTalkMsgData::mpSituation`) |

The [file reference](../../reference/tutorials/files.md) has every count.

**Data classes.** Every class these files hold is nested in its resource class and documented in that class's data model: [`rGUIMessage::HASH_TABLE_NODE`](../../reference/resource-classes/gui-and-text/rGUIMessage.md#data-model), [`rGUIMessage::INDEX`](../../reference/resource-classes/gui-and-text/rGUIMessage.md#data-model), [`rSituationMsgCtrl::cSituationData`](../../reference/resource-classes/gui-and-text/rSituationMsgCtrl.md#data-model).

## Naming

A guide's files are found from its number. A guide is one number, `cTutorialNode::mId`, from 8 to 337 (174 numbers, not consecutive). It names its archive `tguide/tutorial_guide_<n>.arc`, its pages `tutorial_guide_<n>.tdm` and its texts `tutorial_guide_step<n>.gmd`; the ELF formats the archive as `tutorial_guide_%d`. All 174 page files match a node's number, and the list's 174 nodes have an archive each.

## Types and categories

The guides are sorted in the menu by category, and the files say which guide falls in which.

- **The category** is `mCategory`, a number from 0 to 9; its names are in the category message package (`RES_ID_TUTORIAL_GUIDE_CATEGORY_GMD`). The extractor prints them: 0 "The Arisen" (19 guides), 1 "Adventuring Basics" (23), 2 "Job Roles" (33), 3 "About Quests" (13), 4 "Establishments and Locations" (30), 5 "Menu Functions" (12), 6 "Pawns" (9), 7 "Crafting Basics" (5), 8 "Dungeons" (23), 9 "Scenarios" (7). No DWARF enum names them.
- **The opening quest** groups the guides by the [quest number's leading places](quests.md#quest-numbers): main quests `0000` (52 guides) and `0002` (19), the [vocation](../../reference/glossary.md#job) trials `6000` (61), the region trials `6001` to `6005` (11), season 2's tutorials `6020` (14) and `6021` (1), end contents `5020` (4), and cycle contents `9000` (8) and `9002` (4): 74 different quests. The code's three checks name the main, end-contents and tutorial lists; how a `9000` quest's clear reaches one of them is not read.
- **The pages:** 380 in the 174 files (43 files of one page, 82 of two, 32 of three, up to one of seven), with 243 different images.
- The only enum the guide headers declare is `cOpenGuideNo`'s state, outside the GUI ([files and enums](../../reference/tutorials/files.md#enums)).

## The situation talk

`rSituationMsgCtrl` (`.smc`) belongs to an NPC's conversation more than to the guides: each file holds `cSituationData` records, a message group (`mGroupSerial`) bounded by a start quest (`mStartQuestId`, `mIsStartQuestIdStart`) and an end quest (`mEndQuestId`, `mIsEndQuestIdStart`). Of 3,987 records in the 577 files, 461 name a start and an end quest, all main quests (`0000` 234, `0002` 227); 42 mark the start as the quest's start rather than its clear, 53 the end *(inferred from the members' names)*. `cpTalk::getSituationTalkIdx` chooses the record (its locals: `isStart`, `isEnd`, `pTask : cQuestTask*`; a stub), and `isTalkedSituationTalk` remembers that it was said. So an NPC's line follows the story's progress. Its name groups the class here; [NPCs and dialogue](npcs.md) describes it with the NPCs' talk.

## Client side and server side

Putting the pieces together, each side decides its own part of a guide, as far as the evidence reaches.

- **The client decides** which guides exist, what opens each (the quest named in its node, or a quest command), the pages, and the announcement.
- **The server decides** the clears that open guides (the quest lists and completions it sends; [Quests](quests.md#client-side-and-server-side)) and sends the commands that name a guide. No packet of the exported headers names a guide.
- **Where the evidence stops:** the open guides are a bit set in the character's data (`cCharacterData::stTutorialGuide`, reached as `sGame`'s `mCharData.mCharData.mTutorialGuide` in IDA's decompilation), which `registerGuideFromSavedata` reads back (a stub). Whether the client saves it locally or the server keeps it is not read here *(the character data the server sends at login would be the place to look)*. The ELF holds no server code.

## Two guides, file by file

Two guides make the rest concrete, each through its node and its pages.

### Guide 100, "Important Points of Party Play"

Node: `mId` 100, `mCategory` 0 (The Arisen), `mSortNo` 18, `mTitleGmdIdx` 43, `mOpenQuestId` 27 (main quest 00000027, "The Goblin King"). Its archive `tguide/tutorial_guide_100.arc` holds `tutorial_guide_100.tdm` (`mTitleGmdIdx` 100, `mCategoryGmdIdx` 17, five pages: texts 0 to 4 with images 17, 78, 79, 62 and 41) and `tutorial_guide_step100.gmd`. It opens when main quest 27 is cleared: `move` finds 27 among the cleared main quests and calls `openGuide(100)`.

### Guide 8, "Main Quests"

Node: `mId` 8, `mCategory` 3 (About Quests), `mSortNo` 210, `mOpenQuestId` 2 (main quest 00000002, "The Slumbering God"). Like every guide, it opens once: its bit 8 of `mFinishTutorial[0]` set, it no longer opens again on the next clear.

## Sources and method

- The classes, members, enums and parameter names: the exported headers (`sTutorialGuide.h`, `sGuideExt.h`, `rTutorialList.h`, `rTutorialDialogMessage.h`, `rSituationMsgCtrl.h`, `uGUIMenuTutorial.h`, `uGUITutorialPop.h`, `uGUITutorialAnnounce.h`, `cCharacterData.h`, `cpTalk.h`, `cQuestTask.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: the raw tree `nativePC/rom/` and [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s JSON (`tutorial_guide_list.tlt`, every `.tdm` and `.smc`). The category and quest names are the extractor's.
- Corroboration only: IDA's decompilation of `sTutorialGuide::move`, `openGuide`, `addOpenGuideNo` and the callers of `openGuide`.
