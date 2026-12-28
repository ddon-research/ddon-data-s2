// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPhotoUpload.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/ScreenShot.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sScreenShot.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPhotoUpload::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPhotoUpload::MyDTI uGUIPhotoUpload::DTI("uGUIPhotoUpload", &::uGUIBase::DTI, 5728ul, 0u, 0u);

inline uGUIPhotoUpload::cCate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPhotoUpload::cCate::MyDTI uGUIPhotoUpload::cCate::DTI("uGUIPhotoUpload::cCate", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* uGUIPhotoUpload::MyDTI::newInstance() const {
    return new (16u) uGUIPhotoUpload;
}

void* uGUIPhotoUpload::operator new(size_t sz, u32 align) {
    return uGUIPhotoUpload::getAllocator()->memAlloc(sz, align, uGUIPhotoUpload::DTI.getID());
}

MtObject* uGUIPhotoUpload::cCate::MyDTI::newInstance() const {
    return new (16u) uGUIPhotoUpload::cCate(0);
}

uGUIPhotoUpload::uGUIPhotoUpload() : uGUIBase(0u, false) {
    mProc = PR_NONE;
    mTimer = 0.0f;
    memset(static_cast<void*>(&mpGUIRes), 0, 300ul);
    mCateIdArray.mAutoDelete = true;
    mErrMsg.format("");
    mBaseF = mBaseF | 80u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIPhotoUpload"), 0u, false);
}

uGUIPhotoUpload::~uGUIPhotoUpload() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearScreenShotCategory();
}

bool uGUIPhotoUpload::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PHOTO_UPLOAD_GUI"), 129u, 1436407822l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_PHOTO_UPLOAD_GMD", 0u);
}

__attribute__((weak)) void uGUIPhotoUpload::setup() {
    DDON_STUB("uGUIPhotoUpload::setup")
    /* stub */
}

u32 uGUIPhotoUpload::evCtrlDecide(cControl::Message* msg) {
    s32 vPos = 0;
    s32 hPos = 0;
    if (mpVCtrl != nullptr) {
        vPos = mpVCtrl->getCurrentPos();
    }
    if (mpHCtrl != nullptr) {
        hPos = mpHCtrl->getCurrentPos();
    }
    if (mProc == PR_EDIT) {
        if (vPos == 2 && hPos == 1) {
            if (msg != nullptr) {
                msg->changeSE = 5;
            }
            setInputEvent(67);
            return 0;
        }
    }
    setInputEvent(66);
    return 0;
}

u32 uGUIPhotoUpload::evCtrlAdjustCursorH(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIPhotoUpload::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPhotoUpload::evCtrlAdjustCursorV(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) u32 uGUIPhotoUpload::evCtrlMouse(cControl::Message* msg) {
    DDON_STUB("uGUIPhotoUpload::evCtrlMouse")
    return {};
}

void uGUIPhotoUpload::setProc(uGUIPhotoUpload::PR proc) {
    if (mProc != proc) {
        mProc = proc;
        switch (mProc) {
            case PR_CATE_WAIT:
                cGUIUtility::setVisible(mpInstNull, false);
                break;
            case PR_INIT:
                cGUIUtility::setVisible(mpInstNull, true);
                cGUIUtility::setVisible(mMain.null_window, true);
                cGUIUtility::setVisible(mMain.null_pop, false);
                adjustCursor();
                break;
            case PR_EDIT:
                if (mpVCtrl != nullptr) {
                    mpVCtrl->clrCtrlF(16);
                }
                break;
            case PR_EDIT_COMMENT:
                if (mpVCtrl != nullptr) {
                    mpVCtrl->orCtrlF(16);
                }
                setupInput();
                break;
            case PR_EDIT_CATEGORY:
                if (mpVCtrl != nullptr) {
                    mpVCtrl->orCtrlF(16);
                }
                setupPulldown();
                break;
            case PR_AUTH_ADDR_WAIT:
                cGUIUtility::setVisible(mMain.null_window, false);
                cGUIUtility::setVisible(mMain.null_pop, true);
                cGUIUtility::setVisible(mMain.null_pop00, true);
                cGUIUtility::setVisible(mMain.null_pop01, false);
                mTimer = 2.0f;
                sScreenShot::getInstance()->setGetAuthAddr(false);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPhotoAuthAddressReq();
                break;
            case PR_UPLOAD_PRE_WAIT:
                preUpload();
                break;
            case PR_UPLOAD_WAIT:
                upload();
                break;
            case PR_UPLOAD_SUCCES:
                cGUIUtility::setVisible(mMain.null_window, false);
                cGUIUtility::setVisible(mMain.null_pop, true);
                cGUIUtility::setVisible(mMain.null_pop00, false);
                cGUIUtility::setVisible(mMain.null_pop01, true);
                cGUIUtility::setVisible(mMain.msg_pop01_m_txt00, true);
                cGUIUtility::setVisible(mMain.msg_pop01_m_txt01, false);
                adjustCursor();
                break;
            case PR_UPLOAD_FAILED:
                cGUIUtility::setVisible(mMain.null_window, false);
                cGUIUtility::setVisible(mMain.null_pop, true);
                cGUIUtility::setVisible(mMain.null_pop00, false);
                cGUIUtility::setVisible(mMain.null_pop01, true);
                cGUIUtility::setVisible(mMain.msg_pop01_m_txt00, false);
                cGUIUtility::setVisible(mMain.msg_pop01_m_txt01, true);
                adjustCursor();
                break;
            default:
                break;
        }
    }
}

void uGUIPhotoUpload::updateInit() {
    adjustCursor();
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPhotoUpload::updateWait);
}

