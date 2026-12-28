// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGaugeNpc.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cGUIExtNetMgr.h"
#include "cGUIFloorManager.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cState.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpOcdCtrl.h"
#include "cpOmComponent.h"
#include "cpStateManager.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rOmParam.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "sReward.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const MtColor FriendColor(0xffa0f0c8);

static const MtColor FriendAmbientColor(0x00148228);

static const MtColor ClanMemberColor(0xff82c8fa);

static const MtColor ClanMemberAmbientColor(0x000a2896);

MtObject* uGUIGaugeNpcBase::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeNpcBase;
}

uGUIGaugeNpcBase::MODE uGUIGaugeNpcBase::GetMode(uDDOModel* unit) {
    MODE mode = MODE_INVALID;
    if (unit != nullptr && unit->isEnable()) {
        if (unit->isCharacter()) {
            if (unit->isPlayer()) {
                uPlayer* const my_player = sPlayerManager::getInstance()->mpMyPlayer;
                if (unit == my_player) {
                    mode = MODE_PLAYER;
                } else {
                    cContextInstHm* const context = unit->getContextInterface().getContextInstHm();
                    if (context != nullptr && context->isValid()) {
                        const u32 character_id = cContextInterface::getPlCharacterId(context);
                        if (sContextManager::getInstance()->isPartyMember(character_id, 0)) {
                            mode = MODE_CHARACTER_LIFE;
                        } else {
                            mode = MODE_CHARACTER;
                        }
                    }
                }
            } else if (unit->mIsPawn) {
                mode = MODE_CHARACTER_LIFE;
            } else {
                uControl* const ctrl = unit->getCtrl();
                if (ctrl != nullptr && ctrl->mCtrlType == 16) {
                    uControlNpc* const ctrl_npc = static_cast<uControlNpc*>(ctrl);
                    if (ctrl_npc->isAttend()) {
                        mode = MODE_DEFENCE;
                    } else {
                        mode = MODE_NPC;
                    }
                }
            }
        } else if (unit->isOmModel()) {
            mode = MODE_OM;
        }
    }
    return mode;
}

uGUIGaugeNpcBase::~uGUIGaugeNpcBase() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeNpcBase::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GAUGE_NPC_GUI"), 129u, 1456742344l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIGaugeNpcBase::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGaugeNpcBase::move() {
    this->uGUIBase::move();
    mWorldOffset = MtVector3::Zero;
}

void uGUIGaugeNpcBase::moveAfter() {
    this->uGUIBase::moveAfter();
    if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
        setPriority(mPrioIssueIdx, true);
    }
}

void uGUIGaugeNpcBase::draw(cDraw* pDraw) {
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
            this->uGUIBase::draw(pDraw);
        }
    } else {
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIGaugeNpcBase::updatePtr() {
    if (mpUnit != nullptr) {
        if (!mpUnit->isEnable()) {
            mpUnit = nullptr;
            mpHuman = nullptr;
        }
    } else {
        mpHuman = nullptr;
    }
}

void uGUIGaugeNpcBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWorldOffset = offset;
}

void uGUIGaugeNpcBase::setUnit(uDDOModel* pUnit) {
    mpUnit = pUnit;
    if (pUnit != nullptr) {
        if (pUnit->mIsHuman) {
            mpHuman = static_cast<uHuman*>(pUnit);
        } else {
            mpHuman = nullptr;
        }
    } else {
        mpHuman = nullptr;
    }
}

