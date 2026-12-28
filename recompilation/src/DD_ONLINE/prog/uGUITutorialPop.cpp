// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUITutorialPop.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sTutorialGuide.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUITutorialPop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUITutorialPop::MyDTI uGUITutorialPop::DTI("uGUITutorialPop", &::uGUIBase::DTI, 3152ul, 0u, 0u);

MtObject* uGUITutorialPop::MyDTI::newInstance() const {
    return new (16u) uGUITutorialPop;
}

void* uGUITutorialPop::operator new(size_t sz, u32 align) {
    return uGUITutorialPop::getAllocator()->memAlloc(sz, align, uGUITutorialPop::DTI.getID());
}

uGUITutorialPop::uGUITutorialPop() : uGUIBase(1u, false) {
    mpGUIRes = nullptr;
    mpGUIMsg = nullptr;
    mTagName = "";
    mGuideNo = 100u;
    mPageNo = 0u;
    mImgNo = 0u;
    mIsCreateGuideRequest = false;
    mpInstLoading = nullptr;
    mpObjMsg = nullptr;
    mpObjTexImg = nullptr;
    mpHLPage = nullptr;
    mImgArcTicket = sArchiveManager::INVALID_TICKET;
    mpTexImg = nullptr;
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUITutorialPop"), 0u, false);
}

uGUITutorialPop::~uGUITutorialPop() {
    const TICKET t1 = mImgArcTicket;
    const TICKET t2 = sArchiveManager::INVALID_TICKET;
    if (t1 != t2) {
        sArchiveManager::getInstance()->returnTicket(t1);
        mImgArcTicket = t2;
    }
    if (mpTexImg != nullptr) {
        mpTexImg->release();
        mpTexImg = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsg != nullptr) {
        mpGUIMsg->release();
        mpGUIMsg = nullptr;
    }
}

void uGUITutorialPop::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUITutorialPop::loadResource() {
    if (sTutorialGuide::getInstance()->isFinishLoadGuideData(mGuideNo)) {
        if (mImgArcTicket == (sArchiveManager::INVALID_TICKET)) {
            sTutorialGuide::cOpenGuideNo* pOpenGude = sTutorialGuide::getInstance()->getOpenGuideData(mGuideNo);
            if (pOpenGude != nullptr) {
                u32 t0 = pOpenGude->getImageId(0u);
                mImgNo = t0;
                mTagName.format("tu%06d_ID", t0);
                TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                mImgArcTicket = t2;
                sArchiveManager* t3 = sArchiveManager::getInstance();
                t3->addTagEx(t2, rArchiveListArray::convTagId(mTagName.ptr()));
                sArchiveManager::getInstance()->attestationTicket(mImgArcTicket);
                if (!mIsCreateGuideRequest) {
                    mIsCreateGuideRequest = true;
                    sTutorialGuide::getInstance()->createGuideData(mGuideNo);
                }
                if (mpGUIRes == nullptr) {
                    u32 t4 = getArcTag(0u);
                    if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(t4, rArchiveListArray::convSearchId("RES_ID_POP_TUTORIAL_GUI"), 129u, 1448850860l))) != nullptr) {
                        if (mpGUIMsg == nullptr) {
                            u32 t5 = getArcTag(0u);
                            if ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(t5, rArchiveListArray::convSearchId("RES_ID_TUTORIAL_GMD"), 129u, 0l))) != nullptr) {
                                return true;
                            } else {
                                return false;
                            }
                        } else {
                            return true;
                        }
                    } else {
                        return false;
                    }
                } else {
                    if (mpGUIMsg == nullptr) {
                        u32 t5 = getArcTag(0u);
                        if ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(t5, rArchiveListArray::convSearchId("RES_ID_TUTORIAL_GMD"), 129u, 0l))) != nullptr) {
                            return true;
                        } else {
                            return false;
                        }
                    } else {
                        return true;
                    }
                }
            } else {
                if (!mIsCreateGuideRequest) {
                    mIsCreateGuideRequest = true;
                    sTutorialGuide::getInstance()->createGuideData(mGuideNo);
                }
                if (mpGUIRes == nullptr) {
                    u32 t4 = getArcTag(0u);
                    if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(t4, rArchiveListArray::convSearchId("RES_ID_POP_TUTORIAL_GUI"), 129u, 1448850860l))) != nullptr) {
                        if (mpGUIMsg == nullptr) {
                            u32 t5 = getArcTag(0u);
                            if ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(t5, rArchiveListArray::convSearchId("RES_ID_TUTORIAL_GMD"), 129u, 0l))) != nullptr) {
                                return true;
                            } else {
                                return false;
                            }
                        } else {
                            return true;
                        }
                    } else {
                        return false;
                    }
                } else {
                    if (mpGUIMsg == nullptr) {
                        u32 t5 = getArcTag(0u);
                        if ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(t5, rArchiveListArray::convSearchId("RES_ID_TUTORIAL_GMD"), 129u, 0l))) != nullptr) {
                            return true;
                        } else {
                            return false;
                        }
                    } else {
                        return true;
                    }
                }
            }
        } else {
            if (!mIsCreateGuideRequest) {
                mIsCreateGuideRequest = true;
                sTutorialGuide::getInstance()->createGuideData(mGuideNo);
            }
            if (mpGUIRes == nullptr) {
                u32 t4 = getArcTag(0u);
                if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(t4, rArchiveListArray::convSearchId("RES_ID_POP_TUTORIAL_GUI"), 129u, 1448850860l))) != nullptr) {
                    if (mpGUIMsg == nullptr) {
                        u32 t5 = getArcTag(0u);
                        if ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(t5, rArchiveListArray::convSearchId("RES_ID_TUTORIAL_GMD"), 129u, 0l))) != nullptr) {
                            return true;
                        } else {
                            return false;
                        }
                    } else {
                        return true;
                    }
                } else {
                    return false;
                }
            } else {
                if (mpGUIMsg == nullptr) {
                    u32 t5 = getArcTag(0u);
                    if ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(t5, rArchiveListArray::convSearchId("RES_ID_TUTORIAL_GMD"), 129u, 0l))) != nullptr) {
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return true;
                }
            }
        }
    } else {
        sTutorialGuide::getInstance()->loadGuideArc(mGuideNo);
        return false;
    }
}

