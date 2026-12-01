// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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

const MtDTI& uGUIPhotoUpload::getDTI() const {
    return uGUIPhotoUpload::DTI;
}

void* uGUIPhotoUpload::operator new(size_t sz, u32 align) {
    return uGUIPhotoUpload::getAllocator()->memAlloc(sz, align, uGUIPhotoUpload::DTI.getID());
}

uGUIPhotoUpload::uGUIPhotoUpload() : uGUIBase(0u, false) {
    // Approximate from the ELF
    mProc = PR_NONE;
    mTimer = 0.0f;
    memset(static_cast<void*>(&mpGUIRes), 0, 300ul);
    mCateIdArray.mAutoDelete = true;
    mErrMsg.format("");
    mBaseF = mBaseF | 80u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIPhotoUpload"), 0u, false);
}

__attribute__((noinline)) uGUIPhotoUpload::~uGUIPhotoUpload() {
    // Approximate from the ELF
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

void uGUIPhotoUpload::updateInit() {
    adjustCursor();
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPhotoUpload::updateWait);
}

__attribute__((weak)) void uGUIPhotoUpload::updateWait() {
    DDON_STUB("uGUIPhotoUpload::updateWait")
    /* stub */
}

void uGUIPhotoUpload::updateExit() {
    end();
}

