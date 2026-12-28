// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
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

MtObject* uGUIJobMaster::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster(0u, true);
}

void* uGUIJobMaster::operator new(size_t sz, u32 align) {
    return uGUIJobMaster::getAllocator()->memAlloc(sz, align, uGUIJobMaster::DTI.getID());
}

MtObject* uGUIJobMaster::cOrder::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cOrder;
}

MtObject* uGUIJobMaster::cRelease::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cRelease;
}

MtObject* uGUIJobMaster::cListHeader::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cListHeader;
}

MtObject* uGUIJobMaster::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cListItem;
}

MtObject* uGUIJobMaster::cListHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cListHeaderInfo;
}

MtObject* uGUIJobMaster::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobMaster::cListInfo;
}

uGUIJobMaster::uGUIJobMaster(u32 JobId, bool isHandbook) : uGUIBase(1u, false), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mIsInit(false), mJobId(JobId), mEnableJobBit(0u), mIsHandbook(isHandbook), mRequestFlag(0u), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpTabCtrl(nullptr), mpPulldownCtrl(nullptr) {
    setEndType(ENDTYPE_EXIT);
    for (u32 i = 0; i < 10; i++) {
        mOrderList[i].setAutoDelete(true);
    }
    mSkillReleaseList.setAutoDelete(true);
    mAbilityReleaseList.setAutoDelete(true);
    setOpenSE(34u);
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setArcTag(rArchiveListArray::convTagId("uGUIJobMaster"), 0u, false);
    setArcTag(rArchiveListArray::convTagId("skill_icon_all"), 1u, true);
    setArcTag(rArchiveListArray::convTagId("ability_icon_all"), 2u, true);
}

uGUIJobMaster::~uGUIJobMaster() {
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

void uGUIJobMaster::kill() {
    this->uGUIBase::kill();
    static_cast<sGUIExt*>(sGUI::getInstance())->mpGUIJobMaster = nullptr;
}

__attribute__((weak)) void uGUIJobMaster::setup() {
    DDON_STUB("uGUIJobMaster::setup")
    /* stub */
}

u32 uGUIJobMaster::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 1;
}

void uGUIJobMaster::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pInfoBase == nullptr || pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType == 2) {
        cListItem* pItem = static_cast<cListItem*>(pItemBase);
        cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
        cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mTopPos);
        cGUIUtility::setVisible(pItem->mpInstBase, true);
        setInstanceExecuteTree(pItem->mpInstBase, true);
        switch (mFlowId) {
        case FLOW_JOB:
            pItem->mJobIcon.set(pInfo->mId);
            pItem->mJobIcon.setVisible(true);
            setObjectMessage(pItem->mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(pInfo->mId), 0, false);
            cGUIUtility::setVisible(pItem->mpInstAnimStamp, pInfo->mIsComplete);
            break;
        case FLOW_SKILL: {
            const cAcquirement::cCustomSkillData* pData = static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(mJobId);
            if (pData != nullptr) {
                pItem->mSkillIcon.setType(cReferenceUIIconSkill::TYPE_SKILL);
                pItem->mSkillIcon.setImage(pData->getIconId(pInfo->mId));
                pItem->mSkillIcon.setLevel(pInfo->mLv);
                pItem->mSkillIcon.setVisible(true);
                setObjectMessage(pItem->mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(mJobId, pInfo->mId), 0, false);
                mTempStr.format("%d", pInfo->mLv);
                setObjectMessage(pItem->mpObjMsgLvVal, mTempStr.ptr(), 0, false);
                setObjectMessage(pItem->mpObjMsgLvUnit, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), 0, false);
                cGUIUtility::setVisible(pItem->mpInstAnimStamp, pInfo->mIsComplete);
                cGUIUtility::setVisible(pItem->mpInstAnimUpdateIcon, pInfo->mIsUpdate);
            }
            break;
        }
        case FLOW_ABILITY: {
            const cGUIExtNetMgr::BasicAbilityInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityParam(pInfo->mId);
            pItem->mSkillIcon.setType(cReferenceUIIconSkill::TYPE_ABILITY);
            pItem->mSkillIcon.setImage(info.mIconId);
            pItem->mSkillIcon.setLevel(pInfo->mLv);
            pItem->mSkillIcon.setVisible(true);
            setObjectMessage(pItem->mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pInfo->mId), 0, false);
            mTempStr.format("%d", pInfo->mLv);
            setObjectMessage(pItem->mpObjMsgLvVal, mTempStr.ptr(), 0, false);
            setObjectMessage(pItem->mpObjMsgLvUnit, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), 0, false);
            cGUIUtility::setVisible(pItem->mpInstAnimStamp, pInfo->mIsComplete);
            cGUIUtility::setVisible(pItem->mpInstAnimUpdateIcon, pInfo->mIsUpdate);
            break;
        }
        }
    }
}