void uGUIPhotoUpload::kill() {
    this->uGUIBase::kill();
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPhotoUpload::updatePtr() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    if (mpGUISystemMsg->isEnable()) {
        return;
    }
    mpGUISystemMsg = nullptr;
}

void uGUIPhotoUpload::updateWait() {
    mReference.mPulldown.update();
    mReference.mComment.update();
    switch (mProc) {
    case PR_CATE_WAIT:
        updateGetCategoryWait();
        break;
    case PR_INIT:
        setProc(PR_EDIT);
        break;
    case PR_EDIT:
        mReference.mBtn00.update();
        mReference.mBtn01.update();
        break;
    case PR_EDIT_COMMENT:
        updateInput();
        break;
    case PR_EDIT_CATEGORY:
        updatePulldown();
        break;
    case PR_AUTH_ADDR_WAIT:
        updateGetAuthAddrWait();
        break;
    case PR_UPLOAD_PRE_WAIT:
        updatePreUploadWait();
        break;
    case PR_UPLOAD_WAIT:
        updateSendScreenShotWait();
        break;
    case PR_UPLOAD_SUCCES:
    case PR_UPLOAD_FAILED:
        mReference.mBtn02.update();
        break;
    default:
        break;
    }
}

void uGUIPhotoUpload::updateInput() {
    if (mReference.mComment.isEndKeyboard()) {
        MtString replaceWord;
        cGUIUtility::replaceNGWord(
            replaceWord,
            // workaround
            reinterpret_cast<const MtString*>(reinterpret_cast<const u8*>(&mReference.mComment) + 0x110)->ptr(),
            0u);
        mReference.mComment.setMessage(replaceWord.ptr());
        setProc(PR_EDIT);
    }
}

void uGUIPhotoUpload::updatePreUploadWait() {
    if (!sScreenShot::getInstance()->isGetToken()) {
        u32 ret = sScreenShot::getInstance()->getResult();
        if (ret == sScreenShot::RESULT_COMPLETE) {
            setProc(PR_UPLOAD_WAIT);
        } else {
            MtString str = sScreenShot::getInstance()->getResultMsg();
            MT_CHAR out[512];
            u32 index = 0;
            for (u32 i = 0; i < str.length(); i++) {
                s32 length = str.length() - 1;
                if (static_cast<s32>(i) < length && str.ptr()[i] == '\\' && str.ptr()[i + 1] == 'n') {
                    out[index++] = '\n';
                    i++;
                } else {
                    out[index++] = str.ptr()[i];
                }
            }
            out[index] = '\0';
            if (strcmp(out, "error") != 0) {
                setObjectMessage(mMain.msg_pop01_m_txt01, out, 0, false);
            } else {
                setObjectMessage(mMain.msg_pop01_m_txt01, getGMDMsg(6, 0), 0, false);
            }
            setProc(PR_UPLOAD_FAILED);
        }
    }
}

void uGUIPhotoUpload::updateSendScreenShotWait() {
    mTimer -= sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
    if (mTimer > 0.0f) {
        return;
    }
    if (!sScreenShot::getInstance()->isUpload()) {
        u32 ret = sScreenShot::getInstance()->getResult();
        if (ret == sScreenShot::RESULT_COMPLETE) {
            setProc(PR_UPLOAD_SUCCES);
        } else {
            MtString str = sScreenShot::getInstance()->getResultMsg();
            MT_CHAR out[512];
            u32 index = 0;
            for (u32 i = 0; i < str.length(); i++) {
                s32 length = str.length() - 1;
                if (static_cast<s32>(i) < length && str.ptr()[i] == '\\' && str.ptr()[i + 1] == 'n') {
                    out[index++] = '\n';
                    i++;
                } else {
                    out[index++] = str.ptr()[i];
                }
            }
            out[index] = '\0';
            if (strcmp(out, "error") != 0) {
                setObjectMessage(mMain.msg_pop01_m_txt01, out, 0, false);
            } else {
                setObjectMessage(mMain.msg_pop01_m_txt01, getGMDMsg(6, 0), 0, false);
            }
            setProc(PR_UPLOAD_FAILED);
        }
    }
}

