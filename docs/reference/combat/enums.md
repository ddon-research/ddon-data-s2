# Combat enums

The named enums of damage, status conditions, catches, body regions and the player's death (`nObjCondition`, `nCatch`, `nRegionStatus`, `cpHpDamageCtrl`, `cpOcdCtrl`, `cOcdBase`, `cPlDeadFlow` and the others), with their enumerators and values as [DWARF](../glossary.md#dwarf) gives them, and the code that names each value ([Combat](../../explanation/features/combat.md#types-and-categories)).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator after `::`. A [stub](../glossary.md#stub) names nothing, and a value the code compares by number is not counted, so the count is a floor of the code that branches on the value. Two enumerators share a value where DWARF says so.
### `cOcdBase::OCD_CURE_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OCD_CURE_WAIT` | 0 | 0 |  |
| `OCD_CURE_MOVE` | 1 | 0 |  |
| `OCD_CURE_NONE` | 2 | 0 |  |

### `cOcdDamageInfo::ELEMENT_FINAL_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FINAL_ELEMENT_NONE` | 0 | 0 |  |
| `FINAL_ELEMENT_WEP` | 1 | 0 |  |
| `FINAL_ELEMENT_ENCHANT` | 2 | 0 |  |
| `FINAL_ELEMENT_ATTACK_PATAM` | 3 | 0 |  |

### `cOcdIrAdj::RES_STATUS`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 1 | 8 | `ddon_derived::put`, `rActorLight::loadData`, `rEmEffectTable::loadData` |

### `cOcdIrAdjPL::RES_STATUS`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 1 | 8 | `ddon_derived::put`, `rActorLight::loadData`, `rEmEffectTable::loadData` |

### `cPlDeadFlow::FlowState`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STATE_ALIVE` | 0 | 0 |  |
| `STATE_INJURED` | 1 | 0 |  |
| `STATE_LOST` | 2 | 0 |  |
| `STATE_GAMEOVER` | 3 | 0 |  |

### `cpCorePointCtrl::SLAVE_MSG_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_INVALID` | 0 | 0 |  |
| `MODE_NONE` | 1 | 1 | `uEditSaveLoadFlow::uEditSaveLoadFlow` |
| `MODE_REQUEST` | 2 | 0 |  |

### `cpHpDamageCtrl::ATDF_CALC_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ATDM_CALC_NORMAL` | 0 | 0 |  |
| `ATDM_CALC_PL_SP_AT` | 1 | 0 |  |
| `ATDM_CALC_PL_SP_DF` | 2 | 0 |  |

### `cpHpDamageCtrl::RESPAWN_OPTION`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RESPAWN_OPTION_ABILITY_59` | 1 | 0 |  |

### `cpHpDamageCtrl::RESTRAINT_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RESTRAINT_SHRINK` | 0 | 0 |  |
| `RESTRAINT_BLOW` | 1 | 0 |  |
| `RESTRAINT_TYPE_NUM` | 2 | 0 |  |

### `cpOcdCtrl::OCD_EFFECT_CATEGORY`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EFFECT_CATEGORY_INVALID` | 0 | 0 |  |
| `EFFECT_CATEGORY_INIT` | 1 | 0 |  |
| `EFFECT_CATEGORY_REST` | 1 | 0 |  |
| `EFFECT_CATEGORY_BOTTOM` | 2 | 0 |  |
| `EFFECT_CATEGORY_D` | 2 | 0 |  |
| `EFFECT_CATEGORY_C` | 3 | 0 |  |
| `EFFECT_CATEGORY_B` | 4 | 0 |  |
| `EFFECT_CATEGORY_A` | 5 | 0 |  |
| `EFFECT_CATEGORY_NUM` | 6 | 0 |  |