void uGUITutorialPop::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    setInstNull(static_cast<cGUIInstNull*>(getInstance(2, false)), true);
    u32 uPageNum = sTutorialGuide::getInstance()->getGuidePageNum();
    setObjectMessage(getObjectFromId(5, 2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 1), 0, false);
    setObjectMessage(getObjectFromId(5, 3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 2), 0, false);
    setObjectMessage(getObjectFromId(13, 2), sTutorialGuide::getInstance()->getGuideName(mGuideNo), 0, false);
    mpInstLoading = getInstance(18, false);
    if (mpInstLoading != nullptr) {
        mpInstLoading->setVisible(true);
    }
    mpObjMsg = getObjectFromId(14, 2);
    setObjectMessage(mpObjMsg, sTutorialGuide::getInstance()->getGuideMsg(mPageNo), 0, false);
    mpObjTexImg = static_cast<cGUIObjTextureRef*>(getObjectFromId(11, 14));
    if (mpObjTexImg != nullptr) {
        mpObjTexImg->setVisible(false);
    }
    mPager.setup(this, getInstance(6, false), mPageNo, uPageNum, 0);
    mPager.addMouseWheelTouchListInstScissorMask(22);
    if (uPageNum <= 1) {
        mPager.setVisible(false);
    }
    mCloseBtn.setup(this, getInstance(8, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&uGUITutorialPop::evHLPageExit));
    mBtnGuide.setup(this, getInstance(21, false), 0.0f);
    mBtnGuide.addGuide(cReferenceUIBtnGuide::GUIDE_TYPE_END);
    if (uPageNum == 0) {
        uPageNum = 1;
    }
    deleteControl(mpHLPage);
    mpHLPage = nullptr;
    mpHLPage = createControl<cHorizontalList>(uPageNum, nullptr, uPageNum);
    if (mpHLPage != nullptr) {
        mpHLPage->setMessageEvent(&uGUITutorialPop::evHLPageExit, nGUIExt::TRG_CANCEL, nullptr);
        mpHLPage->setMessageEvent(&uGUITutorialPop::evHLPageMove, nGUIExt::TRG_LEFT, nullptr);
        mpHLPage->setMessageEvent(&uGUITutorialPop::evHLPageMove, nGUIExt::TRG_RIGHT, nullptr);
        mpHLPage->setFocus(true);
        mpHLPage->setLoop(false);
        mpHLPage->setTrgLoop(false);
        mpHLPage->setUsePresetSE(true);
        mPager.setOwnerCtrl(mpHLPage);
    }
    updateDisp();
    if (mGuideNo == sTutorialGuide::getInstance()->getDispGuideNo()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE_TUTORIAL, false);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(9);
    setNextFunc(&uGUITutorialPop::updateInit);
}

u32 uGUITutorialPop::evHLPageExit(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUITutorialPop::evHLPageMove(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

void uGUITutorialPop::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITutorialPop::updateWait);
}

