// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPhotoAlbum.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sPad.h"
#include "../../XFramework/sRender.h"
#include "sScreenShot.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPhotoUpload.h"
#include "uGUISystemMsg.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
static const f32 cate_frame[2] = {
    0x1p+0f,
    0x1.8p+1f,
};
}

MtObject* uGUIPhotoAlbum::MyDTI::newInstance() const {
    return new (16u) uGUIPhotoAlbum;
}

void* uGUIPhotoAlbum::operator new(size_t sz, u32 align) {
    return uGUIPhotoAlbum::getAllocator()->memAlloc(sz, align, uGUIPhotoAlbum::DTI.getID());
}

uGUIPhotoAlbum::uGUIPhotoAlbum() : uGUIsMenuBase(0u, false) {
    mUploadProc = static_cast<uGUIPhotoAlbum::PR_UPLOAD>(0);
    mpHCtrl = nullptr;
    mpVCtrl = nullptr;
    mpButtonCtrl = nullptr;
    mpGUIPhotoUpload = nullptr;
    mpGUISystemMsg = nullptr;
    mpInstNullLTop = nullptr;
    mpInstNullRBottom = nullptr;
    mpInstNullAlbum = nullptr;
    mpInstNull = nullptr;
    mpGMDRes = nullptr;
    mpGUIRes = nullptr;
    mbSetupPhoto = false;
    mbChangePhoto = false;
    mbSuccessRead = false;
    mSelectResult = 0;
    mMaxPage = 0;
    mAlbumMode = static_cast<uGUIPhotoAlbum::ALBUM_MODE>(0);
    mFlowId = 0;
    mAlpha = 1.0f;
    mTimer = 0.0f;
    mIsDisp = false;
    mBaseF |= 80u;
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIPhotoAlbum"), 0u, false);
    mOpenSeNo = 37u;
}

uGUIPhotoAlbum::~uGUIPhotoAlbum() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

bool uGUIPhotoAlbum::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PHOTO_ALBUM_GUI"), 129u, 1435891201l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PHOTO_ALBUM_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPhotoAlbum::setup() {
    DDON_STUB("uGUIPhotoAlbum::setup")
    /* stub */
}

u32 uGUIPhotoAlbum::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPhotoAlbum::evCtrlDecide(cControl::Message* msg) {
    const u32 select = getCtrlPos(mpVCtrl);
    if (mFlowId == 3) {
        if (select != 0) {
            if (sScreenShot::getInstance()->isExistsScreenShot() && !mbSetupPhoto) {
                msg->changeSE = 0;
                return 0;
            }
        } else if (mMaxPage <= 0) {
            return 0;
        }
        setInputEvent(66);
    } else if (msg != nullptr) {
        msg->changeSE = 0;
    }
    return 0;
}