### `nCatch::BEARDOWN_EFFECTIVE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BEARDOWN_EFFECTIVE_NORMAL` | 0 | 0 |  |
| `BEARDOWN_EFFECTIVE_GOOD` | 1 | 0 |  |
| `BEARDOWN_EFFECTIVE_BAD` | 2 | 0 |  |
| `BEARDOWN_EFFECTIVE_NOTHING` | 3 | 1 | `cpCatchCtrl::getBeardownEffective` |
| `BEARDOWN_EFFECTIVE_MAX` | 3 | 0 |  |

### `nCatch::CATCH_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CATCH_TYPE_NOTHING` | 0 | 2 | `cpHpDamageCtrl::makeDamageAdj`, `uDDOModel::getCatchType` |
| `CATCH_TYPE_HUMAN_BEARDOWN` | 1 | 0 |  |
| `CATCH_TYPE_CYCLOPS` | 2 | 0 |  |
| `CATCH_TYPE_OGRE` | 3 | 0 |  |
| `CATCH_TYPE_BRING_OM` | 4 | 0 |  |
| `CATCH_TYPE_GOLEM` | 5 | 0 |  |
| `CATCH_TYPE_UNDEAD` | 6 | 0 |  |
| `CATCH_TYPE_HARPY` | 7 | 0 |  |
| `CATCH_TYPE_ORC` | 8 | 0 |  |
| `CATCH_TYPE_SKELTON` | 9 | 0 |  |
| `CATCH_TYPE_BIND_ANCHOR` | 10 | 0 |  |
| `CATCH_TYPE_SYMBOL_DRAGON` | 11 | 0 |  |
| `CATCH_TYPE_GOLD_DRAGON` | 12 | 0 |  |
| `CATCH_TYPE_CHIMERA` | 13 | 0 |  |
| `CATCH_TYPE_CLIMB_ENEMY` | 14 | 0 |  |
| `CATCH_TYPE_GARGOYLE` | 15 | 0 |  |
| `CATCH_TYPE_ELIMINATOR` | 16 | 0 |  |
| `CATCH_TYPE_JOB03_CS14` | 17 | 0 |  |
| `CATCH_TYPE_02_00_BOSS` | 18 | 0 |  |
| `CATCH_TYPE_MEDUSA` | 19 | 0 |  |
| `CATCH_TYPE_ALLIGATOR_SAURIAN` | 20 | 0 |  |
| `CATCH_TYPE_BLACK_KNIGHT` | 21 | 0 |  |
| `CATCH_TYPE_NUM` | 22 | 0 |  |

### `nCatch::ESCAPE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ESCAPE_TYPE_NOTHING` | 0 | 0 |  |
| `ESCAPE_TYPE_ESCAPE` | 1 | 0 |  |
| `ESCAPE_TYPE_CANCEL` | 2 | 0 |  |
| `ESCAPE_TYPE_ERASE` | 3 | 0 |  |

### `nCatch::RELEASE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RELEASE_TYPE_NOTHING` | 0 | 0 |  |
| `RELEASE_TYPE_CANCEL` | 1 | 0 |  |
| `RELEASE_TYPE_TGT_DEAD` | 2 | 0 |  |

### `nObjCondition::IMMUNE_BOOST_LV`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `IMMUNE_BOOST_LV_0` | 0 | 0 |  |
| `IMMUNE_BOOST_LV_1` | 1 | 0 |  |
| `IMMUNE_BOOST_LV_2` | 2 | 0 |  |
| `IMMUNE_BOOST_LV_3` | 3 | 0 |  |
| `IMMUNE_BOOST_LV_4` | 4 | 0 |  |
| `IMMUNE_BOOST_LV_5` | 5 | 0 |  |
| `IMMUNE_BOOST_LV_6` | 6 | 0 |  |
| `IMMUNE_BOOST_LV_7` | 7 | 0 |  |
| `IMMUNE_BOOST_LV_MAX` | 7 | 0 |  |
| `IMMUNE_BOOST_LV_NUM` | 8 | 0 |  |
| `IMMUNE_BOOST_LV_INVALID` | 9 | 4 | `cOcdBase::applyCustomRequest`, `cOcdCustomReqInfo::cOcdCustomReqInfo`, `cOcdCustomReqInfo::clear` |

