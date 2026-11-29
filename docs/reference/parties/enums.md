# Parties: enums

The named enums of the feature's classes, its `PacketData` groups and the network manager, with their enumerators and values as [DWARF](../glossary.md#dwarf) gives them (the export's headers), and the code that names each value. The explanation is [Parties](../../explanation/features/parties.md).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator (qualified, or bare inside the enum's own class). A [stub](../glossary.md#stub) names nothing and a value compared by number is not counted, so the count is a floor.

### `PARTY_MANAGER_TAB` (cMenuPartyManager, [`DD_ONLINE/prog/cMenuBase.h`](/recompilation/src/DD_ONLINE/prog/cMenuBase.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PARTY_MANAGER_TAB_LIST` | 0 | 0 |  |
| `PARTY_MANAGER_TAB_MAIN_PAWN` | 1 | 0 |  |
| `PARTY_MANAGER_TAB_SUPPORT_PAWN` | 2 | 0 |  |
| `PARTY_MANAGER_TAB_PARTY_SEARCH` | 3 | 0 |  |
| `PARTY_MANAGER_TAB_CHARACTER_SEARCH` | 4 | 0 |  |
| `PARTY_MANAGER_TAB_MAX` | 5 | 0 |  |

### `PARTY_MEMBER_LIST_TYPE` (cMenuPartyMemberList, [`DD_ONLINE/prog/cMenuBase.h`](/recompilation/src/DD_ONLINE/prog/cMenuBase.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PARTY_MEMBER_LIST_TYPE_IN_MANAGER` | 0 | 0 |  |

### `SEARCH_TYPE` (cNetGameServer, [`DD_ONLINE/prog/cNetGameServer.h`](/recompilation/src/DD_ONLINE/prog/cNetGameServer.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SEARCH_TYPE_NONE` | 0 | 0 |  |
| `SEARCH_TYPE_PARTY` | 1 | 0 |  |
| `SEARCH_TYPE_QUICK` | 2 | 0 |  |
| `SEARCH_TYPE_CHARACTER` | 3 | 0 |  |
| `SEARCH_TYPE_PAWN` | 4 | 0 |  |
| `SEARCH_TYPE_CLAN` | 5 | 0 |  |
| `SEARCH_TYPE_ENTRY_BOARD` | 6 | 0 |  |

### `E_CONTENT_TYPE` (nNetSv, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTENT_TYPE_BEGIN` | 1 | 0 |  |
| `CONTENT_TYPE_NORMAL` | 1 | 0 |  |
| `CONTENT_TYPE_WORLD_QUEST` | 2 | 0 |  |
| `CONTENT_TYPE_CYCLE` | 3 | 3 | `uGUIContentsBoard::evCtrlChkout`, `uGUIContentsBoard::moveEvent`, `uGUIPopTopSel::evCtrlChkout` |
| `CONTENT_TYPE_END` | 4 | 7 | `uGUIContentsBoard::updateMove`, `uGUIEntryBoardInfo::evCtrlClick`, `uGUIEntryBoardInfo::evCtrlDecide` |
| `CONTENT_TYPE_ENTRY_DEBUG` | 5 | 0 |  |
| `CONTENT_TYPE_QUICK_PARTY_MAIN_QUEST` | 6 | 0 |  |
| `CONTENT_TYPE_QUICK_PARTY_AREA` | 7 | 0 |  |
| `CONTENT_TYPE_LARGE` | 8 | 0 |  |
| `CONTENT_TYPE_MAX` | 9 | 0 |  |

### `PARTY_SYNC_FLAG` (nNetSv, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PARTY_SYNC_01` | 1 | 0 |  |
| `PARTY_SYNC_02` | 2 | 0 |  |
| `PARTY_SYNC_03` | 3 | 0 |  |
| `PARTY_SYNC_04` | 4 | 0 |  |
| `PARTY_SYNC_05` | 5 | 0 |  |
| `PARTY_SYNC_06` | 6 | 0 |  |
| `PARTY_SYNC_07` | 7 | 0 |  |
| `PARTY_SYNC_NUM` | 8 | 1 | `cQuestSyncDataManager::reset` |

### `MODE` (uGUIPartyList, [`DD_ONLINE/prog/uGUIPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_PARTY_MEMBER_INIT` | 0 | 0 |  |
| `MODE_PARTY_MEMBER_LIST` | 1 | 0 |  |
| `MODE_PARTY_MEMBER_AND_REQUEST` | 2 | 0 |  |
| `MODE_PARTY_REQUEST_SHORTCUT` | 3 | 0 |  |
| `MODE_MAIN_PAWN_WAIT` | 4 | 0 |  |
| `MODE_MAIN_PAWN_NONE` | 5 | 0 |  |
| `MODE_MAIN_PAWN_LIST` | 6 | 0 |  |
| `MODE_SUPPORT_PAWN_WAIT` | 7 | 0 |  |
| `MODE_SUPPORT_PAWN_NONE` | 8 | 0 |  |
| `MODE_SUPPORT_PAWN_LIST` | 9 | 0 |  |
| `MODE_PARTY_SEARCH_WAIT` | 10 | 0 |  |
| `MODE_PARTY_SEARCH_NONE` | 11 | 0 |  |
| `MODE_PARTY_SEARCH_LIST` | 12 | 1 | `uGUIPartyList::getSMenuCursorX` |
| `MODE_PARTY_SEARCH_SIMPLE` | 13 | 0 |  |
| `MODE_PLAYER_SEARCH_WAIT` | 14 | 0 |  |
| `MODE_PLAYER_SEARCH_NONE` | 15 | 0 |  |
| `MODE_PLAYER_SEARCH_LIST` | 16 | 1 | `uGUIPartyList::getSMenuCursorX` |
| `MODE_NUM` | 17 | 0 |  |

### `TAB_ID` (uGUIPartyList, [`DD_ONLINE/prog/uGUIPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TAB_PARTY_MEMBER` | 0 | 0 |  |
| `TAB_MAIN_PAWN` | 1 | 0 |  |
| `TAB_SUPPORT_PAWN` | 2 | 0 |  |
| `TAB_PARTY_SEARCH` | 3 | 0 |  |
| `TAB_PLAYER_SEARCH` | 4 | 0 |  |
| `TAB_NUM` | 5 | 0 |  |

### `DISP_MODE` (uGUIPartyList, [`DD_ONLINE/prog/uGUIPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DISP_MODE_DEFAULT` | 0 | 0 |  |
| `DISP_MODE_COMMENT` | 1 | 0 |  |
| `DISP_MODE_NUM` | 2 | 0 |  |

### `CONTROL_ID` (uGUIPartyList, [`DD_ONLINE/prog/uGUIPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_PARTY_MEMBER` | 0 | 0 |  |
| `CONTROL_PARTY_MEMBER_LIST` | 1 | 0 |  |
| `CONTROL_MAIN_PAWN_LIST` | 2 | 0 |  |
| `CONTROL_SUPPORT_PAWN_LIST` | 3 | 0 |  |
| `CONTROL_PARTY_SEARCH` | 4 | 0 |  |
| `CONTROL_PARTY_SEARCH_LIST` | 5 | 0 |  |
| `CONTROL_PARTY_SEARCH_PAGE` | 6 | 0 |  |
| `CONTROL_PARTY_SEARCH_BUTTON` | 7 | 0 |  |
| `CONTROL_PLAYER_SEARCH` | 8 | 0 |  |
| `CONTROL_PLAYER_SEARCH_LIST` | 9 | 0 |  |
| `CONTROL_PLAYER_SEARCH_PAGE` | 10 | 0 |  |

### `CONTROL_LAYOUT` (uGUIPartyList, [`DD_ONLINE/prog/uGUIPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_LAYOUT_LIST` | 0 | 0 |  |
| `CONTROL_LAYOUT_BUTTON` | 1 | 0 |  |
| `CONTROL_LAYOUT_NUM` | 2 | 0 |  |

### `PAGER_ID` (uGUIPartyList, [`DD_ONLINE/prog/uGUIPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PAGER_PARTY_SEARCH` | 0 | 0 |  |
| `PAGER_PLAYER_SEARCH` | 1 | 0 |  |
| `PAGER_NUM` | 2 | 0 |  |

### `BUTTON_ID` (uGUIPartyList, [`DD_ONLINE/prog/uGUIPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_LEAVE` | 0 | 0 |  |
| `BUTTON_SEARCH` | 0 | 0 |  |
| `BUTTON_REQUEST` | 1 | 0 |  |
| `BUTTON_NUM` | 2 | 0 |  |

### `TITLE_ID` (uGUIPartyList, [`DD_ONLINE/prog/uGUIPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TITLE_NAME` | 0 | 0 |  |
| `TITLE_JOB` | 1 | 0 |  |
| `TITLE_LOBBY` | 2 | 0 |  |
| `TITLE_UNION` | 3 | 0 |  |
| `TITLE_LOCATION` | 4 | 0 |  |
| `TITLE_NUM` | 5 | 0 |  |

### `PR` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_PLAYER_SEARCH` | 0 | 2 | `uGUIPopPartyList::evCtrlDecideStart`, `uGUIPopPartyList::getSMenuCursorY` |
| `PR_QUICK_PARTY_AREA` | 1 | 0 |  |
| `PR_QUICK_PARTY_MAIN` | 2 | 0 |  |
| `PR_QUICK_PARTY_NEWS` | 3 | 0 |  |
| `PR_QUICK_CANCEL` | 4 | 0 |  |
| `PR_NUM` | 5 | 0 |  |

### `PPL_GUIDE_BIT` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PPL_INP_NUM` | 1 | 0 |  |
| `PPL_BIT_MAX` | 1 | 0 |  |

### `PULLDOWN_ID` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PULLDOWN_ID_PLAYER_SEARCH_PURPOSE_MAIN` | 0 | 0 |  |
| `PULLDOWN_ID_PLAYER_SEARCH_PLAY_STYLE` | 1 | 0 |  |
| `PULLDOWN_NUM` | 2 | 0 |  |

### `NUMBOX_ID` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NUMBOX_ID_LEVEL_LOW` | 0 | 0 |  |
| `NUMBOX_ID_LEVEL_HIGH` | 1 | 0 |  |
| `NUMBOX_NUM` | 2 | 0 |  |

### `CHECKBOX_ID` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CHECKBOX_ID_BALANCE_JOB` | 0 | 0 |  |
| `CHECKBOX_ID_BALANCE_LEVEL` | 1 | 0 |  |
| `CHECKBOX_ID_JOB_ALL` | 1 | 0 |  |
| `CHECKBOX_ID_LEADER_OK` | 2 | 0 |  |
| `CHECKBOX_NUM` | 3 | 0 |  |

### `CONTROL_ID` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_V` | 0 | 0 |  |
| `CONTROL_JOB` | 1 | 0 |  |
| `CONTROL_BUTTON` | 2 | 0 |  |
| `CONTROL_NUM` | 3 | 0 |  |

### `VL_PR_PLAYER_SEARCH` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `VL_PR_PLAYER_SEARCH_PURPOSE_MAIN` | 0 | 0 |  |
| `VL_PR_PLAYER_SEARCH_PLAY_STYLE` | 1 | 0 |  |
| `VL_PR_PLAYER_SEARCH_JOB_ALL` | 2 | 0 |  |
| `VL_PR_PLAYER_SEARCH_JOB` | 3 | 0 |  |
| `VL_PR_PLAYER_SEARCH_LEVEL_LOW` | 4 | 0 |  |
| `VL_PR_PLAYER_SEARCH_LEVEL_HIGH` | 5 | 0 |  |
| `VL_PR_PLAYER_SEARCH_BUTTON` | 6 | 0 |  |
| `VL_PR_PLAYER_SEARCH_NUM` | 7 | 0 |  |

### `VL_PR_QUICK_PARTY` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `VL_PR_QUICK_PARTY_BALANCE_JOB` | 0 | 0 |  |
| `VL_PR_QUICK_PARTY_BALANCE_LEVEL` | 1 | 0 |  |
| `VL_PR_QUICK_PARTY_LEADER_OK` | 2 | 0 |  |
| `VL_PR_QUICK_PARTY_BUTTON` | 3 | 0 |  |
| `VL_PR_QUICK_PARTY_NUM` | 4 | 0 |  |

### `CONTROL_CATEGORY` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 0 |  |

### `BUTTON_ID` (uGUIPopPartyList, [`DD_ONLINE/prog/uGUIPopPartyList.h`](/recompilation/src/DD_ONLINE/prog/uGUIPopPartyList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_ID_LEFT` | 0 | 0 |  |
| `BUTTON_ID_RIGHT` | 1 | 0 |  |
| `BUTTON_NUM` | 2 | 0 |  |

### `E_JOIN_STATE` (nParty, [`DD_ONLINE/prog/Protocol/PacketData/Party.h`](/recompilation/src/DD_ONLINE/prog/Protocol/PacketData/Party.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `JOIN_STATE_NONE` | 0 | 0 |  |
| `JOIN_STATE_PREPARE` | 1 | 0 |  |
| `JOIN_STATE_ON` | 2 | 0 |  |
