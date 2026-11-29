# World and weather enums

The named enums of the [stage](../glossary.md#stage), travel, marker and weather classes, with their enumerators and values as [DWARF](../glossary.md#dwarf) gives them (the export's headers under [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/)), and the code that names each value. The meanings are in the names; the explanation is [Stages, travel and the area master](../../explanation/features/world.md) and [Weather and time](../../explanation/features/weather.md).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator. A [stub](../glossary.md#stub) names nothing, and most of this code compares by number (`rStageList::isLobby` tests `mType == 1`, `isField` `mType == 2`), so the count is a floor.

The stage list's own type (`rStageList::Info::mType`: 0 none, 1 [lobby](../glossary.md#lobby), 2 field, 3 safe area, 4 dungeon) has no enum in DWARF; its names are [ddon-extractor](../glossary.md#ddon-extractor)'s ([stages](stages.md)). `sAreaExt::STAGE_TYPE` below is another type, the stage's variant (normal, darkness, [extension](../glossary.md#extension)).

### `eJumpType` (sAreaExt)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `JUMP_TYPE_RELOAD_CODE` | 0 | 0 |  |
| `JUMP_TYPE_RELOAD_MENU` | 1 | 0 |  |
| `JUMP_TYPE_CODE` | 2 | 0 |  |
| `JUMP_TYPE_MENU` | 3 | 0 |  |
| `JUMP_TYPE_NUM` | 4 | 0 |  |

### `STAGE_TYPE` (sAreaExt)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STAGE_TYPE_NORMAL` | 0 | 0 |  |
| `STAGE_TYPE_DARKNESS` | 1 | 0 |  |
| `STAGE_TYPE_EXTENSION` | 2 | 0 |  |
| `STAGE_TYPE_NUM` | 3 | 0 |  |

### `MOVE_PROFILE` (aStage)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOVE_PROFILE_000_MOVE_STAGEALL` | 0 | 0 |  |
| `MOVE_PROFILE_010_MOVE_SCENARIOMANAGER` | 1 | 0 |  |
| `MOVE_PROFILE_020_MOVE_SETMANAGER` | 2 | 0 |  |
| `MOVE_PROFILE_NUM` | 3 | 0 |  |

### `STG_ZONE` (nStage)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STG_ZONE_COLOR` | 0 | 0 |  |
| `STG_ZONE_WIND` | 1 | 0 |  |
| `STG_ZONE_GENE` | 2 | 0 |  |
| `STG_ZONE_LIGHT` | 3 | 0 |  |
| `STG_ZONE_NUM` | 4 | 0 |  |

### `LOAD_FLAG` (rStageInfo)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LOAD_FLAG_SCE_DOOR` | 1 | 0 |  |
| `LOAD_FLAG_SCE_FSM` | 2 | 0 |  |
| `LOAD_FLAG_TREE` | 4 | 0 |  |

### `TYPE` (rLayout)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_SCR` | 0 | 4 | `cLayoutSetOm::cLayoutSetOm`, `cSplitLot::~cSplitLot`, `rLayout::clear` |
| `TYPE_PLAN` | 1 | 2 | `cSplitLot::~cSplitLot`, `sSetManager::releaseSplitPartsSet` |
| `TYPE_ENEMY` | 2 | 2 | `cSplitLot::~cSplitLot`, `sSetManager::releaseSplitPartsSet` |
| `TYPE_NPC` | 3 | 2 | `cSplitLot::~cSplitLot`, `sSetManager::releaseSplitPartsSet` |
| `TYPE_TARGET` | 4 | 3 | `cCamImpTarget::getType`, `cSplitLot::~cSplitLot`, `sSetManager::releaseSplitPartsSet` |
| `TYPE_NUM` | 5 | 0 |  |

### `DATA_TYPE` (sMarker)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_TYPE_STAGE` | 0 | 0 |  |
| `DATA_TYPE_FIELD_AREA` | 1 | 0 |  |
| `DATA_TYPE_NUM` | 2 | 0 |  |

### `WARP_TYPE` (cpHumanWarpCtrl)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WARP_TYPE_INIT` | 0 | 0 |  |
| `WARP_TYPE_ONE_WAY_OM` | 0 | 0 |  |
| `WARP_TYPE_NUM` | 1 | 0 |  |

### `OM_REFERENCE_TYPE` (uGUIMap)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `OM_CTRL_REFERENCE` | 0 | 0 |  |
| `OM_SAVE_REFERENCE` | 1 | 0 |  |
| `OM_REFERENCE_NUM` | 2 | 0 |  |

### `FADE_TYPE` (sGame)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FADE_BLACK` | 0 | 0 |  |
| `FADE_WHITE` | 1 | 0 |  |

### `WEATHER_PHASE` (sWeatherManager)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WEATHER_PHASE_DAY` | 0 | 2 | `sSoundManager::getStageBgmReqNo`, `sSoundManager::init` |
| `WEATHER_PHASE_NIGHT` | 1 | 0 |  |
| `WEATHER_PHASE_NUM` | 2 | 0 |  |

### `CUSTOM_WEATHER_FLAG` (sWeatherManager)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CUSTOM_WEATHER_FLAG_ENABLE` | 0 | 0 |  |
| `CUSTOM_WEATHER_FLAG_ID` | 1 | 0 |  |
| `CUSTOM_WEATHER_FLAG_TIME` | 2 | 0 |  |
| `CUSTOM_WEATHER_FLAG_SHADOW_PARAM` | 3 | 0 |  |
| `CUSTOM_WEATHER_FLAG_SHADOW_GROUP` | 4 | 0 |  |
| `CUSTOM_WEATHER_FLAG_SHADOW_DIRECTION` | 5 | 0 |  |
| `CUSTOM_WEATHER_FLAG_LENSFLARE_OFF` | 6 | 0 |  |
| `CUSTOM_WEATHER_FLAG_LIGHT_DIRECTION` | 7 | 0 |  |
| `CUSTOM_WEATHER_FLAG_LIGHT_HEMI_COLOR` | 8 | 0 |  |
| `CUSTOM_WEATHER_FLAG_GRASSWIND_PARAM` | 9 | 0 |  |
| `CUSTOM_WEATHER_FLAG_FOG` | 10 | 0 |  |
| `CUSTOM_WEATHER_FLAG_SUN_OFF` | 11 | 0 |  |
| `CUSTOM_WEATHER_FLAG_GRASS_FADE` | 12 | 0 |  |
| `CUSTOM_WEATHER_FLAG_DISABLE_SCRL_ZONE` | 13 | 0 |  |
| `CUSTOM_WEATHER_FLAG_NUM` | 14 | 0 |  |

### `MANAGE_ENVMAP` (sEnvMapManager)

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ENVMAP_DEFAULT` | 0 | 0 |  |
| `ENVMAP_EFFECT` | 1 | 0 |  |
| `ENVMAP_MAX_NUM` | 2 | 0 |  |
| `ENVMAP_FORCE_UNSIGNED_INTEGER` | -1 | 0 |  |