### `nObjCondition::OCD_BAD_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OCD_BAD_TYPE_INIT` | 4097 | 0 |  |
| `OCD_BAD_POISON` | 4097 | 0 |  |
| `OCD_BAD_SLOW` | 4098 | 0 |  |
| `OCD_BAD_SLEEP` | 4099 | 0 |  |
| `OCD_BAD_FAINT` | 4100 | 0 |  |
| `OCD_BAD_WET` | 4101 | 0 |  |
| `OCD_BAD_OIL` | 4102 | 0 |  |
| `OCD_BAD_SEAL` | 4103 | 0 |  |
| `OCD_BAD_CURSE` | 4104 | 0 |  |
| `OCD_BAD_SOFT_BODY` | 4105 | 0 |  |
| `OCD_BAD_STONE` | 4106 | 0 |  |
| `OCD_BAD_GOLD` | 4107 | 0 |  |
| `OCD_BAD_SPREAD` | 4108 | 0 |  |
| `OCD_BAD_FREEZE` | 4109 | 0 |  |
| `OCD_BAD_ELECTRIC` | 4110 | 0 |  |
| `OCD_BAD_HOLY_ABSORP` | 4111 | 0 |  |
| `OCD_BAD_BLIND` | 4112 | 0 |  |
| `OCD_BAD_FIRE_DEF` | 4113 | 0 |  |
| `OCD_BAD_ICE_DEF` | 4114 | 0 |  |
| `OCD_BAD_ELECTRIC_DEF` | 4115 | 0 |  |
| `OCD_BAD_HOLY_DEF` | 4116 | 0 |  |
| `OCD_BAD_DARK_DEF` | 4117 | 0 |  |
| `OCD_BAD_PHYS_ATK` | 4118 | 0 |  |
| `OCD_BAD_PHYS_DEF` | 4119 | 0 |  |
| `OCD_BAD_MGC_ATK` | 4120 | 0 |  |
| `OCD_BAD_MGC_DEF` | 4121 | 0 |  |
| `OCD_BAD_SLEEP_CHANCE_TIME` | 4122 | 0 |  |
| `OCD_BAD_EROSION_LV1` | 4123 | 0 |  |
| `OCD_BAD_EROSION_LV2` | 4124 | 0 |  |
| `OCD_BAD_EROSION_LV3` | 4125 | 0 |  |
| `OCD_BAD_EROSION_LVMAX` | 4126 | 0 |  |
| `OCD_BAD_ITEM_SEAL` | 4127 | 0 |  |
| `OCD_BAD_TYPE_END` | 4128 | 0 |  |

### `nObjCondition::OCD_IMMUNE_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OCD_IMMUNE_MODE_NORMAL` | 0 | 1 | `cOcdBase::setup` |
| `OCD_IMMUNE_MODE_BOOST` | 1 | 2 | `cOcdBase::applyCustomRequest`, `cOcdBase::setup` |

### `nObjCondition::OCD_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OCD_MODE_NONE` | 0 | 0 |  |
| `OCD_MODE_ACTIVE` | 1 | 1 | `cOcdInfo::isActive` |
| `OCD_MODE_NUM` | 2 | 0 |  |

### `nObjCondition::OCD_MODE_REQ_RESULT`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OCD_RESULT_NONE` | 0 | 1 | `cOcdInfo::turnOffReqResult` |
| `OCD_RESULT_INIT` | 1 | 0 |  |
| `OCD_RESULT_INIT_AND_ACTION` | 2 | 0 |  |
| `OCD_RESULT_INIT_FAILED` | 3 | 0 |  |
| `OCD_RESULT_END` | 4 | 0 |  |
| `OCD_RESULT_END_AND_ACTION` | 5 | 0 |  |
| `OCD_RESULT_MULTI` | 6 | 0 |  |
| `OCD_RESULT_TIME_END` | 7 | 0 |  |
| `OCD_RESULT_TIME_END_AND_ACTION` | 8 | 0 |  |

