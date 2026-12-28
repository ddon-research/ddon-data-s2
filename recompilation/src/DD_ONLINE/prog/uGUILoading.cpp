// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUILoading.h"
#include "Protocol/PacketData/Loading.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rLoadingParam.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUILoading::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUILoading::MyDTI uGUILoading::DTI("uGUILoading", &::uGUIBase::DTI, 2352ul, 0u, 0u);

MtObject* uGUILoading::MyDTI::newInstance() const {
    return new (16u) uGUILoading;
}

void* uGUILoading::operator new(size_t sz, u32 align) {
    return uGUILoading::getAllocator()->memAlloc(sz, align, uGUILoading::DTI.getID());
}

uGUILoading::uGUILoading() : uGUIBase(0u, false) {
    mAreaNo = 0;
    mStageNo = 0;
    mEnable = false;
    mIsUseLoadingInfoSdl = false;
    mpObjTexRefBack = nullptr;
    mpObjMsgText = nullptr;
    mpInstMsg = nullptr;
    mpLoadingParam = nullptr;
    mpGUIRes = nullptr;
    mLoadingId = -1;
    mMsgIdx = 0;
    mImgId = 0;
    mArcTicket = sArchiveManager::INVALID_TICKET;
    mpLoadingMsg = nullptr;
    mpTexImg = nullptr;
    mPos2InstMsgInit = MtVector2::Zero;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUILoading"), 0u, false);
}

uGUILoading::~uGUILoading() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpLoadingParam != nullptr) {
        mpLoadingParam->release();
        mpLoadingParam = nullptr;
    }
    
    const TICKET t1 = mArcTicket;
    const TICKET t2 = sArchiveManager::INVALID_TICKET;
    if (t1 != t2) {
        sArchiveManager::getInstance()->returnTicket(t1);
        mArcTicket = t2;
    }
    
    if (mpTexImg != nullptr) {
        mpTexImg->release();
        mpTexImg = nullptr;
    }
    if (mpLoadingMsg != nullptr) {
        mpLoadingMsg->release();
        mpLoadingMsg = nullptr;
    }
}

bool uGUILoading::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_LOADING00_GUI"), 129u, 1419489049l))) == nullptr)) {
        return false;
    }
    if ((mpLoadingParam == nullptr) && ((mpLoadingParam = static_cast<rLoadingParam*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_LDPARAM_LDP"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUILoading::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(14), true);
    setPlay(true);
    setInstNull(static_cast<cGUIInstNull*>(getInstance(2, false)), true);
    getCastInstance(mpInstMsg, 5);
    mpObjMsgText = getObjectFromId(mpInstMsg, 2);
    mPos2InstMsgInit = MtVector2(mpInstMsg->getPositionX(), mpInstMsg->getPositionY());
    mpObjTexRefBack = static_cast<cGUIObjTextureRef*>(getObjectFromId(4, 3));
    changeUVSize();
    updateDisp();
    setNextFunc(&uGUILoading::updateInit);
}

void uGUILoading::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUILoading::updateWait);
}

void uGUILoading::kill() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpLoadingParam != nullptr) {
        mpLoadingParam->release();
        mpLoadingParam = nullptr;
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t0;
        }
        if (mpTexImg != nullptr) {
            mpTexImg->release();
            mpTexImg = nullptr;
        }
        if (mpLoadingMsg != nullptr) {
            mpLoadingMsg->release();
            mpLoadingMsg = nullptr;
        }
        this->uGUIBase::kill();
    } else {
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t0;
        }
        if (mpTexImg != nullptr) {
            mpTexImg->release();
            mpTexImg = nullptr;
        }
        if (mpLoadingMsg != nullptr) {
            mpLoadingMsg->release();
            mpLoadingMsg = nullptr;
        }
        this->uGUIBase::kill();
    }
}

void uGUILoading::move() {
    this->uGUIBase::move();
    if (mArcTicket != sArchiveManager::INVALID_TICKET && sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
        MtString imgTagId;
        MtString msgTagId;
        {
            MT_CHAR str[1024];
            imgTagId.format("ld%04d_win_ID", mImgId);
            sGUI::getInstance()->getPlatformFilePath(str, imgTagId);
            imgTagId.format("%s", str);
        }
        msgTagId.format("loading_message_%03d", mLoadingId);
        if (mpTexImg != nullptr) {
            mpTexImg->release();
            mpTexImg = nullptr;
        }
        if (mpLoadingMsg != nullptr) {
            mpLoadingMsg->release();
            mpLoadingMsg = nullptr;
        }
        mpTexImg = static_cast<rTexture*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId(imgTagId), rArchiveListArray::convSearchId("RES_ID_TEX"), 1u, false));
        mpLoadingMsg = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId(msgTagId), rArchiveListArray::convSearchId("RES_ID_MSG"), 1u, false));
        if (mArcTicket != sArchiveManager::INVALID_TICKET) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = sArchiveManager::INVALID_TICKET;
        }
        if (mpObjTexRefBack != nullptr && mpTexImg != nullptr) {
            mpObjTexRefBack->setReferenceTexture(mpTexImg);
            mpObjTexRefBack->setVisible(true);
            changeUVSize();
        }
        if (mpLoadingMsg != nullptr && mpLoadingMsg->getMessageNum() != 0) {
            if (!mIsUseLoadingInfoSdl) {
                mMsg = mpLoadingMsg->getMessage(mMsgIdx);
            }
            setObjectMessage(mpObjMsgText, mMsg, 0, false);
            if (mpInstMsg != nullptr) {
                mpInstMsg->setVisible(true);
            }
            if (mpObjMsgText != nullptr) {
                mpObjMsgText->setVisible(true);
            }
        }
    }
}