void uGUIJobMaster::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType == 2) {
        setInstanceExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
        if (pItemBase->mpInstBase != nullptr) {
            pItemBase->mpInstBase->setVisible(false);
        }
        cListItem* pItem = static_cast<cListItem*>(pItemBase);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgLvVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgLvUnit), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgMax), "", 0u, false);
        if (pItem->mpInstAnimStamp != nullptr) {
            pItem->mpInstAnimStamp->cGUIInstance::setVisible(false);
        }
        if (pItem->mpInstAnimUpdateIcon != nullptr) {
            pItem->mpInstAnimUpdateIcon->cGUIInstance::setVisible(false);
        }
        if (pItem->mJobIcon.::uGUIBase::cSupportInstAnim::mpInstance != nullptr) {
            pItem->mJobIcon.::uGUIBase::cSupportInstAnim::mpInstance->cGUIInstance::setVisible(false);
        }
        pItem->mSkillIcon.uGUIBase::cReferenceUIIconSkill::setVisible(false);
    } else {
        if (pItemBase->mItemType == 1) {
            cListHeader* pItem = static_cast<cListHeader*>(pItemBase);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
        }
    }
}

u32 uGUIJobMaster::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIJobMaster::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    setInputEvent(69u);
    return 1;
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

u32 uGUIJobMaster::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (msg->pSender != nullptr && msg->pSender == mpPulldownCtrl) {
            if (mList.mListCtrl.length() == 0) {
                return 0;
            }
            if (msg->current == 0) {
                switch (msg->reason) {
                case nGUIExt::TRG_UP:
                    if (mList.mListCtrl.getListPos() != 0) {
                        if (mpPulldownCtrl != nullptr) {
                            mpPulldownCtrl->setCurrentPos(1, false);
                        }
                        return 0;
                    }
                    break;
                case nGUIExt::TRG_DOWN:
                    if (mList.mListCtrl.getListPos() + 1 != mList.mListCtrl.length()) {
                        if (mpPulldownCtrl != nullptr) {
                            mpPulldownCtrl->setCurrentPos(1, false);
                        }
                        return 0;
                    }
                    break;
                default:
                    break;
                }
            } else {
                switch (msg->reason) {
                case nGUIExt::TRG_UP:
                    if (mList.mListCtrl.getCtrl() != nullptr) {
                        mList.mListCtrl.getCtrl()->setCurrentPos(mList.mListCtrl.getCtrl()->getItemNum() - 1, false);
                    }
                    break;
                case nGUIExt::TRG_DOWN:
                    if (mList.mListCtrl.getCtrl() != nullptr) {
                        mList.mListCtrl.getCtrl()->setCurrentPos(0, false);
                    }
                    break;
                default:
                    break;
                }
            }
        }
        msg->changeSE = 2;
    }
    setInputEvent(INPUTEVENT_ADJUST_CURSOR);
    return 0;
}

void uGUIJobMaster::setProcess(u32 process_id) {
    setPlayingFlow(getFlow(process_id), true);
    play(0.0f);
    
    cGUIUtility::setVisible(mInfo.mpInstNull, false);
    setObjectMessage(mInfo.mpObjMsgEmpty, "", 0, false);
    
    const f32 base_pos_y = cGUIUtility::getPosY(mInfo.mTask[0].mpInstAnim);
    for (u32 i = 1; i < 3; ++i) {
        cGUIUtility::setPosY(mInfo.mTask[i].mpInstAnim, base_pos_y + (mVar.mParam_test_y * i));
    }
    
    cListItem& origin = mList.mListItem[0];
    for (u32 i = 1; i < 9; ++i) {
        cListItem& item = mList.mListItem[i];
        cGUIUtility::setSequenceId(item.mpInstAnimList, cGUIUtility::getSequenceId(origin.mpInstAnimList), false);
        cGUIUtility::setPos(item.mpInstAnimList, cGUIUtility::getPos(origin.mpInstAnimList));
    }
}