### `nObjCondition::OCD_REASON`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OCD_REASON_NONE` | 0 | 9 | `cOcdCache::cOcdCache`, `cOcdCache::clear`, `cOcdCache::update` |
| `OCD_REASON_HIT` | 1 | 1 | `cpOcdCtrl::callbackDamageAfter_apply` |
| `OCD_REASON_SCROLL` | 2 | 0 |  |
| `OCD_REASON_NUM` | 3 | 0 |  |

### `nObjCondition::OCD_REQ_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OCD_REQ_NONE` | 0 | 1 | `cOcdInfo::turnOffChengeRequest` |
| `OCD_REQ_INIT` | 1 | 2 | `cOcdInfo::reqChangeOcdMode`, `cpOcdCtrl::isOcdAlreadyRequest` |
| `OCD_REQ_END` | 2 | 1 | `cpOcdCtrl::reqOcdCure` |
| `OCD_REQ_MULTI` | 3 | 0 |  |
| `OCD_REQ_TIME_END` | 4 | 0 |  |

### `nObjCondition::OCD_SYSTEM_FLAG`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SYSTEM_FLAG_SE_OFF` | 1 | 0 |  |
| `SYSTEM_FLAG_EFF_OFF` | 2 | 2 | `cOcdBase::callOcdEffectFinal`, `cOcdBase::move` |
| `SYSTEM_FLAG_UI_OFF` | 4 | 0 |  |
| `SYSTEM_FLAG_CYCLE_EFF_OFF` | 8 | 0 |  |

### `nRegionStatus::CORE_POINT_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CORE_POINT_NONE` | 0 | 0 |  |
| `CORE_POINT_TYPE_CORE_POINT` | 1 | 1 | `uEnemy::applyOcdAdjEm` |
| `CORE_POINT_TYPE_EROSION_MASK_INIT` | 2 | 0 |  |
| `CORE_POINT_TYPE_EROSION_MASK_1` | 2 | 0 |  |
| `CORE_POINT_TYPE_EROSION_MASK_2` | 3 | 0 |  |
| `CORE_POINT_TYPE_EROSION_MASK_3` | 4 | 0 |  |
| `CORE_POINT_TYPE_EROSION_MASK_4` | 5 | 0 |  |
| `CORE_POINT_TYPE_EROSION_MASK_END` | 5 | 0 |  |
| `CORE_POINT_TYPE_EROSION_TENTACLE_INIT` | 6 | 0 |  |
| `CORE_POINT_TYPE_EROSION_TENTACLE_1` | 6 | 0 |  |
| `CORE_POINT_TYPE_EROSION_TENTACLE_2` | 7 | 0 |  |
| `CORE_POINT_TYPE_EROSION_TENTACLE_3` | 8 | 0 |  |
| `CORE_POINT_TYPE_EROSION_TENTACLE_4` | 9 | 0 |  |
| `CORE_POINT_TYPE_EROSION_TENTACLE_END` | 9 | 0 |  |
| `CORE_POINT_TYPE_NUM` | 10 | 0 |  |
| `CORE_POINT_TYPE_ALL` | 11 | 1 | `cpCorePointCtrl::isCorePointActive` |
| `CORE_POINT_TYPE_EROSION_ALL` | 12 | 1 | `cpCorePointCtrl::isCorePointActive` |
| `CORE_POINT_TYPE_EROSION_TENTACLE_ALL` | 13 | 1 | `cpCorePointCtrl::isCorePointActive` |

### `nRegionStatus::ENDURANCE_CURE_RATE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ENDURANCE_CURE_RATE_NONE` | 0 | 0 |  |
| `ENDURANCE_CURE_RATE_RAGE` | 1 | 1 | `cpEmParamCtrl::update` |
| `ENDURANCE_CURE_RATE_ELECT` | 2 | 0 |  |
| `ENDURANCE_CURE_RATE_TYPE_NUM` | 3 | 0 |  |

