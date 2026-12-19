// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIDogmaOrb.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cEfcHandle.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "rGUIDogmaOrb.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIDogmaOrb::getDTI() const {
    return uGUIDogmaOrb::DTI;
}

__attribute__((noinline)) uGUIDogmaOrb::~uGUIDogmaOrb() {
    DDON_STUB("uGUIDogmaOrb::~uGUIDogmaOrb")
    /* stub */
}

__attribute__((weak)) bool uGUIDogmaOrb::loadResource() {
    DDON_STUB("uGUIDogmaOrb::loadResource")
    return {};
}

__attribute__((weak)) void uGUIDogmaOrb::updatePtr() {
    DDON_STUB("uGUIDogmaOrb::updatePtr")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::setup() {
    DDON_STUB("uGUIDogmaOrb::setup")
    /* stub */
}

void uGUIDogmaOrb::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setChatAlpha(1.0f);
    if (mIsPlayer) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetDogmaOrb(true));
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityCost(true));
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnDogmaOrb(static_cast<u32>(mPawnId), true));
    }
    if (mIsBuyNow) {
        sQuestManagerExt::getInstance()->notifyDogmaOrb();
    }
    this->uGUIBase::kill();
    if (mpDialog != nullptr) {
        mpDialog->kill();
        mpDialog = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandle, 4u);
}

__attribute__((weak)) void uGUIDogmaOrb::moveInput() {
    DDON_STUB("uGUIDogmaOrb::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::moveEvent() {
    DDON_STUB("uGUIDogmaOrb::moveEvent")
    /* stub */
}

void uGUIDogmaOrb::updateWait() {
    // Approximate from the ELF
    f32 t0 = mAimCounter;
    if (0.0f >= t0) {
    } else {
        mAimCounter = t0 - mDeltaTime;
        if (0.0f >= mAimCounter) {
            mPos.x = mAimPosX;
            if (mpScreenBarNull != nullptr) {
                mpScreenBarNull->setPositionX(mScreenBarBasePosX - mAimPosX);
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mPos.x);
                }
            } else {
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mAimPosX);
                }
            }
        } else {
            mPos.x = mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f));
            if (mpScreenBarNull != nullptr) {
                mpScreenBarNull->setPositionX(mScreenBarBasePosX - (mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f))));
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mPos.x);
                }
            } else {
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - (mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f))));
                }
            }
        }
    }
    updatePointerPos();
}

void uGUIDogmaOrb::updateExit() {
    // Approximate from the ELF
    f32 t0 = mAimCounter;
    if (0.0f >= t0) {
    } else {
        mAimCounter = t0 - mDeltaTime;
        if (0.0f >= mAimCounter) {
            mPos.x = mAimPosX;
            if (mpScreenBarNull != nullptr) {
                mpScreenBarNull->setPositionX(mScreenBarBasePosX - mAimPosX);
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mPos.x);
                }
            } else {
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mAimPosX);
                }
            }
        } else {
            mPos.x = mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f));
            if (mpScreenBarNull != nullptr) {
                mpScreenBarNull->setPositionX(mScreenBarBasePosX - (mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f))));
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - mPos.x);
                }
            } else {
                if (mpExplain != nullptr) {
                    mpExplain->setPositionX(mExplainBasePosX - (mAimPosX + ((mAimOldX - mAimPosX) * ((t0 - mDeltaTime) / 2.5f))));
                }
            }
        }
    }
    end();
}

__attribute__((weak)) void uGUIDogmaOrb::updateScroll() {
    DDON_STUB("uGUIDogmaOrb::updateScroll")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::updateWaitAnimation() {
    DDON_STUB("uGUIDogmaOrb::updateWaitAnimation")
    /* stub */
}

void uGUIDogmaOrb::updateWaitServer() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isCompleteMaintenanceRequest()) {
        return;
    }
    setOrbInfo(0u);
    setOrbInfo(1u);
    setOrbInfo(2u);
    setOrbInfo(3u);
    releaseCallBack();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDogmaOrb::updateWait);
    mRoutine = 0;
}

__attribute__((weak)) void uGUIDogmaOrb::initCommon() {
    DDON_STUB("uGUIDogmaOrb::initCommon")
    /* stub */
}