void uGUIPhotoUpload::moveInput() {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mProc) <= 10) {
        if (((12ul >> (static_cast<unsigned long>(mProc) & 31)) & 1ul) == 0) {
            if (((48ul >> (static_cast<unsigned long>(mProc) & 31)) & 1ul) == 0) {
                if (((1536ul >> (static_cast<unsigned long>(mProc) & 31)) & 1ul) != 0) {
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

__attribute__((weak)) void uGUIPhotoUpload::setProc(uGUIPhotoUpload::PR proc) {
    DDON_STUB("uGUIPhotoUpload::setProc")
    /* stub */
}

__attribute__((weak)) void uGUIPhotoUpload::adjustCursor() {
    // Approximate from the ELF
    unsigned int i0_3;
    s32 v0_8;
    s32 v0_9;
    s32 v1_8;
    s32 v1_9;
    if (mpVCtrl != nullptr) {
        if (mpHCtrl != nullptr) {
            if (mRefrenceUIArray.mLength == 0) {
                v1_8 = mpVCtrl->getCurrentPos();
                v1_9 = mpHCtrl->getCurrentPos();
                if (static_cast<unsigned int>(mProc - 9) > 1) {
                    if (static_cast<unsigned int>(mProc - 2) <= 3) {
                        if (v1_8 != 2) {
                            if (v1_8 == 1) {
                                mReference.mComment.uGUIBase::cReferenceUITextBox::setFocus(true);
                            } else {
                                if (v1_8 == 0) {
                                    mReference.mPulldown.uGUIBase::cReferenceUIPullDown::setFocus(true);
                                }
                            }
                        } else {
                            if (v1_9 != 0) {
                                mReference.mBtn01.uGUIBase::cReferenceUIButton::setFocus(true);
                            } else {
                                mReference.mBtn00.uGUIBase::cReferenceUIButton::setFocus(true);
                            }
                        }
                    }
                } else {
                    mReference.mBtn02.uGUIBase::cReferenceUIButton::setFocus(true);
                }
                return;
            } else {
                i0_3 = 0;
                v0_8 = mpVCtrl->getCurrentPos();
                v0_9 = mpHCtrl->getCurrentPos();
            }
        } else {
            if (mRefrenceUIArray.mLength == 0) {
                v1_8 = mpVCtrl->getCurrentPos();
                v1_9 = 0;
                if (static_cast<unsigned int>(mProc - 9) > 1) {
                    if (static_cast<unsigned int>(mProc - 2) <= 3) {
                        if (v1_8 != 2) {
                            if (v1_8 == 1) {
                                mReference.mComment.uGUIBase::cReferenceUITextBox::setFocus(true);
                            } else {
                                if (v1_8 == 0) {
                                    mReference.mPulldown.uGUIBase::cReferenceUIPullDown::setFocus(true);
                                }
                            }
                        } else {
                            if (v1_9 != 0) {
                                mReference.mBtn01.uGUIBase::cReferenceUIButton::setFocus(true);
                            } else {
                                mReference.mBtn00.uGUIBase::cReferenceUIButton::setFocus(true);
                            }
                        }
                    }
                } else {
                    mReference.mBtn02.uGUIBase::cReferenceUIButton::setFocus(true);
                }
                return;
            } else {
                i0_3 = 0;
                v0_8 = mpVCtrl->getCurrentPos();
                v0_9 = 0;
            }
        }
    } else {
        if (mpHCtrl != nullptr) {
            if (mRefrenceUIArray.mLength == 0) {
                v1_8 = 0;
                v1_9 = mpHCtrl->getCurrentPos();
                if (static_cast<unsigned int>(mProc - 9) > 1) {
                    if (static_cast<unsigned int>(mProc - 2) <= 3) {
                        if (v1_8 != 2) {
                            if (v1_8 == 1) {
                                mReference.mComment.uGUIBase::cReferenceUITextBox::setFocus(true);
                            } else {
                                if (v1_8 == 0) {
                                    mReference.mPulldown.uGUIBase::cReferenceUIPullDown::setFocus(true);
                                }
                            }
                        } else {
                            if (v1_9 != 0) {
                                mReference.mBtn01.uGUIBase::cReferenceUIButton::setFocus(true);
                            } else {
                                mReference.mBtn00.uGUIBase::cReferenceUIButton::setFocus(true);
                            }
                        }
                    }
                } else {
                    mReference.mBtn02.uGUIBase::cReferenceUIButton::setFocus(true);
                }
                return;
            } else {
                i0_3 = 0;
                v0_8 = 0;
                v0_9 = mpHCtrl->getCurrentPos();
            }
        } else {
            if (mRefrenceUIArray.mLength == 0) {
                v1_8 = 0;
                v1_9 = 0;
                if (static_cast<unsigned int>(mProc - 9) > 1) {
                    if (static_cast<unsigned int>(mProc - 2) <= 3) {
                        if (v1_8 != 2) {
                            if (v1_8 == 1) {
                                mReference.mComment.uGUIBase::cReferenceUITextBox::setFocus(true);
                            } else {
                                if (v1_8 == 0) {
                                    mReference.mPulldown.uGUIBase::cReferenceUIPullDown::setFocus(true);
                                }
                            }
                        } else {
                            if (v1_9 != 0) {
                                mReference.mBtn01.uGUIBase::cReferenceUIButton::setFocus(true);
                            } else {
                                mReference.mBtn00.uGUIBase::cReferenceUIButton::setFocus(true);
                            }
                        }
                    }
                } else {
                    mReference.mBtn02.uGUIBase::cReferenceUIButton::setFocus(true);
                }
                return;
            } else {
                i0_3 = 0;
                v0_8 = 0;
                v0_9 = 0;
            }
        }
    }
    for (;;) {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->setFocus(false);
        if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
            i0_3 += 1u;
        } else {
            v1_8 = v0_8;
            v1_9 = v0_9;
            break;
        }
    }
    if (static_cast<unsigned int>(mProc - 9) > 1) {
        if (static_cast<unsigned int>(mProc - 2) <= 3) {
            if (v1_8 != 2) {
                if (v1_8 == 1) {
                    mReference.mComment.uGUIBase::cReferenceUITextBox::setFocus(true);
                } else {
                    if (v1_8 == 0) {
                        mReference.mPulldown.uGUIBase::cReferenceUIPullDown::setFocus(true);
                    }
                }
            } else {
                if (v1_9 != 0) {
                    mReference.mBtn01.uGUIBase::cReferenceUIButton::setFocus(true);
                } else {
                    mReference.mBtn00.uGUIBase::cReferenceUIButton::setFocus(true);
                }
            }
        }
    } else {
        mReference.mBtn02.uGUIBase::cReferenceUIButton::setFocus(true);
    }
}

__attribute__((weak)) void uGUIPhotoUpload::updateInput() {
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

__attribute__((weak)) bool uGUIPhotoUpload::setupCategory() {
    DDON_STUB("uGUIPhotoUpload::setupCategory")
    return {};
}

__attribute__((weak)) void uGUIPhotoUpload::upload() {
    DDON_STUB("uGUIPhotoUpload::upload")
    /* stub */
}

__attribute__((weak)) void uGUIPhotoUpload::updatePreUploadWait() {
    DDON_STUB("uGUIPhotoUpload::updatePreUploadWait")
    /* stub */
}

__attribute__((weak)) void uGUIPhotoUpload::updateSendScreenShotWait() {
    DDON_STUB("uGUIPhotoUpload::updateSendScreenShotWait")
    /* stub */
}

__attribute__((weak)) u32 uGUIPhotoUpload::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIPhotoUpload::evCtrlDecide")
    return {};
}

u32 uGUIPhotoUpload::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPhotoUpload::evCtrlAdjustCursorV(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIPhotoUpload::evCtrlAdjustCursorH(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

__attribute__((weak)) u32 uGUIPhotoUpload::evCtrlMouse(cControl::Message* msg) {
    DDON_STUB("uGUIPhotoUpload::evCtrlMouse")
    return {};
}

inline uGUIPhotoUpload::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPhotoUpload::MyDTI uGUIPhotoUpload::DTI("uGUIPhotoUpload", &::uGUIBase::DTI, 5728ul, 0u, 0u);

MtObject* uGUIPhotoUpload::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIPhotoUpload;
}

const MtDTI& uGUIPhotoUpload::cCate::getDTI() const {
    return uGUIPhotoUpload::cCate::DTI;
}

inline uGUIPhotoUpload::cCate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPhotoUpload::cCate::MyDTI uGUIPhotoUpload::cCate::DTI("uGUIPhotoUpload::cCate", &::MtObject::DTI, 16ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPhotoUpload::cCate::MyDTI::newInstance() const {
    DDON_STUB("uGUIPhotoUpload::cCate::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<uGUIPhotoUpload::cCate>::~MtTypedArray();