### `nRegionStatus::HIT_STOP_DEFFENCE_ATTR`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `HIT_STOP_DEFFECE_ATTR_NORMAL` | 0 | 0 |  |
| `HIT_STOP_DEFFECE_ATTR_HIT_STOP_NONE` | 1 | 0 |  |
| `HIT_STOP_DEFFECE_ATTR_HIT_SLOW_NONE` | 2 | 0 |  |
| `HIT_STOP_DEFFECE_ATTR_HIT_STOP_SLOW_NONE` | 3 | 0 |  |
| `HIT_STOP_DEFENCE_ATTR_NUM` | 4 | 0 |  |

### `nRegionStatus::PARENT_REGION_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PARENT_HP` | 0 | 0 |  |
| `PARENT_SHRINK_BLOW` | 1 | 0 |  |
| `PARENT_TYPE_NUM` | 2 | 0 |  |

### `nRegionStatus::P_REGION_CATEGORY`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `P_REGION_CATEGORY_NORMAL` | 0 | 1 | `cParentRegionStatus::cParentRegionStatus` |
| `P_REGION_CATEGORY_EROSION_INIT` | 1 | 0 |  |
| `P_REGION_CATEGORY_EROSION_1` | 1 | 0 |  |
| `P_REGION_CATEGORY_EROSION_2` | 2 | 0 |  |
| `P_REGION_CATEGORY_EROSION_3` | 3 | 0 |  |
| `P_REGION_CATEGORY_EROSION_4` | 4 | 0 |  |
| `P_REGION_CATEGORY_EROSION_END` | 4 | 0 |  |
| `P_REGION_CATEGORY_NUM` | 5 | 0 |  |
| `P_REGION_CATEGORY_EROSION_NUM` | 4 | 0 |  |

### `nRegionStatus::P_REGION_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `P_REGION_MAIN` | 0 | 0 |  |
| `P_REGION_INIT` | 1 | 0 |  |
| `P_REGION_1` | 1 | 0 |  |
| `P_REGION_2` | 2 | 0 |  |
| `P_REGION_3` | 3 | 0 |  |
| `P_REGION_4` | 4 | 0 |  |
| `P_REGION_5` | 5 | 0 |  |
| `P_REGION_6` | 6 | 0 |  |
| `P_REGION_7` | 7 | 0 |  |
| `P_REGION_8` | 8 | 0 |  |
| `P_REGION_MAX` | 9 | 0 |  |
| `P_REGION_NUM` | 10 | 0 |  |
| `P_REGION_INVALID` | 11 | 3 | `cErosionRegion::cErosionRegion`, `cpHpDamageCtrl::regionErosionRegenerateCateInit`, `cpHpDamageCtrl::regionErosionRegeneratePriority` |

### `nRegionStatus::REGION_C_CHANGE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REGION_C_CHANGE_TYPE_SETUP` | 0 | 0 |  |
| `REGION_C_CHANGE_TYPE_SCRIPT` | 1 | 0 |  |
| `REGION_C_CHANGE_TYPE_PROG` | 2 | 0 |  |
| `REGION_C_CHANGE_TYPE_RECEIVE` | 3 | 0 |  |

### `nRegionStatus::REGION_C_STATUS_PRIO`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REGION_C_STATUS_PRIO_NONE` | 1 | 0 |  |
| `REGION_C_STATUS_PRIO_SETUP` | 1 | 0 |  |
| `REGION_C_STATUS_PRIO_SCRIPT` | 1000 | 0 |  |
| `REGION_C_STATUS_PRIO_NORMAL` | 500 | 0 |  |
| `REGION_C_STATUS_PRIO_RAGE` | 800 | 0 |  |
| `REGION_C_STATUS_PRIO_SHAKED` | 801 | 0 |  |
| `REGION_C_STATUS_PRIO_CHANCE_DOWN` | 802 | 0 |  |
| `REGION_C_STATUS_PRIO_OCD` | 600 | 0 |  |
| `REGION_C_STATUS_PRIO_ORIGINAL1` | 901 | 0 |  |
| `REGION_C_STATUS_PRIO_ORIGINAL2` | 900 | 0 |  |
| `REGION_C_STATUS_PRIO_INVALID` | 0 | 0 |  |