void uGUIJobMaster::updateMove() {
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

void uGUIJobMaster::updateLoadWait() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isCompleteMaintenanceRequest()) {
        return;
    }
    
    if (!mIsInit) {
        const JobChangeInfoVec& job_list = static_cast<sGUIExt*>(sGUI::getInstance())->getJobChangeList(0);
        for (u32 i = 0; i < job_list.length(); i++) {
            if (job_list[i] != nullptr) {
                mEnableJobBit |= (1 << job_list[i]->m_ucJobID);
            }
        }
    
        const s32 valid_job_num = cGUIUtility::GetValidJobNum();
        u32 count = 0;
        for (s32 job_index = 0; job_index < valid_job_num; job_index++) {
            const nHuman::JOB_ENUM job_id = cGUIUtility::GetValidJobId(job_index);
            if (isEnableJob(job_id)) {
                mList.mJobList[count++] = job_id;
            }
        }
    
        if (mIsHandbook) {
            mList.mPulldown.setVisibleSize(count);
            for (u32 i = 0; i < count; i++) {
                mList.mPulldown.addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(mList.mJobList[i]), nullptr);
                if (mList.mJobList[i] == mJobId) {
                    mList.mPulldown.setIdx(i);
                }
            }
        }
    
        mIsInit = true;
    }
    
    if (mJobId == nHuman::JOB_ID_ERROR) {
        setFlowId(FLOW_END, true);
        return;
    }
    
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(mJobId) != nullptr) {
        setFlowFromTab(true);
    }
}

void uGUIJobMaster::updatePulldown() {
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

void uGUIJobMaster::setFlowId(u32 flow_id, bool isInit) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpPulldownCtrl != nullptr) {
        mpPulldownCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    switch (mFlowId) {
        case FLOW_JOB:
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mList.mListCtrl.setEnableKey(true);
            if (isInit) {
                setupJob();
            }
            adjustCursor();
            break;
        case FLOW_SKILL:
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mList.mListCtrl.setEnableKey(true);
            if (isInit) {
                setupSkill();
            }
            adjustCursor();
            break;
        case FLOW_ABILITY:
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mList.mListCtrl.setEnableKey(true);
            if (isInit) {
                setupAbility();
            }
            adjustCursor();
            break;
        case FLOW_PULLDOWN:
            setupPulldown();
            break;
        case FLOW_END:
            setDraw(false);
            setNextFunc(&::uGUIJobMaster::updateExit);
            break;
    }
}

void uGUIJobMaster::setupJob() {
    setProcess(5);
    mList.mListCtrl.clear();
    mList.mListCtrl.clearInfo();
    MtTypedArray<cListInfo> list;
    list.setAutoDelete(false);
    addOrderInfo(list, 3);
    for (u32 i = 0; i < 10; i++) {
        const u32 job_id = mList.mJobList[i];
        if (job_id <= 5 && job_id != 2) {
            continue;
        }
        bool isFind = false;
        for (u32 j = 0; j < list.length(); j++) {
            if (list[j]->mId == job_id) {
                isFind = true;
                break;
            }
        }
        if (!isFind) {
            cListInfo* pInfo = new (16u) cListInfo();
            pInfo->mId = job_id;
            pInfo->mIsComplete = true;
            list.add(pInfo);
        }
    }
    setupList(list);
}

