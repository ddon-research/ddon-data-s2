# Stages, travel and the area master

The world of Dragon's Dogma Online is a set of numbered stages: open fields, towns, dungeons and lobbies. The client knows every stage's shape from its files, and the server says which of them a character may enter and what travel costs. This page explains how the client builds that world. It starts with the objects that hold the current stage, follows a jump from one stage to the next, describes the three ways a player travels, and ends with the world map and the area master, who ranks the player's standing in each region. What a stage *places* (its enemies, NPCs and objects) is the layouts' story, told in [Stage layouts](../resources/stage-layouts.md) and on the [rLayout](../../reference/resource-classes/stage-and-map/rLayout.md) page and its [data classes](../../reference/data-classes/layout/index.md); this page links them rather than repeating them. It assumes the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the ELF's debug information (DWARF), so they are facts. The world's units (the stage scene `aStage`, `sAreaExt`, `sMarker`, `sOmManager`, the stage controllers, the stage, field, area, map and layout resources and the map GUI) hold 1,689 methods with code in 87 classes: 1,205 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 484 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). The area master's 23 classes hold 195, of which 136 are rendered. The drivers are mostly stubs: `aStage::move`, `move_warp`, `initStageArchive`, `loadStageResource`, `getStartPosAng`, `warpPlPos`, `sAreaExt::jumpStage(stageNo, posNo)`, `sMarker::loadResourceStage` and `loadResourceFieldArea`, `sOmManager::moveWarpList`. Where this page tells what a driver does, it cites IDA's decompilation of the ELF (corroboration only, never a fact on its own) and says so.

## At a glance

The table sorts the world's parts by the side that supplies them. The client's column is the geography; the server's is permission and state.

| | Client side (files) | Server side (packets) |
| --- | --- | --- |
| Which stages exist, their type and level | [rStageList](../../reference/resource-classes/stage-and-map/rStageList.md) (`base/scr/stage_list.slt`, 371 stages) | the server's own list, `S2C_GET_STAGE_LIST_RES` (`CDataStageInfo`: `m_ulID`, `m_ulStageNo`, `m_unType`, `m_StageAttribute`) |
| What a stage is made of | per stage `scr\st%04d\etc\st%04d`: `.sti`, `.stp`, `.scc`, `.sca`, `.sja`, `.lcd`; layouts, sky, effects | |
| What stands in a stage | the layouts (`.lot`, 13,648) | the objects' saved states (`S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES`, `CDataOmData`: key and value), the gathering items (`S2C_GET_GATHERING_ITEM_LIST_RES`) |
| Where a stage leads | warp objects in the layouts, adjoin lists (`.sal`, `.faa`), start positions (`.stp`) | which warp points are released (`S2C_GET_RELEASE_WARP_POINT_LIST_RES`), their prices (`CDataWarpPoint`: `m_ulID`, `m_ulRimPrice`) |
| The world map | lands, areas, field areas (`.lai`, `.ari`, `.fal`), map data (`.fmd`, `.gmp`, `.msd`), warp locations (`.wal`) | the spots' state (`S2C_GET_SPOT_INFO_LIST_RES`, `CDataSpotInfo`: `m_bIsRelease`, enemies, items) |
| The area master | per area its ranks, spots and spot details (`.amr`, `.ams`, `.amsd`, 17 each) | the rank and points (`S2C_GET_AREA_MASTER_INFO_RES`, `S2C_AREA_POINT_UP_NTC`, `S2C_AREA_RANK_UP_RES`) |

So the client holds the geography (every stage, its contents, its exits, the map) and the words. The server holds which stages and warp points a character may use, what the warps cost, the state of the objects and the area ranks.

## The construction

