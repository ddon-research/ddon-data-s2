// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUITitle.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "aMenu.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cOpeningMovie.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICredit.h"
#include "uGUIOption.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const MtFloat4 elf_mMenuUVTable_25b54b0[6] __asm__("_ZL12mMenuUVTable") __attribute__((visibility("hidden")));
extern bool isRunLauncher;

MT_CHAR gResourceVersion[64];

const MtDTI& uGUITitle::getDTI() const {
    return uGUITitle::DTI;
}

void* uGUITitle::operator new(size_t sz, u32 align) {
    return uGUITitle::getAllocator()->memAlloc(sz, align, uGUITitle::DTI.getID());
}

uGUITitle::uGUITitle() : uGUIBase(0u, false) {
    mpInstAnimLogoBack = nullptr;
    mpInstAnimFixLogo = nullptr;
    mpInstScr = nullptr;
    mpInstNull = nullptr;
    mpGUIRes = nullptr;
    mDistCursor = 0;
    mPosYCursorInit = 0.0f;
    mPosYCursorTgt = 0.0f;
    mpSeRes = nullptr;
    mpSoundRes = nullptr;
    mpCtrl = nullptr;
    mpOpeningMovie = nullptr;
    mpGUIMenuChild = nullptr;
    mAlpha = 1.0f;
    mpGMDRes = nullptr;
    mRno = 0;
    mIsEffectOff = false;
    mMenuNum = 0;
    mMenuTag[4] = 0;
    mMenuTag[5] = 0;
    mMenuTag[2] = 0;
    mMenuTag[3] = 0;
    mMenuTag[0] = 0;
    mMenuTag[1] = 0;
    mpInstMenu[5] = nullptr;
    mpInstMenu[4] = nullptr;
    mpInstMenu[3] = nullptr;
    mpInstMenu[2] = nullptr;
    mpInstMenu[1] = nullptr;
    mpInstMenu[0] = nullptr;
    mpObjMsg = nullptr;
    mpObjWindows[2] = nullptr;
    mpObjWindows[1] = nullptr;
    mpObjWindows[0] = nullptr;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUITitle"), 0u, false);
}

uGUITitle::~uGUITitle() {
    if (mpOpeningMovie != nullptr) {
        delete mpOpeningMovie;
        mpOpeningMovie = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUITitle::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUITitle::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TITLE_00_GUI"), 129u, 1460692978l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TITLE_MENU_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpSoundRes == nullptr) && ((mpSoundRes = static_cast<rSoundStreamRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_START_STQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_TITLE_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUITitle::setup() {
    DDON_STUB("uGUITitle::setup")
    /* stub */
}

void uGUITitle::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIMenuChild != nullptr) {
        mpGUIMenuChild->kill();
        mpGUIMenuChild = nullptr;
    }
    if (mpOpeningMovie != nullptr) {
        delete mpOpeningMovie;
        mpOpeningMovie = nullptr;
    }
    if (sGame::getInstance() == nullptr) {
        return;
    }
    sGame::getInstance()->fadeIn(0.0f, 0u);
}

void uGUITitle::updatePtr() {
}

void uGUITitle::updateInit() {
    MtSize DefaultSize;
    MtSize size;
    DefaultSize = MtSizeF(mpObjWindows[1]->getSize());
    applyCast(mpObjMsg, getObjectFromId(getInstance(42, false), 2));
    size.h = DefaultSize.h * mpObjMsg->getLineNum(0);
    size.w = mpObjMsg->mMsgWidth;
    MtSize tmpSize = size - DefaultSize;
    MtFloat2 ofs;
    ofs.x = tmpSize.w;
    mpObjWindows[0]->setPositionX(mpObjWindows[0]->getPositionX() - ofs.x);
    size.w = floor(static_cast<f32>(size.w));
    size.h = floor(static_cast<f32>(size.h));
    mpObjWindows[1]->setSize(MtFloat2(size.w, size.h));
    sGame::getInstance()->fadeIn(0.0f, 0);
    setNextFunc(&uGUITitle::updateIn);
}

void uGUITitle::updateIn() {
    if (!mIsFlowEnd) {
        return;
    }
    setSequenceIdWithTexRect(mpCtrl->getCurrentPos(), 4u);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateWait);
}

void uGUITitle::updateWait() {
    updateDisp();
    if (mpGUIMenuChild != nullptr) {
        if (mpGUIMenuChild->mResult == RESULT_EXIT) {
            mpGUIMenuChild->kill();
            mpGUIMenuChild = nullptr;
            setSequenceIdWithTexRect(mpCtrl->getCurrentPos(), 4u);
        }
    } else {
        if (mpCtrl != nullptr) {
            mpCtrl->execute();
        }
    }
}