void uGUIJobMaster::adjustCursor() {
    if (mList.mListItem[0].mpInstFocus != nullptr) {
        mList.mListItem[0].mpInstFocus->setSequenceId(1u);
    }
    if (mList.mListItem[1].mpInstFocus != nullptr) {
        mList.mListItem[1].mpInstFocus->setSequenceId(1u);
    }
    if (mList.mListItem[2].mpInstFocus != nullptr) {
        mList.mListItem[2].mpInstFocus->setSequenceId(1u);
    }
    if (mList.mListItem[3].mpInstFocus != nullptr) {
        mList.mListItem[3].mpInstFocus->setSequenceId(1u);
    }
    if (mList.mListItem[4].mpInstFocus != nullptr) {
        mList.mListItem[4].mpInstFocus->setSequenceId(1u);
    }
    if (mList.mListItem[5].mpInstFocus != nullptr) {
        mList.mListItem[5].mpInstFocus->setSequenceId(1u);
    }
    if (mList.mListItem[6].mpInstFocus != nullptr) {
        mList.mListItem[6].mpInstFocus->setSequenceId(1u);
    }
    if (mList.mListItem[7].mpInstFocus != nullptr) {
        mList.mListItem[7].mpInstFocus->setSequenceId(1u);
    }
    if (mList.mListItem[8].mpInstFocus != nullptr) {
        mList.mListItem[8].mpInstFocus->setSequenceId(1u);
    }
    (&mList.mPulldown)->setFocus(false);
    mList.mListCtrl.setEnableKey(false);
    if (!mIsHandbook) {
        goto region_ae9cbc;
    } else {
        if (mpPulldownCtrl != nullptr) {
            if (mpPulldownCtrl->mCurrentPos != 0) {
                goto region_ae9cbc;
            }
        }
    }
    (&mList.mPulldown)->setFocus(true);
    goto region_ae9d10;
    region_ae9cbc:;
    mList.mListCtrl.setEnableKey(true);
    s32 v11_9;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v11_9 = 0;
    } else {
        v11_9 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    mList.mListCtrl.setListPos(static_cast<u32>(v11_9), false);
    setupInfo();
    region_ae9d10:;
    cVerticalList* v13_0 = mpPulldownCtrl;
    if (v13_0 == nullptr) {
        return;
    } else {
        u32 v13_1;
        if (mList.mListCtrl.mInfoArray.mLength != 0) {
            v13_1 = v13_0->mCtrlF & 0xFFFFFFF7u;
        } else {
            v13_1 = v13_0->mCtrlF | 8u;
        }
        v13_0->mCtrlF = v13_1;
        return;
    }
}

void uGUIJobMaster::setupSkill() {
    setProcess(9);
    mList.mListCtrl.clear();
    mList.mListCtrl.clearInfo();
    MtTypedArray<cListInfo> list;
    list.setAutoDelete(false);
    addOrderInfo(list, 1);
    addReleaseInfo(list, true);
    setupList(list);
}

void uGUIJobMaster::setupAbility() {
    setProcess(9);
    mList.mListCtrl.clear();
    mList.mListCtrl.clearInfo();
    MtTypedArray<cListInfo> list;
    list.setAutoDelete(false);
    addOrderInfo(list, 2);
    addReleaseInfo(list, false);
    setupList(list);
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

__attribute__((weak)) void uGUIJobMaster::setupInfo() {
    DDON_STUB("uGUIJobMaster::setupInfo")
    /* stub */
}

void uGUIJobMaster::addOrderInfo(MtTypedArray<uGUIJobMaster::cListInfo>& list, u32 type) {
    const u32 job_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mJobId));
    if (job_index < 10) {
        MtTypedArray<cOrder>& order = mOrderList[job_index];
        for (u32 i = 0; i < order.length(); i++) {
            cOrder* pOrder = order[i];
            if (pOrder != nullptr && pOrder->mReleaseType == type) {
                cListInfo* pInfo = new (16u) cListInfo;
                pInfo->mpOrder = pOrder;
                pInfo->mId = pOrder->mReleaseID;
                pInfo->mLv = pOrder->mReleaseLv;
                pInfo->mIsUpdate = true;
                for (u32 j = 0; j < 3; j++) {
                    stProgress& progress = pOrder->mProgress[j];
                    if (progress.mCurrentNum < progress.mTargetNum) {
                        pInfo->mIsUpdate = false;
                        break;
                    }
                }
                list.add(pInfo);
            }
        }
    }
}

void uGUIJobMaster::setupList(MtTypedArray<uGUIJobMaster::cListInfo>& list) {
    list.setAutoDelete(false);
    struct stSort {
        static bool sort(const cListInfo* src, const cListInfo* dst, u32 param) {
            if (src->mIsComplete != dst->mIsComplete) {
                return src->mIsComplete;
            }
            if (src->mId != dst->mId) {
                return src->mId > dst->mId;
            }
            return src->mLv > dst->mLv;
        }
    };
    list.sort(stSort::sort, 0);
    s32 pos = 0;
    for (u32 i = 0; i < list.length(); i++) {
        cListInfo* pInfo = list[i];
        pInfo->mTopPos = static_cast<f32>(pos);
        pInfo->mBottomPos = static_cast<f32>(pos + mVar.mParam_list_y);
        mList.mListCtrl.addInfo(pInfo);
        pos += mVar.mParam_list_y;
    }
    mList.mListCtrl.setupList(mList.mpInstAnimMask, 2, 3, 4, 0, 0.0f, true);
    cControl* pCtrl = mList.mListCtrl.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUIJobMaster::evCtrlMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
    }
    const s32 pulldown_pos = mList.mListCtrl.length() != 0;
    if (mpPulldownCtrl != nullptr) {
        mpPulldownCtrl->setCurrentPos(pulldown_pos, false);
    }
    if (mList.mListCtrl.length() == 0) {
        cGUIUtility::setVisible(mInfo.mpInstNull, false);
        setObjectMessage(mInfo.mpObjMsgEmpty, getGMDMsg(21, 0), 0, false);
    } else {
        setObjectMessage(mInfo.mpObjMsgEmpty, "", 0, false);
    }
}

