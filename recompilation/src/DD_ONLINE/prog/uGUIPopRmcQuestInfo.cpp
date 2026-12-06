// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGUIPopRmcQuestInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "nQuest.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPopRmcQuestInfo::getDTI() const {
    return uGUIPopRmcQuestInfo::DTI;
}

void* uGUIPopRmcQuestInfo::operator new(size_t sz, u32 align) {
    return uGUIPopRmcQuestInfo::getAllocator()->memAlloc(sz, align, uGUIPopRmcQuestInfo::DTI.getID());
}

uGUIPopRmcQuestInfo::~uGUIPopRmcQuestInfo() {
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

void uGUIPopRmcQuestInfo::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPopRmcQuestInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_BNSINFO_GUI"), 129u, 1419228881l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPopRmcQuestInfo::setup() {
    DDON_STUB("uGUIPopRmcQuestInfo::setup")
    /* stub */
}

void uGUIPopRmcQuestInfo::kill() {
    this->uGUIBase::kill();
}

__attribute__((weak)) void uGUIPopRmcQuestInfo::setScheduleId(nQuest::SCHEDULE_ID schedule_id, nQuest::QUEST_TYPE quest_type) {
    DDON_STUB("uGUIPopRmcQuestInfo::setScheduleId")
    /* stub */
}

__attribute__((weak)) void uGUIPopRmcQuestInfo::updateInit() {
    DDON_STUB("uGUIPopRmcQuestInfo::updateInit")
    /* stub */
}

void uGUIPopRmcQuestInfo::updateWait() {
    // Approximate from the ELF
    if (mMain.mIsChangePage) {
        mMain.mTimer = mMain.mTimer - mDeltaTime;
        if (0.0f >= mMain.mTimer) {
            setupItem();
        }
    }
    for (unsigned int i0_3 = 0; i0_3 <= 5u; i0_3 += 1u) {
        if (mMain.mItem[i0_3].mpInstNull == nullptr) {
            break;
        } else {
            if ((mMain.mItem[i0_3].mpInstNull->mAttr & 1u) == 0) {
                break;
            } else {
                mMain.mItem[i0_3].mCharge.uGUIBase::cReferenceUIChargesInfo::update();
            }
        }
    }
}

__attribute__((weak)) void uGUIPopRmcQuestInfo::setupItem() {
    DDON_STUB("uGUIPopRmcQuestInfo::setupItem")
    /* stub */
}

__attribute__((weak)) bool uGUIPopRmcQuestInfo::setupUnknown(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    DDON_STUB("uGUIPopRmcQuestInfo::setupUnknown")
    return {};
}

__attribute__((weak)) bool uGUIPopRmcQuestInfo::setupArea(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    setObjectMessage(bonus.mpObjMsgBonus,
                     static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 54u),
                     0u, false);
    
    MtString mTempStr;
    mTempStr.format("%.1f", static_cast<f32>(mData.getAreaBonusRate()) / 100.0f);
    setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAreaNameFromId(mData.getAreaId()));
    setMsgAnalyzerWork(1u, mTempStr.ptr());
    
    setObjectMessage(bonus.mpObjMsgExp,
                     static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 94u),
                     0u, false);
    return setupBonusPos(bonus);
}

__attribute__((weak)) bool uGUIPopRmcQuestInfo::setupParty(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    DDON_STUB("uGUIPopRmcQuestInfo::setupParty")
    return {};
}

__attribute__((weak)) bool uGUIPopRmcQuestInfo::setupRaid(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    DDON_STUB("uGUIPopRmcQuestInfo::setupRaid")
    return {};
}

__attribute__((weak)) bool uGUIPopRmcQuestInfo::setupOptionCourse(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    DDON_STUB("uGUIPopRmcQuestInfo::setupOptionCourse")
    return {};
}

__attribute__((weak)) bool uGUIPopRmcQuestInfo::setupBonusPos(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    DDON_STUB("uGUIPopRmcQuestInfo::setupBonusPos")
    return {};
}

inline uGUIPopRmcQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopRmcQuestInfo::MyDTI uGUIPopRmcQuestInfo::DTI("uGUIPopRmcQuestInfo", &::uGUIBase::DTI, 4704ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopRmcQuestInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPopRmcQuestInfo;
}

