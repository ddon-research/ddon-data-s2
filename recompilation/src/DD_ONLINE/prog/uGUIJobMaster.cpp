// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIJobMaster.h"
#include "Protocol/PacketData/JobMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Skill.h"
#include "cAcquirementData.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nHumanMsg.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sContextManager.h"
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

const MtDTI& uGUIJobMaster::getDTI() const {
    return uGUIJobMaster::DTI;
}

void* uGUIJobMaster::operator new(size_t sz, u32 align) {
    return uGUIJobMaster::getAllocator()->memAlloc(sz, align, uGUIJobMaster::DTI.getID());
}

__attribute__((noinline)) uGUIJobMaster::~uGUIJobMaster() {
    // Approximate from the ELF
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIJobMaster::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIJobMaster::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOBMASTER_GUI"), 129u, 1436533106l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_JMASTER_HB_GMD", 0u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 1u)) {
                    return loadGMDarc(getArcTag(0u), "RES_ID_JOB_INFO_GMD", 2u);
                }
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_JMASTER_HB_GMD", 0u)) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 1u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_JOB_INFO_GMD", 2u);
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUIJobMaster::setup() {
    DDON_STUB("uGUIJobMaster::setup")
    /* stub */
}

void uGUIJobMaster::kill() {
    this->uGUIBase::kill();
    static_cast<sGUIExt*>(sGUI::getInstance())->mpGUIJobMaster = nullptr;
}

__attribute__((weak)) void uGUIJobMaster::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUIJobMaster::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::setProcess(u32 process_id) {
    DDON_STUB("uGUIJobMaster::setProcess")
    /* stub */
}

void uGUIJobMaster::moveInput() {
    if (mFlowId != 6) {
        if ((mFlowId - 3u) <= 2u) {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
            }
            if (mpPulldownCtrl != nullptr) {
                mpPulldownCtrl->execute();
            }
            mList.mListCtrl.executeCtrl();
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
        }
    } else {
        mList.mPulldown.execute();
    }
}