void uGUILoading::updateWait() {
    bool flag = sFlag::getInstance()->chkFlag_Status(8) | sFlag::getInstance()->chkFlag_Status(12);
    if (mEnable == flag) {
        return;
    }
    mEnable = flag;
    if (flag) {
        mLoadingId = -1;
        mMsgIdx = 0;
        mImgId = 0;
        mIsUseLoadingInfoSdl = false;
        const CLoadingInfoSchedule* pInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLoadingInfo();
        if (pInfo != nullptr && sGame::getInstance() != nullptr && sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isLobby(sGame::getInstance()->getNextStage()) && sGame::getInstance()->getLandIdFromStage(mStageNo) == 1) {
            mIsUseLoadingInfoSdl = true;
            mLoadingId = 0;
            mImgId = pInfo->m_unImageId;
            mMsg = pInfo->m_wstrText;
        } else {
            if (mpLoadingParam != nullptr && mAreaNo != 0) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby(mStageNo) && sGame::getInstance()->getLandIdFromStage(mStageNo) == 1) {
                    mLoadingId = 0;
                } else {
                    for (u32 i = 0; i < mpLoadingParam->mArray.length(); i++) {
                        if (mAreaNo == mpLoadingParam->mArray[i]->mAreaNo) {
                            mLoadingId = i;
                            break;
                        }
                    }
                }
            }
            if (mLoadingId >= 0 && mpLoadingParam->mArray[mLoadingId]->mList.length() != 0) {
                u32 uIdx = MtRandom::getInstance().randomU32() % mpLoadingParam->mArray[mLoadingId]->mList.length();
                mMsgIdx = mpLoadingParam->mArray[mLoadingId]->mList[uIdx]->mMsgIdx;
                mImgId = mpLoadingParam->mArray[mLoadingId]->mList[uIdx]->mImgId;
            }
        }
        if (mpObjTexRefBack != nullptr) {
            mpObjTexRefBack->setReferenceTexture(nullptr);
            mpObjTexRefBack->setVisible(mAreaNo == 0);
        }
        if (mpInstMsg != nullptr) {
            mpInstMsg->setVisible(false);
        }
        if (mArcTicket != sArchiveManager::INVALID_TICKET || !sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
            if (mArcTicket != sArchiveManager::INVALID_TICKET) {
                sArchiveManager::getInstance()->returnTicket(mArcTicket);
                mArcTicket = sArchiveManager::INVALID_TICKET;
            }
        } else {
            if (mpTexImg != nullptr) {
                mpTexImg->release();
                mpTexImg = nullptr;
            }
            if (mpLoadingMsg != nullptr) {
                mpLoadingMsg->release();
                mpLoadingMsg = nullptr;
            }
        }
        mAreaNo = 0;
        if (mLoadingId >= 0) {
            MtString imgTagId;
            MtString msgTagId;
            {
                MT_CHAR str[1024];
                imgTagId.format("ld%04d_win_ID", mImgId);
                sGUI::getInstance()->getPlatformFilePath(str, imgTagId);
                imgTagId.format("%s", str);
            }
            msgTagId.format("loading_message_%03d", mLoadingId);
            mArcTicket = sArchiveManager::getInstance()->IssueTicket();
            sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(imgTagId));
            sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(msgTagId));
            sArchiveManager::getInstance()->attestationTicket(mArcTicket);
        }
        if (sFlag::getInstance()->chkFlag_Status(12)) {
            if (mpObjTexRefBack != nullptr) {
                mpObjTexRefBack->setVisible(false);
            }
            if (mpObjMsgText != nullptr) {
                mpObjMsgText->setVisible(false);
            }
        }
    }
    updateDisp();
}

void uGUILoading::adjustScale() {
    if (mpInstMsg != nullptr) {
        f32 fScaleRate = getScaleForDefaultResolution(1.0f);
        setInstanceScale(mpInstMsg, fScaleRate);
        mpInstMsg->setPositionX(mPos2InstMsgInit.x * fScaleRate);
        mpInstMsg->setPositionY(mPos2InstMsgInit.y * fScaleRate);
    }
}

const MtDTI& uGUILoading::getDTI() const {
    return uGUILoading::DTI;
}