void uGUITitle::updateOut() {
    updateDisp();
    if (!mIsFlowEnd) {
        return;
    }
    mIsEffectOff = true;
    sGame::getInstance()->fadeOut(0.0f, 0u);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateExit);
}

void uGUITitle::updateMovie() {
    updateDisp();
    switch (static_cast<unsigned int>(mRno - 1)) {
        case 0:
        {
            if (mIsFlowEnd) {
                mRno = 2;
            }
            break;
        }
        case 1:
        {
            mIsEffectOff = true;
            if (mpOpeningMovie != nullptr) {
                delete mpOpeningMovie;
                mpOpeningMovie = nullptr;
                cOpeningMovie* t2 = new (16u) cOpeningMovie;
                if ((mpOpeningMovie = t2) != nullptr) {
                    t2->mEndFadeType = 0;
                    t2->initMovie(0u);
                    mRno = 3;
                }
            } else {
                cOpeningMovie* t2 = new (16u) cOpeningMovie;
                if ((mpOpeningMovie = t2) != nullptr) {
                    t2->mEndFadeType = 0;
                    t2->initMovie(0u);
                    mRno = 3;
                }
            }
            break;
        }
        case 2:
        {
            if (mpOpeningMovie != nullptr) {
                if (mRno == 3) {
                    if (static_cast<unsigned char>(mpOpeningMovie->mRno0 + 253) <= 1) {
                        mpInstNull->setVisible(false);
                        sGame::getInstance()->fadeIn(0.0f, 0u);
                        mRno = 4;
                        if (mpOpeningMovie->moveMovie()) {
                            if (mpOpeningMovie != nullptr) {
                                delete mpOpeningMovie;
                                mpOpeningMovie = nullptr;
                                mRno = 5;
                                mIsEffectOff = false;
                            } else {
                                mRno = 5;
                                mIsEffectOff = false;
                            }
                        }
                    } else {
                        if (mpOpeningMovie->moveMovie()) {
                            if (mpOpeningMovie != nullptr) {
                                delete mpOpeningMovie;
                                mpOpeningMovie = nullptr;
                                mRno = 5;
                                mIsEffectOff = false;
                            } else {
                                mRno = 5;
                                mIsEffectOff = false;
                            }
                        }
                    }
                } else {
                    if (mpOpeningMovie->moveMovie()) {
                        if (mpOpeningMovie != nullptr) {
                            delete mpOpeningMovie;
                            mpOpeningMovie = nullptr;
                            mRno = 5;
                            mIsEffectOff = false;
                        } else {
                            mRno = 5;
                            mIsEffectOff = false;
                        }
                    }
                }
            }
            break;
        }
        case 3:
        {
            if (mpOpeningMovie != nullptr) {
                if (mRno == 3) {
                    if (static_cast<unsigned char>(mpOpeningMovie->mRno0 + 253) <= 1) {
                        mpInstNull->setVisible(false);
                        sGame::getInstance()->fadeIn(0.0f, 0u);
                        mRno = 4;
                        if (mpOpeningMovie->moveMovie()) {
                            if (mpOpeningMovie != nullptr) {
                                delete mpOpeningMovie;
                                mpOpeningMovie = nullptr;
                                mRno = 5;
                                mIsEffectOff = false;
                            } else {
                                mRno = 5;
                                mIsEffectOff = false;
                            }
                        }
                    } else {
                        if (mpOpeningMovie->moveMovie()) {
                            if (mpOpeningMovie != nullptr) {
                                delete mpOpeningMovie;
                                mpOpeningMovie = nullptr;
                                mRno = 5;
                                mIsEffectOff = false;
                            } else {
                                mRno = 5;
                                mIsEffectOff = false;
                            }
                        }
                    }
                } else {
                    if (mpOpeningMovie->moveMovie()) {
                        if (mpOpeningMovie != nullptr) {
                            delete mpOpeningMovie;
                            mpOpeningMovie = nullptr;
                            mRno = 5;
                            mIsEffectOff = false;
                        } else {
                            mRno = 5;
                            mIsEffectOff = false;
                        }
                    }
                }
            }
            break;
        }
        case 4:
        {
            if (sWeatherManager::getInstance()->isEnableWeather()) {
                mpInstNull->setVisible(true);
                rSoundStreamRequest* prRequest = static_cast<sSoundExt*>(sSound::getInstance())->getNoStopStream(static_cast<const MtDTI*>(&aMenu::DTI));
                if (prRequest != nullptr) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(prRequest, 30u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    sGame::getInstance()->fadeIn(0.0f, 0u);
                    setFlowAndInit(8u, false);
                    mpInstAnimFixLogo->setSequenceId(0xF4242u);
                    mpInstAnimLogoBack->setSequenceId(0xF4242u);
                } else {
                    sGame::getInstance()->fadeIn(0.0f, 0u);
                    setFlowAndInit(8u, false);
                    mpInstAnimFixLogo->setSequenceId(0xF4242u);
                    mpInstAnimLogoBack->setSequenceId(0xF4242u);
                }
                mRno = 6;
            }
            break;
        }
        default:
        {
            if (mIsFlowEnd) {
                mRno = 0;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateWait);
                setSequenceIdWithTexRect(mpCtrl->getCurrentPos(), 4u);
                mpInstAnimFixLogo->setSequenceId(1u);
                mpInstAnimLogoBack->setSequenceId(1u);
            }
            break;
        }
    }
}