void uGUIGaugeNpcBase::setupInstances() {
    mpINST_Null = static_cast<cGUIInstNull*>(getInstance(467u, false));
    mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(370u, false));
    mpINST_target = static_cast<cGUIInstAnimation*>(getInstance(508u, false));
    mpINST_msg_name = static_cast<cGUIInstAnimation*>(getInstance(356u, false));
    mpINST_msg_npcname = static_cast<cGUIInstAnimation*>(getInstance(492u, false));
    mpINST_fix_gaugepc = static_cast<cGUIInstAnimation*>(getInstance(476u, false));
    mpINST_fix_icon00 = static_cast<cGUIInstAnimation*>(getInstance(445u, false));
    mpINST_fix_icon_quest = static_cast<cGUIInstAnimation*>(getInstance(509u, false));
    mpINST_autorun_icon = static_cast<cGUIInstAnimation*>(getInstance(0x1FEu, false));
    mpINST_fix_classicon = static_cast<cGUIInstAnimation*>(getInstance(485u, false));
    mpINST_areamaster_icon = static_cast<cGUIInstAnimation*>(getInstance(514u, false));
    mpINST_sos_icon = static_cast<cGUIInstAnimation*>(getInstance(516u, false));
    cGUIInstance* t0 = getInstance(511u, false);
    if ((mpINST_Null_charges = static_cast<cGUIInstNull*>(t0)) != nullptr) {
        t0->setVisible(false);
        if (mpINST_Null_charges != nullptr) {
            mpINST_Null_charges->setExecute(false);
        }
    }
    mpINST_fix_jyoutais.elems[0] = static_cast<cGUIInstAnimation*>(getInstance(506u, false));
    mpINST_fix_jyoutais.elems[1] = static_cast<cGUIInstAnimation*>(getInstance(507u, false));
}

bool uGUIGaugeNpcBase::updatePos(const uDDOModel* unit) {
    bool is_visible = false;
    if (unit == nullptr || !unit->isEnable()) {
        return is_visible;
    }
    cGUIInstNull* const inst_null = mpINST_Null;
    if (inst_null == nullptr) {
        return is_visible;
    }
    mPrioPos = CalcUiPos(unit);
    const MtVector4 vEndPos = nGUI::getScreenPos(mPrioPos - mWorldOffset, sCamera::VIEWPORT_0, nullptr);
    inst_null->setPosition(vEndPos);
    if (vEndPos.z < 0.0f) {
        return is_visible;
    }
    setUpdateMatrix(true);
    calcMatrix(sCamera::getInstance()->getRegion(sCamera::VIEWPORT_0));
    const MtRect bounding_box = inst_null->getBoundingBox2D();
    const MtRect screen_size = sRender::getInstance()->getScreenSize();
    is_visible = screen_size.intersect(bounding_box);
    return is_visible;
}

MtObject* uGUIGaugeNpc::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeNpc;
}

void* uGUIGaugeNpc::operator new(size_t sz, u32 align) {
    return uGUIGaugeNpc::getAllocator()->memAlloc(sz, align, uGUIGaugeNpc::DTI.getID());
}

uGUIGaugeNpc::uGUIGaugeNpc() {
    memset(&mData, 0, sizeof(mData));
    mMode = uGUIGaugeNpcBase::MODE_INVALID;
    mModeOld = uGUIGaugeNpcBase::MODE_INVALID;
    mHeadUiType = nGUIExt::HEAD_UI_TYPE_INVALID;
    mForceVisible = true;
    mIsDrawTargetIcon = false;
    mOmWarpIndex = 0u;
    mOmWarpFrame = 60.0f;
    mOmWarpNum = 0u;
    mDownRno = 0u;
    mMarginIconStatus = 0;
    mOffsetIconStatus = 0;
    mOnlineIconWidth = 0.0f;
    mMarginIconOnline = 0;
    mSosIconAlpha = 0.1f;
}

uGUIGaugeNpc::~uGUIGaugeNpc() {
}

