# Pawn enums

Every named enum of the [pawn](../glossary.md#pawn) headers (each prog header whose file name has `Pawn`, less `rPawnQuestTalk.h`, which the [quests](../quests/enums.md) pages cover): 28 enums, 130 enumerators, with their values as [DWARF](../glossary.md#dwarf) gives them and the rendered code that names each. The meanings are in the enumerators' names; where the [Pawns](../../explanation/features/pawns.md#types-and-categories) page draws more from them, it says so.

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names `<scope>::<enumerator>`, or the bare enumerator inside a member of its scope (anywhere, for a global enum). A [stub](../glossary.md#stub) names nothing, and a value the code compares by number is not counted, so the count is a floor.

Most of these enums are the GUI's (the pawn list, the pawn point and review screens) and the act interfaces' option flags: the values the pawn system keeps in memory. The values the pawn *files* hold (the word situations, the order types, the act groups) have no DWARF enum; [ddon-extractor](../glossary.md#ddon-extractor) names them ([Pawn files](files.md)). Three anonymous enums that matter are not tabled here: `cContextInstHm`'s `PAWN_TYPE_NONE` 0, `PAWN_TYPE_MAIN` 1, `PAWN_TYPE_SUPPORT` 2 and `HM_TYPE_PLAYER` 0, `HM_TYPE_PAWN` 1, `HM_TYPE_HUMAN_ENEMY` 2, and `cPawnQuestManager`'s `TYPE_NONE` 0, `TYPE_BATTLE` 1, `TYPE_DELIVER` 2, `TYPE_PHOTO` 3.

Generated from the client's files; do not edit by hand.

<!-- feature:pawns-enums begin -->
### `ACTINTER_CODERET`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ACTINTER_CODERET_END` | 0 | 83 | `cPawnActInterActArrow::initInter`, `cPawnActInterActArrowChange::initInter`, `cPawnActInterActBindAnchor::updateContinueAreaSupport` |
| `ACTINTER_CODERET_BREAK` | 1 | 42 | `cPawnActInterActArrow::initInter`, `cPawnActInterActArrowChange::initInter`, `cPawnActInterActBindAnchor::updateContinueBindAnchor` |
| `ACTINTER_CODERET_CONTINUE` | 2 | 46 | `cPawnActInterActBindAnchor::initInter`, `cPawnActInterActBindAnchor::updateContinueAreaSupport`, `cPawnActInterActBindAnchor::updateContinueBindAnchor` |
| `ACTINTER_CODERET_NUM` | 3 | 3 | `cPawnActInterMove::updateInterEx`, `cPawnActInterMove::updateInterHikiyose`, `cPawnActInterMove::updateInterWire` |

### `cPawnActInterEnemyClimbMove::OPT_FLAG`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OPT_FLAG_GOLD_BURST` | 0 | 0 |  |
| `OPT_FLAG_CONSIDER_ATTACK_POS` | 1 | 0 |  |
| `OPT_FLAG_CONSIDER_HIT_LAND` | 2 | 0 |  |
| `OPT_FLAG_NUM` | 3 | 0 |  |

### `cPawnActInterGuard::OPT_FLAG`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OPT_FLAG_NML_GUARD` | 0 | 1 | `cPawnActInterGuard::updateInter` |
| `OPT_FLAG_JUST_GUARD` | 1 | 1 | `cPawnActInterGuard::updateInter` |
| `OPT_FLAG_MOVE` | 2 | 1 | `cPawnActInterGuard::updateInter` |
| `OPT_FLAG_NUM` | 3 | 0 |  |

### `cPawnActInterMove::OPT_FLAG`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OPT_FLAG_ON_READY` | 0 | 0 |  |
| `OPT_FLAG_AIR_SKIP` | 1 | 1 | `cPawnActInterMove::updateInterEx` |
| `OPT_FLAG_WALK` | 2 | 0 |  |
| `OPT_FLAG_DIR_NEAR_EM` | 3 | 0 |  |
| `OPT_FLAG_RUN` | 4 | 0 |  |
| `OPT_FLAG_ENABLE_WIRE` | 5 | 1 | `cPawnActInterMove::updateInterEx` |
| `OPT_FLAG_ENABLE_HIKIYOSE` | 6 | 1 | `cPawnActInterMove::updateInterEx` |
| `OPT_FLAG_TGT_NO_MV_BREAK` | 7 | 0 |  |
| `OPT_FLAG_TGT_AWAY_FROM_FRIEND` | 8 | 1 | `cPawnActInterMove::updateInterEx` |
| `OPT_FLAG_CONSIDER_QUICK_CHARGE` | 9 | 1 | `cPawnActInterMove::updateInterEx` |
| `OPT_FLAG_GOLD_BURST` | 10 | 1 | `cPawnActInterMove::updateInterEx` |
| `OPT_FLAG_QUICK_CHARGE` | 11 | 0 |  |
| `OPT_FLAG_NUM` | 12 | 0 |  |

### `cPawnActInterSearchCorePoint::OPT_CORE_SEARCH_FLAG`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OPT_CORE_SEARCH_FLAG_ONE_SEARCH` | 0 | 0 |  |
| `OPT_CORE_EMPTY` | 1 | 0 |  |
| `OPT_CORE_SEARCH_FLAG_NUM` | 2 | 0 |  |

### `cPawnActInterActNo::OPT_FLAG`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OPT_FLAG_COMBO` | 0 | 0 |  |
| `OPT_FLAG_LAND_END` | 1 | 1 | `cPawnActInterActNo::isEndCheck` |
| `OPT_FLAG_ON_NOSEQ` | 2 | 0 |  |
| `OPT_FLAG_NO_CHARGE` | 3 | 0 |  |
| `OPT_FLAG_NO_ANGLE` | 4 | 0 |  |
| `OPT_FLAG_ANGLE_ALL_WAY` | 5 | 0 |  |
| `OPT_FLAG_CHARGE_MAG_WAV` | 6 | 0 |  |
| `OPT_FLAG_MOVE_WAIT_CHARGE` | 7 | 0 |  |
| `OPT_FLAG_ADD_ACT_LV06` | 8 | 0 |  |
| `OPT_FLAG_MSG_EX` | 9 | 0 |  |
| `OPT_FLAG_NO_MSG_TGT_SELF` | 10 | 1 | `cPawnActInterActNo::updateMessage` |
| `OPT_FLAG_ONLY_TARGET_DOWN` | 11 | 1 | `cPawnActInterActNo::isEnableActInterTarget` |
| `OPT_FLAG_GOLD_BURST` | 12 | 0 |  |
| `OPT_FLAG_KAENGOROMO_CANCEL` | 13 | 0 |  |
| `OPT_FLAG_NO_TGT_CHANGE_DOWN` | 14 | 1 | `cPawnActInterActNo::isEnableActInterTarget` |
| `OPT_FLAG_NOT_AT_BOOST` | 15 | 1 | `cPawnActInterActNo::isEnableActInterSpecial` |
| `OPT_FLAG_NOW_SP_BOOST` | 16 | 1 | `cPawnActInterActNo::isEnableActInterSpecial` |
| `OPT_FLAG_SUP_COOLDOWN` | 17 | 1 | `cPawnActInterActNo::isEnableActInterSpecial` |
| `OPT_FLAG_SPIRIT_BARRIER_CHRARGED` | 18 | 1 | `cPawnActInterActNo::isEnableActInterSpecial` |
| `OPT_FLAG_NO_DISP_SPIRIT_BARRIER` | 19 | 1 | `cPawnActInterActNo::isEnableActInterSpecial` |
| `OPT_FLAG_ENABLE_SPIRIT_ANCHOR` | 20 | 1 | `cPawnActInterActNo::isEnableActInterSpecial` |
| `OPT_FLAG_EMPTY` | 21 | 0 |  |
| `OPT_FLAG_NUM` | 22 | 0 |  |

### `cPawnActInterface::CTRL_FLAG`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CTRL_FLAG_SETUP` | 0 | 0 |  |
| `CTRL_FLAG_INIT` | 1 | 1 | `cPawnActInterface::updateActInterfaceCore` |
| `CTRL_FLAG_UPDATE_END` | 2 | 1 | `cPawnActInterface::updateActInterfaceCore` |
| `CTRL_FLAG_BREAK` | 3 | 1 | `cPawnActInterface::updateActInterfaceCore` |
| `CTRL_FLAG_NUM` | 4 | 0 |  |

### `cPawnActInterface::OPT_FLAG`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OPT_FLAG_AUTO_DRAW_SWORD` | 0 | 1 | `cPawnActInterface::updateAutoWeaponMode` |
| `OPT_FLAG_NUM` | 1 | 0 |  |

### `cPawnActInterActChargeMove::WALK_TYPE`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WALK_TYPE_FRONT` | 0 | 0 |  |
| `WALK_TYPE_BACK` | 1 | 0 |  |
| `WALK_TYPE_NONE` | 2 | 0 |  |

### `cPawnActInterActLight::WALK_TYPE`

In `cPawnActInterface.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WALK_TYPE_FRONT` | 0 | 0 |  |
| `WALK_TYPE_BACK` | 1 | 0 |  |
| `WALK_TYPE_NONE` | 2 | 0 |  |

### `REQ_ACTINTER_PRIO`

In `cpPawnThink.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REQ_ACTINTER_PRIO_NONE` | 0 | 0 |  |
| `REQ_ACTINTER_PRIO_PRIO_THINK_NML` | 1 | 1 | `cpPawnThink::movePrioThinkSub` |
| `REQ_ACTINTER_PRIO_DEF` | 2 | 0 |  |
| `REQ_ACTINTER_PRIO_PRIO_THINK_HI` | 3 | 0 |  |
| `REQ_ACTINTER_PRIO_NUM` | 4 | 0 |  |

### `uGUIPawnReview::POS_V`

In `uGUIPawnReview.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `POS_V_FEEDBACK_START` | 0 | 4 | `uGUIPawnReview::getSMenuCursorY`, `uGUIPawnReview::setupControls`, `uGUIPawnReview::uGUIPawnReview` |
| `POS_V_FEEDBACK_END` | 2 | 3 | `uGUIPawnReview::getSMenuCursorY`, `uGUIPawnReview::setupControls`, `uGUIPawnReview::updateFocus` |
| `POS_V_BUTTON` | 3 | 2 | `uGUIPawnReview::getSMenuCursorY`, `uGUIPawnReview::updateFocus` |
| `POS_V_NUM` | 4 | 0 |  |

### `uGUIPawnReview::CONTROL_ID`

In `uGUIPawnReview.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_V` | 0 | 1 | `uGUIPawnReview::getSMenuCursorY` |
| `CONTROL_BUTTON` | 1 | 1 | `uGUIPawnReview::getSMenuCursorY` |
| `CONTROL_NUM` | 2 | 0 |  |

### `uGUIPawnReview::CONTROL_CATEGORY`

In `uGUIPawnReview.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 0 |  |

### `uGUIPawnReview::BUTTON_ID`

In `uGUIPawnReview.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_ID_DECIDE` | 0 | 1 | `uGUIPawnReview::getSMenuCursorY` |
| `BUTTON_ID_CANCEL` | 1 | 1 | `uGUIPawnReview::getSMenuCursorY` |
| `BUTTON_NUM` | 2 | 0 |  |

### `uGUIPawnReview::INPUTEVENT`

In `uGUIPawnReview.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_MOVE` | 66 | 0 |  |
| `INPUTEVENT_DECIDE` | 67 | 0 |  |

### `uGUIPawnReviewEdit::CONTROL_ID`

In `uGUIPawnReviewEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_V` | 0 | 2 | `uGUIPawnReviewEdit::setupControls`, `uGUIPawnReviewEdit::updateFocus` |
| `CONTROL_STAR` | 1 | 2 | `uGUIPawnReviewEdit::setupControls`, `uGUIPawnReviewEdit::updateInit` |
| `CONTROL_BUTTON` | 2 | 2 | `uGUIPawnReviewEdit::setupControls`, `uGUIPawnReviewEdit::updateFocus` |
| `CONTROL_NUM` | 3 | 0 |  |

### `uGUIPawnReviewEdit::CONTROL_CATEGORY`

In `uGUIPawnReviewEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 1 | `uGUIPawnReviewEdit::setupControls` |

### `uGUIPawnReviewEdit::POS_V`

In `uGUIPawnReviewEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `POS_V_STAR` | 0 | 2 | `uGUIPawnReviewEdit::setupControls`, `uGUIPawnReviewEdit::updateFocus` |
| `POS_V_COMMENT_START` | 1 | 2 | `uGUIPawnReviewEdit::setupControls`, `uGUIPawnReviewEdit::updateFocus` |
| `POS_V_COMMENT_END` | 5 | 1 | `uGUIPawnReviewEdit::updateFocus` |
| `POS_V_BUTTON` | 6 | 2 | `uGUIPawnReviewEdit::setupControls`, `uGUIPawnReviewEdit::updateFocus` |
| `POS_V_NUM` | 7 | 1 | `uGUIPawnReviewEdit::setupControls` |

### `uGUIPawnReviewEdit::MOUSE_COLLISION_ID`

In `uGUIPawnReviewEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOUSE_COLLISION_ARROW_L` | 7 | 1 | `uGUIPawnReviewEdit::setupControls` |
| `MOUSE_COLLISION_ARROW_R` | 8 | 1 | `uGUIPawnReviewEdit::setupControls` |

### `uGUIPawnReviewEdit::BUTTON_ID`

In `uGUIPawnReviewEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_DECIDE` | 0 | 1 | `uGUIPawnReviewEdit::setupControls` |
| `BUTTON_CANCEL` | 1 | 0 |  |
| `BUTTON_NUM` | 2 | 1 | `uGUIPawnReviewEdit::setupControls` |

### `uGUIPawnReviewEdit::INPUTEVENT`

In `uGUIPawnReviewEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_MOVE` | 66 | 0 |  |
| `INPUTEVENT_PUSH_ARROW_L` | 67 | 0 |  |
| `INPUTEVENT_PUSH_ARROW_R` | 68 | 0 |  |
| `INPUTEVENT_DECIDE` | 69 | 0 |  |

### `uGUIPopPawnList::PR`

In `uGUIPopPawnList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_MAIN` | 0 | 2 | `uGUIPopPawnList::updateInit`, `uGUIPopPawnList::updateWait` |
| `PR_PULLDOWN` | 1 | 2 | `uGUIPopPawnList::moveEvent`, `uGUIPopPawnList::updateWait` |
| `PR_PULLDOWN_END` | 2 | 1 | `uGUIPopPawnList::updateWait` |
| `PR_STOP` | 3 | 1 | `uGUIPopPawnList::evCtrlCancel` |
| `PR_NUM` | 4 | 0 |  |

### `uGUIPopPawnList::PULLDOWN_ID`

In `uGUIPopPawnList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PULLDOWN_ID_PARTY` | 0 | 0 |  |
| `PULLDOWN_ID_QUEST_SUCCESS` | 1 | 0 |  |
| `PULLDOWN_ID_JOB_LVUP` | 2 | 0 |  |
| `PULLDOWN_ID_PLAYER_DEAD` | 3 | 0 |  |
| `PULLDOWN_ID_WAIT_LOBBY` | 4 | 0 |  |
| `PULLDOWN_ID_WAIT_STAGE` | 5 | 0 |  |
| `PULLDOWN_ID_BATTLE_END` | 6 | 0 |  |
| `PULLDOWN_NUM` | 7 | 4 | `uGUIPopPawnList::applySetting`, `uGUIPopPawnList::setupControls`, `uGUIPopPawnList::setupInstancesAndObjects` |

### `uGUIPopPawnList::GMD_INDEX`

In `uGUIPopPawnList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GMD_DEFAULT` | 0 | 0 |  |
| `GMD_PAWN_EMOTION_NAME` | 1 | 0 |  |

### `uGUIPopPawnList::CONTROL_ID`

In `uGUIPopPawnList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_V` | 0 | 1 | `uGUIPopPawnList::setupControls` |
| `CONTROL_BUTTON` | 1 | 1 | `uGUIPopPawnList::setupControls` |
| `CONTROL_NUM` | 2 | 0 |  |

### `uGUIPopPawnList::CONTROL_CATEGORY`

In `uGUIPopPawnList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 1 | `uGUIPopPawnList::setupControls` |

### `uGUIPopPawnList::POS_V`

In `uGUIPopPawnList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `POS_V_PULLDOWN_START` | 0 | 1 | `uGUIPopPawnList::setupControls` |
| `POS_V_PULLDOWN_END` | 6 | 0 |  |
| `POS_V_BUTTON` | 7 | 1 | `uGUIPopPawnList::setupControls` |
| `POS_V_NUM` | 8 | 1 | `uGUIPopPawnList::setupControls` |

### `uGUIPopPawnList::BUTTON_ID`

In `uGUIPopPawnList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_ID_DECIDE` | 0 | 1 | `uGUIPopPawnList::setupControls` |
| `BUTTON_ID_CANCEL` | 1 | 0 |  |
| `BUTTON_NUM` | 2 | 2 | `uGUIPopPawnList::setupControls`, `uGUIPopPawnList::setupInstancesAndObjects` |

### `uGUIPopPawnList::INPUTEVENT`

In `uGUIPopPawnList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_MOVE` | 66 | 0 |  |
| `INPUTEVENT_DECIDE` | 67 | 0 |  |

### `uGUIPopPawnPoint::PR`

In `uGUIPopPawnPoint.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_NONE` | 0 | 2 | `uGUIPopPawnPoint::adjustCursor`, `uGUIPopPawnPoint::uGUIPopPawnPoint` |
| `PR_INIT` | 1 | 2 | `uGUIPopPawnPoint::adjustCursor`, `uGUIPopPawnPoint::updateWait` |
| `PR_EDIT` | 2 | 5 | `uGUIPopPawnPoint::adjustCursor`, `uGUIPopPawnPoint::evCtrlNumBoxL`, `uGUIPopPawnPoint::evCtrlNumBoxR` |
| `PR_EDIT_JOB` | 3 | 3 | `uGUIPopPawnPoint::adjustCursor`, `uGUIPopPawnPoint::moveInput`, `uGUIPopPawnPoint::updateWait` |
| `PR_EDIT_JOBPOINT` | 4 | 2 | `uGUIPopPawnPoint::moveInput`, `uGUIPopPawnPoint::updateWait` |
| `PR_POINT_WAIT` | 5 | 0 |  |

### `uGUIPopPawnPoint::EBR_GUIDE_BIT`

In `uGUIPopPawnPoint.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EBR_INP_NUM` | 1 | 1 | `uGUIPopPawnPoint::adjustCursor` |
| `EBR_BIT_MAX` | 1 | 1 | `uGUIPopPawnPoint::uGUIPopPawnPoint` |

### `uGUIPopPawnPoint::BTN_TYPE`

In `uGUIPopPawnPoint.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OK_BTN` | 0 | 0 |  |
| `CANCEL_BTN` | 1 | 0 |  |
| `BTN_NUM` | 2 | 0 |  |

### `uGUIPopPawnPoint::INPUTEVENT`

In `uGUIPopPawnPoint.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_MOVE` | 66 | 0 |  |
| `INPUTEVENT_DECIDE` | 67 | 0 |  |
| `INPUTEVENT_START` | 68 | 0 |  |
| `INPUTEVENT_CANCEL` | 69 | 0 |  |
| `INPUTEVENT_CURSOR_V` | 70 | 0 |  |
| `INPUTEVENT_CURSOR_H` | 71 | 0 |  |
| `INPUTEVENT_NUMBOX_L` | 72 | 0 |  |
| `INPUTEVENT_NUMBOX_R` | 73 | 0 |  |
| `INPUTEVENT_MOUSE` | 74 | 0 |  |
<!-- feature:pawns-enums end -->
