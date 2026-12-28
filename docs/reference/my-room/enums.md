# My Room enums

Every enum the room's headers declare (`sMyRoom.h`, `uStageMyRoom.h`, `cFurniture.h`, `cFurnitureMenuFlow.h`, `uGUIMyRoom.h`, `rFurnitureItem.h`, `rMyRoomActParam.h`, `rNPCEmoMyRoom.h`, `rNPCMotMyRoom.h`, `rRoomWearParam.h`), with its enumerators and values as [DWARF](../glossary.md#dwarf) gives them, and the code that names each value; the GUI's unnamed enums are left out. An unnamed enum is shown under its class as `(unnamed)` ([My Room](../../explanation/features/my-room.md#types-and-categories)).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator, qualified anywhere or bare in its own class's unit; a [stub](../glossary.md#stub) names nothing, so the count is a floor.

Generated from the export's headers and rendered bodies; do not edit by hand.

<!-- feature:my-room-enums begin -->
### `sMyRoom::(unnamed)`

Declared in `sMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WEAR_NOTHING` | -1 | 0 |  |
| `WEAR_BATH` | 0 | 0 |  |
| `WEAR_SLEEP` | 1 | 0 |  |
| `DEFAULT_BATH_WEAR` | 0 | 0 |  |
| `DEFAULT_SLEEP_WEAR` | 1 | 0 |  |
| `CAMERA_ROOM_WEAR` | 128 | 0 |  |

### `uStageMyRoom::(unnamed)`

Declared in `uStageMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PATTERN_FOREST` | 0 | 0 |  |
| `PATTERN_COW` | 1 | 0 |  |
| `PATTERN_PIG` | 2 | 0 |  |
| `PATTERN_RABIT` | 3 | 0 |  |
| `PATTERN_GRIFFIN` | 4 | 0 |  |
| `PATTERN_NONE` | 5 | 1 | `uStageMyRoom::clearAnimal` |
| `PATTERN_NUM` | 6 | 0 |  |
| `NPCID_PARTNER` | 7100 | 0 |  |

### `uStageMyRoom::(unnamed)`

Declared in `uStageMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `R0_MOVE_INIT` | 0 | 0 |  |
| `R0_MOVE_MAIN` | 1 | 0 |  |
| `R0_MOVE_EXIT` | 2 | 0 |  |
| `R1_MOVE_INIT` | 0 | 0 |  |
| `R1_MOVE_GET_LIST` | 1 | 0 |  |
| `R1_MOVE_GET_REWARD` | 2 | 0 |  |
| `R1_MOVE_GET_HISTORY` | 3 | 0 |  |
| `R1_MOVE_GET_HISTORY2` | 4 | 0 |  |
| `R1_MOVE_WAIT` | 5 | 0 |  |
| `R1_MOVE_MAIN` | 6 | 0 |  |
| `R1_MOVE_WATCH` | 7 | 0 |  |
| `R1_MOVE_GET_AVAILABLE_LIST` | 8 | 0 |  |
| `R1_MOVE_GET_RELEASE_LIST` | 9 | 0 |  |
| `R1_MOVE_EXIT` | 10 | 0 |  |

### `uStageMyRoom::(unnamed)`

Declared in `uStageMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ANIMAL_TYPE_NUM` | 4 | 0 |  |

### `cFurniture::(unnamed)`

Declared in `cFurniture.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RESULT_NONE` | 0 | 6 | `cServerUIClientControl::move`, `sGUIExt::isExecuteClanQuestBoard`, `sGUIExt::isExecuteDelivery` |
| `RESULT_LIST_GET` | 1 | 0 |  |
| `RESULT_LIST_OK` | 2 | 0 |  |
| `RESULT_LIST_NG` | 3 | 0 |  |
| `RESULT_LAYOUT` | 4 | 0 |  |
| `RESULT_LAYOUT_OK` | 5 | 0 |  |
| `RESULT_LAYOUT_NG` | 6 | 0 |  |

### `cFurniture::(unnamed)`

Declared in `cFurniture.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `R0_INIT` | 0 | 0 |  |
| `R0_SETUP` | 1 | 0 |  |
| `R0_MAIN` | 2 | 0 |  |
| `R0_LAYOUT` | 3 | 0 |  |

### `cFurnitureMenuFlow::STATE_ID`

Declared in `cFurnitureMenuFlow.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STATE_ID_INVALID` | 0 | 3 | `cFurnitureMenuFlow::end`, `cFurnitureMenuFlow::isMove`, `cFurnitureMenuFlow::move` |
| `STATE_ID_MYROOM_LOAD` | 1 | 2 | `cFurnitureMenuFlow::move`, `cFurnitureMenuFlow::start` |
| `STATE_ID_MYROOM_INPUT` | 2 | 1 | `cFurnitureMenuFlow::move` |
| `STATE_ID_MYROOM_POPUP_LOAD` | 3 | 2 | `cFurnitureMenuFlow::move`, `cFurnitureMenuFlow::onListInputEventDecide` |
| `STATE_ID_MYROOM_POPUP_INPUT` | 4 | 2 | `cFurnitureMenuFlow::move`, `cFurnitureMenuFlow::moveStateMyRoomPopupLoad` |
| `STATE_ID_MYROOM_POPUP_CANCEL` | 5 | 2 | `cFurnitureMenuFlow::move`, `cFurnitureMenuFlow::onPopupListInputEventCancel` |
| `STATE_ID_MYROOM_POPUP_DECIDE` | 6 | 2 | `cFurnitureMenuFlow::move`, `cFurnitureMenuFlow::onPopupListInputEventDecide` |
| `STATE_ID_MYROOM_POPUP_WAIT` | 7 | 1 | `cFurnitureMenuFlow::move` |

### `uGUIMyRoomPopup::CONTROL_ID`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_ID_BASE` | 0 | 1 | `uGUIMyRoomPopup::setupControls` |
| `CONTROL_ID_LAYOUT` | 1 | 3 | `uGUIMyRoomPopup::evDecide`, `uGUIMyRoomPopup::setupControls`, `uGUIMyRoomPopup::updateFocus` |
| `CONTROL_ID_LIST` | 2 | 0 |  |
| `CONTROL_ID_BUTTON` | 3 | 3 | `uGUIMyRoomPopup::evDecide`, `uGUIMyRoomPopup::setupControls`, `uGUIMyRoomPopup::updateFocus` |

### `uGUIMyRoomPopup::LAYOUT_ID`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LAYOUT_ID_LIST` | 0 | 3 | `uGUIMyRoomPopup::evDecide`, `uGUIMyRoomPopup::setupControls`, `uGUIMyRoomPopup::updateFocus` |
| `LAYOUT_ID_BUTTON` | 1 | 3 | `uGUIMyRoomPopup::evDecide`, `uGUIMyRoomPopup::setupControls`, `uGUIMyRoomPopup::updateFocus` |
| `LAYOUT_NUM` | 2 | 1 | `uGUIMyRoomPopup::setupControls` |

### `uGUIMyRoomPopup::CONTROL_CATEGORY`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 2 | `uGUIMyRoomPopup::onMoveInput`, `uGUIMyRoomPopup::setupControls` |

### `uGUIMyRoomPopup::BUTTON_ID`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_ID_DECIDE` | 0 | 3 | `uGUIBase::evCtrlcReferenceUICheckListHListDecide`, `uGUIMyRoomPopup::evDecide`, `uGUIMyRoomPopup::setupControls` |
| `BUTTON_ID_CANCEL` | 1 | 2 | `uGUIBase::evCtrlcReferenceUICheckListHListDecide`, `uGUIMyRoomPopup::evDecide` |
| `BUTTON_NUM` | 2 | 1 | `uGUIMyRoomPopup::setupControls` |

### `uGUIMyRoomPopup::INPUTEVENT`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_DECIDE` | 66 | 3 | `uGUIMyRoom::evCtrlDecide`, `uGUIMyRoom::onMoveEvent`, `uGUIMyRoomPopup::onMoveEvent` |
| `INPUTEVENT_CANCEL` | 67 | 2 | `uGUIMyRoom::onMoveEvent`, `uGUIMyRoomPopup::onMoveEvent` |
| `INPUTEVENT_MOVE_LAYOUT` | 68 | 0 |  |
| `INPUTEVENT_MOVE_BUTTON` | 69 | 0 |  |
| `INPUTEVENT_SELECT_LIST_TOP` | 70 | 1 | `uGUIMyRoomPopup::onMoveEvent` |
| `INPUTEVENT_SELECT_LIST_BOTTOM` | 71 | 1 | `uGUIMyRoomPopup::onMoveEvent` |

### `uGUIMyRoomPopup::cList::cItem::MODE`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_CHECKBOX` | 0 | 3 | `uGUIMyRoomPopup::cList::cInfo::addMouseTouchList`, `uGUIMyRoomPopup::cList::cItem::onDecide`, `uGUIMyRoomPopup::cList::cItem::show` |
| `MODE_PULLDOWN` | 1 | 5 | `uGUIMyRoomPopup::cList::cInfo::addMouseTouchList`, `uGUIMyRoomPopup::cList::cItem::moveEvent`, `uGUIMyRoomPopup::cList::cItem::onDecide` |

### `uGUIMyRoom::CONTROL_ID`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_ID_BASE` | 0 | 1 | `uGUIMyRoomPopup::setupControls` |
| `CONTROL_ID_LIST` | 1 | 0 |  |

### `uGUIMyRoom::CONTROL_CATEGORY`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CONTROL_CATEGORY_DEFAULT` | 0 | 2 | `uGUIMyRoomPopup::onMoveInput`, `uGUIMyRoomPopup::setupControls` |

### `uGUIMyRoom::INPUTEVENT`

Declared in `uGUIMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INPUTEVENT_DECIDE` | 66 | 3 | `uGUIMyRoom::evCtrlDecide`, `uGUIMyRoom::onMoveEvent`, `uGUIMyRoomPopup::onMoveEvent` |
| `INPUTEVENT_CANCEL` | 67 | 2 | `uGUIMyRoom::onMoveEvent`, `uGUIMyRoomPopup::onMoveEvent` |

### `cFurnitureGroup::(unnamed)`

Declared in `rFurnitureItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 1 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cFurnitureItem::(unnamed)`

Declared in `rFurnitureItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 1 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cFurnitureLayout::(unnamed)`

Declared in `rFurnitureItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 1 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cMyRoomActParam::(unnamed)`

Declared in `rMyRoomActParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `COND_NOTHING` | 0 | 0 |  |
| `COND_NOT_FIRST` | 1 | 0 |  |

### `cMyRoomActParam::ResStatus`

Declared in `rMyRoomActParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 14 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `rNPCEmoMyRoom::(unnamed)`

Declared in `rNPCEmoMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BANK_EMO` | 6 | 0 |  |

### `rNPCMotMyRoom::(unnamed)`

Declared in `rNPCMotMyRoom.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BANK_CO` | 0 | 0 |  |
| `BANK_NPC_SP` | 5 | 0 |  |
| `BANK_NPC_CO` | 8 | 0 |  |
| `BANK_AREA` | 10 | 0 |  |
| `BANK_EMO` | 6 | 0 |  |

### `cRoomWearParam::(unnamed)`

Declared in `rRoomWearParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_PL_ROOM` | 0 | 0 |  |
| `TYPE_PAWN_ROOM` | 1 | 0 |  |
| `TYPE_PAWN_BATH` | 2 | 0 |  |
| `TYPE_PAWN_SLEEP` | 3 | 0 |  |

### `cRoomWearParam::ResStatus`

Declared in `rRoomWearParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 1 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |
<!-- feature:my-room-enums end -->