void uGUIGaugeNpc::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPlay(true);
    setFlowAndInit(16, false);
    setupInstances();
    getCastObject(mData.mpOBJ_msg_name_m_name, mpINST_msg_name, 2);
    getCastObject(mData.mpOBJ_msg_npcname_m_npcname, mpINST_msg_npcname, 3);
    getCastObject(mData.mpOBJ_fix_icon00_f_icon, mpINST_fix_icon00, 5);
    getCastObject(mData.mpOBJ_fix_icon00_base, mpINST_fix_icon00, 6);
    getCastObject(mData.mpOBJ_fix_gaugepc_ColorAdjust, mpINST_fix_gaugepc, 80);
    getCastObject(mData.mpOBJ_fix_gaugepc_m_name, mpINST_fix_gaugepc, 2);
    getCastObject(mData.mpOBJ_fix_gaugepc_Null_hp, mpINST_fix_gaugepc, 8);
    getCastObject(mData.mpOBJ_fix_gaugepc_fix_life, mpINST_fix_gaugepc, 4);
    getCastObject(mData.mpOBJ_fix_gaugepc_fix_life_dying, mpINST_fix_gaugepc, 82);
    getCastObject(mData.mpOBJ_fix_gaugepc_fix_ailment00, mpINST_fix_gaugepc, 72);
    getCastObject(mData.mpOBJ_fix_gaugepc_fix_life_siro00, mpINST_fix_gaugepc, 6);
    getCastObject(mData.mpOBJ_fix_gaugepc_Null_timer, mpINST_fix_gaugepc, 21);
    getCastObject(mData.mpOBJ_fix_gaugepc_fix_timer, mpINST_fix_gaugepc, 22);
    getCastObject(mData.mpOBJ_fix_gaugepc_Null_rescue, mpINST_fix_gaugepc, 77);
    getCastObject(mData.mpOBJ_fix_gaugepc_f_rescue, mpINST_fix_gaugepc, 78);
    getCastObject(mData.mpOBJ_sos_icon_ColorAdjust, mpINST_sos_icon, 35);
    cGUIObjTexture* obj_fix_icon_online_f_icon;
    getCastObject(obj_fix_icon_online_f_icon, mpINST_fix_classicon, 3);
    mOnlineIconWidth = cGUIUtility::getSize(obj_fix_icon_online_f_icon).x;
    mMarginIconOnline = getVariableInitParamS32FromId(94);
    mMarginIconStatus = getVariableInitParamS32FromId(95);
    mOffsetIconStatus = getVariableInitParamS32FromId(96);
    mIconQuest.setup(this, mpINST_fix_icon_quest);
    mIconOnlineStatus.setup(this, mpINST_fix_classicon);
    mChargesInfo.setup(this, getInstance(512, false), 0);
    mChargesInfo.setVisible(false);
    const nGpCourse::E_GP_COURSE_EFFECT gp_course_effects[2] = { nGpCourse::GP_COURSE_EFFECT_PAWN_AUTO_RESCUE, nGpCourse::GP_COURSE_EFFECT_PAWN_RESCUE_MOTION_SHORTEN };
    const u32 disp_flags = cReferenceUIChargesInfo::DISPF_CHKCHARGES | cReferenceUIChargesInfo::DISPF_CENTER | cReferenceUIChargesInfo::DISPF_CHKCH_ALWAYS;
    for (u32 i = 0; i < 2; ++i) {
        const nGpCourse::E_GP_COURSE_EFFECT gp_course_effect = gp_course_effects[i];
        mChargesInfo.addData(gp_course_effect, disp_flags, nullptr);
    }
    for (u32 i = 0; i < 2; ++i) {
        mStatusIcons[i].setup(mpINST_fix_jyoutais[i]);
    }
    cGUIUtility::setAnalyzeTag(mData.mpOBJ_msg_name_m_name, false);
    cGUIUtility::setAnalyzeTag(mData.mpOBJ_msg_npcname_m_npcname, false);
    cGUIUtility::setAnalyzeTag(mData.mpOBJ_fix_gaugepc_m_name, false);
    cGUIUtility::setVisible(mpINST_fix_icon00, false);
    cGUIUtility::setExecute(mpINST_fix_icon00, false);
    cGUIUtility::setVisible(mpINST_autorun_icon, false);
    cGUIUtility::setExecute(mpINST_autorun_icon, false);
    cGUIUtility::setVisible(mpINST_fix_classicon, false);
    cGUIUtility::setExecute(mpINST_fix_classicon, false);
    cGUIUtility::setVisible(mpINST_areamaster_icon, false);
    cGUIUtility::setExecute(mpINST_areamaster_icon, false);
    cGUIUtility::setVisible(mpINST_sos_icon, false);
    cGUIUtility::setExecute(mpINST_sos_icon, false);
    mIconQuest.setVisible(false);
    mIconQuest.setExecute(false);
    cGUIUtility::setVisible(mpINST_Null_all, false);
    cGUIUtility::setExecute(mpINST_Null_all, false);
    setMode(mMode);
    setNextFunc(&uGUIGaugeNpc::updateInit);
}