void uGUIDogmaOrb::initScreen1() {
    static const u32 org_inst_id_tbl[9] = {
        524,
        531,
        532,
        799,
        537,
        535,
        800,
        536,
        538,
    };
    static const u32 tree_inst_id_tbl[8] = {
        526,
        527,
        528,
        529,
        530,
        577,
        525,
        777,
    };
    static const u32 category00_null_id_tbl[10] = {
        540,
        541,
        542,
        543,
        544,
        545,
        546,
        547,
        539,
        575,
    };
    static const u32 category01_null_id_tbl[10] = {
        549,
        550,
        551,
        552,
        553,
        554,
        555,
        556,
        548,
        576,
    };
    static const u32 category02_null_id_tbl[10] = {
        558,
        559,
        560,
        561,
        562,
        563,
        564,
        565,
        557,
        578,
    };
    static const u32 category03_null_id_tbl[10] = {
        567,
        568,
        569,
        570,
        571,
        572,
        573,
        574,
        566,
        579,
    };
    initScreenCmnInst(&mScreen[1], org_inst_id_tbl);
    initScreenTree(1, tree_inst_id_tbl);
    initScreenCircle(1, 0, category00_null_id_tbl);
    initScreenCircle(1, 1, category01_null_id_tbl);
    initScreenCircle(1, 2, category02_null_id_tbl);
    initScreenCircle(1, 3, category03_null_id_tbl);
    if (mScreen[1].pScreen != nullptr) {
        mScreen[1].pScreen->setPositionY(mScreen[1].pScreen->mPosition.y - mScreenSize);
    }
    mScreen[1].SetFrame = 1.0f;
}

void uGUIDogmaOrb::initScreen2() {
    static const u32 org_inst_id_tbl[9] = {
        580,
        587,
        588,
        799,
        593,
        591,
        800,
        592,
        594,
    };
    static const u32 tree_inst_id_tbl[8] = {
        582,
        583,
        584,
        585,
        586,
        633,
        581,
        778,
    };
    static const u32 category00_null_id_tbl[10] = {
        596,
        597,
        598,
        599,
        600,
        601,
        602,
        603,
        595,
        631,
    };
    static const u32 category01_null_id_tbl[10] = {
        605,
        606,
        607,
        608,
        609,
        610,
        611,
        612,
        604,
        632,
    };
    static const u32 category02_null_id_tbl[10] = {
        614,
        615,
        616,
        617,
        618,
        619,
        620,
        621,
        613,
        634,
    };
    static const u32 category03_null_id_tbl[10] = {
        623,
        624,
        625,
        626,
        627,
        628,
        629,
        630,
        622,
        635,
    };
    initScreenCmnInst(&mScreen[2], org_inst_id_tbl);
    initScreenTree(2, tree_inst_id_tbl);
    initScreenCircle(2, 0, category00_null_id_tbl);
    initScreenCircle(2, 1, category01_null_id_tbl);
    initScreenCircle(2, 2, category02_null_id_tbl);
    initScreenCircle(2, 3, category03_null_id_tbl);
    if (mScreen[2].pScreen != nullptr) {
        mScreen[2].pScreen->setPositionY(mScreen[2].pScreen->mPosition.y + (mScreenSize * -2.0f));
    }
    mScreen[2].SetFrame = 2.0f;
}

void uGUIDogmaOrb::initScreen3() {
    static const u32 org_inst_id_tbl[9] = {
        718,
        725,
        726,
        799,
        731,
        729,
        800,
        730,
        732,
    };
    static const u32 tree_inst_id_tbl[8] = {
        720,
        721,
        722,
        723,
        724,
        771,
        719,
        779,
    };
    static const u32 category00_null_id_tbl[10] = {
        734,
        735,
        736,
        737,
        738,
        739,
        740,
        741,
        733,
        769,
    };
    static const u32 category01_null_id_tbl[10] = {
        743,
        744,
        745,
        746,
        747,
        748,
        749,
        750,
        742,
        770,
    };
    static const u32 category02_null_id_tbl[10] = {
        752,
        753,
        754,
        755,
        756,
        757,
        758,
        759,
        751,
        772,
    };
    static const u32 category03_null_id_tbl[10] = {
        761,
        762,
        763,
        764,
        765,
        766,
        767,
        768,
        760,
        773,
    };
    initScreenCmnInst(&mScreen[3], org_inst_id_tbl);
    initScreenTree(3, tree_inst_id_tbl);
    initScreenCircle(3, 0, category00_null_id_tbl);
    initScreenCircle(3, 1, category01_null_id_tbl);
    initScreenCircle(3, 2, category02_null_id_tbl);
    initScreenCircle(3, 3, category03_null_id_tbl);
    if (mScreen[3].pScreen != nullptr) {
        mScreen[3].pScreen->setPositionY(mScreen[3].pScreen->mPosition.y + (mScreenSize * -3.0f));
    }
    mScreen[3].SetFrame = 3.0f;
}

