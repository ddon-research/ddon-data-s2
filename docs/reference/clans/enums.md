# Clans: enums

The named enums of the feature's classes, its `PacketData` groups and the network manager, with their enumerators and values as [DWARF](../glossary.md#dwarf) gives them (the export's headers), and the code that names each value. The explanation is [Clans](../../explanation/features/clans.md).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator (qualified, or bare inside the enum's own class). A [stub](../glossary.md#stub) names nothing and a value compared by number is not counted, so the count is a floor.

### `PR` (cGUIClanExecutor, [`DD_ONLINE/prog/cGUIClanExecutor.h`](/recompilation/src/DD_ONLINE/prog/cGUIClanExecutor.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_NONE` | 0 | 1 | `cGUIClanExecutor::cGUIClanExecutor` |
| `PR_INIT` | 1 | 1 | `cGUIClanExecutor::start` |
| `PR_WAIT` | 2 | 0 |  |
| `PR_ARC` | 3 | 0 |  |
| `PR_UNION` | 4 | 0 |  |
| `PR_UNION_GUI` | 5 | 0 |  |
| `PR_UNION_GUI_WAKEUP` | 6 | 0 |  |
| `PR_EXIT` | 7 | 0 |  |
| `PR_STARTEND` | 8 | 0 |  |
| `PR_MAX` | 9 | 0 |  |

### `MODE` (cMenuClanApplyManager, [`DD_ONLINE/prog/cMenuBaseClan.h`](/recompilation/src/DD_ONLINE/prog/cMenuBaseClan.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_NONE` | 0 | 0 |  |
| `MODE_LEADER` | 1 | 0 |  |
| `MODE_USER` | 2 | 0 |  |

### `MODE` (cMenuClanInfoManager, [`DD_ONLINE/prog/cMenuBaseClan.h`](/recompilation/src/DD_ONLINE/prog/cMenuBaseClan.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_MEMBER` | 0 | 0 |  |
| `MODE_LEADER` | 1 | 0 |  |
| `MODE_SEARCH` | 2 | 0 |  |

### `BUTTON_INDEX` (uGUIClanEditBase, [`DD_ONLINE/prog/uGUIClanEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_DECIDE` | 0 | 0 |  |
| `BUTTON_CANCEL` | 1 | 0 |  |
| `BUTTON_NUM` | 2 | 0 |  |

### `INPUTEVENT` (uGUIClanEditBase, [`DD_ONLINE/prog/uGUIClanEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_MOVE` | 66 | 0 |  |
| `INPUTEVENT_DECIDE` | 67 | 0 |  |

### `CONTROL_ID` (uGUIClanEditInputNameBase, [`DD_ONLINE/prog/uGUIClanEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_POS_V` | 0 | 0 |  |
| `CONTROL_BUTTON` | 1 | 0 |  |

### `CONTROL_CATEGORY` (uGUIClanEditInputNameBase, [`DD_ONLINE/prog/uGUIClanEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 0 |  |

### `POS_V` (uGUIClanEditInputNameBase, [`DD_ONLINE/prog/uGUIClanEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `POS_V_TEXTBOX` | 0 | 0 |  |
| `POS_V_BUTTON` | 1 | 0 |  |
| `POS_V_NUM` | 2 | 0 |  |

### `EDITBUTTON_ID` (uGUIClanScoutEntry, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDITBUTTON_MOTTO` | 0 | 0 |  |
| `EDITBUTTON_TIME` | 1 | 0 |  |
| `EDITBUTTON_FEATURE` | 2 | 0 |  |
| `EDITBUTTON_NUM` | 3 | 0 |  |

### `POS_V` (uGUIClanScoutEntry, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `POS_V_MOTTO` | 0 | 0 |  |
| `POS_V_TIME` | 1 | 0 |  |
| `POS_V_FEATURE` | 2 | 0 |  |
| `POS_V_COMMENT` | 3 | 0 |  |
| `POS_V_BUTTON` | 4 | 0 |  |
| `POS_V_NUM` | 5 | 0 |  |

### `CONTROL_ID` (uGUIClanScoutEntry, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_POS_V` | 0 | 0 |  |
| `CONTROL_BUTTON` | 1 | 0 |  |

### `CONTROL_CATEGORY` (uGUIClanScoutEntry, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 0 |  |

### `BUTTON_ID` (uGUIClanScoutEntry, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_DECIDE` | 0 | 0 |  |
| `BUTTON_CANCEL` | 1 | 0 |  |
| `BUTTON_NUM` | 2 | 0 |  |

### `INPUTEVENT` (uGUIClanScoutEntry, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_MOVE` | 66 | 0 |  |
| `INPUTEVENT_DECIDE` | 67 | 0 |  |

### `CHECKLIST_PAGE` (uGUIClanScoutEntry, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CHECKLIST_PAGE_MOTTO` | 0 | 0 |  |
| `CHECKLIST_PAGE_FEATURE` | 0 | 0 |  |
| `CHECKLIST_PAGE_DAY` | 0 | 0 |  |
| `CHECKLIST_PAGE_HOUR` | 1 | 0 |  |
| `CHECKLIST_PAGE_MAX` | 2 | 0 |  |

### `CONTROL_ID` (uGUIClanScout, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_DECIDE` | 0 | 0 |  |
| `CONTROL_SCOUT_ENTRY_LIST` | 1 | 0 |  |
| `CONTROL_SCOUT_ENTRY_PAGE` | 2 | 0 |  |
| `CONTROL_INVALID` | 3 | 0 |  |

### `CONTROL_CATEGORY` (uGUIClanScout, [`DD_ONLINE/prog/uGUIClanScout.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanScout.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DECIDE` | 0 | 0 |  |
| `CONTROL_CATEGORY_SCOUT_ENTRY` | 1 | 0 |  |

### `CONTROL_ID` (uGUIClanSearch, [`DD_ONLINE/prog/uGUIClanSearch.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanSearch.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_DECIDE` | 0 | 0 |  |
| `CONTROL_SEARCH_CLAN` | 1 | 0 |  |
| `CONTROL_SEARCH_CLAN_LIST` | 2 | 0 |  |
| `CONTROL_SEARCH_CLAN_PAGE` | 3 | 0 |  |
| `CONTROL_INVALID` | 4 | 0 |  |

### `CONTROL_LAYOUT` (uGUIClanSearch, [`DD_ONLINE/prog/uGUIClanSearch.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanSearch.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_LAYOUT_LIST` | 0 | 0 |  |
| `CONTROL_LAYOUT_BUTTON` | 1 | 0 |  |
| `CONTROL_LAYOUT_NUM` | 2 | 0 |  |

### `CONTROL_CATEGORY` (uGUIClanSearch, [`DD_ONLINE/prog/uGUIClanSearch.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanSearch.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 0 |  |

### `MEMBER_DISP_MODE` (uGUIClanStatusBase, [`DD_ONLINE/prog/uGUIClanStatus.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanStatus.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MEMBER_DISP_MODE_DEFAULT` | 0 | 0 |  |
| `MEMBER_DISP_MODE_LOGIN` | 1 | 0 |  |
| `MEMBER_DISP_MODE_COMMENT` | 2 | 0 |  |
| `MEMBER_DISP_MODE_NUM` | 3 | 0 |  |

### `COLUMN_TYPE` (uGUIClanStatusBase, [`DD_ONLINE/prog/uGUIClanStatus.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanStatus.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `COLUMN_TYPE_NONE` | 0 | 0 |  |
| `COLUMN_TYPE_MEMBER` | 1 | 0 |  |
| `COLUMN_TYPE_HISTORY` | 2 | 0 |  |

### `COLUMN_ID` (uGUIClanStatusBase, [`DD_ONLINE/prog/uGUIClanStatus.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanStatus.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `COLUMN_MEMBER_NAME` | 0 | 0 |  |
| `COLUMN_MEMBER_JOB` | 1 | 0 |  |
| `COLUMN_MEMBER_LOBBY` | 2 | 0 |  |
| `COLUMN_MEMBER_DUMMY` | 3 | 0 |  |
| `COLUMN_MEMBER_DATE` | 4 | 0 |  |
| `COLUMN_MEMBER_PARTY` | 5 | 0 |  |
| `COLUMN_MEMBER_COMMENT` | 2 | 0 |  |
| `COLUMN_HISTORY_DATE` | 0 | 0 |  |
| `COLUMN_HISTORY_DETAIL` | 1 | 0 |  |
| `COLUMN_NUM` | 6 | 0 |  |

### `INPUTEVENT` (uGUIClanStatusBase, [`DD_ONLINE/prog/uGUIClanStatus.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanStatus.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_DISP_CHANGE` | 66 | 0 |  |
| `INPUTEVENT_INHERITANCE_START` | 67 | 0 |  |

### `CONTROL_ID` (uGUIClanStatus, [`DD_ONLINE/prog/uGUIClanStatus.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanStatus.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_TAB` | 0 | 0 |  |
| `CONTROL_BUTTON_COMMON` | 1 | 0 |  |
| `CONTROL_BUTTON_STATUS` | 2 | 0 |  |
| `CONTROL_BUTTON_MEMBER` | 3 | 0 |  |
| `CONTROL_MEMBER` | 4 | 0 |  |
| `CONTROL_HISTORY` | 5 | 0 |  |

### `CONTROL_CATEGORY` (uGUIClanStatus, [`DD_ONLINE/prog/uGUIClanStatus.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanStatus.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_COMMON` | 0 | 0 |  |
| `CONTROL_CATEGORY_STATUS` | 1 | 0 |  |
| `CONTROL_CATEGORY_MEMBER` | 2 | 0 |  |
| `CONTROL_CATEGORY_HISTORY` | 3 | 0 |  |

### `TAB_ID` (uGUIClanStatus, [`DD_ONLINE/prog/uGUIClanStatus.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanStatus.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TAB_STATUS` | 0 | 0 |  |
| `TAB_MEMBER` | 1 | 0 |  |
| `DEFAULT_TAB_NUM` | 2 | 0 |  |
| `TAB_HISTORY` | 2 | 0 |  |
| `MY_CLAN_TAB_NUM` | 3 | 0 |  |
| `TAB_NUM_MAX` | 3 | 0 |  |

### `INPUTEVENT` (uGUIClanStatus, [`DD_ONLINE/prog/uGUIClanStatus.h`](/recompilation/src/DD_ONLINE/prog/uGUIClanStatus.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_CHANGE_TAB` | 67 | 0 |  |
| `INPUTEVENT_EDIT_STATUS` | 68 | 0 |  |
| `INPUTEVENT_AREA_INFO` | 69 | 0 |  |

### `E_CLAN_PERMISSION` (nClan, [`DD_ONLINE/prog/Protocol/PacketData/Clan.h`](/recompilation/src/DD_ONLINE/prog/Protocol/PacketData/Clan.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CLAN_PERMISSION_NONE` | 0 | 0 |  |
| `CLAN_PERMISSION_JOIN_REQUEST_OK` | 1 | 0 |  |
| `CLAN_PERMISSION_JOIN_REQUEST_NG` | 2 | 0 |  |
| `CLAN_PERMISSION_SCOUT_ENTRY_INVITE` | 3 | 0 |  |
| `CLAN_PERMISSION_MEMBER_KICK` | 4 | 0 |  |
| `CLAN_PERMISSION_MASTER_NEGOTIATE` | 5 | 0 |  |
| `CLAN_PERMISSION_STATUS_CHANGE` | 6 | 1 | `uGUIClanStatus::evCtrlEditStatus` |
| `CLAN_PERMISSION_POSITION_SET` | 7 | 0 |  |
| `CLAN_PERMISSION_INVITE` | 8 | 0 |  |
| `CLAN_PERMISSION_SHOP_BUY` | 9 | 0 |  |
| `CLAN_PERMISSION_CONCIERGE_CHANGE` | 10 | 0 |  |
| `CLAN_PERMISSION_BASE_RELEASE` | 11 | 0 |  |

### `CLAN_DAY` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CLAN_DAY_NONE` | 0 | 0 |  |
| `CLAN_DAY_NOTHING` | 0 | 0 |  |
| `CLAN_DAY_EVERYDAY` | 2 | 0 |  |
| `CLAN_DAY_WEEKDAY` | 4 | 0 |  |
| `CLAN_DAY_WEEKEND` | 8 | 0 |  |
| `CLAN_DAY_HOLIDAY` | 16 | 0 |  |
| `CLAN_DAY_DEFAULT` | 2 | 0 |  |
| `CLAN_DAY_MAX` | 5 | 0 |  |

### `CLAN_EMBLEM_BASE` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CLAN_EMBLEM_BASE_NONE` | 0 | 0 |  |
| `CLAN_EMBLEM_BASE_DEFAULT` | 1 | 0 |  |
| `CLAN_EMBLEM_BASE_MAX` | 20 | 0 |  |

### `CLAN_EMBLEM_COLOR` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CLAN_EMBLEM_COLOR_NONE` | 0 | 0 |  |
| `CLAN_EMBLEM_MAIN_COLOR_DEFAULT` | 1 | 0 |  |
| `CLAN_EMBLEM_SUB_COLOR_DEFAULT` | 2 | 0 |  |
| `CLAN_EMBLEM_COLOR_MAX` | 128 | 0 |  |

### `CLAN_EMBLEM_MARK` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CLAN_EMBLEM_MARK_NONE` | 0 | 0 |  |
| `CLAN_EMBLEM_MARK_DEFAULT` | 1 | 0 |  |
| `CLAN_EMBLEM_MARK_MAX` | 20 | 0 |  |

### `CLAN_FEATURE` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CLAN_FEATURE_NONE` | 0 | 0 |  |
| `CLAN_FEATURE_NOTHING` | 0 | 0 |  |
| `CLAN_FEATURE_DEFAULT` | 2 | 0 |  |
| `CLAN_FEATURE_MAX` | 23 | 0 |  |

### `CLAN_HOUR` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CLAN_HOUR_NONE` | 0 | 0 |  |
| `CLAN_HOUR_NOTHING` | 0 | 0 |  |
| `CLAN_HOUR_ANYTIME` | 2 | 0 |  |
| `CLAN_HOUR_MORNING` | 4 | 0 |  |
| `CLAN_HOUR_DAYTIME` | 8 | 0 |  |
| `CLAN_HOUR_NIGHT` | 16 | 0 |  |
| `CLAN_HOUR_DEFAULT` | 2 | 0 |  |
| `CLAN_HOUR_MAX` | 5 | 0 |  |

### `CLAN_MOTTO` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CLAN_MOTTO_NONE` | 0 | 0 |  |
| `CLAN_MOTTO_NOTHING` | 0 | 0 |  |
| `CLAN_MOTTO_DEFAULT` | 2 | 0 |  |
| `CLAN_MOTTO_MAX` | 7 | 0 |  |