void uGUIGaugeNpc::setMode(uGUIGaugeNpcBase::MODE mode) {
    if (static_cast<unsigned int>(mode - 1) <= 5) {
        mMode = mode;
    }
}

void uGUIGaugeNpc::updateInit() {
    updateMode();
    updateDisp();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeNpc::updateWait);
}

void uGUIGaugeNpc::draw(cDraw* pDraw) {
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
            this->uGUIBase::draw(pDraw);
        }
    } else {
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIGaugeNpc::resetMode(uGUIGaugeNpcBase::MODE mode) {
    mModeOld = MODE_INVALID;
    mMode = mode;
}

void uGUIGaugeNpc::setObjectName(MT_CTSTR name) {
    if (name != nullptr) {
        if (name != (&mObjectName.mStr[0])) {
            size_t t0 = strlen(name);
            mObjectName.mLength = (static_cast<int>(t0) <= 127) ? static_cast<unsigned int>(t0) : 127u;
            if (((static_cast<int>(t0) <= 127) ? static_cast<unsigned int>(t0) : 127u) != 0) {
                memcpy(static_cast<void*>(&mObjectName.mStr[0]), static_cast<const void*>(name), (static_cast<int>(t0) <= 127) ? static_cast<unsigned int>(t0) : 127u);
                mObjectName.mStr[(static_cast<int>(t0) <= 127) ? static_cast<unsigned int>(t0) : 127u] = 0;
            } else {
                mObjectName.mStr[0] = 0;
            }
        }
    } else {
        mObjectName.mStr[0] = 0;
        mObjectName.mLength = 0;
    }
}

void uGUIGaugeNpc::setTitleName(MT_CTSTR name) {
    if (name != nullptr) {
        if (name != (&mTitleName.mStr[0])) {
            size_t t0 = strlen(name);
            mTitleName.mLength = (static_cast<int>(t0) <= 127) ? static_cast<unsigned int>(t0) : 127u;
            if (((static_cast<int>(t0) <= 127) ? static_cast<unsigned int>(t0) : 127u) != 0) {
                memcpy(static_cast<void*>(&mTitleName.mStr[0]), static_cast<const void*>(name), (static_cast<int>(t0) <= 127) ? static_cast<unsigned int>(t0) : 127u);
                mTitleName.mStr[(static_cast<int>(t0) <= 127) ? static_cast<unsigned int>(t0) : 127u] = 0;
            } else {
                mTitleName.mStr[0] = 0;
            }
        }
    } else {
        mTitleName.mStr[0] = 0;
        mTitleName.mLength = 0;
    }
}

__attribute__((weak)) void uGUIGaugeNpc::updateMode() {
    DDON_STUB("uGUIGaugeNpc::updateMode")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeNpc::updateDisp() {
    DDON_STUB("uGUIGaugeNpc::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeNpc::updateWait() {
    DDON_STUB("uGUIGaugeNpc::updateWait")
    /* stub */
}

bool uGUIGaugeNpc::checkFloorGroup() const {
    bool is_my_player_floor_group = false;
    if (mMode == MODE_PLAYER) {
        is_my_player_floor_group = true;
    } else if (mpUnit != nullptr && mpUnit->isEnable()) {
        cGUIFloorManager* const floor_manager = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorManager();
        const s32 hit_floor_group_no = floor_manager != nullptr ? floor_manager->getHitFloorGroupNo() : cGUIFloorManager::DISABLE_GROUP;
        if (mMode == MODE_OM && mpUnit->isOmModel()) {
            uOmModel* const om_model = static_cast<uOmModel*>(mpUnit);
            cOmControl* const om_ctrl = om_model->mOmComp.mpOmControl;
            if (om_ctrl != nullptr) {
                const s32 om_gloor_group_no = om_ctrl->mFloorGroupNo;
                is_my_player_floor_group = om_gloor_group_no == cGUIFloorManager::DISABLE_GROUP || om_gloor_group_no == hit_floor_group_no;
            }
        } else {
            cContextInstance* const unit_context = mpUnit->getContextInst();
            if (unit_context != nullptr && unit_context->isValid()) {
                const s32 unit_floor_group_no = cContextInterface::getFloorGroupNo(unit_context);
                is_my_player_floor_group = unit_floor_group_no == cGUIFloorManager::DISABLE_GROUP || unit_floor_group_no == hit_floor_group_no;
            }
        }
    }
    return is_my_player_floor_group;
}

__attribute__((weak)) void uGUIGaugeNpc::updateName() {
    DDON_STUB("uGUIGaugeNpc::updateName")
    /* stub */
}

void uGUIGaugeNpc::updateHpGauge(cContextInstHm* context) {
    const f32 hp_max_rate = cGUIUtility::GetCurseHpRate(mpHuman);
    cGUIUtility::SetCurseGaugeObj(mData.mpOBJ_fix_gaugepc_fix_ailment00, hp_max_rate);
    const f32 hp_max = static_cast<f32>(cContextInterface::getHpMax(context, nullptr, 0)) / hp_max_rate;
    if (hp_max > 0.0f) {
        const f32 hp = static_cast<f32>(cContextInterface::getHp(context, nullptr, 0));
        const f32 hp_percent = hp * 100.0f / hp_max;
        if (hp_percent > 30.0f) {
            cGUIUtility::setVisible(mData.mpOBJ_fix_gaugepc_fix_life, true);
            cGUIUtility::setVisible(mData.mpOBJ_fix_gaugepc_fix_life_dying, false);
            setStatusGauge(mData.mpOBJ_fix_gaugepc_fix_life, nullptr, hp, hp_max, true);
        } else {
            cGUIUtility::setVisible(mData.mpOBJ_fix_gaugepc_fix_life, false);
            cGUIUtility::setVisible(mData.mpOBJ_fix_gaugepc_fix_life_dying, true);
            setStatusGauge(mData.mpOBJ_fix_gaugepc_fix_life_dying, nullptr, hp, hp_max, true);
        }
        const f32 hp_while = static_cast<f32>(cContextInterface::getHpWhite(context, nullptr));
        setStatusGauge(mData.mpOBJ_fix_gaugepc_fix_life_siro00, nullptr, hp_while, hp_max, true);
    }
}

bool uGUIGaugeNpc::isVisibleAreaMasterIcon(u32 npcId) {
    if (sNpcManager::getInstance()->isHaveEnableFunction(npcId, 21u)) {
        if (mpUnit != nullptr) {
            uControlNpc* t0 = mpUnit->getCtrlNpc();
            if (t0 != nullptr) {
                if (t0->isDispClassName()) {
                    const u32 area_id = sGame::getInstance()->getArea(static_cast<MtVector3*>(nullptr));
                    u32 v0_1 = static_cast<sGUIExt*>(sGUI::getInstance())->mAreaPointList.size();
                    if (v0_1 == 0) {
                        return false;
                    } else {
                        MtObject* * v0_2 = static_cast<sGUIExt*>(sGUI::getInstance())->mAreaPointList.getBuffer();
                        for (unsigned int i0_3 = 0;;) {
                            if (v0_2[static_cast<int>(i0_3)] != nullptr) {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_3)]) + 8)) == area_id) {
                                    return (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_3)]) + 28)) != 0;
                                }
                            }
                            if ((i0_3 + 1u) < v0_1) {
                                i0_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

void uGUIGaugeNpc::updateOmInfo() {
    if (mpUnit == nullptr || !mpUnit->isEnable() || !mpUnit->isOmModel()) {
        return;
    }
    uOmModel* const om_model = static_cast<uOmModel*>(mpUnit);
    cOmComponent& omComp = om_model->mOmComp;
    cOmControl* const pOmCtrl = omComp.mpOmControl;
    const u32 stat = pOmCtrl != nullptr ? pOmCtrl->mLot.mListStat : 0;
    u32 scheduleId = sQuestManagerExt::getInstance()->getQuestTargetOmScheduleId(om_model);
    mIconQuest.setSdlId(scheduleId, 1, nullptr);
    s32 icon_frame = -1;
    if (omComp.isOnFlag  (0x80000)) {
        if (stat == 1 || stat == 2) {
            icon_frame = 0;
        }
    } else if (omComp.isOnFlag(0x100000)) {
        if (stat == 1 || stat == 2) {
            icon_frame = 2;
        }
    } else if (omComp.isOnFlag(2)) {
        if (checkClosedByOmCtrl(pOmCtrl)) {
            icon_frame = 1;
        }
    }
    if (icon_frame != -1) {
        cGUIUtility::setCurrentFrame(mData.mpOBJ_fix_icon00_f_icon, static_cast<f32>(icon_frame), true);
        cGUIUtility::setCurrentFrame(mData.mpOBJ_fix_icon00_base, 0.0f, true);
        cGUIUtility::setVisible(mpINST_fix_icon00, true);
        cGUIUtility::setExecute(mpINST_fix_icon00, true);
        cGUIUtility::setVisible(mData.mpOBJ_fix_icon00_f_icon, true);
    } else {
        cGUIUtility::setVisible(mpINST_fix_icon00, false);
        cGUIUtility::setExecute(mpINST_fix_icon00, false);
    }
}

void uGUIGaugeNpc::updateOmWarpNames() {
    cpOmWarp* const om_warp = getOmWarpComponent();
    if (om_warp != nullptr) {
        u32 disp_num = 0;
        for (u32 i = 0; i < om_warp->mWarpNum; i++) {
            const cpOmWarp::stWarpParam* const param = om_warp->getWarpParam(i);
            if (param != nullptr && om_warp->IsValidWarpParam(*param)) {
                MtString stg_name;
                u8 level = 0;
                om_warp->getStageName(stg_name, level, param);
                if (level != 0) {
                    MtString str;
                    str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 38);
                    str.format(str, level);
                    mOmWarpNames[disp_num].format("%s\n%s", str.ptr(), stg_name.ptr());
                } else {
                    mOmWarpNames[disp_num].format("%s", stg_name.ptr());
                }
                disp_num++;
            }
        }
        mOmWarpNum = disp_num;
        const f32 om_warp_frame = mOmWarpFrame + getDeltaTime();
        if (om_warp_frame < 60.0f) {
            mOmWarpFrame = om_warp_frame;
        } else {
            mOmWarpFrame = 0.0f;
            mOmWarpIndex = disp_num != 0 ? (mOmWarpIndex + 1) % disp_num : 0;
            setOmWarpName(mOmWarpIndex);
        }
    } else {
        mOmWarpNum = 0;
        setTitleName("");
    }
}