void uGUITutorialPop::kill() {
    this->uGUIBase::kill();
    sTutorialGuide* t0 = sTutorialGuide::getInstance();
    if (t0->mpTutorialDetail != nullptr) {
        t0->mpTutorialDetail->release();
        t0->mpTutorialDetail = nullptr;
        cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
        if (mImgArcTicket != t1) {
            sArchiveManager::getInstance()->returnTicket(mImgArcTicket);
            mImgArcTicket = t1;
        }
        if (mpTexImg != nullptr) {
            mpTexImg->release();
            mpTexImg = nullptr;
        }
        if (mpGUIRes != nullptr) {
            mpGUIRes->release();
            mpGUIRes = nullptr;
        }
        if (mpGUIMsg != nullptr) {
            mpGUIMsg->release();
            mpGUIMsg = nullptr;
        }
    } else {
        cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
        if (mImgArcTicket != t1) {
            sArchiveManager::getInstance()->returnTicket(mImgArcTicket);
            mImgArcTicket = t1;
        }
        if (mpTexImg != nullptr) {
            mpTexImg->release();
            mpTexImg = nullptr;
        }
        if (mpGUIRes != nullptr) {
            mpGUIRes->release();
            mpGUIRes = nullptr;
        }
        if (mpGUIMsg != nullptr) {
            mpGUIMsg->release();
            mpGUIMsg = nullptr;
        }
    }
}

void uGUITutorialPop::move() {
    uGUIBase::move();
    if (mImgArcTicket != sArchiveManager::INVALID_TICKET && sArchiveManager::getInstance()->isTicketLoadFinish(mImgArcTicket)) {
        MtString tagId;
        tagId.format("tu%06d_ID", mImgNo);
        if (mpTexImg != nullptr) {
            mpTexImg->release();
            mpTexImg = nullptr;
        }
        mpTexImg = static_cast<rTexture*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId(tagId), rArchiveListArray::convSearchId("RES_ID_TEX"), 1, false));
        if (mImgArcTicket != sArchiveManager::INVALID_TICKET) {
            sArchiveManager::getInstance()->returnTicket(mImgArcTicket);
            mImgArcTicket = sArchiveManager::INVALID_TICKET;
        }
        if (mpObjTexImg != nullptr) {
            mpObjTexImg->setReferenceTexture(mpTexImg);
            mpObjTexImg->setVisible(true);
        }
    }
    if (mpObjTexImg != nullptr && mpInstLoading != nullptr) {
        mpInstLoading->setVisible(!mpObjTexImg->isVisible());
    }
}

void uGUITutorialPop::updateWait() {
    (&mButton)->update();
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
    mPager.uGUIBase::cReferenceUINumPager::update();
}

void uGUITutorialPop::updateExit() {
    end();
}

void uGUITutorialPop::moveInput() {
    mCloseBtn.execute();
    mPager.execute();
    if (mpHLPage == nullptr) {
        return;
    }
    mpHLPage->execute();
}

void uGUITutorialPop::moveEvent() {
    if (getInputEvent() == INPUTEVENT_NUMPAGER_CLICK_L || getInputEvent() == INPUTEVENT_NUMPAGER_CLICK_R || getInputEvent() == INPUTEVENT_MOVE) {
        evPageMove();
    } else if (getInputEvent() == INPUTEVENT_EXIT) {
        evPageExit();
    }
}

void uGUITutorialPop::evPageMove() {
    mPageNo = mpHLPage != nullptr ? mpHLPage->getCurrentPos() : 0;
    u32 uImgNo = 0;
    sTutorialGuide::cOpenGuideNo* pOpenGude = sTutorialGuide::getInstance()->getOpenGuideData(mGuideNo);
    if (pOpenGude != nullptr) {
        uImgNo = pOpenGude->getImageId(mPageNo);
    }
    if (mImgNo != uImgNo) {
        mImgNo = uImgNo;
        if (mpObjTexImg != nullptr) {
            mpObjTexImg->setReferenceTexture(nullptr);
            mpObjTexImg->setVisible(false);
        }
        if (mImgArcTicket == sArchiveManager::INVALID_TICKET && sArchiveManager::getInstance()->isTicketLoadFinish(mImgArcTicket)) {
            if (mpTexImg != nullptr) {
                mpTexImg->release();
                mpTexImg = nullptr;
            }
        } else if (mImgArcTicket != sArchiveManager::INVALID_TICKET) {
            sArchiveManager::getInstance()->returnTicket(mImgArcTicket);
            mImgArcTicket = sArchiveManager::INVALID_TICKET;
        }
        MtString tagId;
        tagId.format("tu%06d_ID", mImgNo);
        mImgArcTicket = sArchiveManager::getInstance()->IssueTicket();
        sArchiveManager::getInstance()->addTagEx(mImgArcTicket, rArchiveListArray::convTagId(tagId));
        sArchiveManager::getInstance()->attestationTicket(mImgArcTicket);
    }
    updateDisp();
}

const MtDTI& uGUITutorialPop::getDTI() const {
    return uGUITutorialPop::DTI;
}

