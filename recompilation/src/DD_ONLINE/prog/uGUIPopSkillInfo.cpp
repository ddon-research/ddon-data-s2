// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIPopSkillInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Skill.h"
#include "cAcquirementData.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAcquirement.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopSkillInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopSkillInfo::MyDTI uGUIPopSkillInfo::DTI("uGUIPopSkillInfo", &::uGUIBase::DTI, 2656ul, 0u, 0u);

MtObject* uGUIPopSkillInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPopSkillInfo(false);
}

void* uGUIPopSkillInfo::operator new(size_t sz, u32 align) {
    return uGUIPopSkillInfo::getAllocator()->memAlloc(sz, align, uGUIPopSkillInfo::DTI.getID());
}

uGUIPopSkillInfo::uGUIPopSkillInfo(bool isChatSubMenu) : uGUIBase(0u, isChatSubMenu), mMode(0u), mpInstNull(static_cast<cGUIInstNull*>(nullptr)), mpGMDAbilityInfo(static_cast<rGUIMessage*>(nullptr)), mpGMDRes(static_cast<rGUIMessage*>(nullptr)), mpGUIRes(static_cast<rGUI*>(nullptr)), mpInstNullLvIcon(static_cast<cGUIInstNull*>(nullptr)), mpObjMsgTerm02(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTerm01(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTerm00(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTermTitle(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgCaptionText(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgCaptionTitle(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgEffectText(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgEffectTitle(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLvVal(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLv(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTitle(static_cast<cGUIObjMessage*>(nullptr)) {
    mBaseF = mBaseF | 80u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIPopSkillInfo"), 0u, false);
}

uGUIPopSkillInfo::~uGUIPopSkillInfo() {
    if (mpGMDAbilityInfo != nullptr) {
        mpGMDAbilityInfo->release();
        mpGMDAbilityInfo = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopSkillInfo::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPopSkillInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_SKILL_INFO_GUI"), 129u, 1430119094l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpGMDAbilityInfo == nullptr) && ((mpGMDAbilityInfo = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ABILITY_INFO_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPopSkillInfo::kill() {
    this->uGUIBase::kill();
}

void uGUIPopSkillInfo::move() {
    this->uGUIBase::move();
}

void uGUIPopSkillInfo::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
        cGUIInstance* t1 = getInstance(11u, false);
        mpInstNull = static_cast<cGUIInstNull*>(t1);
        setInstNull(static_cast<cGUIInstNull*>(t1), true);
        cGUIInstance* t2 = getInstance(472u, false);
        cGUIInstance* t3 = getInstance(613u, false);
        mIcon.setup(static_cast<uGUIBase*>(this), t2, t3, getInstance(473u, false));
        mIcon.setLevelVisible(false);
        mpObjMsgTitle = static_cast<cGUIObjMessage*>(getObjectFromId(614u, 3u));
        cGUIInstance* pInst = getInstance(370u, false);
        mpObjMsgName = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 2u));
        mpObjMsgLv = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 13u));
        mpObjMsgLvVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 36u));
        cGUIInstance* t4 = getInstance(372u, false);
        mpInstNullLvIcon = static_cast<cGUIInstNull*>(t4);
        setInstanceVisible(t4, false);
        cGUIInstance* t5 = getInstance(117u, false);
        mpObjMsgEffectTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 23u));
        mpObjMsgEffectText = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 28u));
        mpObjMsgCaptionTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 30u));
        mpObjMsgCaptionText = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 32u));
        mpObjMsgTermTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 34u));
        mpObjMsgTerm00 = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 35u));
        mpObjMsgTerm01 = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 37u));
        mpObjMsgTerm02 = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 38u));
    } else {
        cGUIInstance* t1 = getInstance(11u, false);
        mpInstNull = static_cast<cGUIInstNull*>(t1);
        setInstNull(static_cast<cGUIInstNull*>(t1), true);
        cGUIInstance* t2 = getInstance(472u, false);
        cGUIInstance* t3 = getInstance(613u, false);
        mIcon.setup(static_cast<uGUIBase*>(this), t2, t3, getInstance(473u, false));
        mIcon.setLevelVisible(false);
        mpObjMsgTitle = static_cast<cGUIObjMessage*>(getObjectFromId(614u, 3u));
        cGUIInstance* pInst = getInstance(370u, false);
        mpObjMsgName = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 2u));
        mpObjMsgLv = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 13u));
        mpObjMsgLvVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 36u));
        cGUIInstance* t4 = getInstance(372u, false);
        mpInstNullLvIcon = static_cast<cGUIInstNull*>(t4);
        setInstanceVisible(t4, false);
        cGUIInstance* t5 = getInstance(117u, false);
        mpObjMsgEffectTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 23u));
        mpObjMsgEffectText = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 28u));
        mpObjMsgCaptionTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 30u));
        mpObjMsgCaptionText = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 32u));
        mpObjMsgTermTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 34u));
        mpObjMsgTerm00 = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 35u));
        mpObjMsgTerm01 = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 37u));
        mpObjMsgTerm02 = static_cast<cGUIObjMessage*>(getObjectFromId(t5, 38u));
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopSkillInfo::updateMove);
}

void uGUIPopSkillInfo::updateMove() {
    mIcon.uGUIBase::cReferenceUIIconSkill::update();
}

__attribute__((weak)) void uGUIPopSkillInfo::setupInfo(u32 type, u32 job_id, u32 id, u32 lv, bool isPlayer, u32 need_pl_lv, u32 now_pl_lv, u32 need_jp, u32 now_jp) {
    DDON_STUB("uGUIPopSkillInfo::setupInfo")
    /* stub */
}

const MtDTI& uGUIPopSkillInfo::getDTI() const {
    return uGUIPopSkillInfo::DTI;
}