void uGUIJobMaster::addReleaseInfo(MtTypedArray<uGUIJobMaster::cListInfo>& list, bool isSkill) {
    const u32 border_lv = isSkill ? 5 : 4;
    MtTypedArray<cRelease>& release = isSkill ? mSkillReleaseList : mAbilityReleaseList;
    for (u32 i = 0; i < release.length(); i++) {
        cRelease* pRelease = release[i];
        if (pRelease == nullptr) {
            continue;
        }
        if (pRelease->mJob == mJobId && pRelease->mAcquirementLv >= border_lv) {
            cListInfo* pInfo = new (16u) cListInfo;
            pInfo->mId = pRelease->mAcquirementNo;
            pInfo->mLv = pRelease->mAcquirementLv;
            pInfo->mIsComplete = true;
            list.add(pInfo);
        }
    }
}

void uGUIJobMaster::requestServerNext() {
    if (isRequest(REQ_FLAG_GET_JOB_LIST)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIJobMaster::requestGetJobList);
            mServerCommandStatusRsv = 0x187;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIJobMaster::callbackGetJobList);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIJobMaster::requestGetJobList);
            mServerCommandStatus = 0x187;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIJobMaster::callbackGetJobList);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_ORDER_PROGRESS)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIJobMaster::requestGetJobMasterOrderProg);
            mServerCommandStatusRsv = 0x177;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIJobMaster::callbackGetJobMasterOrderProg);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIJobMaster::requestGetJobMasterOrderProg);
            mServerCommandStatus = 0x177;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIJobMaster::callbackGetJobMasterOrderProg);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_RELEASE_SKILL)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIJobMaster::requestReleaseSkillList);
            mServerCommandStatusRsv = 0x15a;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIJobMaster::callbackReleaseSkillList);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIJobMaster::requestReleaseSkillList);
            mServerCommandStatus = 0x15a;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIJobMaster::callbackReleaseSkillList);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_RELEASE_ABILITY)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIJobMaster::requestReleaseAbilityList);
            mServerCommandStatusRsv = 0x15b;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIJobMaster::callbackReleaseAbilityList);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIJobMaster::requestReleaseAbilityList);
            mServerCommandStatus = 0x15b;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIJobMaster::callbackReleaseAbilityList);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(2, true);
    }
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

void uGUIJobMaster::getPacketData(nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES* pPacket) {
    if (!isRequest(1)) {
        return;
    }
    const u32 job_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mJobId));
    if (job_index >= nHuman::JOB_ID_NUM) {
        return;
    }
    mOrderList[job_index].deleteAll(true);
    const ActiveJobOrderVec& list = pPacket->ActiveJobOrderList();
    for (u32 i = 0; i < list.length(); i++) {
        const CDataActiveJobOrder* pOrder = list[i];
        if (pOrder) {
            cOrder* pAdd = new (16u) cOrder;
            pAdd->mReleaseID = pOrder->m_unReleaseID;
            pAdd->mReleaseType = pOrder->m_ucReleaseType;
            pAdd->mReleaseLv = pOrder->m_ucReleaseLv;
            const JobOrderProgressVec& progress_list = pOrder->m_JobOrderProgressList;
            for (u32 j = 0; j < progress_list.length() && j < 3; j++) {
                const CDataJobOrderProgress* pProgress = progress_list[j];
                if (pProgress) {
                    stProgress& progress = pAdd->mProgress[j];
                    progress.mTargetID = pProgress->m_unTargetID;
                    progress.mTargetRank = pProgress->m_unTargetRank;
                    progress.mTargetNum = pProgress->m_unTargetNum;
                    progress.mCurrentNum = pProgress->m_unCurrentNum;
                    progress.mConditionType = pProgress->m_ucConditionType;
                }
            }
            mOrderList[job_index].add(pAdd);
        }
    }
}