Four objects share the world between them. A scene manager knows every stage by number, a scene object holds the stage the player stands in, a marker system draws the map and the compass, and the object manager keeps the warps near the player. The diagram shows which holds what and which decides where the player goes next. A filled diamond is ownership, a plain arrow a pointer or a creation; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-world-classes.mmd"
```

**`sAreaExt : sArea`** (`sAreaExt.h`) is the scene manager, and it is the one object that knows every stage. It owns the stage list (`getStageList()`) and translates a stage's number into the two other ways the game refers to it: the server's id (`convertStageId(stgNo)` asks `cNetGameServer::convertStageNoToId`, a rendered body that walks the server's list for `m_ulStageNo` and answers its `m_ulID`, or 0 when the server does not have the stage) and an index in the list (`convertStageIndex`). It also answers what kind of stage a number is: `isLobby(stgNo)`, `isField(stgNo)` and `getStageType(stgNo)`, and two rules that are rendered bodies, `isLestaniaStage(stageNo)` (true for 100 to 102) and `isJobActArea(stgNo)` (false for list types 1 and 3). When the player leaves a stage, `jumpStage(stageNo, posNo)` changes it.

**`aStage : cArea`** (`aStage.h`) is the scene of the stage the player is in. It holds three kinds of state. First the stage's root resources: its information, its start positions and its connectors (`mpStageInfo : rStageInfo*`, `mprStartPos : rStartPos*`, `mpStageConnect : rStageConnect*`). Then whatever movement is under way: a jump to another stage (`mGuardData : GuardData` with `mJmpStatus`, `mJmpStageNo`, `mJmpPosNo`; `mJmpFadeType`, `mpJmpDTI`) or a warp inside this one (`mWarpStartPosNo`, `mWarpType`, `mWarpWaitTimer`, `mWarpStartPos`). Last, what runs while the player stands there: its schedulers (`mpScrSchdl`, `mpEffSchdl`, `mpLanternSchdl`, `mpLightSchdl`), its sound zones and its event state. It can say what kind of stage it is in many ways (`isField`, `isLobby`, `isSafeArea`, `isDungeon`, `isCustomStage`, `isSoloStage`, `isCraftStage`, `isMyRoomStage`, `isTrainingRoomStage`, `isHouse`), and it keeps one of three controllers, chosen by the stage's shape: `uStageFieldCtrl`, `uStageJointCtrl` or `uStagePartsCtrl`.

**The stage controllers** are how one scene class serves stages as different as an open field and a dungeon. `uStageFieldCtrl` cuts an open field into a grid of cells. `nStage::stStageSplitData` describes that grid: the stage number, the grid's origin (`mStartPosX`, `mStartPosZ`), its counts (`mSplitNumX`, `mSplitNumZ`) and a cell's size (`mLengthX`, `mLengthZ`), and the layouts are named by cell (`st%04d_%02dm%02dn`). `uStageJointCtrl` instead joins the areas of an [rStageJoint](../../reference/resource-classes/stage-and-map/rStageJoint.md) grid; 8 stages have one, and `aStage::getJointAreaNo(pos)` is rendered. `uStagePartsCtrl` builds a dungeon from parts: [rStageCustom](../../reference/resource-classes/stage-and-map/rStageCustom.md) lists them (`cStageCtrl::createCustomArea(rStageCustom*)` makes one `cStageCtrl::Area` per part, with `mAreaNo`, `mDepth` and `mGroupNo`), and [rStageConnect](../../reference/resource-classes/stage-and-map/rStageConnect.md)'s connectors join them.

**`sMarker : cSystem`** (`sMarker.h`) draws the map and the compass, so it holds everything that says where things are. That is the field areas (`mpFieldAreaList`), the stage and field-area adjoin lists that name each place's neighbours (`mpStageAdjoinListRes`, `mpFieldAreaAdjoinListRes`), four stage and four field-area marker files (`mpStageMarkerInfo[4]`, `mpFieldAreaMarkerInfo[4]`, one per `rQuestMarkerInfo::RES_TYPE`), the dungeon markers, and the current stage and field area (`mStageNo`, `mFieldAreaId`). Its markers come from two sources, `DATA_TYPE_STAGE` and `DATA_TYPE_FIELD_AREA`. The lookups between field areas, stages and lands are rendered (`getFieldAreaIdFromBelongStage`, `getFieldAreaIdFromStageList`, `getStageNoFromFieldAreaId`, `getFieldAreaName`, `getDispFieldAreaIdFromLandId`).

**`sOmManager : sUnitManager`** (`sOmManager.h`) manages the stage's objects (`createOmCtrl(omID, isQuest, questNo, stageNo)`), and among them it keeps track of the warps near the player. It holds the list of warps (`mWarpList : MtTypedArray<cWarpData>`, each with `mType`, `mNextStageNo`, `mNextStartPos` and `mpOwner`), the nearest one (`mpWarpNearest`), and the archives of the stages the warps lead to, which it loads ahead (`addWarpArcLoader(stageNo, startPos)`, `mWarpArcLoader`).

## How a stage changes

Every journey, whatever starts it, ends as a request to go to a stage and a numbered position in it. This section follows that request until the player stands there: the client checks it, switches the scene, loads the stage's root file and then its contents, and places the player, while the server confirms the change. In the diagram, boxes are the client's steps and the external ones the packets.

```mermaid
--8<-- "diagrams/feature-world-jump.mmd"
```

1. **The request.** Whatever moves the player (a warp object, a door, an event, a quest's `resultStageJump(stageNo, startPos, ...)`, the warp menu) ends in `aStage::requestStageJump(stageNo, posNo, fadeType, isSync)`. Its body is rendered and proven: it refuses while another jump is pending (`mJmpStatus != 0`), when the stage is not in the list (`convertStageIndex < 0`), and when the client is logged in and the server's stage list has no id for the number (`convertStageNoToId == 0`); otherwise it sets `mJmpStatus` 1, the stage and position, the fade, the sync flag, and the scene to go to, `aStage`, or `aLobby` when `rStageList::isLobby(stageNo)`. A warp inside the same stage is `requestWarp(startPosNo, type)`, which stores the position and type and raises a flag (`sFlag::setFlag(4, 9, ...)`, rendered).
2. **The jump.** `sAreaExt::jumpStage(stageNo, posNo)` (a stub; IDA's decompilation at 0x722ac0) finds the stage in the list, stores it as `sGame::mGuardData.mReqStageNo` and `mReqStartPosNo`, and jumps to the scene: `aLobby` for a lobby, `aCharacterEditGame` for stage 160, `aStage` for the rest (the scene names from the DTIs' users in IDA). `aStage::getNextStage` (rendered) reads the number back.
3. **The stage's root.** `aStage::initStageArchive(stgNo)` (a stub; IDA at 0xa770) formats `scr\st%04d\etc\st%04d` and loads it as the stage's [rStageInfo](../../reference/resource-classes/stage-and-map/rStageInfo.md); it tags the archive `st%04d_00m00n` (and `craft_common` for a craft stage, `rStageInfo::mIsCraftStage`), and by `rStageInfo::mFlag` makes the controller: bit 2 a `uStageJointCtrl`, bit 8 a `uStagePartsCtrl` and the stage's `rStageConnect` from the same path, bit 0x20 a `uStageFieldCtrl` (`initSplitData(stageNo)`). With no `rStageInfo` it returns to the title. The same path, with other extensions, names the stage's other root files: `.stp`, `.scc`, `.sca`, `.sja`, `.lcd` (the ELF's string `scr\st%04d\etc\st%04d`; the files below).
4. **The contents.** The stage then loads its layouts by cell and type (`scr\st%04d\etc\st%04d_%02dm%02dn%s%02d`, and `scr\pd\pd%03d\etc\pd%03d_%02d%s` for a parts dungeon: the ELF's strings), its doors, FSMs and waypoints (`st%04d_door`, `st%04d_fsm`, `st%04d_waypoint`), its sky and weather ([Weather and time](weather.md)), its sound and its effects (`loadStageResource`, `loadResStageWeather`, `loadResStageSound`, `loadResStageEffect`: stubs).
5. **The position.** [rStartPos](../../reference/resource-classes/stage-and-map/rStartPos.md) holds the stage's numbered entry points; `aStage::getStartPosAng(posNo, pos, ang, idx)` (a stub) answers the position and angle for the number the jump carried.
6. **The answer.** The server confirms the change with `S2C_AREA_CHANGE_RES` (`m_unStageNo`, `m_bIsBase`, `m_StageFeatureList`, which `aStage::setStageFeature` keeps, up to 5 in `mStageFeature`) *(inferred: the packet's members and `setStageFeature(const CommonU32Vec&)`; its handler is not read here)*.

## Warps

A player travels in three ways: by walking through a warp object in a stage, by paying at a rift in the warp menu, or by crossing a stage's edge to its neighbour. Only the warp menu involves the server, which releases and prices its points; the other two the client resolves from its own files. All three end in a stage number and a start position:

- **Warp objects in a stage.** A layout's [cSetInfoOmWarp](../../reference/data-classes/layout/cSetInfoOmWarp.md) (1,281 records) names up to three destinations, each a stage (`mStageNo`), a start position (`mStartPosNo`), a quest and flag that gate it (`mQuestNo`, `mFlagNo`) and a spot (`mSpotId`). The object registers with `sOmManager::addWarpList(owner)` as a `cWarpData` (`mNextStageNo`, `mNextStartPos`), and the manager loads the destination's archive ahead (`addWarpArcLoader(stageNo, startPos)`, rendered). One-way passages move the player within a stage (`cpHumanWarpCtrl::requestOneWayWarp(worldPos, angle)`, `WARP_TYPE_ONE_WAY_OM`).
- **The warp menu (the rift).** The warp points are the warp locations of `ui/gui_cmn/ui/03_warp/warpLocationList.wal` ([rWarpLocation](../../reference/resource-classes/stage-and-map/rWarpLocation.md): 61 points, each an id, an area, a stage, a start position and a map spot; the lobby's 9 in `lobbyWarpLocationList.wal`). The server lists the released points (`S2C_GET_RELEASE_WARP_POINT_LIST_RES`) and their prices (`S2C_GET_WARP_POINT_LIST_RES`, `CDataWarpPoint`: `m_ulID`, `m_ulRimPrice`; per area `S2C_GET_AREA_WARP_POINT_LIST_RES`, `CDataAreaWarpPoint`: `m_unAreaID`, `m_unWarpPointID`, `m_unPrice`); the client asks `C2S_WARP_REQ` (`m_unCurrentPointID`, `m_unDestPointID`, `m_unPrice`) and the server answers `S2C_WARP_RES` (`m_unWarpPointID`, `m_unrim`: the rift crystals left). Favourites (`S2C_GET_FAVORITE_WARP_POINT_LIST_RES`, `CDataFavoriteWarpPoint`: the favourite's place in the list, point, price), a party leader's warp (`S2C_LEADER_WARP_NTC`: `m_unDestPointID`, `m_unRestSecond`) and the return point (`S2C_GET_RETURN_LOCATION_RES`, `CDataJumpLocation`: `m_ulStageId`, `m_unStartPos`) complete it. That a packet's warp point id is a `.wal` entry's `Id` is *inferred* from the names.
- **Exits.** [rStageAdjoinList](../../reference/resource-classes/stage-and-map/rStageAdjoinList.md) (`marker/st%04d_marker/scr/st%04d/etc/st%04d_adjoin.sal`, 297 files) and [rFieldAreaAdjoinList](../../reference/resource-classes/stage-and-map/rFieldAreaAdjoinList.md) (5) give each stage's and field area's exits and jump positions, which `sMarker` reads to point the way to a neighbouring stage (`getStageAdjoinMarkerInfo(stageNo)`, `getConnectPos(currentPos, targetPos, ...)`: stubs) *(inferred from the member and function names)*.

The area master's rank-ups also release warp points (`S2C_AREA_RANK_UP_RES::m_ReleaseWarpList`).

## The resources

A stage is not one file but many. Its root files sit together in the stage's folder and share its number; its layouts are cut by cell into thousands of small files; and the map and the area master keep their own tables beside them. The table gives every class a stage, the map or the area master reads, with its path in the client's files and the code that reads it. The counts are files of the PC client, build 02030004, read through ddon-extractor's JSON ([the per-stage table](../../reference/world/stages.md)).

| Class | Files | Path | Who reads it |
| --- | --- | --- | --- |
| [rStageList](../../reference/resource-classes/stage-and-map/rStageList.md) | 1 | `base/scr/stage_list.slt` | `sAreaExt::getStageList()` |
| [rStageInfo](../../reference/resource-classes/stage-and-map/rStageInfo.md) | 293 | `stage/st<4>/st<4>/scr/st<4>/etc/st<4>.sti` | `aStage::initStageArchive` |
| [rStartPos](../../reference/resource-classes/stage-and-map/rStartPos.md) | 289 | `.../etc/st<4>.stp` | `aStage::mprStartPos` |
| [rStageConnect](../../reference/resource-classes/stage-and-map/rStageConnect.md) | 46 | `.../etc/st<4>.scc` | `initStageArchive` for a parts stage |
| [rStageCustom](../../reference/resource-classes/stage-and-map/rStageCustom.md) | 159 | `.../etc/st<4>.sca` | `cStageCtrl::createCustomArea` |
| [rStageCustomPartsEx](../../reference/resource-classes/stage-and-map/rStageCustomPartsEx.md), [rStageCustomParts](../../reference/resource-classes/stage-and-map/rStageCustomParts.md) | 154, 5 | `.../scr/pd/pd<3>/etc/pd<3>_ver<1>.scpx`, `pd<3>.scp` | the parts controller *(inferred)* |
| [rStageJoint](../../reference/resource-classes/stage-and-map/rStageJoint.md) | 8 | `.../etc/st<4>.sja` | `uStageJointCtrl` *(inferred)* |
| [rLocationData](../../reference/resource-classes/stage-and-map/rLocationData.md) | 33 | `.../etc/st<4>.lcd` | `aStage::moveLocation` (`mLocationFlag`) *(inferred)* |
| [rLayout](../../reference/resource-classes/stage-and-map/rLayout.md) | 13,648 in 289 stages | `stage/st<4>/lot/st<4>_<2>m<2>n/.../st<4>_<2>m<2>n_<type><2>.lot` | the set manager; [Stage layouts](../resources/stage-layouts.md) |
| [rLayoutGroupParamList](../../reference/resource-classes/stage-and-map/rLayoutGroupParamList.md) | 2,054 | `.../etc/st<4>_{s,p,e}.gpl`, `pd<3>_<2>_s.gpl` | the layout groups' areas and zones |
| [rStageAdjoinList](../../reference/resource-classes/stage-and-map/rStageAdjoinList.md) | 297 | `marker/st<4>_marker/scr/st<4>/etc/st<4>_adjoin.sal` | `sMarker::mpStageAdjoinListRes` |
| [rDungeonMarker](../../reference/resource-classes/stage-and-map/rDungeonMarker.md) | 2 | `marker/st<4>_marker/.../st<4>_dungeon.dmi` | `sMarker::mpDungeonMarker` |
| [rFieldAreaList](../../reference/resource-classes/stage-and-map/rFieldAreaList.md) | 1 | `game_common/etc/FieldArea/field_area_list.fal` | `sMarker::mpFieldAreaList` |
| [rFieldAreaAdjoinList](../../reference/resource-classes/stage-and-map/rFieldAreaAdjoinList.md), [rFieldAreaMarkerInfo](../../reference/resource-classes/stage-and-map/rFieldAreaMarkerInfo.md) | 5; 191 | `FieldArea/FieldArea<3>_marker/etc/FieldArea/FieldArea<3>_adjoin.faa`; 16 `FieldArea<3>_marker_{sce,ect,om,npc}.fmi` there and 175 in quest archives | `sMarker` (`FieldArea%03d_marker`, the ELF's string) |
| [rLandInfo](../../reference/resource-classes/stage-and-map/rLandInfo.md), [rAreaInfo](../../reference/resource-classes/stage-and-map/rAreaInfo.md), [rAreaInfoStage](../../reference/resource-classes/stage-and-map/rAreaInfoStage.md), [rAreaInfoJointArea](../../reference/resource-classes/stage-and-map/rAreaInfoJointArea.md) | 1 each | `game_common/scr/land_list.lai`, `area_list.ari`, `area_stage_list.ars`, `area_ja_list.arj` | the map and the area master *(inferred)* |
| [rWarpLocation](../../reference/resource-classes/stage-and-map/rWarpLocation.md) | 2 | `ui/gui_cmn/ui/03_warp/warpLocationList.wal`, `ui/uGUIRimWarp/.../lobbyWarpLocationList.wal` | the warp menu (`uGUIRimWarp`) |
| [rFieldMapData](../../reference/resource-classes/stage-and-map/rFieldMapData.md) | 77 | `ui/00_map/map/field<3>/field<3>_m<2>_<4>_<4>/.../...fmd` (63), `sfield<3>_...` (10), `scr/lm/landMarkField<2>.fmd` (3) | the map screen (`uGUIMap`) |
| [rGUIMapSetting](../../reference/resource-classes/stage-and-map/rGUIMapSetting.md) | 232 | `ui/00_map/map/{pd,rm,lb,field}<3>/..._m<2>.gmp` | the map screen |
| [rMapSpotData](../../reference/resource-classes/stage-and-map/rMapSpotData.md), [rMapSpotStageList](../../reference/resource-classes/stage-and-map/rMapSpotStageList.md), [rStageToSpot](../../reference/resource-classes/stage-and-map/rStageToSpot.md), [rStageMap](../../reference/resource-classes/stage-and-map/rStageMap.md), [rStartPosArea](../../reference/resource-classes/stage-and-map/rStartPosArea.md) | 13; 1 each | `scr/msd/st<4>/scr/msd/st<4>.msd`; `mapSpotStageList.msl`, `stage_to_spot.sts`, `stage_map.smp`, `ui/gui_cmn/scr/st<4>/etc/st<4>.sta` | the map screen's spots and labels |
| [rZone](../../reference/resource-classes/stage-and-map/rZone.md) | 3,141 (no extractor JSON; the raw client's files) | `stage/pd<3>/.../pd<3>_om<2>.zon`, `_light<2>.zon`, sound triggers | light, fog, sound and effect zones (`sWeatherManager`, `aStage::setSoundTrigger`) |
| [rOmParam](../../reference/resource-classes/game-data-tables/rOmParam.md), [rOmKey](../../reference/resource-classes/game-data-other/rOmKey.md) | 2; 1 | `game_common/obj/om/pmparam.omp`, `om/om_game_common/obj/om/omkey.omk` | `sOmManager::mprOmParam`, `mprOmKey` |
| [rAreaMasterRankData](../../reference/resource-classes/gui-and-text/rAreaMasterRankData.md), [rAreaMasterSpotData](../../reference/resource-classes/gui-and-text/rAreaMasterSpotData.md), [rAreaMasterSpotDetailData](../../reference/resource-classes/gui-and-text/rAreaMasterSpotDetailData.md) | 17 each | `ui/uGUIAreaMaster/ui/00_param/master/am_rank_<2>.amr`, `am_spot_<2>.ams`, `am_spot_detail_<2>.amsd` | `uGUIAreaMaster`, as `RES_ID_AM_RANK_%02d_AMR`, `RES_ID_AM_SPOT_%02d_AMS`, `RES_ID_AM_SPOT_DETAIL_%02d_AMSD` (the ELF's strings) |

Three region classes look as if they belong here by name ([rChildRegionStatusParam](../../reference/resource-classes/game-data-tables/rChildRegionStatusParam.md), its list and [rParentRegionStatusParam](../../reference/resource-classes/game-data-tables/rParentRegionStatusParam.md)), but their 748 files sit under `EM/` and `Human/`: they are the body regions of enemies and players, not places, and belong to the enemies' page.

## Naming

Knowing how stages are numbered lets a reader find any stage's files and guess what a stage is before opening it. A stage is one number, `rStageList::Info::mStageNo`, and every file of the stage carries it in four digits, `st%04d` (the ELF's formats: `scr\st%04d\etc\st%04d`, `st%04d_%02dm%02dn`, `st%04d_door`, `stage_examine_st%04d`). The stage's files sit in the dump at `stage/st<4>/st<4>/scr/st<4>/etc/`, its layouts at `stage/st<4>/lot/st<4>_<z>m<x>n/` (z and x the split cell, the type letter and the group number after it: [Stage layouts](../resources/stage-layouts.md#a-stage-is-many-small-files)), its sky at `.../scr/sky/`, its effect schedulers at `.../effect/sdl/`, its markers at `marker/st<4>_marker/`. A parts dungeon's own pieces are numbered `pd%03d` inside the stage that uses them.

By the first digits, the stages group by kind; the list's type is what the code reads, and the leading digits only follow it ([every stage, with the counts](../../reference/world/stages.md)):

| Stage numbers | Stages | Type (rStageList) | What they are (the stage list's names and types, [stage names](../../reference/names/stages.md)) |
| --- | --- | --- | --- |
| 0-99, 9001 | 80 | dungeon | test and check rooms (`テストステージ`, `OM検証部屋`), most with no folder in the dump |
| 100-124 | 11 fields, 1 dungeon | field | the open fields: Lestania 100 and the battlefield outside Gritten Fort 101 (`isLestaniaStage`: 100 to 102), Bloodbane Isle 110-113, Phindym's fields 120-124 |
| 150, 151, 160 | 3 | 0 | the movie room, the ending room, the character editor's room (`aCharacterEditGame`) |
| 200-213 | 7 lobbies, 1 dungeon | lobby | the White Dragon Temple and its rooms, the clan hall, the Arisen's room |
| 300-381 | 31 safe areas, 15 dungeons | safe area | houses and inns, the stages `aStage::isHouse` keeps (its `keep_stage_list`, 300 to 381 among 48 numbers) |
| 400-439, 500-577, 700-733, 800-890 | 192 | mostly dungeon | forts, castles, caves, catacombs, wells, dens; the few safe areas among them are camps and forts (Gritten Fort 400, the Expedition Garrison 801) |
| 600-625 | 7 safe areas, 6 dungeons | safe area | shops and Mergoda's residences |
| 900-960 | 3 lobbies, 6 safe areas, 8 dungeons | mixed | the centrums of season 2 (Morfall 920, Dana 930, Grindua 921) and the Foreigner's places |

The world map's numbers are separate: 3 lands (`LandId`), 17 areas (`AreaId`, the area master's 17 files and `sQuestManagerExt`'s area ranks), 5 field areas (`FieldAreaId`, `FieldArea%03d_marker`, `field%03d` in the map files), 61 warp points (`.wal` `Id`) and the map spots (`SpotId`, 450 upward in the warp list) ([the tables](../../reference/world/stages.md#lands-areas-and-field-areas)). The server's stage id is a third numbering again: packets carry `m_ulStageId` or `m_unStageID` where they mean it and `m_unStageNo` where they mean the number, and `convertStageNoToId` translates.

## Types and categories

The client sorts stages and their parts along several axes, and only some of them are enums. The most important, the stage's type, is a bare number the code tests; the rest are DWARF's enums ([all of them, with the code that names each](../../reference/world/enums.md)):

- **The stage's type** is `rStageList::Info::mType`, with no enum in DWARF: the code tests 1 for a lobby (`rStageList::isLobby`) and 2 for a field (`isField`); `sAreaExt::isJobActArea` excludes 1 and 3. ddon-extractor names 0 to 4 `NONE`, `LOBBY`, `FIELD`, `SAFE_AREA`, `DUNGEON`, which `aStage`'s `isSafeArea` and `isDungeon` match *(inferred)*.
- **`sAreaExt::STAGE_TYPE`** is another axis: `NORMAL`, `DARKNESS`, `EXTENSION`; **`sAreaExt::eJumpType`**: `RELOAD_CODE`, `RELOAD_MENU`, `CODE`, `MENU`, the ways a scene is re-entered *(inferred from the names)*.
- **`rStageInfo::LOAD_FLAG`**: `SCE_DOOR` 1, `SCE_FSM` 2, `TREE` 4, what a stage loads besides its layouts; `rStageInfo::mFlag`'s bits 2, 8 and 0x20 choose the controller (IDA, above).
- **`rLayout::TYPE`**: `SCR`, `PLAN`, `ENEMY`, `NPC`, `TARGET`, the layout files' type letters ([Stage layouts](../resources/stage-layouts.md)).
- **`nStage::STG_ZONE`**: `COLOR`, `WIND`, `GENE`, `LIGHT`, the stage's zone kinds; **`sMarker::DATA_TYPE`**: `STAGE`, `FIELD_AREA`; **`cpHumanWarpCtrl::WARP_TYPE`**: `ONE_WAY_OM`; **`sGame::FADE_TYPE`**: `BLACK`, `WHITE`, the fade a jump takes.

## The area master

Each of the 17 areas has a master who ranks the player's standing in it. The client holds three tables per area, numbered by area (`am_rank_01` is area 1, Hidell Plains, through `am_rank_17`, Kingal Canyon; each file's `AreaId` matches its number):

- **Ranks** ([rAreaMasterRankData](../../reference/resource-classes/gui-and-text/rAreaMasterRankData.md), `.amr`): 15 per area, each with the points it takes, a bonus type, the master's message and its message group. Over the 255 ranks the bonus types are, in ddon-extractor's names, unblocking an area or a path 92, a new powerful enemy 90, support goods 67, a vocation master 5 and better resources 1.
- **Spots** ([rAreaMasterSpotData](../../reference/resource-classes/gui-and-text/rAreaMasterSpotData.md), `.ams`): 13 to 24 per area, each a spot id, a category (general, settlements and structures, monster caution spots, adventure spots), a position, a recommended level and a text.
- **Spot details** ([rAreaMasterSpotDetailData](../../reference/resource-classes/gui-and-text/rAreaMasterSpotDetailData.md), `.amsd`): 10 to 20 per area, each spot's enemies (with group, level and rank) and items.

The files describe the ranks; the player's standing is the server's. It sends it in `S2C_GET_AREA_MASTER_INFO_RES` (`m_unAreaId`, `m_unRank`, `m_unPoint`, `m_unWeekPoint`, `m_unLastWeekPoint`, `m_unToNextPoint`, `m_ReleaseList`, `m_bCanReciveSupply`, `m_bCanRankUp`, `m_SupplyItemInfoList`), `S2C_GET_AREA_BASE_INFO_LIST_RES` (`CDataAreaBaseInfo` per area, with the clan's area points), `S2C_AREA_POINT_UP_NTC` (`m_unAddPoint`, `m_unTotalPoint`, `m_bCanRankUp`) and `S2C_AREA_RANK_UP_RES` (`m_unAreaRank`, `m_ReleaseList`, `m_ReleaseWarpList`). The spots' state comes as `CDataSpotInfo` (`m_unSpotID`, `m_unStageID`, `m_bIsRelease`, `m_bIsNew`, the enemies and items seen). So the files say what each rank gives and what each spot holds; which rank a player has, and so which of it is open, the server sends. `uGUIAreaMaster` holds 116 methods with code, 59 rendered. The supply's packets (`S2C_GET_AREA_SUPPLY_INFO_RES`: `m_ucSupplyGrade`, `m_RewardItemInfoList`) and the area quest hints (`CDataAreaQuestHint`: schedule, price, sold) are the area master's too (`AreaMaster.h`, 13 `CData` classes).

## Client side and server side

Putting the pieces together, each side decides its own part of the world, as far as the evidence reaches.

- **The client decides** what a stage is (its files), where its exits lead (the warp objects' destinations, the adjoin lists), where a player appears (the start positions), what the map shows, and what an area rank brings. It refuses a jump to a stage it does not list.
- **The server decides** which stages exist for this session and their ids (`S2C_GET_STAGE_LIST_RES`), which warp points are open and what they cost, the objects' saved states and the gathering points' items, which areas and spots are released, and the area ranks; a jump to a stage the server does not list is refused on the client too (`requestStageJump`). The ELF holds no server code: what the server checks before it answers `C2S_WARP_REQ`, or how it computes area points, is outside it *(inferred from the request and answer members)*.
- **Where the evidence stops:** the jump's steps between `initStageArchive` and the player standing at the start position (`aStage::move`, `move_warp`, `loadStageResource`) are stubs, read here in IDA only as far as `initStageArchive`; the handlers that store the warp lists are not read.

## Two stages, file by file

Two stages show how differently the same machinery can be used: a field that holds a whole continent in one cut-up stage, and a small lobby that the client treats as a scene of its own.

### A field: 100, Lestania

Stage 100, list id 1, type 2 (field), named by field area 1 and by `isLestaniaStage`. Its folder `stage/st0100/` holds the root files `st0100.sti` and `st0100.stp` in `st0100/scr/st0100/etc/`, its sky in `st0100/scr/sky/` (`w_st_def.wsi`, `w_param_def.wtl` for weathers 1 to 3, three fog curves `fog_def_{f,c,r}.wtf`, the scheduler `st_model_sdl.sdl`, cloud and star textures), and 2,153 layout files, the most of any stage, in its split folders `lot/st0100_<z>m<x>n/` ([Stage layouts](../resources/stage-layouts.md)). It is the destination most warp objects name first, and 33 of the 61 warp points land on it, each at its own start position (Tel at position 52, Rotes 53, Lynwood 54, Jingen 140, Kinoza 141, ...: [warp points](../../reference/world/stages.md#warp-points)): one stage, cut into cells, that holds the whole continent's open land, its towns reached by start position rather than by stage.

### A lobby: 200, the White Dragon Temple

Stage 200, list id 2, type 1 (lobby): `requestStageJump` sends it to `aLobby` rather than `aStage`, and `isJobActArea` is false there. Its folder holds `st0200.sti`, `st0200.stp`, `st0200.lcd`, its door and FSM scripts (`st0200_door.sce`, `st0200_fsm.sce`), its layout group lists (`_s`, `_p`, `_n.gpl`) and 39 layout files; it has no field area. Warp point 1 lands on it at start position 7 (spot 450, area 1 Hidell Plains); the lobby's own warp list (`lobbyWarpLocationList.wal`, 9 points) is what the warp menu offers inside it.

## Sources and method

- The classes, members, enums and parameter names: the exported headers, `recompilation/src/DD_ONLINE/prog/` (`aStage.h`, `sAreaExt.h`, `sMarker.h`, `sOmManager.h`, `cStageCtrl.h`, `nStage.h`, `cpHumanWarpCtrl.h`, `rStageList.h`, `Protocol/PacketData/Stage.h`, `Warp.h`, `AreaMaster.h`, `Protocol/UserSession/S2C.h` and `C2S.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: every file of the client's data through ddon-extractor's JSON, and the raw client's loose files for the classes the extractor writes no JSON for (`rZone`). The stage type's and the area-master bonus types' names are ddon-extractor's.
- Corroboration only: IDA's decompilation of the PS4 ELF (`sAreaExt::jumpStage(stageNo, posNo)`, `aStage::initStageArchive`) and the ELF's strings (the path formats).
- The packets: those of stages and travel (35 server-to-client and 5 client-to-server) and of the area master (8 server-to-client), told apart from the timers, orb releases and logins whose names look alike.
