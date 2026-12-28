# Event and scenario enums

Every enum the event and scenario headers declare (`sEventManager.h`, `cScenario.h`, `cScenarioElement.h`, `rEventParam.h`, `uGUIEventSkip.h`, `rPrologueHmStatus.h`, [`XFramework/rScheduler.h`](/recompilation/src/XFramework/rScheduler.h)), with its enumerators and values as [DWARF](../glossary.md#dwarf) gives them, and the code that names each value. An unnamed enum is shown under its class as `(unnamed)`. The meanings are in the names; [Events, cutscenes and the scenario](../../explanation/features/events.md#types-and-categories) says where the files carry each.

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator, qualified anywhere or bare in its own class's unit. A [stub](../glossary.md#stub) names nothing, and a value the code compares by number is not counted, so the count is a floor.

Generated from the export's headers and rendered bodies; do not edit by hand.

<!-- feature:events-enums begin -->
### `sEventManager::SYNC_FLAG`

Declared in `sEventManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SYNC_FLAG_READY` | 0 | 1 | `sEventManager::isSyncReadyEventAll` |
| `SYNC_FLAG_CANCEL` | 1 | 1 | `sEventManager::checkCancelButton` |
| `SYNC_FLAG_FINISH` | 2 | 2 | `sEventManager::isSyncEventAll`, `sEventManager::isSyncFinishEventAll` |

### `sEventManager::(unnamed)`

Declared in `sEventManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `R0_IDLE` | 0 | 1 | `sEventManager::reqPlay` |
| `R0_INIT` | 1 | 1 | `sEventManager::reqPlay` |
| `R0_SYNC` | 2 | 0 |  |
| `R0_PLAY` | 3 | 0 |  |
| `R0_CANCEL` | 4 | 1 | `sEventManager::move_r0_play` |
| `R0_FINAL` | 5 | 1 | `sEventManager::move_r0_play` |
| `R0_INIT_FSM` | 6 | 1 | `sEventManager::reqPlay` |
| `R0_PLAY_FSM` | 7 | 0 |  |
| `R0_JUMP` | 8 | 0 |  |
| `R0_WAIT_JUMP_STAGE` | 9 | 0 |  |

### `sEventManager::(unnamed)`

Declared in `sEventManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RNOSKIP_EXEC` | 0 | 1 | `uGUIEventSkip::updateEventMode` |
| `RNOSKIP_DIALOG` | 1 | 0 |  |
| `RNOSKIP_PMSKIP` | 2 | 1 | `uGUIEventSkip::updateEventMode` |
| `RNOSKIP_SKIP` | 3 | 0 |  |

### `sEventManager::(unnamed)`

Declared in `sEventManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SDL_FSM_SUB_NUM` | 3 | 2 | `sEventManager::loadResourceFSM`, `sEventManager::sEventManager` |
| `EFC_FSM_NUM` | 2 | 0 |  |
| `FSM_EFC_TYPE_COMMON` | 0 | 0 |  |
| `FSM_EFC_TYPE_EVENT` | 1 | 0 |  |
| `FSM_EFC_TYPE_OM` | 2 | 0 |  |
| `FSM_EFC_TYPE_EVENT2` | 3 | 0 |  |

### `SCENARIO_ACTION_RETURN`

Declared in `cScenario.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SCENARIO_ACTION_RETURN_CONTINUE` | 0 | 0 |  |
| `SCENARIO_ACTION_RETURN_SLEEP` | 1 | 0 |  |
| `SCENARIO_ACTION_RETURN_FINISH` | 2 | 0 |  |

### `SCENARIO_BOOT_ENUM`

Declared in `cScenario.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SCENARIO_BOOT_NO_AREA` | 0 | 0 |  |
| `SCENARIO_BOOT_LATER` | 1 | 0 |  |
| `SCENARIO_BOOT_DURING` | 2 | 0 |  |
| `SCENARIO_BOOT_ONCE` | 3 | 0 |  |
| `SCENARIO_BOOT_TRIGGER` | 4 | 0 |  |
| `SCENARIO_BOOT_BTN` | 5 | 0 |  |
| `SCENARIO_BOOT_BTN_ONCE` | 6 | 0 |  |
| `SCENARIO_BOOT_MAX` | 7 | 0 |  |

### `SCENARIO_PRIO_ENUM`

Declared in `cScenario.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SCENARIO_PRIO_00_MAX` | 0 | 0 |  |
| `SCENARIO_PRIO_01` | 1 | 0 |  |
| `SCENARIO_PRIO_02` | 2 | 0 |  |
| `SCENARIO_PRIO_03` | 3 | 0 |  |
| `SCENARIO_PRIO_04_DEF` | 4 | 1 | `cScenario::MyDTI::newInstance` |
| `SCENARIO_PRIO_05` | 5 | 0 |  |
| `SCENARIO_PRIO_06` | 6 | 0 |  |
| `SCENARIO_PRIO_07` | 7 | 0 |  |
| `SCENARIO_PRIO_08_MIN` | 8 | 0 |  |
| `SCENARIO_PRIO_NUM` | 9 | 0 |  |

### `SCENARIO_TASK_ENUM`

Declared in `cScenario.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SCENARIO_TASK_SCE` | 0 | 0 |  |
| `SCENARIO_TASK_DOOR` | 1 | 0 |  |
| `SCENARIO_TASK_FSM` | 2 | 0 |  |
| `SCENARIO_TASK_CUSTOM` | 3 | 0 |  |
| `SCENARIO_TASK_MAX` | 4 | 0 |  |
| `SCENARIO_TASK_ERROR` | 5 | 0 |  |

### `cScenario::SYS_STATUS_FLAG`

Declared in `cScenario.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SYS_STATUS_SET_AREA` | 1 | 1 | `cScenario::releaseArea` |
| `SYS_STATUS_FINISHED` | 4 | 1 | `cScenario::reqActionEnd` |
| `SYS_STATUS_SET_ACTBTN` | 8 | 0 |  |

### `cScenarioArg_BootFSM::(unnamed)`

Declared in `cScenarioElement.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TCH_INVESTIGATE` | 0 | 0 |  |

### `cEventParam::EVENT_TYPE`

Declared in `rEventParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_CUTIN` | 0 | 0 |  |
| `TYPE_MOVIE` | 1 | 1 | `sEventManager::reqPlay` |
| `TYPE_FSM` | 2 | 1 | `sGUIExt::createTelopFSM` |

### `cEventParam::LIGHT_CTRL_TYPE`

Declared in `rEventParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LIGHT_CTRL_NONE` | 0 | 0 |  |
| `LIGHT_CTRL_ALL` | 1 | 0 |  |
| `LIGHT_CTRL_NO_NIGHT` | 2 | 0 |  |
| `LIGHT_CTRL_ONLY_NIGHT` | 3 | 0 |  |

### `cEventParam::OM_CTRL_TYPE`

Declared in `rEventParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OM_CTRL_NORMAL` | 0 | 0 |  |
| `OM_CTRL_NO_DISP` | 1 | 0 |  |
| `OM_CTRL_NO_SET` | 2 | 0 |  |
| `OM_CTRL_UPDATE` | 3 | 1 | `sOmManager::startCutscene` |
| `OM_CTRL_ARC_LOAD` | 4 | 1 | `sOmManager::startCutscene` |

### `cEventParam::EVENT_FLAG`

Declared in `rEventParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_NONE` | 0 | 0 |  |
| `FLAG_LIGHT1` | 1 | 1 | `sEventManager::loadResource` |
| `FLAG_DUMMY` | 2 | 0 |  |
| `FLAG_NO_FSM_SDL` | 4 | 1 | `sEventManager::loadResourceFSM` |
| `FLAG_NO_PARTY` | 8 | 1 | `sEventManager::isSyncEventAll` |
| `FLAG_CHG_SUB_MIXER` | 16 | 0 |  |
| `FLAG_ON_STG_BGM` | 32 | 0 |  |
| `FLAG_ON_BTL_BGM` | 64 | 0 |  |

### `uGUIEventSkip::SKIP_MODE`

Declared in `uGUIEventSkip.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EVENT_SKIP_MODE` | 0 | 5 | `cOpeningMovie::initMovie`, `sEventManager::move_r0_init_fsm`, `sEventManager::move_r0_sync` |
| `GENERAL_SKIP_MODE` | 1 | 2 | `uGUIEventSkip::setup`, `uGUIEventSkip::updateWait` |
| `SKIP_MODE_NUM` | 2 | 0 |  |

### `cPrologueHmStatus::(unnamed)`

Declared in `rPrologueHmStatus.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 0 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `rScheduler::TRACK::TYPE`

Declared in `rScheduler.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_UNKNOWN` | 0 | 0 |  |
| `TYPE_ROOT` | 1 | 1 | `rScheduler::load` |
| `TYPE_UNIT` | 2 | 4 | `rScheduler::load`, `uMetaSet::deleteNoUnitObject`, `uScheduler::deleteTrackWork` |
| `TYPE_SYSTEM` | 3 | 1 | `rScheduler::load` |
| `TYPE_SCHEDULER` | 4 | 0 |  |
| `TYPE_OBJECT` | 5 | 1 | `rScheduler::load` |
| `TYPE_INT` | 6 | 3 | `cDDMaterialCtrl::cShaderDataAnimation::setCommonState`, `rScheduler::load`, `sApp::addIntItem` |
| `TYPE_INT64` | 7 | 1 | `rScheduler::load` |
| `TYPE_VECTOR` | 8 | 2 | `cDDMaterialCtrl::cShaderDataAnimation::setCommonState`, `rScheduler::load` |
| `TYPE_FLOAT` | 9 | 3 | `cDDMaterialCtrl::cShaderDataAnimation::setCommonState`, `rScheduler::load`, `sApp::addFloatItem` |
| `TYPE_FLOAT64` | 10 | 1 | `rScheduler::load` |
| `TYPE_BOOL` | 11 | 99 | `MtCollisionUtil::MtArrayEx::createProperty`, `MtSerializer::readDynamicProperty`, `MtSerializer::writeClass` |
| `TYPE_REF` | 12 | 1 | `rScheduler::load` |
| `TYPE_RESOURCE` | 13 | 1 | `rScheduler::load` |
| `TYPE_STRING` | 14 | 32 | `MtCollisionUtil::MtArrayEx::createProperty`, `MtCollisionUtil::MtDtiObject::createProperty`, `MtCollisionUtil::MtFuncBase::createProperty` |
| `TYPE_EVENT` | 15 | 5 | `cFSMTaskCtrl::addFSMTaskCamEvFromName`, `cFSMTaskCtrl::addFSMTaskEventFromName`, `cGUIObjText::executeMTag` |
| `TYPE_MATRIX` | 16 | 9 | `MtSerializer::readDynamicProperty`, `MtSerializer::writeClass`, `cGeomConvexHull::createProperty` |

### `rScheduler::KEY::MODE`

Declared in `rScheduler.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_CONSTANT` | 0 | 0 |  |
| `MODE_OFFSET` | 1 | 0 |  |
| `MODE_TRIGGER` | 2 | 0 |  |
| `MODE_LINEAR` | 3 | 0 |  |
| `MODE_OFFSET_F` | 4 | 0 |  |
| `MODE_HERMITE` | 5 | 0 |  |
<!-- feature:events-enums end -->
