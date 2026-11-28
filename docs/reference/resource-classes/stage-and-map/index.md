---
icon: lucide/map
---

# Stage and map

The files that describe the world's places: [stages](../../glossary.md#stage) and areas, how they connect ([rStageAdjoinList](../stage-and-map/rStageAdjoinList.md), [rStageConnect](../stage-and-map/rStageConnect.md), [rStageJoint](../stage-and-map/rStageJoint.md)), what each holds ([rStageInfo](../stage-and-map/rStageInfo.md), [rLayout](../stage-and-map/rLayout.md), [rZone](../stage-and-map/rZone.md)), the field and map screens' data ([rFieldMapData](../stage-and-map/rFieldMapData.md), [rMapSpotData](../stage-and-map/rMapSpotData.md)), navigation ([rNavigationMesh](../stage-and-map/rNavigationMesh.md)), start and warp points, occluders, and the sky, grass and weather of a stage. 42 classes ([resource graph](../../glossary.md#resource-graph)); stage classes reference each other more than any other category does, and reach sound, effects, textures and collision.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rAreaInfo](rAreaInfo.md) | `.ari` | Reconstructed | The world's areas, each with an id and a place on the world map |
| [rAreaInfoJointArea](rAreaInfoJointArea.md) | `.arj` | Reconstructed | Which area each joint area belongs to |
| [rAreaInfoStage](rAreaInfoStage.md) | `.ars` | Reconstructed | Which area each stage lies in |
| [rDungeonMarker](rDungeonMarker.md) | `.dmi` | Reconstructed | A dungeon's warp points and where they lead |
| [rEditStageParam](rEditStageParam.md) | `.esp` | Reconstructed | The character editor stage's weather, time and resources |
| [rFieldAreaAdjoinList](rFieldAreaAdjoinList.md) | `.faa` | Reconstructed | A field area's exits to other stages |
| [rFieldAreaList](rFieldAreaList.md) | `.fal` | Reconstructed | The field areas, their land, area and stages |
| [rFieldAreaMarkerInfo](rFieldAreaMarkerInfo.md) | `.fmi` | Reconstructed | Marker positions in a field area, for objects, NPCs and [quests](../../glossary.md#quest) |
| [rFieldMapData](rFieldMapData.md) | `.fmd` | Reconstructed | The points the map screen shows for a field or stage |
| [rGrass](rGrass.md) | `.grs` | Reconstructed | A stage's grass blades, clusters and wind settings |
| [rGUIMapSetting](rGUIMapSetting.md) | `.gmp` | Reconstructed | How the map screen lays out one map |
| [rLandInfo](rLandInfo.md) | `.lai` | Reconstructed | The lands and the areas each holds |
| [rLayout](rLayout.md) | `.lot` | Reconstructed | What a stage places, and where: enemies, NPCs, objects |
| [rLayoutGroupParamList](rLayoutGroupParamList.md) | `.gpl` | Reconstructed | Area and zone shapes per layout group |
| [rLayoutPreset](rLayoutPreset.md) | `.lop` | Reconstructed | Layout presets by keyword |
| [rLocationData](rLocationData.md) | `.lcd` | Reconstructed | A stage's named locations and safe zones |
| [rMapSpotData](rMapSpotData.md) | `.msd` | Reconstructed | The spots a stage's map screen labels |
| [rMapSpotStageList](rMapSpotStageList.md) | `.msl` | Reconstructed | The stages that have map spots |
| [rNavigationMesh](rNavigationMesh.md) | `.nav` | Reconstructed | A stage part's navigation mesh for path finding |
| [rOccluder](rOccluder.md) | `.occ` | Reconstructed | Occlusion quads for a room or field part |
| [rOccluderEx](rOccluderEx.md) | `.oce` | Reconstructed | Which occluder files a stage uses per area |
| [rPlantTree](rPlantTree.md) | `.plt` | Reconstructed | Where a field stage places its trees |
| [rSky](rSky.md) | `.sky` | Reconstructed | The parameters of a physically based sky |
| [rStageAdjoinList](rStageAdjoinList.md) | `.sal` | Reconstructed | A stage's exits and jump positions |
| [rStageConnect](rStageConnect.md) | `.scc` | Reconstructed | Connector points of a stage's parts and their connections |
| [rStageCustom](rStageCustom.md) | `.sca` | Reconstructed | Which parts a customizable stage uses, and its areas |
| [rStageCustomParts](rStageCustomParts.md) | `.scp` | Reconstructed | The parts a customizable stage is built from |
| [rStageCustomPartsEx](rStageCustomPartsEx.md) | `.scpx` | Reconstructed | The extended parts list most customizable stages use |
| [rStageInfo](rStageInfo.md) | `.sti` | Reconstructed | The root description of a stage and every resource it uses |
| [rStageJoint](rStageJoint.md) | `.sja` | Reconstructed | A field stage's grid of areas and the parts each joins |
| [rStageList](rStageList.md) | `.slt` | Reconstructed | Every stage, with its type and recommended level |
| [rStageMap](rStageMap.md) | `.smp` | Reconstructed | The map screen's description of each stage |
| [rStageToSpot](rStageToSpot.md) | `.sts` | Reconstructed | Stage numbers to map spots |
| [rStarCatalog](rStarCatalog.md) | `.stc` | Reconstructed | The sky's star field |
| [rStartPos](rStartPos.md) | `.stp` | Reconstructed | Where players enter a stage |
| [rStartPosArea](rStartPosArea.md) | `.sta` | Reconstructed | Start positions to area ids |
| [rWarpLocation](rWarpLocation.md) | `.wal` | Reconstructed | The warp destinations a player can choose |
| [rWeatherFogInfo](rWeatherFogInfo.md) | `.wtf` | Reconstructed | A fog curve over the day |
| [rWeatherInfoTbl](rWeatherInfoTbl.md) | `.wta` | Reconstructed | The game's weathers and their effect and sound scripts |
| [rWeatherParamInfoTbl](rWeatherParamInfoTbl.md) | `.wtl` | Reconstructed | How each weather looks on one stage |
| [rWeatherStageInfo](rWeatherStageInfo.md) | `.wsi` | Reconstructed | A stage's sky, stars and environment colours |
| [rZone](rZone.md) | `.zon` | Partial: 2,742 of 3,141 load | Shapes in space that switch sound, light, fog and effects by place |

Purposes rest on member names unless the page says otherwise.