__attribute__((weak)) void uGUIDogmaOrb::initScreenCmnInst(uGUIDogmaOrb::_SCRN_INST* pScrnInst, const u32* pInstIdTbl) {
    DDON_STUB("uGUIDogmaOrb::initScreenCmnInst")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::initScreenTree(s32 ScreenNo, const u32* pInstIdTbl) {
    DDON_STUB("uGUIDogmaOrb::initScreenTree")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::initScreenCircle(s32 ScreenNo, s32 CircleNo, const u32* pInstIdTbl) {
    DDON_STUB("uGUIDogmaOrb::initScreenCircle")
    /* stub */
}

u32 uGUIDogmaOrb::evCtrlCursorDecide(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->reason == nGUIExt::TRG_DECIDE) {
            setInputEvent(69u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCursorCancel(cControl::Message* pMsg) {
    // Approximate from the ELF
    if (mpSoundRes != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 35u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    }
    mBaseF = mBaseF | 4u;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDogmaOrb::updateExit);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlCursorUDMove(cControl::Message* pMsg) {
    // Approximate from the ELF
    if (pMsg != nullptr) {
        if (mMode == 0) {
            switch (pMsg->reason) {
                case nGUIExt::BTN_START:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            return 1;
                        }
                        case 1:
                        {
                            mCategoryPos = 0;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 2:
                        {
                            mCategoryPos = 3;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 3:
                        {
                            return 1;
                        }
                        case 4:
                        {
                            return 1;
                        }
                        case 5:
                        {
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                case nGUIExt::TRG_DOWN:
                {
                    if (static_cast<unsigned int>(mCategoryPos) <= 5) {
                        if (((54ul >> static_cast<unsigned long>(mCategoryPos & 31)) & 1ul) == 0) {
                            if (mCategoryPos == 0) {
                                mCategoryPos = 1;
                            } else {
                                if (mCategoryPos == 3) {
                                    mCategoryPos = 2;
                                }
                            }
                            setInputEvent(73u);
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        setInputEvent(73u);
                        return 1;
                    }
                    break;
                }
                case nGUIExt::TRG_LEFT:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            return 1;
                        }
                        case 1:
                        {
                            return 1;
                        }
                        case 2:
                        {
                            mCategoryPos = 5;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 3:
                        {
                            mCategoryPos = 4;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 4:
                        {
                            mCategoryPos = 0;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 5:
                        {
                            mCategoryPos = 1;
                            setInputEvent(73u);
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                case nGUIExt::TRG_RIGHT:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            mCategoryPos = 4;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 1:
                        {
                            mCategoryPos = 5;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 2:
                        {
                            return 1;
                        }
                        case 3:
                        {
                            return 1;
                        }
                        case 4:
                        {
                            mCategoryPos = 3;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 5:
                        {
                            mCategoryPos = 2;
                            setInputEvent(73u);
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                default:
                {
                    setInputEvent(73u);
                    return 1;
                }
            }
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCursorLRMove(cControl::Message* pMsg) {
    // Approximate from the ELF
    if (pMsg != nullptr) {
        if (mMode == 0) {
            switch (pMsg->reason) {
                case nGUIExt::BTN_START:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            return 1;
                        }
                        case 1:
                        {
                            mCategoryPos = 0;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 2:
                        {
                            mCategoryPos = 3;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 3:
                        {
                            return 1;
                        }
                        case 4:
                        {
                            return 1;
                        }
                        case 5:
                        {
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                case nGUIExt::TRG_DOWN:
                {
                    if (static_cast<unsigned int>(mCategoryPos) <= 5) {
                        if (((54ul >> static_cast<unsigned long>(mCategoryPos & 31)) & 1ul) == 0) {
                            if (mCategoryPos == 0) {
                                mCategoryPos = 1;
                            } else {
                                if (mCategoryPos == 3) {
                                    mCategoryPos = 2;
                                }
                            }
                            setInputEvent(73u);
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        setInputEvent(73u);
                        return 1;
                    }
                    break;
                }
                case nGUIExt::TRG_LEFT:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            return 1;
                        }
                        case 1:
                        {
                            return 1;
                        }
                        case 2:
                        {
                            mCategoryPos = 5;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 3:
                        {
                            mCategoryPos = 4;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 4:
                        {
                            mCategoryPos = 0;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 5:
                        {
                            mCategoryPos = 1;
                            setInputEvent(73u);
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                case nGUIExt::TRG_RIGHT:
                {
                    switch (mCategoryPos) {
                        case 0:
                        {
                            mCategoryPos = 4;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 1:
                        {
                            mCategoryPos = 5;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 2:
                        {
                            return 1;
                        }
                        case 3:
                        {
                            return 1;
                        }
                        case 4:
                        {
                            mCategoryPos = 3;
                            setInputEvent(73u);
                            return 1;
                        }
                        case 5:
                        {
                            mCategoryPos = 2;
                            setInputEvent(73u);
                            return 1;
                        }
                        default:
                        {
                            setInputEvent(73u);
                            return 1;
                        }
                    }
                    break;
                }
                default:
                {
                    setInputEvent(73u);
                    return 1;
                }
            }
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 uGUIDogmaOrb::evCtrlGaugeCursorRStick(cControl::Message* pMsg) {
    DDON_STUB("uGUIDogmaOrb::evCtrlGaugeCursorRStick")
    return {};
}

u32 uGUIDogmaOrb::evCtrlGaugeMouseDecide(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (mpGaugeCtrl != nullptr) {
            mpGaugeCtrl->setCurrentPos(pMsg->mouse_hit_id, false);
            setInputEvent(71u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorDecide(cControl::Message* pMsg) {
    setInputEvent(75u);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorCancel(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        setInputEvent(67u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorTreeMove(cControl::Message* pMsg) {
    setInputEvent(74u);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorMove(cControl::Message* pMsg) {
    // Approximate from the ELF
    if (pMsg != nullptr) {
        if (mpCircleCtrl != nullptr) {
            if (mCircleCursorMoveOfs == 0) {
                switch (mpCircleCtrl->getOldPos()) {
                    case 0:
                    {
                        if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(1, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason == nGUIExt::TRG_LEFT) {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(7, false);
                                setInputEvent(74u);
                                return 1;
                            } else {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 1:
                    {
                        switch (pMsg->reason) {
                            case nGUIExt::BTN_START:
                            {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(0, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_DOWN:
                            {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(2, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_LEFT:
                            {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(0, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_RIGHT:
                            {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(2, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            default:
                            {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 2:
                    {
                        if (pMsg->reason == nGUIExt::TRG_DOWN) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(3, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason == nGUIExt::BTN_START) {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(1, false);
                                setInputEvent(74u);
                                return 1;
                            } else {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 3:
                    {
                        if (static_cast<unsigned int>(pMsg->reason - 1) <= 1) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(4, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason != nGUIExt::BTN_START) {
                                if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                                    mCircleCursorMoveOfs = -1;
                                    mpCircleCtrl->setCurrentPos(2, false);
                                    setInputEvent(74u);
                                    return 1;
                                } else {
                                    mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                    return 1;
                                }
                            } else {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(2, false);
                                setInputEvent(74u);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 4:
                    {
                        if (pMsg->reason == nGUIExt::TRG_LEFT) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(5, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(3, false);
                                setInputEvent(74u);
                                return 1;
                            } else {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 5:
                    {
                        switch (pMsg->reason) {
                            case nGUIExt::BTN_START:
                            {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(6, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_DOWN:
                            {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(4, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_LEFT:
                            {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(6, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            case nGUIExt::TRG_RIGHT:
                            {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(4, false);
                                setInputEvent(74u);
                                return 1;
                            }
                            default:
                            {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 6:
                    {
                        if (pMsg->reason == nGUIExt::BTN_START) {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(7, false);
                            setInputEvent(74u);
                            return 1;
                        } else {
                            if (pMsg->reason == nGUIExt::TRG_DOWN) {
                                mCircleCursorMoveOfs = -1;
                                mpCircleCtrl->setCurrentPos(5, false);
                                setInputEvent(74u);
                                return 1;
                            } else {
                                mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                return 1;
                            }
                        }
                        break;
                    }
                    case 7:
                    {
                        if (pMsg->reason != nGUIExt::TRG_RIGHT) {
                            if (pMsg->reason != nGUIExt::BTN_START) {
                                if (static_cast<unsigned int>(pMsg->reason - 1) <= 1) {
                                    mCircleCursorMoveOfs = -1;
                                    mpCircleCtrl->setCurrentPos(6, false);
                                    setInputEvent(74u);
                                    return 1;
                                } else {
                                    mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                                    return 1;
                                }
                            } else {
                                mCircleCursorMoveOfs = 1;
                                mpCircleCtrl->setCurrentPos(0, false);
                                setInputEvent(74u);
                                return 1;
                            }
                        } else {
                            mCircleCursorMoveOfs = 1;
                            mpCircleCtrl->setCurrentPos(0, false);
                            setInputEvent(74u);
                            return 1;
                        }
                        break;
                    }
                    default:
                    {
                        mpCircleCtrl->setCurrentPos(mpCircleCtrl->getOldPos(), false);
                        return 1;
                    }
                }
            } else {
                mpCircleCtrl->setCurrentPos(static_cast<s32>(((mCircleCursorMoveOfs + mpCircleCtrl->getOldPos()) - ((((mCircleCursorMoveOfs + mpCircleCtrl->getOldPos()) + (static_cast<unsigned int>(((mCircleCursorMoveOfs + mpCircleCtrl->getOldPos()) + 8) >> 31) >> 29)) + 8u) & 0xFFFFFFF8u)) + 8u), false);
                setInputEvent(74u);
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCategoryCursorLRMove(cControl::Message* pMsg) {
    // Approximate from the ELF
    if (pMsg != nullptr) {
        if (mpCircleCtrl != nullptr) {
            if (pMsg->reason != nGUIExt::TRG_RB) {
                if (pMsg->reason == nGUIExt::TRG_LB) {
                    mpCircleCtrl->setCurrentPos(static_cast<s32>((mpCircleCtrl->mOldPos - (((mpCircleCtrl->mOldPos + (static_cast<unsigned int>((mpCircleCtrl->mOldPos + 7) >> 31) >> 29)) + 7u) & 0xFFFFFFF8u)) + 7u), false);
                    setInputEvent(74u);
                }
            } else {
                mpCircleCtrl->setCurrentPos(static_cast<s32>((mpCircleCtrl->mOldPos - (((mpCircleCtrl->mOldPos + (static_cast<unsigned int>((mpCircleCtrl->mOldPos + 9) >> 31) >> 29)) + 9u) & 0xFFFFFFF8u)) + 9u), false);
                setInputEvent(74u);
            }
            return 1;
        }
    }
    return 0;
}

__attribute__((weak)) u32 uGUIDogmaOrb::evCtrlCategoryMouseSelect(cControl::Message* pMsg) {
    DDON_STUB("uGUIDogmaOrb::evCtrlCategoryMouseSelect")
    return {};
}

u32 uGUIDogmaOrb::evCtrlCategoryMouseDecide(cControl::Message* pMsg) {
    mCategoryPos = pMsg->click_vol;
    setInputEvent(76u);
    return 1;
}

u32 uGUIDogmaOrb::evCtrlCategoryTreeMouseSelect(cControl::Message* pMsg) {
    if (mpTreeCtrl != nullptr) {
        if (mMode == 1) {
            if (mCategoryPos > 3) {
                if (pMsg->mouse_hit_id != mpTreeCtrl->mOldPos) {
                    mCategoryPos = 4;
                    setInputEvent(68u);
                }
            } else {
                mCategoryPos = 4;
                setInputEvent(68u);
            }
        } else {
            mCategoryPos = 4;
            setInputEvent(68u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIDogmaOrb::evCtrlCategoryTreeMouseDecide(cControl::Message* pMsg) {
    mCategoryPos = 4;
    setInputEvent(76u);
    return 1;
}

__attribute__((weak)) void uGUIDogmaOrb::evDecide() {
    DDON_STUB("uGUIDogmaOrb::evDecide")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::setParam() {
    DDON_STUB("uGUIDogmaOrb::setParam")
    /* stub */
}

void uGUIDogmaOrb::initScreenDisp(s32 ScreenNo) {
    initCategoryDisp(ScreenNo, 0);
    updateCategoryFocusDisp(ScreenNo, 0);
    initCategoryDisp(ScreenNo, 1);
    updateCategoryFocusDisp(ScreenNo, 1);
    initCategoryDisp(ScreenNo, 2);
    updateCategoryFocusDisp(ScreenNo, 2);
    initCategoryDisp(ScreenNo, 3);
    updateCategoryFocusDisp(ScreenNo, 3);
    initCategoryDisp(ScreenNo, 4);
    updateCategoryFocusDisp(ScreenNo, 4);
}

__attribute__((weak)) void uGUIDogmaOrb::initCategoryDisp(s32 ScreenNo, s32 CategoryNo) {
    DDON_STUB("uGUIDogmaOrb::initCategoryDisp")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::initIconS(uGUIDogmaOrb::_ICON_INST* pIconS) {
    DDON_STUB("uGUIDogmaOrb::initIconS")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::updateCategoryFocusDisp(s32 ScreenNo, s32 CategoryNo) {
    DDON_STUB("uGUIDogmaOrb::updateCategoryFocusDisp")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::setCategoryCircleFocus(s32 ScreenNo, s32 CircleNo, bool IsFocus) {
    DDON_STUB("uGUIDogmaOrb::setCategoryCircleFocus")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::setCategoryTreeFocus(s32 ScreenNo, bool IsFocus) {
    DDON_STUB("uGUIDogmaOrb::setCategoryTreeFocus")
    /* stub */
}

void uGUIDogmaOrb::setIconSSequence(uGUIDogmaOrb::_ICON_INST* pIconS, u32 SeqId) {
    if (pIconS->IsBuyed) {
        if (pIconS->pIconClosed != nullptr) {
            pIconS->pIconClosed->setVisible(false);
            pIconS->pIconClosed->setExecute(false);
        }
        if (pIconS->pIconOpened != nullptr) {
            pIconS->pIconOpened->setVisible(true);
            pIconS->pIconOpened->setExecute(true);
            pIconS->pIconOpened->setSequenceId(SeqId);
            pIconS->pIconOpened->setCurrentFrame(pIconS->SetFrame, true);
        }
    } else {
        if (pIconS->pIconClosed != nullptr) {
            pIconS->pIconClosed->setVisible(true);
            pIconS->pIconClosed->setExecute(true);
            pIconS->pIconClosed->setSequenceId(SeqId);
            pIconS->pIconClosed->setCurrentFrame(pIconS->SetFrame, true);
        }
        if (pIconS->pIconOpened != nullptr) {
            pIconS->pIconOpened->setVisible(false);
            pIconS->pIconOpened->setExecute(false);
        }
    }
    if (pIconS->pPoint == nullptr) {
        return;
    }
    if (!pIconS->IsBuyed) {
        if (SeqId != 7) {
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pIconS->pPoint), true);
            setInstanceVisibleTree(static_cast<cGUIInstance*>(pIconS->pPoint), true);
            if (SeqId == 5) {
                if (sItemManager::getInstance()->getDogma() < pIconS->Price) {
                    pIconS->pPoint->setSequenceId(0xF4267u);
                } else {
                    pIconS->pPoint->setSequenceId(5u);
                }
            } else {
                if (SeqId == 4) {
                    if (sItemManager::getInstance()->getDogma() < pIconS->Price) {
                        pIconS->pPoint->setSequenceId(0xF4253u);
                    } else {
                        pIconS->pPoint->setSequenceId(4u);
                    }
                } else {
                    if (sItemManager::getInstance()->getDogma() < pIconS->Price) {
                        pIconS->pPoint->setSequenceId(0xF4255u);
                    } else {
                        pIconS->pPoint->setSequenceId(6u);
                    }
                }
            }
        } else {
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pIconS->pPoint), false);
            setInstanceVisibleTree(static_cast<cGUIInstance*>(pIconS->pPoint), false);
        }
    } else {
        setInstanceExecuteTree(static_cast<cGUIInstance*>(pIconS->pPoint), false);
        setInstanceVisibleTree(static_cast<cGUIInstance*>(pIconS->pPoint), false);
    }
}

void uGUIDogmaOrb::setIconLSequence(uGUIDogmaOrb::_ICON_INST* pIconL, u32 SeqId) {
    if (pIconL->IsBuyed) {
        if (pIconL->pIconClosed != nullptr) {
            pIconL->pIconClosed->setVisible(false);
            pIconL->pIconClosed->setExecute(false);
        }
        if (pIconL->pIconOpened != nullptr) {
            pIconL->pIconOpened->setVisible(true);
            pIconL->pIconOpened->setExecute(true);
            pIconL->pIconOpened->setSequenceId(SeqId);
            if (16.0f > pIconL->SetFrame) {
                pIconL->pIconOpened->setCurrentFrame(0.0f, true);
            } else {
                pIconL->pIconOpened->setCurrentFrame(1.0f, true);
            }
        }
    } else {
        if (pIconL->pIconClosed != nullptr) {
            pIconL->pIconClosed->setVisible(true);
            pIconL->pIconClosed->setExecute(true);
            pIconL->pIconClosed->setSequenceId(SeqId);
            pIconL->pIconClosed->setCurrentFrame(pIconL->SetFrame, true);
        }
        if (pIconL->pIconOpened != nullptr) {
            pIconL->pIconOpened->setVisible(false);
            pIconL->pIconOpened->setExecute(false);
        }
    }
}

__attribute__((weak)) void uGUIDogmaOrb::startBGEffect() {
    DDON_STUB("uGUIDogmaOrb::startBGEffect")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::updateGaugeDisp(s32 ScreenNo, s32 CategoryNo) {
    DDON_STUB("uGUIDogmaOrb::updateGaugeDisp")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::updateExplain() {
    DDON_STUB("uGUIDogmaOrb::updateExplain")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::updateGuide() {
    mGuide.clearGuide();
    if (mMode != 1) {
        return;
    }
    mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
    if (mCategoryPos <= 3) {
        mGuide.addGuide(nKeyCustom::KEY_CUSTOM_KEY_UP, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), nGUIExt::ICONTAGKB_4WAY, static_cast<MT_CTSTR>(nullptr), false);
        mGuide.addBtnIcon(1u, nKeyCustom::KEY_CUSTOM_UI_LB);
        mGuide.addBtnIcon(1u, nKeyCustom::KEY_CUSTOM_UI_RB);
    }
}

__attribute__((weak)) void uGUIDogmaOrb::updateBarPercent() {
    DDON_STUB("uGUIDogmaOrb::updateBarPercent")
    /* stub */
}

s32 uGUIDogmaOrb::getBuyedSkillNum(s32 ScreenNo) {
    return (((((((((((((((((((((((((((((((((((mScreen[ScreenNo].Circle[0].Icon[0].IsBuyed + mScreen[ScreenNo].Circle[0].Icon[1].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[2].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[3].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[4].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[5].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[6].IsBuyed) + mScreen[ScreenNo].Circle[0].Icon[7].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[0].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[1].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[2].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[3].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[4].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[5].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[6].IsBuyed) + mScreen[ScreenNo].Circle[1].Icon[7].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[0].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[1].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[2].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[3].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[4].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[5].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[6].IsBuyed) + mScreen[ScreenNo].Circle[2].Icon[7].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[0].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[1].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[2].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[3].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[4].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[5].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[6].IsBuyed) + mScreen[ScreenNo].Circle[3].Icon[7].IsBuyed) + mScreen[ScreenNo].IconL[0].IsBuyed) + mScreen[ScreenNo].IconL[1].IsBuyed) + mScreen[ScreenNo].IconL[2].IsBuyed) + mScreen[ScreenNo].IconL[3].IsBuyed) + mScreen[ScreenNo].IconL[4].IsBuyed;
}

__attribute__((weak)) void uGUIDogmaOrb::startGaugeUp() {
    DDON_STUB("uGUIDogmaOrb::startGaugeUp")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::setGetSkillIcon() {
    DDON_STUB("uGUIDogmaOrb::setGetSkillIcon")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::setDialog() {
    DDON_STUB("uGUIDogmaOrb::setDialog")
    /* stub */
}

__attribute__((weak)) void uGUIDogmaOrb::setSkillBuyed() {
    DDON_STUB("uGUIDogmaOrb::setSkillBuyed")
    /* stub */
}

__attribute__((weak)) cGUIInstAnimation* uGUIDogmaOrb::setCircleGetAllSkill() {
    DDON_STUB("uGUIDogmaOrb::setCircleGetAllSkill")
    return nullptr;
}

__attribute__((weak)) void uGUIDogmaOrb::setOrbInfo(u32 PageNo) {
    DDON_STUB("uGUIDogmaOrb::setOrbInfo")
    /* stub */
}

void uGUIDogmaOrb::initRequest() {
    mStatus = 1;
    if (mIsPlayer) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetDogmaOrb(true));
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnDogmaOrb(static_cast<u32>(mPawnId), true));
    }
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true));
    updateGuide();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDogmaOrb::updateWaitServer);
    mRoutine = 0;
}

void uGUIDogmaOrb::toOperateScreen() {
    // Approximate from the ELF
    mMode = 0;
    updateCategoryFocusDisp(mNowScreenNo, 0);
    updateCategoryFocusDisp(mNowScreenNo, 1);
    updateCategoryFocusDisp(mNowScreenNo, 2);
    updateCategoryFocusDisp(mNowScreenNo, 3);
    updateCategoryFocusDisp(mNowScreenNo, 4);
    if (mCategoryPos <= 3) {
        if (static_cast<unsigned int>(mCategoryPos - 2) <= 1) {
            if (mAspect >= 1.6f) {
            } else {
                if (mPos.x != -180.0f) {
                    mAimPosX = -180.0f;
                    mAimOldX = mPos.x;
                    mAimCounter = 2.5f;
                }
            }
        } else {
            if (static_cast<unsigned int>(mCategoryPos) <= 1) {
                if (mAspect >= 1.6f) {
                } else {
                    if (mPos.x != 180.0f) {
                        mAimPosX = 180.0f;
                        mAimOldX = mPos.x;
                        mAimCounter = 2.5f;
                    }
                }
            }
        }
    } else {
        if (mAspect >= 1.6f) {
        } else {
            if (mPos.x != 0.0f) {
                mAimPosX = 0.0f;
                mAimOldX = mPos.x;
                mAimCounter = 2.5f;
            }
        }
    }
    updateGuide();
    setCtrlStatus();
}

__attribute__((weak)) void uGUIDogmaOrb::setCtrlStatus() {
    if (mMode == 1) {
        if (mpCtrl != nullptr) {
            mpCtrl->mCtrlF = mpCtrl->mCtrlF | 8u;
        }
        if (mpGaugeCtrl != nullptr) {
            mpGaugeCtrl->mCtrlF = mpGaugeCtrl->mCtrlF | 8u;
        }
        if (mCategoryPos <= 3) {
            if (mpCircleCtrl != nullptr) {
                mpCircleCtrl->mCtrlF = mpCircleCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpTreeCtrl != nullptr) {
                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF | 8u;
            }
        } else {
            if (mpCircleCtrl != nullptr) {
                mpCircleCtrl->mCtrlF = mpCircleCtrl->mCtrlF | 8u;
            }
            if (mpTreeCtrl != nullptr) {
                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        }
    } else {
        if (mMode == 0) {
            if (mpCtrl != nullptr) {
                mpCtrl->mCtrlF = mpCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpGaugeCtrl != nullptr) {
                mpGaugeCtrl->mCtrlF = mpGaugeCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCircleCtrl != nullptr) {
                mpCircleCtrl->mCtrlF = mpCircleCtrl->mCtrlF | 8u;
            }
            if (mpTreeCtrl != nullptr) {
                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF | 8u;
            }
        }
    }
}

__attribute__((weak)) void uGUIDogmaOrb::releaseCallBack() {
    DDON_STUB("uGUIDogmaOrb::releaseCallBack")
    /* stub */
}

__attribute__((weak)) bool uGUIDogmaOrb::getSkillRequestServer() {
    DDON_STUB("uGUIDogmaOrb::getSkillRequestServer")
    return {};
}

__attribute__((weak)) bool uGUIDogmaOrb::getPawnSkillRequestServer() {
    DDON_STUB("uGUIDogmaOrb::getPawnSkillRequestServer")
    return {};
}

__attribute__((weak)) void uGUIDogmaOrb::getSkillCallBack() {
    DDON_STUB("uGUIDogmaOrb::getSkillCallBack")
    /* stub */
}

bool uGUIDogmaOrb::isExitOrbDevote() {
    if (mIsPlayer) {
        return false;
    } else {
        return sContextManager::getInstance()->getMyPawnContext(static_cast<u32>(mPawnId), 0u) == nullptr;
    }
}

__attribute__((weak)) void uGUIDogmaOrb::updatePointerPos() {
    DDON_STUB("uGUIDogmaOrb::updatePointerPos")
    /* stub */
}

inline uGUIDogmaOrb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIDogmaOrb::MyDTI uGUIDogmaOrb::DTI("uGUIDogmaOrb", &::uGUIBase::DTI, 18576ul, 0u, 0u);

MtObject* uGUIDogmaOrb::MyDTI::newInstance() const {
    return new (16u) uGUIDogmaOrb;
}