void uGUIJobMaster::moveEvent() {
    // Approximate from the ELF
    if (static_cast<int>(getInputEvent()) <= 43) {
        if ((getInputEvent() - 9u) <= 3u) {
            adjustCursor();
        }
    } else {
        switch (getInputEvent() - 44u) {
            case 0:
            {
                mList.mPulldown.moveEvent();
                break;
            }
            case 1:
            {
                mList.mPulldown.moveEvent();
                break;
            }
            case 2:
            {
                mList.mPulldown.moveEvent();
                break;
            }
            case 4:
            {
                mList.mPulldown.moveEvent();
                break;
            }
            case 5:
            {
                mList.mPulldown.moveEvent();
                break;
            }
            case 6:
            {
                mList.mPulldown.moveEvent();
                break;
            }
            case 7:
            {
                mList.mPulldown.moveEvent();
                break;
            }
            case 22:
            {
                setFlowId(6u, true);
                break;
            }
            case 23:
            {
                setFlowId(7u, true);
                break;
            }
            case 24:
            {
                setFlowId(7u, true);
                break;
            }
            case 25:
            {
                if (mpTabCtrl != nullptr) {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    if (mpTabCtrl != nullptr) {
                        if (mpTabCtrl->getCurrentPos() != 0) {
                            if (mpTabCtrl->getCurrentPos() == 1) {
                                setFlowId(5u, true);
                            } else {
                                if (mpTabCtrl->getCurrentPos() == 2) {
                                    setFlowId(3u, true);
                                }
                            }
                        } else {
                            setFlowId(4u, true);
                        }
                    } else {
                        setFlowId(4u, true);
                    }
                } else {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    if (mpTabCtrl != nullptr) {
                        if (mpTabCtrl->getCurrentPos() != 0) {
                            if (mpTabCtrl->getCurrentPos() == 1) {
                                setFlowId(5u, true);
                            } else {
                                if (mpTabCtrl->getCurrentPos() == 2) {
                                    setFlowId(3u, true);
                                }
                            }
                        } else {
                            setFlowId(4u, true);
                        }
                    } else {
                        setFlowId(4u, true);
                    }
                }
                break;
            }
            case 26:
            {
                adjustCursor();
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void uGUIJobMaster::updateMove() {
    // Approximate from the ELF
    if (mFlowId == 6) {
        updatePulldown();
    } else {
        if (mFlowId == 2) {
            updateLoadWait();
        }
    }
    mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
    (&mMain.mTab)->update();
    mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
    (&mList.mListItem[0].mJobIcon)->update();
    mList.mListItem[0].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    (&mList.mListItem[1].mJobIcon)->update();
    mList.mListItem[1].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    (&mList.mListItem[2].mJobIcon)->update();
    mList.mListItem[2].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    (&mList.mListItem[3].mJobIcon)->update();
    mList.mListItem[3].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    (&mList.mListItem[4].mJobIcon)->update();
    mList.mListItem[4].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    (&mList.mListItem[5].mJobIcon)->update();
    mList.mListItem[5].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    (&mList.mListItem[6].mJobIcon)->update();
    mList.mListItem[6].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    (&mList.mListItem[7].mJobIcon)->update();
    mList.mListItem[7].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    (&mList.mListItem[8].mJobIcon)->update();
    mList.mListItem[8].mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
    mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
    (&mList.mJobIcon)->update();
    (&mList.mPulldown)->update();
    (&mInfo.mJobIcon)->update();
    mInfo.mSkillIcon.uGUIBase::cReferenceUIIconSkill::update();
}

void uGUIJobMaster::updateExit() {
    end();
}

__attribute__((weak)) void uGUIJobMaster::setupJob() {
    DDON_STUB("uGUIJobMaster::setupJob")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::setupSkill() {
    DDON_STUB("uGUIJobMaster::setupSkill")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::setupAbility() {
    DDON_STUB("uGUIJobMaster::setupAbility")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::addOrderInfo(MtTypedArray<uGUIJobMaster::cListInfo>& list, u32 type) {
    DDON_STUB("uGUIJobMaster::addOrderInfo")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::addReleaseInfo(MtTypedArray<uGUIJobMaster::cListInfo>& list, bool isSkill) {
    DDON_STUB("uGUIJobMaster::addReleaseInfo")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::setupList(MtTypedArray<uGUIJobMaster::cListInfo>& list) {
    DDON_STUB("uGUIJobMaster::setupList")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::adjustCursor() {
    DDON_STUB("uGUIJobMaster::adjustCursor")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::setupInfo() {
    DDON_STUB("uGUIJobMaster::setupInfo")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::updatePulldown() {
    // Approximate from the ELF
    if (mList.mPulldown.mState != uGUIBase::cReferenceUIPullDown::STATE_NONE) {
        return;
    }
    if (static_cast<unsigned int>(mList.mPulldown.mCursorIdx) <= 9) {
        unsigned int t0 = mList.mJobList[static_cast<unsigned int>(mList.mPulldown.mCursorIdx)];
        if (t0 == mJobId) {
            if (mpTabCtrl != nullptr) {
                if (mpTabCtrl->getCurrentPos() != 0) {
                    if (mpTabCtrl->getCurrentPos() == 1) {
                        setFlowId(5u, false);
                    } else {
                        if (mpTabCtrl->getCurrentPos() == 2) {
                            setFlowId(3u, false);
                        }
                    }
                } else {
                    setFlowId(4u, false);
                }
            } else {
                setFlowId(4u, false);
            }
        } else {
            mJobId = t0;
            mList.mJobIcon.set(t0);
            static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(mJobId);
            const u32 job_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mJobId));
            if (job_index <= 9u) {
                if (mOrderList[job_index].mLength != 0) {
                    setFlowId(2u, true);
                } else {
                    mRequestFlag = mRequestFlag | 2u;
                    if (mFlowId != 1) {
                        setFlowId(1u, true);
                        requestServerNext();
                    }
                }
            } else {
                setFlowId(2u, true);
            }
        }
    } else {
        if (mpTabCtrl != nullptr) {
            if (mpTabCtrl->getCurrentPos() != 0) {
                if (mpTabCtrl->getCurrentPos() == 1) {
                    setFlowId(5u, false);
                } else {
                    if (mpTabCtrl->getCurrentPos() == 2) {
                        setFlowId(3u, false);
                    }
                }
            } else {
                setFlowId(4u, false);
            }
        } else {
            setFlowId(4u, false);
        }
    }
}

__attribute__((weak)) void uGUIJobMaster::updateLoadWait() {
    DDON_STUB("uGUIJobMaster::updateLoadWait")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIJobMaster::setupListItem")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    DDON_STUB("uGUIJobMaster::hideListItem")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::requestServerNext() {
    DDON_STUB("uGUIJobMaster::requestServerNext")
    /* stub */
}

bool uGUIJobMaster::requestGetJobList() {
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true));
    return true;
}

void uGUIJobMaster::callbackGetJobList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestServerNext();
}

bool uGUIJobMaster::requestGetJobMasterOrderProg() {
    // Approximate from the ELF
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getJobMasterOrderProgress(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 2264));
}

void uGUIJobMaster::callbackGetJobMasterOrderProg() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestServerNext();
}

bool uGUIJobMaster::requestReleaseSkillList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReleaseSkillList();
}

void uGUIJobMaster::callbackReleaseSkillList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestServerNext();
}

bool uGUIJobMaster::requestReleaseAbilityList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReleaseAbilityList();
}

void uGUIJobMaster::callbackReleaseAbilityList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFF7u;
    requestServerNext();
}

__attribute__((weak)) void uGUIJobMaster::getPacketData(nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES* pPacket) {
    DDON_STUB("uGUIJobMaster::getPacketData")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::getPacketData(nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES* pPacket) {
    DDON_STUB("uGUIJobMaster::getPacketData")
    /* stub */
}

__attribute__((weak)) void uGUIJobMaster::getPacketData(nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES* pPacket) {
    DDON_STUB("uGUIJobMaster::getPacketData")
    /* stub */
}

u32 uGUIJobMaster::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (mIsHandbook) {
            if ((mpPulldownCtrl != nullptr) && (mpPulldownCtrl->mCurrentPos != 0)) {
                return 0;
            }
            msg->changeSE = 4;
            setInputEvent(66u);
            return 1;
        }
    } else {
        if (mIsHandbook) {
            if ((mpPulldownCtrl != nullptr) && (mpPulldownCtrl->mCurrentPos != 0)) {
                return 0;
            }
            setInputEvent(66u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIJobMaster::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIJobMaster::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 1;
}

u32 uGUIJobMaster::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    setInputEvent(69u);
    return 1;
}

__attribute__((weak)) u32 uGUIJobMaster::evCtrlAdjustCursor(cControl::Message* msg) {
    DDON_STUB("uGUIJobMaster::evCtrlAdjustCursor")
    return {};
}

u32 uGUIJobMaster::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender != mpDecideCtrl) {
                if (msg->pSender == mList.mListCtrl.mpVCtrl) {
                    if (mpPulldownCtrl != nullptr) {
                        mpPulldownCtrl->setCurrentPos(1, false);
                    }
                    evCtrlAdjustCursor(msg);
                }
            } else {
                if (mpPulldownCtrl != nullptr) {
                    mpPulldownCtrl->setCurrentPos(0, false);
                }
                adjustCursor();
                msg->changeSE = 0;
                if (mIsHandbook) {
                    if ((mpPulldownCtrl != nullptr) && (mpPulldownCtrl->mCurrentPos != 0)) {
                        return 0;
                    }
                    msg->changeSE = 4;
                    setInputEvent(66u);
                    return 1;
                }
            }
        }
    }
    return 0;
}