u32 uGUIPhotoAlbum::evCtrlStart(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIPhotoAlbum::evCtrlAdjustSideCursor(cControl::Message* msg) {
    if (mFlowId != 7) {
        if (mFlowId == 3) {
            setInputEvent(69u);
        }
    } else {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIPhotoAlbum::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIPhotoAlbum::evCtrlMouse(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
        if (msg->mouse_hit_id <= 1) {
            if (mpVCtrl != nullptr) {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                    if (mFlowId == 3) {
                        if (mpVCtrl->mCurrentPos != 0) {
                            if (sScreenShot::getInstance()->isExistsScreenShot()) {
                                if (!mbSetupPhoto) {
                                    msg->changeSE = 0;
                                } else {
                                    setInputEvent(66u);
                                }
                            } else {
                                setInputEvent(66u);
                            }
                        } else {
                            if (mMaxPage > 0) {
                                setInputEvent(66u);
                            }
                        }
                    } else {
                        msg->changeSE = 0;
                    }
                } else {
                    if (mFlowId == 3) {
                        if (mpVCtrl->mCurrentPos != 0) {
                            if (sScreenShot::getInstance()->isExistsScreenShot()) {
                                if (!mbSetupPhoto) {
                                    msg->changeSE = 0;
                                } else {
                                    setInputEvent(66u);
                                }
                            } else {
                                setInputEvent(66u);
                            }
                        } else {
                            if (mMaxPage > 0) {
                                setInputEvent(66u);
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void uGUIPhotoAlbum::kill() {
    this->uGUIBase::kill();
    if (mAlbum.mpObjTexRefSamnail != nullptr) {
        mAlbum.mpObjTexRefSamnail->setReferenceTexture(static_cast<rTexture*>(nullptr));
    }
    if (mFull.mpObjTexRefSamnailFull != nullptr) {
        mFull.mpObjTexRefSamnailFull->setReferenceTexture(static_cast<rTexture*>(nullptr));
    }
    if (sScreenShot::getInstance() != nullptr) {
        sScreenShot::getInstance()->releaseScreenShotTexture();
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPhotoUpload != nullptr) {
        mpGUIPhotoUpload->kill();
        mpGUIPhotoUpload = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPhotoAlbum::updatePtr() {
}

void uGUIPhotoAlbum::updateInit() {
    init();
    if (mFlowId == 7) {
        updateAlpha();
        mFull.mNumPageBtn.uGUIBase::cReferenceUINumPager::update();
    } else {
        if (mFlowId == 3) {
            mAlbum.mNumPageBtn.uGUIBase::cReferenceUINumPager::update();
            mAlbum.mClose.uGUIBase::cReferenceUICloseBtn::update();
        }
    }
    mCateList.mCursor.uGUIBase::cReferenceUIVlCursor::update();
    mCateList.mEnable[0] = true;
    mCateList.mEnable[1] = mbSetupPhoto;
    if (changePhoto()) {
        if (mAlbumMode == UPLOAD_MODE) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPhotoAlbum::updateUpload);
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPhotoAlbum::updateWait);
}

void uGUIPhotoAlbum::init() {
    MtStringEx<128> tmp;
    s32 saveMaxPage = 100;
    mMaxPage = 1;
    if (mpHCtrl != nullptr) {
        mpHCtrl->resetItemNum(1, nullptr, 0);
    }
    setObjectMessage(mAlbum.mpObjMsgTitle00, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 5), 0, false);
    setObjectMessage(mAlbum.mpObjMsgTitle01, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4), 0, false);
    setObjectMessage(mAlbum.mpObjMsgSaveTitle, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3), 0, false);
    setObjectMessage(mAlbum.mpObjMsgSaveSlash, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8), 0, false);
    MtColor color;
    color.rgba = mMaxPage == saveMaxPage ? 0xff1414aau : 0xff969696u;
    setMsgAnalyzerWork(0, cGUIUtility::getNumberString<128>(tmp, mMaxPage));
    setObjectMessageColor(mAlbum.mpObjMsgSaveNum, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10), color, 0, false);
    setMsgAnalyzerWork(0, cGUIUtility::getNumberString<128>(tmp, saveMaxPage));
    setObjectMessage(mAlbum.mpObjMsgSaveMax, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10), 0, false);
    setObjectMessage(mAlbum.mpObjMsgHeadTitle, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2), 0, false);
    mAlbum.mNumPageBtn.setOwnerCtrl(mpHCtrl);
    setObjectMessage(mFull.mpObjMsgTitle00, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1), 0, false);
    setObjectMessage(mFull.mpObjMsgTitle01, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0), 0, false);
    mFull.mNumPageBtn.setOwnerCtrl(mpHCtrl);
    setSequenceId(mFull.mpInstAnmTitle, 0xf4240, false);
    setObjectMessage(mCateList.mCate[0].mpObjMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6), 0, false);
    mCateList.mCate[0].mpObjTex->setCurrentFrame(1.0f, true);
    setObjectMessage(mCateList.mCate[1].mpObjMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 12), 0, false);
    mCateList.mCate[1].mpObjTex->setCurrentFrame(3.0f, true);
    adjustCategory();
    mbChangePhoto = true;
}

void uGUIPhotoAlbum::updateWait() {
    if (mFlowId == 7) {
        updateAlpha();
        mFull.mNumPageBtn.uGUIBase::cReferenceUINumPager::update();
    } else {
        if (mFlowId == 3) {
            mAlbum.mNumPageBtn.uGUIBase::cReferenceUINumPager::update();
            mAlbum.mClose.uGUIBase::cReferenceUICloseBtn::update();
        }
    }
    mCateList.mCursor.uGUIBase::cReferenceUIVlCursor::update();
    mCateList.mEnable[0] = true;
    mCateList.mEnable[1] = mbSetupPhoto;
    if (!changePhoto()) {
        return;
    }
    if (mAlbumMode != UPLOAD_MODE) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPhotoAlbum::updateUpload);
}

void uGUIPhotoAlbum::updateAlpha() {
    if (mIsDisp) {
        mAlpha += 0.2f;
        if (mAlpha > 1.0f) {
            mAlpha = 1.0f;
        }
        mTimer += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
        if (mTimer >= 5.0f) {
            mIsDisp = false;
        }
    } else {
        mAlpha += -0.2f;
        if (mAlpha < 0.0f) {
            mAlpha = 0.0f;
        }
    }
    if (sPad::getInstance()->getOn(0u) != 0 || static_cast<sKeyboardExt*>(sKeyboard::getInstance())->isKbGetOn() || (static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isMouseMode() && static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.getPos() != static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.getPosOld())) {
        mIsDisp = true;
        mTimer = 0.0f;
    }
    mFull.mpInstNullLefttop->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlpha));
    mFull.mpInstNullRightbottom->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlpha));
}