### `nRegionStatus::REGION_C_STATUS_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REGION_C_STATUS_NONE` | 0 | 1 | `cpRegionStatusCtrl::cpRegionStatusCtrl` |
| `REGION_C_STATUS_SETUP` | 1 | 0 |  |
| `REGION_C_STATUS_SCRIPT` | 2 | 0 |  |
| `REGION_C_STATUS_PROG_INIT` | 3 | 0 |  |
| `REGION_C_STATUS_NORMAL` | 3 | 0 |  |
| `REGION_C_STATUS_RAGE` | 4 | 0 |  |
| `REGION_C_STATUS_SHAKED` | 5 | 0 |  |
| `REGION_C_STATUS_CHANCE_DOWN` | 6 | 0 |  |
| `REGION_C_STATUS_EM_ORIGINAL_01` | 7 | 0 |  |
| `REGION_C_STATUS_EM_ORIGINAL_02` | 8 | 0 |  |
| `REGION_C_STATUS_END` | 9 | 0 |  |
| `REGION_C_STATUS_TYPE_NUM` | 9 | 0 |  |
| `REGION_C_STATUS_INVALID` | 10 | 0 |  |

### `nRegionStatus::REGION_REGENERATE_PRIORITY`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REGION_REGENERATE_PRIORITY_HIGH_HIGH` | 100 | 0 |  |
| `REGION_REGENERATE_PRIORITY_HIGH` | 75 | 0 |  |
| `REGION_REGENERATE_PRIORITY_MIDLE` | 50 | 0 |  |
| `REGION_REGENERATE_PRIORITY_LOW` | 25 | 1 | `cParentRegionStatus::cParentRegionStatus` |
| `REGION_REGENERATE_PRIORITY_LOW_LOW` | 10 | 1 | `cpHpDamageCtrl::getRegenerateProprity` |
| `REGION_REGENERATE_PRIORITY_MAX` | 100 | 0 |  |
| `REGION_REGENERATE_PRIORITY_MIN` | 10 | 0 |  |

### `nRegionStatus::RESION_SURFACE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SURFACE_INIT` | 0 | 0 |  |
| `SURFACE_LIQUID` | 0 | 0 |  |
| `SURFACE_MEAT` | 1 | 0 |  |
| `SURFACE_BONE` | 2 | 0 |  |
| `SURFACE_WOOD` | 3 | 0 |  |
| `SURFACE_STONE` | 4 | 0 |  |
| `SURFACE_IRON` | 5 | 0 |  |
| `SURFACE_SMOKE` | 6 | 0 |  |
| `SURFACE_GOLD` | 7 | 0 |  |
| `SURFACE_WEEK1` | 8 | 0 |  |
| `SURFACE_WEEK2` | 9 | 0 |  |
| `SURFACE_ICE` | 10 | 0 |  |
| `SURFACE_EROSION` | 11 | 0 |  |
| `SURFACE_NUM` | 12 | 0 |  |

### `sObjCondition::OCD_COMMON_PATAM_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OCD_COMMON_EM` | 0 | 0 |  |
| `OCD_COMMON_BIG_EM` | 1 | 0 |  |
| `OCD_COMMON_HMEM` | 2 | 0 |  |
| `OCD_COMMON_PL_PAWN` | 3 | 0 |  |
| `OCD_COMMON_TYPE_NUM` | 4 | 0 |  |

### `uGUIDamage::stInstInfo::STEP`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STEP_INVALID` | 0 | 0 |  |
| `STEP_FADEIN` | 1 | 0 |  |
| `STEP_DISP` | 2 | 0 |  |
| `STEP_FADEOUT` | 3 | 0 |  |
