# Framework types

<!-- data-model:generated begin -->
The types the resource classes' data reaches that have no page of their own: the MT framework's basics, the renderer's types and the runtime objects a resource refers to. Generated from the bundle `output_2026-11-28_031_merge668`.

## MT basics

| Type | Resource classes reaching it |
| --- | --- |
| `MtAABB` | 11 |
| `MtAABB4` | 1 |
| `MtArray` | 15 |
| `MtCipher` | 1 |
| `MtCollisionUtil::MtArrayEx` | 1 |
| `MtColor` | 10 |
| `MtCylinder` | 1 |
| `MtDTI` | 286 |
| `MtEaseCurve` | 1 |
| `MtFloat2` | 5 |
| `MtFloat3` | 7 |
| `MtFloat3A` | 1 |
| `MtFloat3x3` | 1 |
| `MtFloat4` | 3 |
| `MtHermiteCurve` | 3 |
| `MtMatrix` | 5 |
| `MtOBB` | 7 |
| `MtObject` | 247 |
| `MtPoint` | 2 |
| `MtProperty` | 1 |
| `MtQuaternion` | 2 |
| `MtRangeF` | 2 |
| `MtRangeU16` | 1 |
| `MtRect` | 1 |
| `MtSize` | 1 |
| `MtSphere` | 6 |
| `MtStream` | 1 |
| `MtString` | 29 |
| `MtTypedArray` | 1 |
| `MtTypedArray<AreaHitShape>` | 2 |
| `MtTypedArray<cAIPawnAutoMotionNode>` | 1 |
| `MtTypedArray<cAISensorNodeRes>` | 1 |
| `MtTypedArray<cAbilityData>` | 1 |
| `MtTypedArray<cAbilityParam::cParamData>` | 1 |
| `MtTypedArray<cAbilityParam>` | 1 |
| `MtTypedArray<cAreaHit>` | 1 |
| `MtTypedArray<cDDMaterialCtrl::cShaderData>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimation::cAnimData>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimation>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimationToDefault>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataDamage>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataEmission>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataMaterial>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataMaterialOldData>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataOutline>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataSdlData>` | 2 |
| `MtTypedArray<cDDMaterialCtrl::cShaderDataStatusAilments>` | 2 |
| `MtTypedArray<cEffectCorrectParam>` | 1 |
| `MtTypedArray<cEnemyGroup::cEmList>` | 1 |
| `MtTypedArray<cEventParam::cOmList>` | 1 |
| `MtTypedArray<cGroupParam::cID>` | 1 |
| `MtTypedArray<cGroupParam::cLifeArea>` | 1 |
| `MtTypedArray<cMagicCommand>` | 1 |
| `MtTypedArray<cMagicCommandList>` | 1 |
| `MtTypedArray<cPawnAIActInter>` | 1 |
| `MtTypedArray<cPrioThkCmd>` | 1 |
| `MtTypedArray<cQuestGroup>` | 1 |
| `MtTypedArray<cQuestSet>` | 1 |
| `MtTypedArray<cQuestStage>` | 1 |
| `MtTypedArray<cSpotEnemyData>` | 1 |
| `MtTypedArray<cSpotItemData>` | 1 |
| `MtTypedArray<cStageMap::cParam>` | 1 |
| `MtTypedArray<cStaminaDecList>` | 1 |
| `MtTypedArray<cStaminaDecParam>` | 1 |
| `MtTypedArray<cWeatherCloudModel>` | 1 |
| `MtTypedArray<cWeatherScriptCmd>` | 1 |
| `MtTypedArray<cZoneLayout::cInGameGroupManager>` | 1 |
| `MtTypedArray<nMarker::cMarkerInfo::cCtrlFlag>` | 1 |
| `MtTypedArray<nMarker::cMarkerInfo::cVector3>` | 1 |
| `MtTypedArray<nZone::cContentsPool::cContentsList>` | 1 |
| `MtTypedArray<nZone::cLayoutElement>` | 1 |
| `MtTypedArray<rAreaInfo::cAreaInfo>` | 1 |
| `MtTypedArray<rAreaInfoJointArea::cAreaInfoJointArea>` | 1 |
| `MtTypedArray<rAreaInfoStage::cAreaInfoStage>` | 1 |
| `MtTypedArray<rCycleQuestInfo::cCycleQuestInfo>` | 1 |
| `MtTypedArray<rCycleQuestInfo::cCycleQuestSituationInfo>` | 1 |
| `MtTypedArray<rDungeonMarker::cPosition>` | 1 |
| `MtTypedArray<rDungeonMarker::cWarpInfo::cIndex>` | 1 |
| `MtTypedArray<rDungeonMarker::cWarpInfo>` | 1 |
| `MtTypedArray<rFieldAreaAdjoinList::cAdjoinInfo::cVector3>` | 1 |
| `MtTypedArray<rFieldAreaList::cFieldAreaInfo::cStageNo>` | 1 |
| `MtTypedArray<rFieldAreaMarkerInfo::cMarkerInfo>` | 1 |
| `MtTypedArray<rGUIMapSetting::cData>` | 1 |
| `MtTypedArray<rItemList::rParam>` | 1 |
| `MtTypedArray<rItemList::rVsEnemyParam>` | 1 |
| `MtTypedArray<rJobTutorialQuestList::cQuestId>` | 1 |
| `MtTypedArray<rLandInfo::cLandInfo::cLandAreaInfo>` | 1 |
| `MtTypedArray<rLandInfo::cLandInfo>` | 1 |
| `MtTypedArray<rLoadingParam::cData>` | 1 |
| `MtTypedArray<rLoadingParam::cDataList>` | 1 |
| `MtTypedArray<rMsgSet::cMsgData>` | 1 |
| `MtTypedArray<rMsgSet::cMsgGroup>` | 1 |
| `MtTypedArray<rNpcLedgerList::cItem::cInstitution>` | 1 |
| `MtTypedArray<rNpcLedgerList::cItem::cInstitutionOpenData>` | 1 |
| `MtTypedArray<rNpcLedgerList::cItem>` | 1 |
| `MtTypedArray<rOmKey::cItem>` | 1 |
| `MtTypedArray<rOmKey::cOmKey>` | 1 |
| `MtTypedArray<rPawnQuestTalk::cTalkData>` | 1 |
| `MtTypedArray<rQuestMarkerInfo::cInfo>` | 1 |
| `MtTypedArray<rQuestTextData::cTextData>` | 1 |
| `MtTypedArray<rSituationMsgCtrl::cSituationData>` | 1 |
| `MtTypedArray<rSoundBank>` | 1 |
| `MtTypedArray<rSoundEQ::cEQData>` | 1 |
| `MtTypedArray<rSoundMotionSe::cSoundMotionSeData>` | 1 |
| `MtTypedArray<rSoundReverb::cSoundReverbData>` | 1 |
| `MtTypedArray<rSoundSequenceSe::SequenceSe::Command>` | 1 |
| `MtTypedArray<rSoundSequenceSe::SequenceSe>` | 1 |
| `MtTypedArray<rSoundSource>` | 1 |
| `MtTypedArray<rSoundSubMixer::Fader>` | 1 |
| `MtTypedArray<rStageAdjoinList::cAdjoinInfo::cIndex>` | 1 |
| `MtTypedArray<rStageAdjoinList::cAdjoinInfo>` | 1 |
| `MtTypedArray<rStageAdjoinList::cJumpPosition>` | 1 |
| `MtTypedArray<rStageCustomPartsEx::AreaParam>` | 1 |
| `MtTypedArray<rTblMenuComm::cData>` | 1 |
| `MtTypedArray<rTblMenuComm::cDataList>` | 1 |
| `MtTypedArray<rTblMenuOption::cCaption>` | 1 |
| `MtTypedArray<rTblMenuOption::cCtgr>` | 1 |
| `MtTypedArray<rTblMenuOption::cData>` | 1 |
| `MtTypedArray<rTblMenuOption::cPulldown>` | 1 |
| `MtTypedArray<rTblMenuOption::cTab>` | 1 |
| `MtTypedArray<rTutorialDialogMessage::cDialogPage>` | 1 |
| `MtTypedArray<rTutorialList::cTutorialNode>` | 1 |
| `MtTypedArray<rTutorialQuestGroup::cGroup::cQuestId>` | 1 |
| `MtTypedArray<rTutorialQuestGroup::cGroup>` | 1 |
| `MtTypedArray<rWaypoint2::cRoute2>` | 1 |
| `MtTypedArray<rWaypoint::cPoint>` | 1 |
| `MtTypedArray<rWaypoint::cRoute>` | 1 |
| `MtVector2` | 3 |
| `MtVector3` | 67 |
| `MtVector4` | 5 |

## Renderer types

| Type | Resource classes reaching it |
| --- | --- |
| `cDraw::BRANCH_STATE` | 1 |
| `cDraw::CMD_BRANCH` | 1 |
| `cDraw::CONTEXT` | 1 |
| `cDraw::GEOM_STATE` | 1 |
| `cDraw::STATE_CUE` | 1 |
| `cDraw::TAG` | 1 |
| `nDraw::Animation::ANIMATION_LIST` | 1 |
| `nDraw::CommandCache` | 3 |
| `nDraw::FORMAT_TYPE` | 1 |
| `nDraw::IndexBuffer` | 4 |
| `nDraw::Material` | 6 |
| `nDraw::Material::STATE` | 1 |
| `nDraw::OBJECT` | 1 |
| `nDraw::OBJECT_INFO` | 1 |
| `nDraw::SHADER_STATE` | 1 |
| `nDraw::Texture` | 4 |
| `nDraw::VertexBuffer` | 8 |

## Runtime references

| Type | Resource classes reaching it |
| --- | --- |
| `cUnit` | 2 |
| `uBaseModel` | 2 |
| `uDDOModel` | 1 |
| `uModel` | 2 |

<!-- data-model:generated end -->