void uGUIJobMaster::getPacketData(nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES* pPacket) {
    if (isRequest(REQ_FLAG_GET_RELEASE_SKILL)) {
        mSkillReleaseList.deleteAll(true);
        const MtTypedArray<CDataReleaseAcquirementParam>& list = pPacket->m_ReleaseAcquirementParamList;
        for (u32 i = 0; i < list.length(); i++) {
            const CDataReleaseAcquirementParam* pParam = list[i];
            if (pParam != nullptr) {
                cRelease* pAdd = new (16) cRelease;
                pAdd->mAcquirementNo = pParam->m_unAcquirementNo;
                pAdd->mAcquirementParamID = pParam->m_unAcquirementParamID;
                pAdd->mJob = pParam->m_ucJob;
                pAdd->mType = pParam->m_ucType;
                pAdd->mAcquirementLv = pParam->m_ucAcquirementLv;
                mSkillReleaseList.add(pAdd);
            }
        }
    }
}

void uGUIJobMaster::getPacketData(nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES* pPacket) {
    if ((mRequestFlag & (1u << REQ_FLAG_GET_RELEASE_ABILITY)) != 0) {
        const MtTypedArray<CDataReleaseAcquirementParam>& list = const_cast<const nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES*>(pPacket)->ReleaseAcquirementParamList();
        mAbilityReleaseList.deleteAll(true);
        for (u32 i = 0; i < list.length(); i++) {
            const CDataReleaseAcquirementParam* pParam = static_cast<const CDataReleaseAcquirementParam*>(list[i]);
            if (pParam != nullptr) {
                cRelease* pAdd = new (16u) cRelease;
                pAdd->mAcquirementNo = pParam->m_unAcquirementNo;
                pAdd->mAcquirementParamID = pParam->m_unAcquirementParamID;
                pAdd->mJob = pParam->m_ucJob;
                pAdd->mType = pParam->m_ucType;
                pAdd->mAcquirementLv = pParam->m_ucAcquirementLv;
                mAbilityReleaseList.add(pAdd);
            }
        }
    }
}

const MtDTI& uGUIJobMaster::getDTI() const {
    return uGUIJobMaster::DTI;
}

const MtDTI& uGUIJobMaster::cListItem::getDTI() const {
    return uGUIJobMaster::cListItem::DTI;
}

uGUIJobMaster::stList::stList() : mpInstAnimMask(nullptr), mpObjMsgJobName(nullptr) {
    memset(mJobList, 0, sizeof(mJobList));
}

const MtDTI& uGUIJobMaster::cListInfo::getDTI() const {
    return uGUIJobMaster::cListInfo::DTI;
}

const MtDTI& uGUIJobMaster::cListHeaderInfo::getDTI() const {
    return uGUIJobMaster::cListHeaderInfo::DTI;
}

const MtDTI& uGUIJobMaster::cListHeader::getDTI() const {
    return uGUIJobMaster::cListHeader::DTI;
}

const MtDTI& uGUIJobMaster::cRelease::getDTI() const {
    return uGUIJobMaster::cRelease::DTI;
}

const MtDTI& uGUIJobMaster::cOrder::getDTI() const {
    return uGUIJobMaster::cOrder::DTI;
}

inline uGUIJobMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::MyDTI uGUIJobMaster::DTI("uGUIJobMaster", &::uGUIBase::DTI, 10608ul, 0u, 0u);

inline uGUIJobMaster::cOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cOrder::MyDTI uGUIJobMaster::cOrder::DTI("uGUIJobMaster::cOrder", &::cUIObject::DTI, 80ul, 0u, 0u);

inline uGUIJobMaster::cRelease::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cRelease::MyDTI uGUIJobMaster::cRelease::DTI("uGUIJobMaster::cRelease", &::cUIObject::DTI, 24ul, 0u, 0u);

inline uGUIJobMaster::cListHeader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cListHeader::MyDTI uGUIJobMaster::cListHeader::DTI("uGUIJobMaster::cListHeader", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUIJobMaster::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cListItem::MyDTI uGUIJobMaster::cListItem::DTI("uGUIJobMaster::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 424ul, 0u, 0u);

inline uGUIJobMaster::cListHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cListHeaderInfo::MyDTI uGUIJobMaster::cListHeaderInfo::DTI("uGUIJobMaster::cListHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIJobMaster::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobMaster::cListInfo::MyDTI uGUIJobMaster::cListInfo::DTI("uGUIJobMaster::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

template MtTypedArray<uGUIJobMaster::cRelease>::~MtTypedArray();

template MtTypedArray<uGUIJobMaster::cOrder>::~MtTypedArray();

template MtTypedArray<uGUIJobMaster::cListInfo>::~MtTypedArray();

