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

static const MtFloat4 mMenuUVTable[6] = {
    MtFloat4(0.0f, 760.0f, 390.0f, 808.0f),
    MtFloat4(0.0f, 760.0f, 390.0f, 808.0f),
    MtFloat4(0.0f, 808.0f, 390.0f, 856.0f),
    MtFloat4(0.0f, 856.0f, 390.0f, 904.0f),
    MtFloat4(0.0f, 904.0f, 390.0f, 952.0f),
    MtFloat4(646.0f, 760.0f, 1024.0f, 808.0f),
};

inline uGUITitle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUITitle::MyDTI uGUITitle::DTI("uGUITitle", &::uGUIBase::DTI, 2640ul, 0u, 0u);

MtObject* uGUITitle::MyDTI::newInstance() const {
    return new (16u) uGUITitle;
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

void uGUITitle::createMenu() {
        static const u32 mMenuTable[2][5] = {
            { SEL_START, SEL_CREDITS, SEL_CONFIG, SEL_EXIT, SEL_NONE },
            { SEL_START, SEL_OPENING_MOVIE, SEL_CREDITS, SEL_CONFIG, SEL_EXIT },
        };
        u32 menuTableIdx = sGame::getInstance()->isOpeningMovieLook();
    if (menuTableIdx != 0) {
        mMenuNum = 5;
    } else {
        mMenuNum = 4;
    }
    cGUIObjTexture* pTex00;
        cGUIObjTexture* pTex01;
        cGUIObjTexture* pTex02;
        for (s32 i = 0; i < mMenuNum; i++) {
            mMenuTag[i] = mMenuTable[menuTableIdx][i];
            mpInstMenu[i] = ManageDuplicateAuto(getInstance(20, false));
            copyInstanceExecuteTree(getInstance(20, false), mpInstMenu[i]);
            setInstanceVisibleTree(mpInstMenu[i], true);
            static_cast<cGUIInstNull*>(mpInstMenu[i])->setPositionY(mDistCursor * i);
            pTex00 = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstMenu[i], 4));
            pTex01 = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstMenu[i], 5));
            pTex02 = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstMenu[i], 2));
            if (pTex00 != nullptr && pTex01 != nullptr && pTex02 != nullptr) {
                pTex00->setTextureRect(::elf_mMenuUVTable_25b54b0[mMenuTag[i]]);
                pTex01->setTextureRect(::elf_mMenuUVTable_25b54b0[mMenuTag[i]]);
                pTex02->setTextureRect(::elf_mMenuUVTable_25b54b0[mMenuTag[i]]);
            }
        }
        setInstanceVisibleTree(getInstance(20, false), false);
        setInstanceExecuteTree(getInstance(20, false), false);
}

u32 uGUITitle::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        switch (msg->pSender->getCurrentTag()) {
        case 1:
            setSequenceIdWithTexRect(msg->pSender->getCurrentPos(), 1000000);
            setNextFunc(&uGUITitle::updateOut);
            setFlowAndInit(4, false);
            mpInstAnimFixLogo->setSequenceId(3);
            mpInstAnimLogoBack->setSequenceId(3);
            static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpSoundRes, 1, reinterpret_cast<uintptr>(this), nullptr, nullptr);
            break;
        case 2:
            setSequenceIdWithTexRect(msg->pSender->getCurrentPos(), 1000000);
            setFlowAndInit(11, false);
            mpInstAnimFixLogo->setSequenceId(3);
            mpInstAnimLogoBack->setSequenceId(3);
            static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpSoundRes, 2, reinterpret_cast<uintptr>(this), nullptr, nullptr);
            mRno = 1;
            setNextFunc(&uGUITitle::updateMovie);
            break;
        case 3:
        case 4:
            setSequenceIdWithTexRect(msg->pSender->getCurrentPos(), 1000000);
            mRno = 7;
            setNextFunc(&uGUITitle::updateCredit);
            setFlowAndInit(7, false);
            mpInstAnimFixLogo->setSequenceId(1000003);
            mpInstAnimLogoBack->setSequenceId(1000003);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
            break;
        case 5:
            setSequenceIdWithTexRect(msg->pSender->getCurrentPos(), 1000000);
            setNextFunc(&uGUITitle::updateGameExit);
            setFlowAndInit(4, false);
            mpInstAnimFixLogo->setSequenceId(3);
            mpInstAnimLogoBack->setSequenceId(3);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
            break;
        }
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            evCtrlMove(msg);
        } else {
            updateDisp();
        }
    }
    return 0;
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

void uGUITitle::updateIn() {
    if (!mIsFlowEnd) {
        return;
    }
    setSequenceIdWithTexRect(mpCtrl->getCurrentPos(), 4u);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateWait);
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

void uGUITitle::updateOut() {
    updateDisp();
    if (!mIsFlowEnd) {
        return;
    }
    mIsEffectOff = true;
    sGame::getInstance()->fadeOut(0.0f, 0u);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITitle::updateExit);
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

const MtDTI& uGUITitle::getDTI() const {
    return uGUITitle::DTI;
}