void uGUITitle::updateCredit() {
    updateDisp();
    if (!mIsFlowEnd) {
        return;
    }
    switch (mRno) {
    case RNO_CREDIT_INIT:
        if (mpGUIMenuChild != nullptr) {
            mpGUIMenuChild->kill();
            mpGUIMenuChild = nullptr;
        }
        if (mpCtrl->getCurrentTag() == 3) {
            mpGUIMenuChild = new (16u) uGUICredit;
            if (mpGUIMenuChild != nullptr) {
                sUnit::getInstance()->addBottom(LINE_18, mpGUIMenuChild, sUnitExt::GPT_UI_SUB);
                static_cast<uGUICredit*>(mpGUIMenuChild)->setCreditType(0);
            }
        } else {
            mpGUIMenuChild = new (16u) uGUIOption;
            if (mpGUIMenuChild != nullptr) {
                sUnit::getInstance()->addBottom(LINE_18, mpGUIMenuChild, sUnitExt::GPT_UI_SUB);
                static_cast<uGUIOption*>(mpGUIMenuChild)->setOptionType(1);
            }
        }
        mRno = RNO_CREDIT_WAIT;
        break;
    case RNO_CREDIT_WAIT:
        if (mpGUIMenuChild != nullptr) {
            if (mpGUIMenuChild->mResult == RESULT_EXIT) {
                mpGUIMenuChild->kill();
                mpGUIMenuChild = nullptr;
                mpInstAnimFixLogo->setSequenceId(0xF4242u);
                mpInstAnimLogoBack->setSequenceId(0xF4242u);
                setFlowAndInit(8u, false);
                mRno = RNO_CREDIT_END;
            }
        }
        break;
    default:
        mRno = RNO_NONE;
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUITitle::updateWait);
        setSequenceIdWithTexRect(mpCtrl->getCurrentPos(), 4u);
        mpInstAnimFixLogo->setSequenceId(1u);
        mpInstAnimLogoBack->setSequenceId(1u);
        break;
    }
}

void uGUITitle::updateExit() {
    mIsEffectOff = true;
    end();
}

void uGUITitle::updateGameExit() {
    updateDisp();
    if (!mIsFlowEnd) {
        return;
    }
    mIsEffectOff = true;
    sGame::getInstance()->fadeOut(0.0f, 0u);
    isRunLauncher = true;
    sMain::getInstance()->exit();
}

u32 uGUITitle::evCtrlDecide(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(msg->pSender) + 3120)) != 0) {
            switch ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(msg->pSender) + 3120)) + (static_cast<long>(static_cast<int>(msg->pSender->getCurrentTag())) * 4)) + 0)) - 1u) {
                case 0:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateOut);
                    setFlowAndInit(4u, false);
                    mpInstAnimFixLogo->setSequenceId(3u);
                    mpInstAnimLogoBack->setSequenceId(3u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpSoundRes, 1u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                case 1:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    setFlowAndInit(11u, false);
                    mpInstAnimFixLogo->setSequenceId(3u);
                    mpInstAnimLogoBack->setSequenceId(3u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpSoundRes, 2u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    mRno = 1;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateMovie);
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                case 2:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    mRno = 7;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateCredit);
                    setFlowAndInit(7u, false);
                    mpInstAnimFixLogo->setSequenceId(0xF4243u);
                    mpInstAnimLogoBack->setSequenceId(0xF4243u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                case 3:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    mRno = 7;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateCredit);
                    setFlowAndInit(7u, false);
                    mpInstAnimFixLogo->setSequenceId(0xF4243u);
                    mpInstAnimLogoBack->setSequenceId(0xF4243u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                case 4:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateGameExit);
                    setFlowAndInit(4u, false);
                    mpInstAnimFixLogo->setSequenceId(3u);
                    mpInstAnimLogoBack->setSequenceId(3u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                default:
                {
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
            }
        } else {
            switch (msg->pSender->getCurrentTag() - 1u) {
                case 0:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateOut);
                    setFlowAndInit(4u, false);
                    mpInstAnimFixLogo->setSequenceId(3u);
                    mpInstAnimLogoBack->setSequenceId(3u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpSoundRes, 1u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                case 1:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    setFlowAndInit(11u, false);
                    mpInstAnimFixLogo->setSequenceId(3u);
                    mpInstAnimLogoBack->setSequenceId(3u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpSoundRes, 2u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    mRno = 1;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateMovie);
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                case 2:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    mRno = 7;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateCredit);
                    setFlowAndInit(7u, false);
                    mpInstAnimFixLogo->setSequenceId(0xF4243u);
                    mpInstAnimLogoBack->setSequenceId(0xF4243u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                case 3:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    mRno = 7;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateCredit);
                    setFlowAndInit(7u, false);
                    mpInstAnimFixLogo->setSequenceId(0xF4243u);
                    mpInstAnimLogoBack->setSequenceId(0xF4243u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                case 4:
                {
                    setSequenceIdWithTexRect(static_cast<s32>(msg->pSender->getCurrentTag()), 0xF4240u);
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateGameExit);
                    setFlowAndInit(4u, false);
                    mpInstAnimFixLogo->setSequenceId(3u);
                    mpInstAnimLogoBack->setSequenceId(3u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
                default:
                {
                    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                        evCtrlMove(msg);
                        return 0;
                    } else {
                        updateDisp();
                        return 0;
                    }
                    break;
                }
            }
        }
    } else {
        return 0;
    }
}

