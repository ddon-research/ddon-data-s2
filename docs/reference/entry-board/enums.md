# Entry board, quick party and raids: enums

The named enums of the feature's classes, its `PacketData` groups and the network manager, with their enumerators and values as [DWARF](../glossary.md#dwarf) gives them (the export's headers), and the code that names each value. The explanation is [Entry board, quick party and raids](../../explanation/features/entry-board.md).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator (qualified, or bare inside the enum's own class). A [stub](../glossary.md#stub) names nothing and a value compared by number is not counted, so the count is a floor.

### `CONTENTS_OPEN_TYPE` (cMenuContentsExecutor, [`DD_ONLINE/prog/cMenuEntryBoard.h`](/recompilation/src/DD_ONLINE/prog/cMenuEntryBoard.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NPC_OPEN` | 0 | 0 |  |
| `MENU_OPEN` | 1 | 0 |  |
| `NEWS_PAPER_OPEN` | 2 | 0 |  |
| `INVITATION_OPEN` | 3 | 1 | `uGUIGameMenu::updateInviteEntry` |

### `CONTENTS_TYPE` (cMenuContentsExecutor, [`DD_ONLINE/prog/cMenuEntryBoard.h`](/recompilation/src/DD_ONLINE/prog/cMenuEntryBoard.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NONE_CONTENTS_TYPE` | -1 | 1 | `uGUIGameMenu::updateInviteEntry` |
| `CYCLE_CONTENTS_TYPE` | 0 | 0 |  |
| `END_CONTENTS_TYPE` | 1 | 0 |  |
| `CONTENTS_TYPE_MAX` | 2 | 0 |  |

### `TYPE` (cMenuEntryBoardItem, [`DD_ONLINE/prog/cMenuEntryBoard.h`](/recompilation/src/DD_ONLINE/prog/cMenuEntryBoard.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ENTRY_BOARD_ITEM_TYPE_CREATE` | 0 | 0 |  |
| `ENTRY_BOARD_ITEM_TYPE_INFO` | 1 | 0 |  |
| `ENTRY_BOARD_ITEM_TYPE_JOIN` | 2 | 0 |  |

### `PR` (uGUIEntryBoard, [`DD_ONLINE/prog/uGUIEntryBoard.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoard.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_TEST` | 0 | 0 |  |
| `PR_MAX` | 1 | 0 |  |

### `PTS_GUIDE_BIT` (uGUIEntryBoard, [`DD_ONLINE/prog/uGUIEntryBoard.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoard.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PTS_DECIDE` | 1 | 0 |  |
| `PTS_MEMBER` | 2 | 0 |  |
| `PTS_BIT_MAX` | 2 | 0 |  |

### `CURSOR_STATE` (uGUIEntryBoardInfo, [`DD_ONLINE/prog/uGUIEntryBoardInfo.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoardInfo.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CURSOR_UNFOCUS` | 0 | 0 |  |
| `CURSOR_FOCUS` | 1 | 0 |  |
| `CURSOR_SELECT` | 2 | 0 |  |
| `CURSOR_STATE_NUM` | 3 | 0 |  |

### `PR` (uGUIEntryBoardInfo, [`DD_ONLINE/prog/uGUIEntryBoardInfo.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoardInfo.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_VIEW` | 0 | 3 | `uGUIEntryBoardInfo::evCtrlClick`, `uGUIEntryBoardInfo::evCtrlClickWindow`, `uGUIEntryBoardInfo::setProc` |
| `PR_SELECT` | 1 | 3 | `uGUIEntryBoardInfo::evCtrlClick`, `uGUIEntryBoardInfo::evCtrlDecide`, `uGUIEntryBoardInfo::setProc` |
| `PR_POPUP` | 2 | 0 |  |
| `PR_MAX` | 3 | 0 |  |

### `DISP_STATE` (uGUIEntryBoardInfo, [`DD_ONLINE/prog/uGUIEntryBoardInfo.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoardInfo.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DISP_PLAYER` | 0 | 0 |  |
| `DISP_UNLIMITED_RECRUIT` | 1 | 0 |  |
| `DISP_LIMITED_RECRUIT` | 2 | 0 |  |
| `DISP_STATE_NUM` | 3 | 0 |  |

### `EBI_GUIDE_BIT` (uGUIEntryBoardInfo, [`DD_ONLINE/prog/uGUIEntryBoardInfo.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoardInfo.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EBI_RETURN` | 1 | 0 |  |
| `EBI_BIT_MAX` | 1 | 0 |  |

### `PR` (uGUIEntryBoardPopRecruit, [`DD_ONLINE/prog/uGUIEntryBoardPopRecruit.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoardPopRecruit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_MAIN` | 0 | 0 |  |
| `PR_MAX` | 1 | 0 |  |

### `PR` (uGUIEntryBoardRecruit, [`DD_ONLINE/prog/uGUIEntryBoardRecruit.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoardRecruit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_MAIN` | 0 | 0 |  |
| `PR_MAX` | 1 | 0 |  |

### `EBR_GUIDE_BIT` (uGUIEntryBoardRecruit, [`DD_ONLINE/prog/uGUIEntryBoardRecruit.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoardRecruit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EBR_INP_NUM` | 1 | 0 |  |
| `EBR_BIT_MAX` | 1 | 0 |  |

### `JOB_ROLE` (uGUIEntryBoardRecruit, [`DD_ONLINE/prog/uGUIEntryBoardRecruit.h`](/recompilation/src/DD_ONLINE/prog/uGUIEntryBoardRecruit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ROLE_00` | 0 | 0 |  |
| `ROLE_01` | 1 | 0 |  |
| `ROLE_02` | 2 | 0 |  |
| `ROLE_MAX` | 3 | 0 |  |

### `QUICK_MATCH_TYPE` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `QUICK_MATCH_TYPE_MAIN_QUEST` | 0 | 1 | `cNetGameServer::getLastQuickSubPurposeMsg` |
| `QUICK_MATCH_TYPE_AREA` | 1 | 1 | `cNetGameServer::getLastQuickSubPurposeMsg` |
| `QUICK_MATCH_TYPE_NEWSPAPER` | 2 | 1 | `cNetGameServer::getLastQuickSubPurposeMsg` |

### `PLAY_START_TYPE` (nNetSv, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PLAY_START_NORMAL` | 0 | 0 |  |
| `PLAY_START_CYCLE_CONTENTS` | 1 | 0 |  |