__attribute__((weak)) bool uGUIPhotoAlbum::changePhoto() {
    DDON_STUB("uGUIPhotoAlbum::changePhoto")
    return {};
}

void uGUIPhotoAlbum::updateUpload() {
    switch (mUploadProc) {
    case PR_UPLOAD_INIT: {
        if (mpGUIPhotoUpload != nullptr) {
            mpGUIPhotoUpload->kill();
            mpGUIPhotoUpload = nullptr;
        }
        uGUIPhotoUpload* t1 = new (16u) uGUIPhotoUpload;
        mpGUIPhotoUpload = t1;
        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 13u);
        reinterpret_cast<MtString*>(reinterpret_cast<u8*>(t1) + 0x1658)->format(t2);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(getMoveLine())), mpGUIPhotoUpload, getUnitGroup());
        uGUIPhotoUpload* t4 = mpGUIPhotoUpload;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t4) + 0x69c) =
            getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + 0x6a0);
        mUploadProc = PR_UPLOAD_WAIT;
        break;
    }
    case PR_UPLOAD_WAIT:
        if ((mpGUIPhotoUpload->*&uGUIPhotoAlbum::mResult) != RESULT_EXIT) {
            break;
        }
        if (mpGUIPhotoUpload != nullptr) {
            mpGUIPhotoUpload->*&uGUIPhotoAlbum::mEndType = ENDTYPE_KILL;
            (mpGUIPhotoUpload->*&uGUIPhotoAlbum::end)();
        }
        mpGUIPhotoUpload = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        mAlbumMode = VIEW_MODE;
        mUploadProc = PR_UPLOAD_INIT;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&uGUIPhotoAlbum::updateWait);
        break;
    }
}

void uGUIPhotoAlbum::updateExit() {
    end();
}

void uGUIPhotoAlbum::moveInput() {
    if (mAlbumMode == UPLOAD_MODE) {
        return;
    }
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->mResult == RESULT_EXIT) {
            mpGUISystemMsg->mEndType = 0;
            mpGUISystemMsg->mpCheckExitGUIFunc = &::uGUIBase::forceExitFunc;
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUISystemMsg) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUISystemMsg) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                mpGUISystemMsg->callbackChangeVisibleTrueToFalse();
            }
            mpGUISystemMsg = nullptr;
        }
    } else {
        if (mFlowId == 7) {
            mFull.mNumPageBtn.execute();
        } else {
            if (mFlowId == 3) {
                mAlbum.mClose.execute();
                mAlbum.mNumPageBtn.execute();
                if (mpVCtrl != nullptr) {
                    mpVCtrl->execute();
                }
            }
        }
        if (mpHCtrl != nullptr) {
            if (mpButtonCtrl != nullptr) {
                mpHCtrl->execute();
                mpButtonCtrl->execute();
            }
        }
    }
}

void uGUIPhotoAlbum::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            adjustCategory();
            evDecide();
            break;
        }
        case 1:
        {
            if (mFlowId == 7) {
                mFlowId = 3;
                setPlayingFlow(getFlow(3u), true);
                if (mFlowId == 7) {
                    if (mpHCtrl != nullptr) {
                        mFull.mNumPageBtn.mNum = mpHCtrl->getCurrentPos();
                        mFull.mNumPageBtn.changeString();
                    } else {
                        mFull.mNumPageBtn.mNum = 0;
                        mFull.mNumPageBtn.changeString();
                    }
                } else {
                    if (mFlowId == 3) {
                        if (mpHCtrl != nullptr) {
                            mAlbum.mNumPageBtn.mNum = mpHCtrl->getCurrentPos();
                            mAlbum.mNumPageBtn.changeString();
                            adjustCategory();
                        } else {
                            mAlbum.mNumPageBtn.mNum = 0;
                            mAlbum.mNumPageBtn.changeString();
                            adjustCategory();
                        }
                    }
                }
            } else {
                if (mFlowId == 3) {
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPhotoAlbum::updateExit);
                }
            }
            break;
        }
        case 2:
        {
            adjustCategory();
            break;
        }
        case 4:
        {
            if (mFlowId == 3) {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPhotoAlbum::updateExit);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIPhotoAlbum::evDecide() {
    const u32 select = getCtrlPos(mpVCtrl);
    if (mFlowId != 3) {
        return;
    }
    if (select == 1) {
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->kill();
            mpGUISystemMsg = nullptr;
        }
        if (sScreenShot::getInstance()->isExistsScreenShot()) {
            mUploadProc = PR_UPLOAD_INIT;
            mAlbumMode = UPLOAD_MODE;
        } else {
            mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 13u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
        }
    } else if (select == 0) {
        if (mMaxPage > 0) {
            mFlowId = 7;
            setPlayingFlow(getFlow(7u), true);
            switch (mFlowId) {
            case 7:
                mFull.mNumPageBtn.mNum = getCtrlPos(mpHCtrl);
                mFull.mNumPageBtn.changeString();
                break;
            case 3:
                mAlbum.mNumPageBtn.mNum = getCtrlPos(mpHCtrl);
                mAlbum.mNumPageBtn.changeString();
                adjustCategory();
                break;
            }
            if (mCateList.mCursor.mpInstance != nullptr) {
                mCateList.mCursor.mpInstance->setVisible(false);
            }
        }
    }
    if (select < CATE_NUM) {
        setSequenceId(mCateList.mCate[select].mpInstAnm, 4u, false);
        mCateList.mCate[select].mpObjTex->setCurrentFrame(::cate_frame[select], true);
    }
}