MtObject* uGUIJobMaster::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster(0u, true);
}

uGUIJobMaster::stList::stList() {
    DDON_STUB("uGUIJobMaster::stList::stList")
    /* stub */
}

const MtDTI& uGUIJobMaster::cListHeader::getDTI() const {
    return uGUIJobMaster::cListHeader::DTI;
}

inline uGUIJobMaster::cListHeader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cListHeader::MyDTI uGUIJobMaster::cListHeader::DTI("uGUIJobMaster::cListHeader", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

MtObject* uGUIJobMaster::cListHeader::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cListHeader;
}

const MtDTI& uGUIJobMaster::cListItem::getDTI() const {
    return uGUIJobMaster::cListItem::DTI;
}

inline uGUIJobMaster::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cListItem::MyDTI uGUIJobMaster::cListItem::DTI("uGUIJobMaster::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 424ul, 0u, 0u);

MtObject* uGUIJobMaster::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cListItem;
}

const MtDTI& uGUIJobMaster::cOrder::getDTI() const {
    return uGUIJobMaster::cOrder::DTI;
}

inline uGUIJobMaster::cOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cOrder::MyDTI uGUIJobMaster::cOrder::DTI("uGUIJobMaster::cOrder", &::cUIObject::DTI, 80ul, 0u, 0u);

MtObject* uGUIJobMaster::cOrder::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIJobMaster::cOrder;
}

const MtDTI& uGUIJobMaster::cRelease::getDTI() const {
    return uGUIJobMaster::cRelease::DTI;
}

inline uGUIJobMaster::cRelease::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cRelease::MyDTI uGUIJobMaster::cRelease::DTI("uGUIJobMaster::cRelease", &::cUIObject::DTI, 24ul, 0u, 0u);

MtObject* uGUIJobMaster::cRelease::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cRelease;
}

const MtDTI& uGUIJobMaster::cListInfo::getDTI() const {
    return uGUIJobMaster::cListInfo::DTI;
}

inline uGUIJobMaster::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cListInfo::MyDTI uGUIJobMaster::cListInfo::DTI("uGUIJobMaster::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

MtObject* uGUIJobMaster::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cListInfo;
}

const MtDTI& uGUIJobMaster::cListHeaderInfo::getDTI() const {
    return uGUIJobMaster::cListHeaderInfo::DTI;
}

inline uGUIJobMaster::cListHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cListHeaderInfo::MyDTI uGUIJobMaster::cListHeaderInfo::DTI("uGUIJobMaster::cListHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIJobMaster::cListHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cListHeaderInfo;
}

template MtTypedArray<uGUIJobMaster::cListInfo>::~MtTypedArray();

template MtTypedArray<uGUIJobMaster::cOrder>::~MtTypedArray();

template MtTypedArray<uGUIJobMaster::cRelease>::~MtTypedArray();