void uGUIPhotoUpload::updateExit() {
    end();
}

void uGUIPhotoUpload::moveInput() {
    if (static_cast<unsigned int>(mProc) <= 10) {
        if (((12u >> (mProc & 31)) & 1u) == 0) {
            if (((48u >> (mProc & 31)) & 1u) == 0) {
                if (((1536u >> (mProc & 31)) & 1u) != 0) {
                    if (mpButtonCtrl != nullptr) {
                        mpButtonCtrl->execute();
                    }
                }
            } else {
                mReference.mPulldown.execute();
                mReference.mComment.execute();
            }
        } else {
            if (mpHCtrl != nullptr) {
                mpHCtrl->execute();
            }
            if (mpVCtrl != nullptr) {
                mpVCtrl->execute();
            }
            mReference.mPulldown.execute();
            mReference.mComment.execute();
        }
    }
}

__attribute__((weak)) void uGUIPhotoUpload::moveEvent() {
    DDON_STUB("uGUIPhotoUpload::moveEvent")
    /* stub */
}

void uGUIPhotoUpload::adjustCursor() {
    const s32 vPos = mpVCtrl != nullptr ? mpVCtrl->getCurrentPos() : 0;
    const s32 hPos = mpHCtrl != nullptr ? mpHCtrl->getCurrentPos() : 0;
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    switch (mProc) {
    case PR_INIT:
    case PR_EDIT:
    case PR_EDIT_COMMENT:
    case PR_EDIT_CATEGORY:
        switch (vPos) {
        case 0:
            mReference.mPulldown.setFocus(true);
            break;
        case 1:
            mReference.mComment.setFocus(true);
            break;
        case 2:
            if (hPos == 0) {
                mReference.mBtn00.setFocus(true);
            } else {
                mReference.mBtn01.setFocus(true);
            }
            break;
        }
        break;
    case PR_UPLOAD_SUCCES:
    case PR_UPLOAD_FAILED:
        mReference.mBtn02.setFocus(true);
        break;
    default:
        break;
    }
}

void uGUIPhotoUpload::upload() {
    if (mReference.mPulldown.mCursorIdx < static_cast<s32>(mCateIdArray.length())) {
        sScreenShot::getInstance()->setShotCategory(mCateIdArray.at(mReference.mPulldown.mCursorIdx)->id);
    }
    sScreenShot::getInstance()->setShotComment(mReference.mComment.getMessage());
    u32 error = sScreenShot::getInstance()->uploadScreenShot();
    switch (error) {
    case sScreenShot::RET_NO_SSHOT:
        setObjectMessage(mMain.msg_pop01_m_txt01, mErrMsg, 0, false);
        setProc(PR_UPLOAD_FAILED);
        break;
    case sScreenShot::RET_UPLOAD_NOW:
        setObjectMessage(mMain.msg_pop01_m_txt01, getGMDMsg(9, 0), 0, false);
        setProc(PR_UPLOAD_FAILED);
        break;
    case sScreenShot::RET_FAILED:
    case sScreenShot::RET_NOT_LOGIN:
    case sScreenShot::RET_NOT_STAGE:
    case sScreenShot::RET_NOT_GAME:
    case sScreenShot::RET_NOT_CLIENT:
    case sScreenShot::RET_NOT_BUFF:
    case sScreenShot::RET_GET_TOKEN_NOW:
    case sScreenShot::RET_NG_UPLOAD_URL:
        setObjectMessage(mMain.msg_pop01_m_txt01, getGMDMsg(6, 0), 0, false);
        setProc(PR_UPLOAD_FAILED);
        break;
    case sScreenShot::RET_NOT_GET_TOKEN:
    default:
        break;
    }
}

bool uGUIPhotoUpload::setupCategory() {
    MtTypedArray<CDataScreenShotCategory>* pVec = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getScreenShotCategory();
    if (pVec == nullptr) {
        return false;
    }
    mCateIdArray.deleteAll(true);
    mReference.mPulldown.deleteMsgList();
    u32 size = pVec->length();
    if (size == 0) {
        return false;
    }
    for (u32 i = 0; i < size; i++) {
        mReference.mPulldown.addMessage(pVec->at(i)->m_wstrName, true);
        mCateIdArray.add(new (16) cCate(pVec->at(i)->m_unId));
    }
    if (mCateIdArray.length() <= 6) {
        mReference.mPulldown.setVisibleSize(mCateIdArray.length());
    }
    return true;
}

const MtDTI& uGUIPhotoUpload::getDTI() const {
    return uGUIPhotoUpload::DTI;
}

const MtDTI& uGUIPhotoUpload::cCate::getDTI() const {
    return uGUIPhotoUpload::cCate::DTI;
}

template MtTypedArray<uGUIPhotoUpload::cCate>::~MtTypedArray();