void uGUIPhotoAlbum::adjustCategory() {
    const u32 select = getCtrlPos(mpVCtrl);
    if (mFlowId == 3) {
        for (u32 i = 0; i < CATE_NUM; i++) {
            setSequenceId(mCateList.mCate[i].mpInstAnm, 1u, false);
            mCateList.mCate[i].mpObjTex->setCurrentFrame(cate_frame[i], true);
        }
        if (select < CATE_NUM) {
            setSequenceId(mCateList.mCate[select].mpInstAnm, 5u, false);
            mCateList.mCate[select].mpObjTex->setCurrentFrame(cate_frame[select], true);
            mCateList.mCursor.setPosTargetY(cGUIUtility::getPosY(mCateList.mCate[select].mpInstNull) + mCateList.mCursorOffset.y, false);
            mCateList.mCursor.setVisible(true);
        }
    }
}

void uGUIPhotoAlbum::adjustScale() {
    if (mpInstNullAlbum == nullptr) {
        return;
    }
    if (mpInstNullRBottom == nullptr) {
        return;
    }
    if (mpInstNullLTop == nullptr) {
        return;
    }
    f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    cGUIInstNull* t0 = mpInstNullAlbum;
    if (t0 != nullptr) {
        t0->setScaleX(fScaleRate);
        t0->setScaleY(fScaleRate);
        t0->setScaleZ(fScaleRate);
        cGUIInstNull* t1 = mpInstNullRBottom;
        if (t1 != nullptr) {
            t1->setScaleX(fScaleRate);
            t1->setScaleY(fScaleRate);
            t1->setScaleZ(fScaleRate);
            cGUIInstNull* t2 = mpInstNullLTop;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
            }
        } else {
            cGUIInstNull* t2 = mpInstNullLTop;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
            }
        }
    } else {
        cGUIInstNull* t1 = mpInstNullRBottom;
        if (t1 != nullptr) {
            t1->setScaleX(fScaleRate);
            t1->setScaleY(fScaleRate);
            t1->setScaleZ(fScaleRate);
            cGUIInstNull* t2 = mpInstNullLTop;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
            }
        } else {
            cGUIInstNull* t2 = mpInstNullLTop;
            if (t2 != nullptr) {
                t2->setScaleX(fScaleRate);
                t2->setScaleY(fScaleRate);
                t2->setScaleZ(fScaleRate);
            }
        }
    }
}

bool uGUIPhotoAlbum::isForceSamplerLinear(cGUIObject* pObj) const {
    if (!this->uGUIBase::isForceSamplerLinear(pObj)) {
        if (mpInstNullAlbum != nullptr) {
            if (mpInstNullAlbum->mScale.x > 1.0f) {
                return true;
            }
        }
        return false;
    } else {
        return true;
    }
}

const MtDTI& uGUIPhotoAlbum::getDTI() const {
    return uGUIPhotoAlbum::DTI;
}

inline uGUIPhotoAlbum::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPhotoAlbum::MyDTI uGUIPhotoAlbum::DTI("uGUIPhotoAlbum", &::uGUIsMenuBase::DTI, 3600ul, 0u, 0u);

namespace {
static const MtFloat2 LIMIT_RESOLUTION(1920.0f, 1080.0f);
}

template MtTypedArray<uGUIPhotoAlbum::cItem>::~MtTypedArray();