void uGUIGaugeNpc::setNameColor() {
    switch (static_cast<unsigned int>(mMode - 1)) {
        case 0:
        {
            if (mData.mpOBJ_fix_gaugepc_ColorAdjust != nullptr) {
                mData.mpOBJ_fix_gaugepc_ColorAdjust->mAmbientColor.rgba = mNameAmbientColor.rgba;
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_fix_gaugepc_m_name), mNameColor);
            } else {
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_fix_gaugepc_m_name), mNameColor);
            }
            break;
        }
        case 1:
        {
            if (mData.mpOBJ_fix_gaugepc_ColorAdjust != nullptr) {
                mData.mpOBJ_fix_gaugepc_ColorAdjust->mAmbientColor.rgba = mNameAmbientColor.rgba;
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_fix_gaugepc_m_name), mNameColor);
            } else {
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_fix_gaugepc_m_name), mNameColor);
            }
            break;
        }
        case 2:
        {
            if (mpINST_msg_name != nullptr) {
                mpINST_msg_name->mAmbientColor.rgba = mNameAmbientColor.rgba;
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_name_m_name), mNameColor);
            } else {
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_name_m_name), mNameColor);
            }
            break;
        }
        case 3:
        {
            if (mpINST_msg_name != nullptr) {
                mpINST_msg_name->mAmbientColor.rgba = mNameAmbientColor.rgba;
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_name_m_name), mNameColor);
                if (mpINST_msg_npcname != nullptr) {
                    mpINST_msg_npcname->mAmbientColor.rgba = mNameAmbientColor.rgba;
                    setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_npcname_m_npcname), mNameColor);
                } else {
                    setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_npcname_m_npcname), mNameColor);
                }
            } else {
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_name_m_name), mNameColor);
                if (mpINST_msg_npcname != nullptr) {
                    mpINST_msg_npcname->mAmbientColor.rgba = mNameAmbientColor.rgba;
                    setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_npcname_m_npcname), mNameColor);
                } else {
                    setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_npcname_m_npcname), mNameColor);
                }
            }
            break;
        }
        case 4:
        {
            if (mpINST_msg_npcname != nullptr) {
                mpINST_msg_npcname->mAmbientColor.rgba = mNameAmbientColor.rgba;
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_npcname_m_npcname), mNameColor);
            } else {
                setMessageColor(static_cast<cGUIObject*>(mData.mpOBJ_msg_npcname_m_npcname), mNameColor);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIGaugeNpc::setOmWarpName(u32 warpIndex) {
    if (mOmWarpNum != 0) {
        if (warpIndex < mOmWarpNum) {
            MT_CTSTR name = mOmWarpNames[warpIndex];
            if (mTitleName.mStr != name) {
                const s32 length = static_cast<s32>(strlen(name));
                const s32 limit = 127;
                const s32& clamped = limit < length ? limit : length;
                mTitleName.mLength = static_cast<u32>(clamped);
                if (mTitleName.mLength != 0) {
                    memcpy(mTitleName.mStr, name, mTitleName.mLength);
                    mTitleName.mStr[mTitleName.mLength] = 0;
                } else {
                    mTitleName.mStr[0] = 0;
                }
            }
        } else {
            MT_CTSTR name = mOmWarpNames[0];
            if (mTitleName.mStr != name) {
                const s32 length = static_cast<s32>(strlen(name));
                const s32 limit = 127;
                const s32& clamped = limit < length ? limit : length;
                mTitleName.mLength = static_cast<u32>(clamped);
                if (mTitleName.mLength != 0) {
                    memcpy(mTitleName.mStr, name, mTitleName.mLength);
                    mTitleName.mStr[mTitleName.mLength] = 0;
                } else {
                    mTitleName.mStr[0] = 0;
                }
            }
        }
    } else {
        setTitleName("");
    }
}

u32 uGUIGaugeNpc::IOcdIcon::getOcdIconParamNum() const {
    return 2;
}

nGUIExt::OCD_ICON_CATEGORY uGUIGaugeNpc::IOcdIcon::getOcdIconCategory(u32 paramIndex) const {
    static const nGUIExt::OCD_ICON_CATEGORY categorys[2] = {
        static_cast<const nGUIExt::OCD_ICON_CATEGORY>(0),
        static_cast<const nGUIExt::OCD_ICON_CATEGORY>(1),
    };
    if (paramIndex <= 1u) {
        return categorys[paramIndex];
    } else {
        return nGUIExt::OCD_ICON_CATEGORY_NUM;
    }
}

nGUIExt::OcdIconParam& uGUIGaugeNpc::IOcdIcon::refOcdIconParam(u32 paramIndex) {
    return mOwner.mStatusInfos.elems[(paramIndex <= 1u) ? paramIndex : 0u].mParam;
}

bool uGUIGaugeNpc::IOcdIcon::isOcdActive(u32 ocdId) const {
    return mHuman.isAbnormalConditionActive(ocdId);
}

bool uGUIGaugeNpc::IOcdIcon::isOcdAccumulating(u32 ocdId) const {
    return false;
}

void uGUIGaugeNpc::IOcdIcon::setOcdIcon(u32 iconIndex, u32 ocdId, nGUIExt::OCD_ICON_ANIM iconAnim, f32 animFrame) {
    cGUIInstAnimation* const inst_anim = mOwner.mpINST_fix_jyoutais[iconIndex];
    if (inst_anim == nullptr) {
        return;
    }
    inst_anim->setVisible(true);
    inst_anim->setExecute(true);
    mOwner.mStatusIcons[iconIndex].set(ocdId);
    mOwner.setStatusIconPositionX(inst_anim, static_cast<s32>(iconIndex));
}

MtObject* uGUITouchTargetSelector::MyDTI::newInstance() const {
    return new (16u) uGUITouchTargetSelector;
}

void* uGUITouchTargetSelector::operator new(size_t sz, u32 align) {
    return uGUITouchTargetSelector::getAllocator()->memAlloc(sz, align, uGUITouchTargetSelector::DTI.getID());
}

uGUITouchTargetSelector::uGUITouchTargetSelector() : mpOBJ_target_m_key(nullptr), mpOBJ_target_left(nullptr), mpOBJ_target_right(nullptr), mpOBJ_target_center(nullptr) {
}

uGUITouchTargetSelector::~uGUITouchTargetSelector() {
}

void uGUITouchTargetSelector::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPlay(true);
    setFlowAndInit(16u, false);
    setupInstances();
    mpOBJ_target_m_key = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_target), 3u));
    mpOBJ_target_left = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_target), 4u));
    mpOBJ_target_right = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_target), 5u));
    mpOBJ_target_center = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_target), 6u));
    if (mpINST_Null_all != nullptr) {
        mpINST_Null_all->setVisible(false);
        if (mpINST_Null_all != nullptr) {
            mpINST_Null_all->setExecute(false);
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITouchTargetSelector::updateInit);
}