u32 uGUITitle::evCtrlMove(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason != nGUIExt::MOUSE_OVER && msg->reason != nGUIExt::MOUSE_DECIDE) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 1, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
        }
        mPosYCursorTgt = mPosYCursorInit + mDistCursor * msg->pSender->getCurrentPos();
        for (s32 i = 0; i < mMenuNum; i++) {
            if (i == msg->pSender->getCurrentPos()) {
                setSequenceIdWithTexRect(i, 4);
            } else {
                setSequenceIdWithTexRect(i, 1);
            }
        }
        updateDisp();
    }
    return 0;
}

void uGUITitle::updateDisp() {
    if (mpCtrl == nullptr) {
        return;
    }
    if (mpInstNull == nullptr || mpInstNull->getDTI() != cGUIInstNull::DTI) {
        return;
    }
    if (mpInstScr == nullptr || mpInstScr->getDTI() != cGUIInstNull::DTI) {
        return;
    }
    if (mpGUIMenuChild != nullptr) {
        if (mpCtrl->getCurrentTag() != SEL_CREDITS) {
            mAlpha -= sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
            if (mAlpha < 0.5f) {
                mAlpha = 0.5f;
            }
        }
    } else {
        mAlpha += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
        if (mAlpha > 1.0f) {
            mAlpha = 1.0f;
        }
    }
    static_cast<cGUIInstNull*>(mpInstNull)->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlpha));
    f32 fMove = mPosYCursorTgt - static_cast<cGUIInstNull*>(mpInstScr)->getPositionY();
    if (fabsf(fMove) > 1.0f) {
        fMove *= 0.5f;
        static_cast<cGUIInstNull*>(mpInstScr)->setPositionY(static_cast<cGUIInstNull*>(mpInstScr)->getPositionY() + fMove);
    } else {
        static_cast<cGUIInstNull*>(mpInstScr)->setPositionY(mPosYCursorTgt);
    }
}

__attribute__((weak)) void uGUITitle::createMenu() {
    DDON_STUB("uGUITitle::createMenu")
    /* stub */
}

void uGUITitle::setSequenceIdWithTexRect(s32 index, u32 seqId) {
    if (index > -1) {
        if (index < mMenuNum) {
            setSequenceId(static_cast<cGUIInstAnimation*>(mpInstMenu[index]), seqId, false);
            cGUIObjTexture* pTex00 = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstMenu[index], 4u));
            cGUIObjTexture* pTex01 = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstMenu[index], 5u));
            cGUIObjTexture* pTex02 = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstMenu[index], 2u));
            if (pTex00 != nullptr) {
                if (pTex01 != nullptr) {
                    if (pTex02 != nullptr) {
                        pTex00->setTextureRect(elf_mMenuUVTable_25b54b0[mMenuTag[index]]);
                        pTex01->setTextureRect(elf_mMenuUVTable_25b54b0[mMenuTag[index]]);
                        pTex02->setTextureRect(elf_mMenuUVTable_25b54b0[mMenuTag[index]]);
                    }
                }
            }
        }
    }
}

inline uGUITitle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUITitle::MyDTI uGUITitle::DTI("uGUITitle", &::uGUIBase::DTI, 2640ul, 0u, 0u);

MtObject* uGUITitle::MyDTI::newInstance() const {
    return new (16u) uGUITitle;
}

