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

const MtDTI& uGUITutorialPop::getDTI() const {
    return uGUITutorialPop::DTI;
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

__attribute__((weak)) void uGUITutorialPop::setup() {
    DDON_STUB("uGUITutorialPop::setup")
    /* stub */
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

__attribute__((weak)) void uGUITutorialPop::move() {
    DDON_STUB("uGUITutorialPop::move")
    /* stub */
}

void uGUITutorialPop::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITutorialPop::updateWait);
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
    // Approximate from the ELF
    if ((getInputEvent() - 52u) > 1u) {
        if (getInputEvent() == 67) {
            evPageMove();
        } else {
            if (getInputEvent() == 66) {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITutorialPop::updateExit);
            }
        }
    } else {
        evPageMove();
    }
}

__attribute__((weak)) void uGUITutorialPop::evPageMove() {
    DDON_STUB("uGUITutorialPop::evPageMove")
    /* stub */
}

u32 uGUITutorialPop::evHLPageExit(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUITutorialPop::evHLPageMove(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

inline uGUITutorialPop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUITutorialPop::MyDTI uGUITutorialPop::DTI("uGUITutorialPop", &::uGUIBase::DTI, 3152ul, 0u, 0u);

MtObject* uGUITutorialPop::MyDTI::newInstance() const {
    return new (16u) uGUITutorialPop;
}

