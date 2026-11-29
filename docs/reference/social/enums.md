# Friends, mail, chat and the Caplink: enums

The named enums of the feature's classes, its `PacketData` groups and the network manager, with their enumerators and values as [DWARF](../glossary.md#dwarf) gives them (the export's headers), and the code that names each value. The explanation is [Friends, mail, chat and the Caplink](../../explanation/features/social.md).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator (qualified, or bare inside the enum's own class). A [stub](../glossary.md#stub) names nothing and a value compared by number is not counted, so the count is a floor.

### `LIST_TYPE` (cMenuFriendList, [`DD_ONLINE/prog/cMenuBase.h`](/recompilation/src/DD_ONLINE/prog/cMenuBase.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LIST_TYPE_APPLYING` | 0 | 1 | `cMenuFriendList::getListType` |
| `LIST_TYPE_APPROVING` | 1 | 1 | `cMenuFriendList::getListType` |
| `LIST_TYPE_FRIEND` | 2 | 1 | `cMenuFriendList::getListType` |

### `LIST_TYPE` (cMenuMail, [`DD_ONLINE/prog/cMenuBase.h`](/recompilation/src/DD_ONLINE/prog/cMenuBase.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LIST_TYPE_INVALID` | 0 | 0 |  |
| `LIST_TYPE_USER` | 1 | 0 |  |
| `LIST_TYPE_SYSTEM` | 2 | 0 |  |

### `INPUT_RNO` (sChat, [`DD_ONLINE/prog/sChat.h`](/recompilation/src/DD_ONLINE/prog/sChat.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUT_RNO_IDLE` | 0 | 0 |  |
| `INPUT_RNO_MOVE` | 1 | 0 |  |

### `CAPMN_FLOW` (uGUICaplinkMailNotice, [`DD_ONLINE/prog/uGUICaplinkMailNotice.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkMailNotice.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLOW_NONE` | 0 | 0 |  |
| `FLOW_MAIL` | 1 | 0 |  |
| `FLOW_TIME` | 2 | 0 |  |
| `FLOW_END` | 3 | 0 |  |

### `CAPMN_BTN` (uGUICaplinkMailNotice, [`DD_ONLINE/prog/uGUICaplinkMailNotice.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkMailNotice.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BTN_OK` | 0 | 0 |  |
| `BTN_CANCEL` | 1 | 0 |  |
| `BTN_NUM` | 2 | 0 |  |

### `CAPMN_LIST_NUM` (uGUICaplinkMailNotice, [`DD_ONLINE/prog/uGUICaplinkMailNotice.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkMailNotice.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MAIL_0` | 0 | 0 |  |
| `MAIL_1` | 1 | 0 |  |
| `MAIL_2` | 2 | 0 |  |
| `MAIL_3` | 3 | 0 |  |
| `MAIL_4` | 4 | 0 |  |
| `MAIL_NUM` | 5 | 0 |  |
| `TIME_0` | 0 | 0 |  |
| `TIME_1` | 1 | 0 |  |
| `TIME_2` | 2 | 0 |  |
| `TIME_3` | 3 | 0 |  |
| `TIME_NUM` | 4 | 0 |  |
| `LIST_MAX` | 5 | 0 |  |

### `FLOW_ID` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLOW_NONE` | 0 | 0 |  |
| `FLOW_INIT` | 1 | 0 |  |
| `FLOW_SELECT` | 2 | 0 |  |
| `FLOW_IMG_SLCT_WAIT` | 3 | 0 |  |
| `FLOW_NAME_INP_WAIT` | 4 | 0 |  |
| `FLOW_COMMENT_INP_WAIT` | 5 | 0 |  |
| `FLOW_PULLDOWN_EXE` | 6 | 0 |  |
| `FLOW_TAGBTN_EXE` | 7 | 0 |  |
| `FLOW_NOTICEBTN_EXE` | 8 | 0 |  |
| `FLOW_SAVE_DLG` | 9 | 0 |  |
| `FLOW_SAVE_PROFILE` | 10 | 0 |  |
| `FLOW_UPDATE_PROFILE` | 11 | 0 |  |
| `FLOW_SAVE_CONTENT` | 12 | 0 |  |
| `FLOW_SAVE_DEVICE_SETTING` | 13 | 0 |  |
| `FLOW_SAVE_NOTIFY_TIME` | 14 | 0 |  |
| `FLOW_END` | 15 | 0 |  |

### `CPE_GUIDE_BIT` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CPE_DECIDE` | 1 | 0 |  |
| `CPE_BIT_MAX` | 1 | 0 |  |

### `CPLNK_PRF_EDIT_DEF` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INVALID_NUM` | -1 | 0 |  |
| `GMD_IDX_0` | 0 | 0 |  |

### `CPLNK_BTN` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_DECIDE` | 0 | 0 |  |
| `BUTTON_CANCEL` | 1 | 0 |  |
| `BUTTON_NUM` | 2 | 0 |  |

### `CPLNK_V` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `V_MAIN` | 0 | 0 |  |
| `V_BTN` | 1 | 0 |  |
| `V_MAX` | 2 | 0 |  |

### `CPLNK_H` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `H_LIST` | 0 | 0 |  |
| `H_SCROLL` | 1 | 0 |  |
| `H_MAX` | 2 | 0 |  |

### `CPLNK_LIST` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LIST_IMG` | 0 | 0 |  |
| `LIST_NAME_TEXT` | 1 | 0 |  |
| `LIST_COMMENT_TEXT` | 2 | 0 |  |
| `LIST_MAX` | 3 | 0 |  |

### `CPE_ITM_KIND_NUM` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SUB_DDO` | 0 | 0 |  |
| `SUB_PROFILE` | 1 | 0 |  |
| `SUB_CAPLINK` | 2 | 0 |  |
| `SUBHEAD_NUM` | 3 | 0 |  |
| `PULL_PLAY_INFO` | 0 | 0 |  |
| `PULL_ONLINE_PRIVACY` | 1 | 0 |  |
| `PULL_PROF_PRIVACY` | 2 | 0 |  |
| `PULL_FIND_SEARCH` | 3 | 0 |  |
| `PULL_CAPTALK_PRIVACY` | 4 | 0 |  |
| `PULL_MAIL_RECEIVE` | 5 | 0 |  |
| `PULLDOWN_NUM` | 6 | 0 |  |
| `BTN_RENAME_TAG` | 0 | 0 |  |
| `BTN_MAIL_SETTING` | 1 | 0 |  |
| `BTN_NUM` | 2 | 0 |  |

### `CPLNK_DLG` (uGUICaplinkProfileEdit, [`DD_ONLINE/prog/uGUICaplinkProfileEdit.h`](/recompilation/src/DD_ONLINE/prog/uGUICaplinkProfileEdit.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DLG_SAVE` | 0 | 0 |  |
| `DLG_MAX` | 1 | 0 |  |

### `GMD_ID` (uGUIChat, [`DD_ONLINE/prog/uGUIChat.h`](/recompilation/src/DD_ONLINE/prog/uGUIChat.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GMD_ID_DEFAULT` | 0 | 0 |  |
| `GMD_ID_FILTER_NAME` | 1 | 0 |  |

### `ROUTINE_NO` (uGUICommunityList, [`DD_ONLINE/prog/uGUICommunityList.h`](/recompilation/src/DD_ONLINE/prog/uGUICommunityList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `R_NO_COM_WAIT` | 0 | 0 |  |
| `R_NO_MAIN_LOOP` | 1 | 0 |  |
| `R_NO_END` | 2 | 0 |  |
| `R_NO_MAX` | 3 | 0 |  |

### `EX_END_TYPE` (uGUICommunityList, [`DD_ONLINE/prog/uGUICommunityList.h`](/recompilation/src/DD_ONLINE/prog/uGUICommunityList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NORMAL` | 0 | 0 |  |
| `CANCEL` | 1 | 0 |  |
| `SUCCESS` | 2 | 0 |  |
| `EX_END_TYPE_MAX` | 3 | 0 |  |

### `MODE` (uGUICommunityList, [`DD_ONLINE/prog/uGUICommunityList.h`](/recompilation/src/DD_ONLINE/prog/uGUICommunityList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FRIEND_LIST` | 0 | 0 |  |
| `ACTIVE_LIST` | 1 | 0 |  |
| `NEAR_PLAYER` | 2 | 0 |  |
| `BLACK_LIST` | 3 | 0 |  |
| `TAB_NUM` | 4 | 0 |  |

### `ACTIVE_MODE_BIT` (uGUICommunityList, [`DD_ONLINE/prog/uGUICommunityList.h`](/recompilation/src/DD_ONLINE/prog/uGUICommunityList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FRIEND_LIST_BIT` | 1 | 0 |  |
| `ACTIVE_LIST_BIT` | 2 | 0 |  |
| `NEAR_PLAYER_BIT` | 4 | 0 |  |
| `BLACK_LIST_BIT` | 8 | 0 |  |
| `ALL_TAB_BIT` | 15 | 0 |  |

### `ACTION_RSTRICT_BIT` (uGUICommunityList, [`DD_ONLINE/prog/uGUICommunityList.h`](/recompilation/src/DD_ONLINE/prog/uGUICommunityList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TELL_ONLY_BIT` | 1 | 0 |  |
| `CTRL_CHAT_BIT` | 2 | 0 |  |
| `GET_CHAR_INFO_BIT` | 4 | 0 |  |
| `NORMAL_BIT` | 0 | 0 |  |

### `DISP_PATTERN` (uGUICommunityList::cTabDataInData, [`DD_ONLINE/prog/uGUICommunityList.h`](/recompilation/src/DD_ONLINE/prog/uGUICommunityList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DEFAULT` | 0 | 0 |  |
| `APPLY` | 1 | 0 |  |
| `CONFIRM` | 2 | 0 |  |
| `CATEGORY` | 3 | 0 |  |

### `ADD_INFO` (uGUICommunityList::cTabDataInData, [`DD_ONLINE/prog/uGUICommunityList.h`](/recompilation/src/DD_ONLINE/prog/uGUICommunityList.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INFO_NONE` | 0 | 0 |  |
| `INFO_FRIEND` | 1 | 0 |  |
| `INFO_CLAN` | 2 | 0 |  |

### `FG_DM` (uGUIFreeGroupChat, [`DD_ONLINE/prog/uGUIFreeGroupChat.h`](/recompilation/src/DD_ONLINE/prog/uGUIFreeGroupChat.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DM_DEFAULT` | 0 | 0 |  |
| `DM_COMMENT` | 1 | 0 |  |
| `DM_MAX` | 2 | 0 |  |

### `FGC_DEF` (uGUIFreeGroupChat, [`DD_ONLINE/prog/uGUIFreeGroupChat.h`](/recompilation/src/DD_ONLINE/prog/uGUIFreeGroupChat.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FGC_GMD_IDX_0` | 0 | 0 |  |

### `INPUTEVENT_FGC` (uGUIFreeGroupChat, [`DD_ONLINE/prog/uGUIFreeGroupChat.h`](/recompilation/src/DD_ONLINE/prog/uGUIFreeGroupChat.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_VMOVE` | 66 | 0 |  |
| `INPUTEVENT_PAGEMOVE` | 67 | 0 |  |
| `INPUTEVENT_HMOVE` | 68 | 0 |  |
| `INPUTEVENT_SWITCH` | 69 | 0 |  |
| `INPUTEVENT_LIST_UPDATE` | 70 | 0 |  |

### `MAIL_TAB` (uGUIMail, [`DD_ONLINE/prog/uGUIMail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TAB_UNREAD` | 0 | 0 |  |
| `TAB_USER` | 1 | 0 |  |
| `TAB_SYSTEM` | 2 | 0 |  |
| `TAB_MAX` | 3 | 0 |  |

### `MAIL_DEF` (uGUIMail, [`DD_ONLINE/prog/uGUIMail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MAIL_SMENU_UPDATE` | 0 | 0 |  |
| `MAIL_SMENU_CREATE_GET` | 1 | 0 |  |
| `MAIL_GMD_IDX_0` | 0 | 0 |  |

### `BTN_CURSOR` (uGUIMail, [`DD_ONLINE/prog/uGUIMail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BTN_RECEIVE` | 0 | 0 |  |
| `BTN_CREATE` | 1 | 0 |  |
| `BTN_MAX` | 2 | 0 |  |

### `GUIDE_BIT` (uGUIMail, [`DD_ONLINE/prog/uGUIMail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GUIDE_DELETE` | 1 | 0 |  |
| `GUIDE_SUBMENU` | 2 | 0 |  |
| `GUIDE_BIT_MAX` | 2 | 0 |  |

### `V_CURSOR` (uGUIMail, [`DD_ONLINE/prog/uGUIMail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `V_CURSOR_BTN` | 0 | 0 |  |
| `V_CURSOR_LIST` | 1 | 0 |  |
| `V_CURSOR_MAX` | 2 | 0 |  |

### `MAIL_DETAIL_DEF` (uGUIMailDetail, [`DD_ONLINE/prog/uGUIMailDetail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMailDetail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MAIL_DETAIL_GMD_IDX_0` | 0 | 0 |  |

### `V_CURSOR` (uGUIMailDetail, [`DD_ONLINE/prog/uGUIMailDetail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMailDetail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `V_CURSOR_ITEM` | 0 | 0 |  |
| `V_CURSOR_BTN` | 1 | 0 |  |
| `V_CURSOR_MAX` | 2 | 0 |  |

### `GUIDE_BIT` (uGUIMailDetail, [`DD_ONLINE/prog/uGUIMailDetail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMailDetail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GUIDE_CHANGE_INFO` | 1 | 0 |  |
| `GUIDE_BIT_MAX` | 1 | 0 |  |

### `MAILDIALOG_INPUTEVENT` (uGUIMailDetail, [`DD_ONLINE/prog/uGUIMailDetail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMailDetail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_ADJUST_BUTTON` | 66 | 0 |  |
| `INPUTEVENT_SHORTCUT` | 67 | 0 |  |
| `INPUTEVENT_ADJUST_CURSOR` | 68 | 0 |  |
| `INPUTEVENT_ADJUST_CURSOR_ITEM` | 69 | 0 |  |
| `INPUTEVENT_ADJUST_CURSOR_BTN` | 70 | 0 |  |
| `INPUTEVENT_BTN_CLICK_ADJ` | 71 | 0 |  |
| `INPUTEVENT_ITEM_OVER` | 72 | 0 |  |
| `INPUTEVENT_ITEM_OUT` | 73 | 0 |  |

### `BTN_CURSOR` (uGUIMailDetail, [`DD_ONLINE/prog/uGUIMailDetail.h`](/recompilation/src/DD_ONLINE/prog/uGUIMailDetail.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BTN_ITEM_GET` | 0 | 0 |  |
| `BTN_REPLY` | 1 | 0 |  |
| `BTN_DELETE` | 2 | 0 |  |
| `BTN_MAX` | 3 | 0 |  |

### `PAWN_SHARE_RANGE` (nNet, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PAWN_SHARE_RANGE_INVALID` | 0 | 0 |  |
| `PAWN_SHARE_RANGE_ANYONE` | 1 | 1 | `cCharacterData::stOptionData::getHeaderShareRange` |
| `PAWN_SHARE_RANGE_FRIEND_ONLY` | 2 | 0 |  |
| `PAWN_SHARE_RANGE_CRAN_ONLY` | 3 | 0 |  |
| `PAWN_SHARE_RANGE_FRIEND_CRAN_ONLY` | 4 | 0 |  |
| `PAWN_SHARE_RANGE_NOBODY` | 5 | 0 |  |

### `E_MAIL_TYPE` (nNetSv, [`DD_ONLINE/prog/nNet.h`](/recompilation/src/DD_ONLINE/prog/nNet.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MAIL_TYPE_USER` | 1 | 0 |  |
| `MAIL_TYPE_OPERATION` | 2 | 0 |  |

### `E_CHAT_MSG_TYPE` (nChatMsgType, [`generated/shared/ChatMsgType.h`](/recompilation/src/generated/shared/ChatMsgType.h))

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CHAT_MSG_TYPE_SAY` | 0 | 0 |  |
| `CHAT_MSG_TYPE_SHOUT` | 1 | 0 |  |
| `CHAT_MSG_TYPE_TELL` | 2 | 0 |  |
| `CHAT_MSG_TYPE_SYSTEM` | 3 | 0 |  |
| `CHAT_MSG_TYPE_PARTY` | 4 | 0 |  |
| `CHAT_MSG_TYPE_SHOUT_ALL` | 5 | 0 |  |
| `CHAT_MSG_TYPE_GROUP` | 6 | 0 |  |
| `CHAT_MSG_TYPE_CLAN` | 7 | 0 |  |
| `CHAT_MSG_TYPE_ENTRYBOARD` | 8 | 0 |  |
| `CHAT_MSG_TYPE_MANAGEMENT_GUIDE_C` | 9 | 0 |  |
| `CHAT_MSG_TYPE_MANAGEMENT_GUIDE_N` | 10 | 0 |  |
| `CHAT_MSG_TYPE_MANAGEMENT_ALERT_C` | 11 | 0 |  |
| `CHAT_MSG_TYPE_MANAGEMENT_ALERT_N` | 12 | 0 |  |
| `CHAT_MSG_TYPE_CLAN_NOTICE` | 13 | 0 |  |