void uGUITouchTargetSelector::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITouchTargetSelector::updateWait);
}

__attribute__((weak)) void uGUITouchTargetSelector::updateWait() {
    DDON_STUB("uGUITouchTargetSelector::updateWait")
    /* stub */
}

const MtDTI& uGUIGaugeNpcBase::getDTI() const {
    return uGUIGaugeNpcBase::DTI;
}

const MtDTI& uGUIGaugeNpc::getDTI() const {
    return uGUIGaugeNpc::DTI;
}

const MtDTI& uGUITouchTargetSelector::getDTI() const {
    return uGUITouchTargetSelector::DTI;
}

inline uGUIGaugeNpcBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeNpcBase::MyDTI uGUIGaugeNpcBase::DTI("uGUIGaugeNpcBase", &::uGUIBase::DTI, 2432ul, 0u, 0u);

inline uGUIGaugeNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeNpc::MyDTI uGUIGaugeNpc::DTI("uGUIGaugeNpc", &::uGUIGaugeNpcBase::DTI, 4064ul, 0u, 0u);

inline uGUITouchTargetSelector::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUITouchTargetSelector::MyDTI uGUITouchTargetSelector::DTI("uGUITouchTargetSelector", &::uGUIGaugeNpcBase::DTI, 2480ul, 0u, 0u);

