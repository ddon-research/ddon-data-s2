// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGPShop.h"
#include "Protocol/PacketData/Common.h"
#include "../../generated/shared/Error.h"
#include "Protocol/PacketData/GP.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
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
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGPConfirm.h"
#include "uGUIGPShopDialog.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIGPShop::getDTI() const {
    return uGUIGPShop::DTI;
}

void* uGUIGPShop::operator new(size_t sz, u32 align) {
    return uGUIGPShop::getAllocator()->memAlloc(sz, align, uGUIGPShop::DTI.getID());
}

void uGUIGPShop::setStartType(uGUIGPShop::SHOPMENU_TYPE Type) {
    switch (Type) {
        case SHOPMENU_CHARGE:
        {
            mType = 1;
            break;
        }
        case SHOPMENU_USED:
        {
            mType = 2;
            break;
        }
        case SHOPMENU_VOICE_PICKUP:
        {
            mType = 0;
            break;
        }
        case SHOPMENU_VOICE_MAN:
        {
            mType = 0;
            break;
        }
        case SHOPMENU_VOICE_WOMAN:
        {
            mType = 0;
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void uGUIGPShop::setSystemMessageForBuy() {
    DDON_STUB("uGUIGPShop::setSystemMessageForBuy")
    /* stub */
}

uGUIGPShop::~uGUIGPShop() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGPDialog != nullptr) {
        mpGPDialog->exitGUI();
    }
    mpGPDialog = nullptr;
    if (mpGPConfirm != nullptr) {
        mpGPConfirm->exitGUI();
    }
    mpGPConfirm = nullptr;
    if (mpDialog != nullptr) {
        mpDialog->exitGUI();
    }
    mpDialog = nullptr;
    if (mpDialog2 != nullptr) {
        mpDialog2->exitGUI();
    }
    mpDialog2 = nullptr;
    for (u32 idx = 0; idx < MENU_LIST_MAX; idx++) {
        mLineup[idx].deleteAll(true);
    }
}

bool uGUIGPShop::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GPSHOP_GUI"), 129u, 1473837398l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GPSHOP_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIGPShop::updatePtr() {
    if (mpGPDialog != nullptr) {
        if (!mpGPDialog->isEnable()) {
            mpGPDialog = nullptr;
        }
    }
    if (mpGPConfirm != nullptr) {
        if (!mpGPConfirm->isEnable()) {
            mpGPConfirm = nullptr;
        }
    }
    if (mpDialog == nullptr) {
        return;
    }
    if (mpDialog->isEnable()) {
        return;
    }
    mpDialog = nullptr;
}

void uGUIGPShop::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    mShopControl.setup(static_cast<uGUIBase*>(this));
    mStatusControl.setup(static_cast<uGUIBase*>(this));
    initCommon();
    initShopCommon();
    initShop();
    initCharge();
    initStatusCommon();
    initUsed();
    initNoUse();
    initHistory();
    setupStatusMenu();
    setType(mType);
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::initRequestServer);
        mServerCommandStatusRsv = 204;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::initRequestServer);
        mServerCommandStatus = 204;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::kill() {
    mHoldBrowserType = 1;
    mReqBrowserType = 0;
    if (mpGPConfirm == nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
    }
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGPDialog != nullptr) {
        mpGPDialog->mEndType = 0;
        mpGPDialog->end();
    }
    mpGPDialog = nullptr;
    if (mpGPConfirm != nullptr) {
        mpGPConfirm->mEndType = 0;
        mpGPConfirm->end();
    }
    mpGPConfirm = nullptr;
    if (mpDialog != nullptr) {
        mpDialog->mEndType = 0;
        mpDialog->end();
    }
    mpDialog = nullptr;
    if (mpDialog2 != nullptr) {
        mpDialog2->mEndType = 0;
        mpDialog2->end();
    }
    mpDialog2 = nullptr;
}

void uGUIGPShop::adjustScale() {
    this->uGUIBase::adjustScale();
    if (mpGPConfirm != nullptr) {
        return;
    }
    if (mpGPDialog != nullptr) {
        return;
    }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isExecBrowser()) {
        return;
    }
    f32 scale = getScaleForDefaultResolution(1.0f);
    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserPos(mBrowserPos.x * scale, mBrowserPos.y * scale);
}

void uGUIGPShop::moveInput() {
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        return;
    }
    if (manageGPDialog()) {
        return;
    }
    if (mIsPageChange) {
        return;
    }
    if (mpGPConfirm == nullptr) {
        if (!mIsCAPChargeBrowserExec) {
            mClose.execute();
            bool t0 = mIsBrowserExec;
            bool t1 = static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser();
            if (!t0) {
                if (t1) {
                    mIsBrowserExec = true;
                    mGuide.setVisible(false);
                } else {
                    switch (mType) {
                        case 0:
                        {
                            mShopScrollbar.mIsAutoUpdateMouseOperation = false;
                            if (moveDialogShop()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mShopScrollbar.mIsAutoUpdateMouseOperation = true;
                                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mShopControl.moveInput();
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 1:
                        {
                            mChargeScrollbar.mIsAutoUpdateMouseOperation = false;
                            if (moveDialogGS()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                if (mIsCAPChargeBrowserExec) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mChargeScrollbar.mIsAutoUpdateMouseOperation = true;
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        if (mIsBrowserExec) {
                                            if (mInputEventId != 0) {
                                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                                mIsBrowserExec = false;
                                                mGuide.setVisible(true);
                                            }
                                        }
                                    } else {
                                        mShopControl.moveInput();
                                        if (mIsBrowserExec) {
                                            if (mInputEventId != 0) {
                                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                                mIsBrowserExec = false;
                                                mGuide.setVisible(true);
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 2:
                        {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mStatusControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                            break;
                        }
                        case 3:
                        {
                            if (moveDialogUse()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mStatusControl.moveInput();
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 4:
                        {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mStatusControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                            break;
                        }
                        default:
                        {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                            break;
                        }
                    }
                }
            } else {
                if (!t1) {
                    if (mIsBrowserExec) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                    }
                    mIsBrowserExec = false;
                    mGuide.setVisible(true);
                } else {
                    switch (mType) {
                        case 0:
                        {
                            mShopScrollbar.mIsAutoUpdateMouseOperation = false;
                            if (moveDialogShop()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mShopScrollbar.mIsAutoUpdateMouseOperation = true;
                                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mShopControl.moveInput();
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 1:
                        {
                            mChargeScrollbar.mIsAutoUpdateMouseOperation = false;
                            if (moveDialogGS()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                if (mIsCAPChargeBrowserExec) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mChargeScrollbar.mIsAutoUpdateMouseOperation = true;
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        if (mIsBrowserExec) {
                                            if (mInputEventId != 0) {
                                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                                mIsBrowserExec = false;
                                                mGuide.setVisible(true);
                                            }
                                        }
                                    } else {
                                        mShopControl.moveInput();
                                        if (mIsBrowserExec) {
                                            if (mInputEventId != 0) {
                                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                                mIsBrowserExec = false;
                                                mGuide.setVisible(true);
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 2:
                        {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mStatusControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                            break;
                        }
                        case 3:
                        {
                            if (moveDialogUse()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mStatusControl.moveInput();
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 4:
                        {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mStatusControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                            break;
                        }
                        default:
                        {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                            break;
                        }
                    }
                }
            }
        } else {
            switch (mType) {
                case 0:
                {
                    mShopScrollbar.mIsAutoUpdateMouseOperation = false;
                    if (moveDialogShop()) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mShopScrollbar.mIsAutoUpdateMouseOperation = true;
                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        } else {
                            mShopControl.moveInput();
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        }
                    }
                    break;
                }
                case 1:
                {
                    mChargeScrollbar.mIsAutoUpdateMouseOperation = false;
                    if (moveDialogGS()) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        if (mIsCAPChargeBrowserExec) {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        } else {
                            mChargeScrollbar.mIsAutoUpdateMouseOperation = true;
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mShopControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 2:
                {
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mStatusControl.moveInput();
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    }
                    break;
                }
                case 3:
                {
                    if (moveDialogUse()) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        } else {
                            mStatusControl.moveInput();
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        }
                    }
                    break;
                }
                case 4:
                {
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mStatusControl.moveInput();
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    }
                    break;
                }
                default:
                {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                    break;
                }
            }
        }
    } else {
        switch (mType) {
            case 0:
            {
                mShopScrollbar.mIsAutoUpdateMouseOperation = false;
                if (moveDialogShop()) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    mShopScrollbar.mIsAutoUpdateMouseOperation = true;
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mShopControl.moveInput();
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    }
                }
                break;
            }
            case 1:
            {
                mChargeScrollbar.mIsAutoUpdateMouseOperation = false;
                if (moveDialogGS()) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    if (mIsCAPChargeBrowserExec) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mChargeScrollbar.mIsAutoUpdateMouseOperation = true;
                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        } else {
                            mShopControl.moveInput();
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        }
                    }
                }
                break;
            }
            case 2:
            {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    mStatusControl.moveInput();
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                }
                break;
            }
            case 3:
            {
                if (moveDialogUse()) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mStatusControl.moveInput();
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    }
                }
                break;
            }
            case 4:
            {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    mStatusControl.moveInput();
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                }
                break;
            }
            default:
            {
                if (mIsBrowserExec) {
                    if (mInputEventId != 0) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                        mIsBrowserExec = false;
                        mGuide.setVisible(true);
                    }
                }
                break;
            }
        }
    }
}

__attribute__((weak)) void uGUIGPShop::moveEvent() {
    DDON_STUB("uGUIGPShop::moveEvent")
    /* stub */
}

void uGUIGPShop::updateWait() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateGP();
}

void uGUIGPShop::updateShop() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateGP();
    manageExecBrowser();
    if (mIsBrowserLowPriority) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setLowPriorityBrowser();
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
    }
    mShopMenuCursor.uGUIBase::cReferenceUIVlCursor::update();
    mShopScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
    }
    if (mMode != 1) {
        if (mMode == 0) {
            updateShopMenuPointer();
            return;
        }
    } else {
        s32 v0_0 = mShopControl.getCurrentPos(4u);
        int i0_1 = 0;
        for (s32* v0_2 = &mShopItem[0].mIndex; i0_1 <= 8; i0_1 = i0_1 + 1, v0_2 += 54) {
            if ((*v0_2) == v0_0) {
                if (i0_1 > -1) {
                    if (mShopCursorX == 1) {
                        setPointerPos(static_cast<cGUIObject*>(mShopItem[i0_1].mInst.pDetailPointerPos), MtVector2::Zero);
                    } else {
                        if (mShopCursorX == 0) {
                            setPointerPos(static_cast<cGUIObject*>(mShopItem[i0_1].mInst.pBuyPointerPos), MtVector2::Zero);
                        }
                    }
                }
                return;
            }
        }
    }
}

void uGUIGPShop::updateCharge() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateGP();
    manageExecBrowser();
    if (mIsBrowserLowPriority) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setLowPriorityBrowser();
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
    }
    mShopMenuCursor.uGUIBase::cReferenceUIVlCursor::update();
    mChargeScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
    if (mMode != 1) {
        if (mMode == 0) {
            updateShopMenuPointer();
        }
        return;
    } else {
        if (mShopControl.getCurrentPos(5u) != 0) {
            s32 v0_0 = mShopControl.getCurrentPos(7u);
            int i0_1 = 0;
            for (s32* v0_2 = &mChargeItem[0].mIndex; i0_1 <= 6; i0_1 = i0_1 + 1, v0_2 += 54) {
                if ((*v0_2) == v0_0) {
                    if (i0_1 > -1) {
                        setPointerPos(static_cast<cGUIObject*>(mChargeItem[i0_1].mInst.pBuyPointerPos), MtVector2::Zero);
                        return;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    setPointerPos(static_cast<cGUIObject*>(mpCAPChargePointerPos), MtVector2::Zero);
}

__attribute__((weak)) void uGUIGPShop::updateUsed() {
    DDON_STUB("uGUIGPShop::updateUsed")
    /* stub */
}

void uGUIGPShop::updateNoUse() {
    updateCommon();
    manageBrowser();
    mStatusMenuCursor.update();
    mNoUseScrollbar.update(getDeltaTime());
    updateIndicator();
    switch (mMode) {
    case 0:
        updateStatusMenuPointer();
        break;
    case 1: {
        s32 instno = getNoUseListInstNo();
        if (instno >= 0) {
            switch (mNoUseCursorX) {
            case 0:
                setPointerPos(mNoUseList[instno].mInst.pBuyPointerPos, MtVector2::Zero);
                break;
            case 1:
                setPointerPos(mNoUseList[instno].mInst.pDetailPointerPos, MtVector2::Zero);
                break;
            }
        }
        break;
    }
    }
}

void uGUIGPShop::updateHistory() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateGP();
    manageExecBrowser();
    if (mIsBrowserLowPriority) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setLowPriorityBrowser();
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
    }
    mStatusMenuCursor.uGUIBase::cReferenceUIVlCursor::update();
    mHistoryScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
    updateStatusMenuPointer();
}

void uGUIGPShop::updateChangePage() {
    if (mRoutine != 2) {
        if (mRoutine == 1) {
            mCount = mCount - mDeltaTime;
            if (0.0f >= mCount) {
                mCount = 0.2f;
                mRoutine = 2;
            }
        } else {
            if (mRoutine == 0) {
                mRoutine = 1;
                mCount = sMain::getInstance()->getFps() * 0.3f;
                unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFBFFFu;
                if ((t1 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    } else {
        mCount = mCount - mDeltaTime;
        if (0.0f >= mCount) {
            mIsPageChange = false;
            setType(mType);
            startType();
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 16384u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    }
}

void uGUIGPShop::initCommon() {
    cGUIInstance* t0 = getInstance(311u, false);
    mpTitleEng = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 2u));
    mpTitleJp = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 3u));
    mGuide.setup(static_cast<uGUIBase*>(this), getInstance(388u, false), 0.0f);
    cGUIInstance* t1 = getInstance(606u, false);
    if ((mpNoList = static_cast<cGUIInstAnimation*>(t1)) != nullptr) {
        t1->setVisible(false);
        cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(mpNoList), 2u);
        if (t2 != nullptr) {
            setObjectMessage(t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
            cGUIInstance* t3 = getInstance(622u, false);
            if ((mpNoListUsed = static_cast<cGUIInstAnimation*>(t3)) != nullptr) {
                t3->setVisible(false);
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpNoListUsed), 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            } else {
                cGUIObject* t4 = getObjectFromId(t3, 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            }
        } else {
            cGUIInstance* t3 = getInstance(622u, false);
            if ((mpNoListUsed = static_cast<cGUIInstAnimation*>(t3)) != nullptr) {
                t3->setVisible(false);
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpNoListUsed), 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            } else {
                cGUIObject* t4 = getObjectFromId(t3, 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            }
        }
    } else {
        cGUIObject* t2 = getObjectFromId(t1, 2u);
        if (t2 != nullptr) {
            setObjectMessage(t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
            cGUIInstance* t3 = getInstance(622u, false);
            if ((mpNoListUsed = static_cast<cGUIInstAnimation*>(t3)) != nullptr) {
                t3->setVisible(false);
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpNoListUsed), 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            } else {
                cGUIObject* t4 = getObjectFromId(t3, 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            }
        } else {
            cGUIInstance* t3 = getInstance(622u, false);
            if ((mpNoListUsed = static_cast<cGUIInstAnimation*>(t3)) != nullptr) {
                t3->setVisible(false);
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpNoListUsed), 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            } else {
                cGUIObject* t4 = getObjectFromId(t3, 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            }
        }
    }
}

__attribute__((weak)) void uGUIGPShop::initShopCommon() {
    DDON_STUB("uGUIGPShop::initShopCommon")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::initShop() {
    DDON_STUB("uGUIGPShop::initShop")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::initCharge() {
    DDON_STUB("uGUIGPShop::initCharge")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::initStatusCommon() {
    DDON_STUB("uGUIGPShop::initStatusCommon")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::initUsed() {
    DDON_STUB("uGUIGPShop::initUsed")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::initNoUse() {
    DDON_STUB("uGUIGPShop::initNoUse")
    /* stub */
}

void uGUIGPShop::initHistory() {
    cGUIObjMessage* pmsg;
    getCastObject(pmsg, 505, 3);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 18), 0, false);
    }
    getCastObject(pmsg, 610, 2);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 49), 0, false);
    }
    _HistoryList& item = mHistoryList[0].mInst;
    getCastInstance(item.pInst, 459);
    if (item.pInst != nullptr) {
        item.pInst->setVisible(false);
        mHistoryBaseY = item.pInst->getPositionY();
    } else {
        mHistoryBaseY = 0.0f;
    }
    getCastObject(item.pTime, item.pInst, 3);
    getCastObject(item.pItemName, item.pInst, 14);
    getCastObject(item.pNum, item.pInst, 5);
    applyCast(mHistoryList[0].mpInstMouseCollision, item.pInst);
    cGUIInstNull* pnull;
    getCastInstance(pnull, 457);
    for (u32 idx = 1; idx < HISTORY_LIST_MAX; idx++) {
        _HistoryList& list = mHistoryList[idx].mInst;
        applyCast(list.pInst, ManageDuplicate(item.pInst, pnull));
        if (list.pInst != nullptr) {
            getCastObject(list.pTime, list.pInst, 3);
            getCastObject(list.pItemName, list.pInst, 14);
            getCastObject(list.pNum, list.pInst, 5);
            applyCast(mHistoryList[idx].mpInstMouseCollision, list.pInst);
            list.pInst->setExecute(true);
        } else {
            list.pTime = list.pItemName = list.pNum = nullptr;
        }
    }
    cGUIInstance* pInstScrollBar = getInstance(576, false);
    cGUIObject* pObjWheelArea = getObjectFromId(519, 11);
    mHistoryScrollbar.mpOwner = this;
    mHistoryScrollbar.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUIGPShop::updateScrollHistoryListDisp);
    mHistoryScrollbar.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUIGPShop::updateScrollHistoryListHide);
    mHistoryScrollbar.cScrollCtrl::setup(this, pInstScrollBar, pnull, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (s32 idx = 0; idx < HISTORY_LIST_MAX; idx++) {
        mHistoryScrollbar.addItem(&mHistoryList[idx]);
    }
    mStatusControl.addControl(&mHistoryScrollbar, MGR_ID_HISTORY, CONTROL_CATEGORY_STATUS);
    f32 ofsh = static_cast<f32>(getVariableInitParamU32FromId(10));
    mHistoryOfsH = ofsh;
    f32 curh = static_cast<f32>(getVariableInitParamS32FromId(10));
    MtFloat2 size(450.0f, curh);
    mHistoryScrollbar.setupCursor(getInstance(458, false), size, ofsh);
    mHistoryScrollbar.setFocusCursor(false);
}

void uGUIGPShop::initCallBack() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isCOGLogin()) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::capRequestServer);
            mServerCommandStatusRsv = 207;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack2);
            mpServerFailedFuncRsv = static_cast<ServerFailedCallBack>(&::uGUIGPShop::funcErrorGetCAPCallBack);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::capRequestServer);
            mServerCommandStatus = 207;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack2);
            mpServerFailedFunc = static_cast<ServerFailedCallBack>(&::uGUIGPShop::funcErrorGetCAPCallBack);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        mIsGetCAPSuccess = false;
        mCAPNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGetCAP();
        updateCAP();
        mChargeScrollbar.setupAllItem();
        updateChargeCursor(false);
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
            mServerCommandStatusRsv = 222;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
            mServerCommandStatus = 222;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

void uGUIGPShop::initCallBack2() {
    mCAPNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGetCAP();
    updateCAP();
    mChargeScrollbar.setupAllItem();
    updateChargeCursor(false);
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
        mServerCommandStatusRsv = 222;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
        mServerCommandStatus = 222;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::initCallBack3() {
    setupShopMenu();
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::nouseRequestServer);
        mServerCommandStatusRsv = 217;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack4);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::nouseRequestServer);
        mServerCommandStatus = 217;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack4);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::initCallBack4() {
    mIsNoUseRequest = true;
    setupStatusNoUse();
    mStatusControl.setCurrentPos(4u, 0);
    mNoUseCursorX = 0;
    if (mType == 3) {
        if (mpNoList != nullptr) {
            mpNoList->setVisible(mNoUseListNum == 0);
        }
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mNetMgr.mData.ReceiveGetCogId) {
        if (mpCOGId != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(mpCOGId), "", 0u, false);
        }
        startType();
    } else {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::cogidRequestServer);
            mServerCommandStatusRsv = 210;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack5);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::cogidRequestServer);
            mServerCommandStatus = 210;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack5);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

void uGUIGPShop::initCallBack5() {
    if (mpCOGId != nullptr) {
        setObjectMessage(static_cast<cGUIObject*>(mpCOGId), "", 0u, false);
    }
    startType();
}

__attribute__((weak)) void uGUIGPShop::lineupCallBack() {
    DDON_STUB("uGUIGPShop::lineupCallBack")
    /* stub */
}

void uGUIGPShop::urlCallBack() {
    mBrowserPos = MtFloat2(1015.0f, 120.0f);
    static_cast<sGUIExt*>(sGUI::getInstance())->startBrowser(nullptr, 1015.0f, 120.0f, 750.0f, 500.0f, false, true, 0);
    setMyWindowStatusForBrowserExec(true);
}

void uGUIGPShop::chargeCallBack() {
    mIsChargeRequest = true;
    mShopControl.setCurrentPos(5u, 1);
    mShopControl.setCurrentPos(7u, 0);
    setupCharge();
    if (mType != 1) {
        return;
    }
    updateChargeCursor(false);
    if (mpNoList == nullptr) {
        return;
    }
    mpNoList->setVisible(mChargeNum == 0);
}

void uGUIGPShop::usedCallBack() {
    mIsUsedRequest = true;
    setupStatusUsed();
    mStatusControl.setCurrentPos(3u, 0);
    mUsedCursorX = 1;
    if (mType != 2) {
        return;
    }
    if (mpNoListUsed == nullptr) {
        return;
    }
    mpNoListUsed->setVisible(mUsedListNum <= 1);
}

void uGUIGPShop::legendpawnCallBack() {
    mIsLegendPawnRequest = true;
    if (mIsUsedRequest) {
        mIsUsedRequest = true;
        setupStatusUsed();
        mStatusControl.setCurrentPos(3u, 0);
        mUsedCursorX = 1;
        if (mType == 2) {
            if (mpNoListUsed != nullptr) {
                mpNoListUsed->setVisible(mUsedListNum <= 1);
            }
        }
    } else {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::usedRequestServer);
            mServerCommandStatusRsv = 219;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::usedCallBack);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::usedRequestServer);
            mServerCommandStatus = 219;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::usedCallBack);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

void uGUIGPShop::nouseCallBack() {
    mIsNoUseRequest = true;
    setupStatusNoUse();
    mStatusControl.setCurrentPos(4u, 0);
    mNoUseCursorX = 0;
    if (mType != 3) {
        return;
    }
    if (mpNoList == nullptr) {
        return;
    }
    mpNoList->setVisible(mNoUseListNum == 0);
}

void uGUIGPShop::nouseCallBackForDetail() {
    mIsNoUseRequest = true;
    setupStatusNoUse();
    mStatusControl.setCurrentPos(4u, 0);
    mNoUseCursorX = 0;
    if (mType == 3) {
        if (mpNoList != nullptr) {
            mpNoList->setVisible(mNoUseListNum == 0);
        }
    }
    updateDetail();
}

void uGUIGPShop::historyCallBack() {
    mIsHistoryRequest = true;
    setupStatusHistory();
    mStatusControl.setCurrentPos(5u, 0);
    if (mType != 4) {
        return;
    }
    if (mpNoList == nullptr) {
        return;
    }
    mpNoList->setVisible(mHistoryListNum == 0);
}

void uGUIGPShop::initGetCAPCallBack() {
    mCAPNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGetCAP();
    updateCAP();
    mChargeScrollbar.setupAllItem();
    updateChargeCursor(false);
}

__attribute__((weak)) void uGUIGPShop::setupShopMenu() {
    DDON_STUB("uGUIGPShop::setupShopMenu")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::setupCharge() {
    DDON_STUB("uGUIGPShop::setupCharge")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::setupStatusMenu() {
    DDON_STUB("uGUIGPShop::setupStatusMenu")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::setupStatusUsed() {
    DDON_STUB("uGUIGPShop::setupStatusUsed")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::setupStatusNoUse() {
    DDON_STUB("uGUIGPShop::setupStatusNoUse")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::setupStatusHistory() {
    DDON_STUB("uGUIGPShop::setupStatusHistory")
    /* stub */
}

u32 uGUIGPShop::evCtrlStart(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIGPShop::evCtrlShopMenuCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIGPShop::evCtrlShopMenuDecide(cControl::Message* pMsg) {
    if (mpServerRequestFunc == static_cast<uGUIBase::ServerRequestFunc>(0)) {
        s32 t0 = mShopControl.getCurrentPos(0u);
        if (t0 != 2) {
            if (t0 == 1) {
                if (mShopItemNum > 0) {
                    setInputEvent(72u);
                }
            } else {
                if (t0 == 0) {
                    if (mChargeNum > 0) {
                        setInputEvent(81u);
                    }
                }
            }
        } else {
            if (mIsGPDialogOpen) {
                setInputEvent(66u);
            } else {
                setInputEvent(67u);
            }
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlShopMenuCursorUD(cControl::Message* pMsg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUIGPShop::evCtrlShopMenuMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->click_vol != 2) {
            if (pMsg->click_vol == 1) {
                if (mShopControl.getCurrentPos(0u) == 1) {
                    s32 t0 = mShopControl.getOldPos(2u);
                    if (pMsg->mouse_hit_id != t0) {
                        mShopControl.setCurrentPos(0u, 1);
                        mShopControl.setCurrentPos(2u, pMsg->mouse_hit_id);
                        setInputEvent(74u);
                    } else {
                        if (mpServerRequestFunc == static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            s32 t2 = mShopControl.getCurrentPos(0u);
                            if (t2 != 2) {
                                if (t2 == 1) {
                                    if (mShopItemNum > 0) {
                                        setInputEvent(72u);
                                    }
                                } else {
                                    if (t2 == 0) {
                                        if (mChargeNum > 0) {
                                            setInputEvent(81u);
                                        }
                                    }
                                }
                            } else {
                                if (mIsGPDialogOpen) {
                                    setInputEvent(66u);
                                } else {
                                    setInputEvent(67u);
                                }
                            }
                            return 1;
                        }
                    }
                    return 1;
                } else {
                    mShopControl.setCurrentPos(0u, 1);
                    mShopControl.setCurrentPos(2u, pMsg->mouse_hit_id);
                    setInputEvent(74u);
                    return 1;
                }
            } else {
                if (pMsg->click_vol == 0) {
                    s32 t1 = mShopControl.getCurrentPos(0u);
                    if (pMsg->click_vol == t1) {
                        if (mpServerRequestFunc == static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            s32 t2 = mShopControl.getCurrentPos(0u);
                            if (t2 != 2) {
                                if (t2 == 1) {
                                    if (mShopItemNum > 0) {
                                        setInputEvent(72u);
                                    }
                                } else {
                                    if (t2 == 0) {
                                        if (mChargeNum > 0) {
                                            setInputEvent(81u);
                                        }
                                    }
                                }
                            } else {
                                if (mIsGPDialogOpen) {
                                    setInputEvent(66u);
                                } else {
                                    setInputEvent(67u);
                                }
                            }
                            return 1;
                        }
                    } else {
                        mShopControl.setCurrentPos(0u, 0);
                        setInputEvent(74u);
                    }
                    return 1;
                } else {
                    return 0;
                }
            }
        } else {
            mShopControl.setCurrentPos(0u, 2);
            if (mpServerRequestFunc == static_cast<uGUIBase::ServerRequestFunc>(0)) {
                s32 t2 = mShopControl.getCurrentPos(0u);
                if (t2 != 2) {
                    if (t2 == 1) {
                        if (mShopItemNum > 0) {
                            setInputEvent(72u);
                        }
                    } else {
                        if (t2 == 0) {
                            if (mChargeNum > 0) {
                                setInputEvent(81u);
                            }
                        }
                    }
                } else {
                    if (mIsGPDialogOpen) {
                        setInputEvent(66u);
                    } else {
                        setInputEvent(67u);
                    }
                }
                return 1;
            } else {
                return 1;
            }
        }
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlShopMenuChangeStatus(cControl::Message* pMsg) {
    setInputEvent(88u);
    return 1;
}

u32 uGUIGPShop::evCtrlShopToBrowser(cControl::Message* pMsg) {
    if (mHoldBrowserType == 2) {
        setInputEvent(71u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlShopCancel(cControl::Message* pMsg) {
    setInputEvent(73u);
    return 0;
}

u32 uGUIGPShop::evCtrlShopDecide(cControl::Message* pMsg) {
    u32 b2_3;
    if (mShopCursorX == 1) {
        setInputEvent(80u);
        b2_3 = 1;
    } else {
        if (mShopCursorX != 0) {
            b2_3 = 0;
        } else {
            s32 v0_0 = mShopControl.getCurrentPos(4u);
            int i0_1 = 0;
            for (s32* v0_2 = &mShopItem[0].mIndex; i0_1 <= 8; i0_1 = i0_1 + 1, v0_2 += 54) {
                if ((*v0_2) == v0_0) {
                    if (i0_1 > -1) {
                        if (mShopItem[i0_1].mInst.isEnable) {
                            setInputEvent(78u);
                        }
                    }
                    b2_3 = 1;
                    return b2_3;
                }
            }
            b2_3 = 1;
        }
    }
    return b2_3;
}

u32 uGUIGPShop::evCtrlShopCursorUD(cControl::Message* pMsg) {
    setInputEvent(75u);
    return 0;
}

u32 uGUIGPShop::evCtrlShopCursorLR(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->reason == nGUIExt::TRG_RIGHT) {
            mShopCursorX = static_cast<s32>((mShopCursorX - (((mShopCursorX + (static_cast<unsigned int>(mShopCursorX + 3) >> 31)) + 3u) & 0xFFFFFFFEu)) + 3u);
        } else {
            if (pMsg->reason == nGUIExt::TRG_LEFT) {
                mShopCursorX = static_cast<s32>((mShopCursorX - (((mShopCursorX + (static_cast<unsigned int>(mShopCursorX + 1) >> 31)) + 1u) & 0xFFFFFFFEu)) + 1u);
            }
        }
        setInputEvent(79u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlShopMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        mShopControl.setCurrentPos(4u, pMsg->mouse_hit_id);
        s32 t0 = pMsg->click_vol;
        mShopCursorX = t0;
        if (t0 != 0) {
            setInputEvent(77u);
        } else {
            setInputEvent(76u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlChargeCancel(cControl::Message* pMsg) {
    setInputEvent(73u);
    return 1;
}

u32 uGUIGPShop::evCtrlChargeDecide(cControl::Message* pMsg) {
    // Approximate from the ELF
    if ((mpCAPChargeButton != nullptr) && (mShopControl.getCurrentPos(5u) == 0)) {
        if (!mIsNGCAPCharge) {
            if (sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE) {
                setInputEvent(86u);
            } else {
                setInputEvent(85u);
            }
        } else {
            setInputEvent(86u);
        }
        return 1;
    }
    s32 v0_0;
    int i0_1;
    s32* v0_2;
    if (mShopControl.getCurrentPos(5u) == 0) {
        return 1;
    } else {
        v0_0 = mShopControl.getCurrentPos(7u);
        i0_1 = 0;
        v0_2 = &mChargeItem[0].mIndex;
    }
    for (;;) {
        if ((*v0_2) != v0_0) {
            if ((i0_1 + 1) > 6) {
                return 1;
            } else {
                i0_1 = i0_1 + 1;
                v0_2 += 54;
            }
        } else {
            break;
        }
    }
    if (i0_1 > -1) {
        if (mChargeItem[i0_1].mInst.isEnable) {
            setInputEvent(87u);
        }
    }
    return 1;
}

u32 uGUIGPShop::evCtrlChargeCursorUD(cControl::Message* pMsg) {
    setInputEvent(82u);
    return 1;
}

u32 uGUIGPShop::evCtrlChargeToBrowser(cControl::Message* pMsg) {
    setInputEvent(89u);
    return 1;
}

u32 uGUIGPShop::evCtrlChargeMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->click_vol == 1) {
            mShopControl.setCurrentPos(5u, 1);
            mShopControl.setCurrentPos(7u, pMsg->mouse_hit_id);
            setInputEvent(84u);
        } else {
            mShopControl.setCurrentPos(5u, 0);
            setInputEvent(83u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlStatusMenuCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIGPShop::evCtrlStatusMenuDecide(cControl::Message* pMsg) {
    if (mStatusControl.getCurrentPos(0u) == 1) {
        if (mIsGPDialogOpen) {
            setInputEvent(66u);
        } else {
            setInputEvent(68u);
        }
        return 1;
    } else {
        s32 t0 = mStatusControl.getCurrentPos(1u);
        if (t0 != 2) {
            if (t0 == 1) {
                if (mNoUseListNum > 0) {
                    setInputEvent(100u);
                }
            } else {
                if (t0 == 0) {
                    if (mUsedListNum > 0) {
                        setInputEvent(94u);
                    }
                }
            }
        } else {
            if (mHistoryListNum > 0) {
                setInputEvent(103u);
            }
        }
        return 1;
    }
}

u32 uGUIGPShop::evCtrlStatusMenuCursorUD(cControl::Message* pMsg) {
    setInputEvent(90u);
    return 1;
}

u32 uGUIGPShop::evCtrlStatusMenuMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->click_vol != 0) {
            s32 t0 = pMsg->mouse_hit_id;
            if (t0 == mStatusControl.getOldPos(1u)) {
                evCtrlStatusMenuDecide(static_cast<cControl::Message*>(nullptr));
            } else {
                setInputEvent(91u);
            }
            return 1;
        } else {
            mStatusControl.setCurrentPos(0u, 1);
            if (mIsGPDialogOpen) {
                setInputEvent(66u);
            } else {
                setInputEvent(68u);
            }
            return 1;
        }
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlStatusMenuChangeShop(cControl::Message* pMsg) {
    setInputEvent(93u);
    return 1;
}

u32 uGUIGPShop::evCtrlUsedCancel(cControl::Message* pMsg) {
    setInputEvent(92u);
    return 0;
}

u32 uGUIGPShop::evCtrlUsedDecide(cControl::Message* pMsg) {
    if (mStatusControl.getCurrentPos(3u) > 0) {
        setInputEvent(97u);
    } else {
        setInputEvent(107u);
    }
    return 1;
}

u32 uGUIGPShop::evCtrlNoUseCancel(cControl::Message* pMsg) {
    setInputEvent(92u);
    return 0;
}

u32 uGUIGPShop::evCtrlNoUseDecide(cControl::Message* pMsg) {
    if (mNoUseCursorX != 0) {
        setInputEvent(99u);
        return 0;
    } else {
        setInputEvent(98u);
        return 1;
    }
}

u32 uGUIGPShop::evCtrlNoUseCursorLR(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->reason == nGUIExt::TRG_RIGHT) {
            mNoUseCursorX = static_cast<s32>((mNoUseCursorX - (((mNoUseCursorX + (static_cast<unsigned int>(mNoUseCursorX + 3) >> 31)) + 3u) & 0xFFFFFFFEu)) + 3u);
        } else {
            if (pMsg->reason == nGUIExt::TRG_LEFT) {
                mNoUseCursorX = static_cast<s32>((mNoUseCursorX - (((mNoUseCursorX + (static_cast<unsigned int>(mNoUseCursorX + 1) >> 31)) + 1u) & 0xFFFFFFFEu)) + 1u);
            }
        }
        setInputEvent(102u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlHistoryCancel(cControl::Message* pMsg) {
    setInputEvent(92u);
    return 1;
}

u32 uGUIGPShop::evCtrlHistoryDecide(cControl::Message* pMsg) {
    setInputEvent(104u);
    return 1;
}

__attribute__((weak)) void uGUIGPShop::updateShopMenuCursor() {
    DDON_STUB("uGUIGPShop::updateShopMenuCursor")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::updateShopPage(u32 MenuId) {
    DDON_STUB("uGUIGPShop::updateShopPage")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::updateShopCursor(bool IsOperate) {
    DDON_STUB("uGUIGPShop::updateShopCursor")
    /* stub */
}

void uGUIGPShop::updateShopButton(bool IsOperate) {
    s32 v0_0 = mShopControl.getCurrentPos(4u);
    int i0_1 = 0;
    for (s32* v0_2 = &mShopItem[0].mIndex; i0_1 <= 8; i0_1 = i0_1 + 1, v0_2 += 54) {
        if ((*v0_2) == v0_0) {
            if (i0_1 > -1) {
                s32 t0 = mShopCursorX;
                setButtonSequenceCore(mShopItem[i0_1].mInst.pBuyButton, IsOperate, t0 == 0, mShopItem[i0_1].mInst.isEnable);
                if (mShopItem[i0_1].mInst.pDetailButton != nullptr) {
                    if (mType == 2) {
                        if (t0 == 0) {
                            mShopItem[i0_1].mInst.pDetailButton->setSequenceId(7u);
                        } else {
                            if (IsOperate) {
                                mShopItem[i0_1].mInst.pDetailButton->setSequenceId(4u);
                            } else {
                                mShopItem[i0_1].mInst.pDetailButton->setSequenceId(1u);
                            }
                        }
                    } else {
                        if (IsOperate) {
                            if (t0 != 0) {
                                mShopItem[i0_1].mInst.pDetailButton->setSequenceId(4u);
                            } else {
                                mShopItem[i0_1].mInst.pDetailButton->setSequenceId(6u);
                            }
                        } else {
                            mShopItem[i0_1].mInst.pDetailButton->setSequenceId(1u);
                        }
                    }
                }
            }
            return;
        }
    }
}

__attribute__((weak)) void uGUIGPShop::updateChargeCursor(bool IsOperate) {
    DDON_STUB("uGUIGPShop::updateChargeCursor")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::updateStatusMenuCursor() {
    DDON_STUB("uGUIGPShop::updateStatusMenuCursor")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::updateUsedCursor(bool IsOperate) {
    DDON_STUB("uGUIGPShop::updateUsedCursor")
    /* stub */
}

void uGUIGPShop::updateUsedButton(bool IsOperate) {
    // Approximate from the ELF
    s32* v0_3 = &mUsedList[0].mIndex;
    for (unsigned int i0_8 = 0; i0_8 <= 7u; v0_3 += 58, i0_8 = i0_8 + 1u) {
        s32 t0 = *v0_3;
        if (t0 == mStatusControl.getCurrentPos(3u)) {
            s32 t1 = mUsedCursorX;
            setButtonSequenceCore(mUsedList[i0_8].mInst.pBuyButton, IsOperate, t1 == 0, mUsedList[i0_8].mInst.isEnable);
            if (mUsedList[i0_8].mInst.pDetailButton != nullptr) {
                if (mType == 2) {
                    if (t1 == 0) {
                        mUsedList[i0_8].mInst.pDetailButton->setSequenceId(7u);
                    } else {
                        if (IsOperate) {
                            mUsedList[i0_8].mInst.pDetailButton->setSequenceId(4u);
                        } else {
                            mUsedList[i0_8].mInst.pDetailButton->setSequenceId(1u);
                        }
                    }
                } else {
                    if (IsOperate) {
                        if (t1 != 0) {
                            mUsedList[i0_8].mInst.pDetailButton->setSequenceId(4u);
                        } else {
                            mUsedList[i0_8].mInst.pDetailButton->setSequenceId(6u);
                        }
                    } else {
                        mUsedList[i0_8].mInst.pDetailButton->setSequenceId(1u);
                    }
                }
            }
            return;
        }
    }
}

__attribute__((weak)) void uGUIGPShop::updateNoUseCursor(bool IsOperate) {
    DDON_STUB("uGUIGPShop::updateNoUseCursor")
    /* stub */
}

void uGUIGPShop::updateNoUseButton(bool IsOperate) {
    // Approximate from the ELF
    s32* v0_3 = &mNoUseList[0].mIndex;
    for (unsigned int i0_8 = 0; i0_8 <= 7u; v0_3 += 58, i0_8 = i0_8 + 1u) {
        s32 t0 = *v0_3;
        if (t0 == mStatusControl.getCurrentPos(4u)) {
            s32 t1 = mNoUseCursorX;
            setButtonSequenceCore(mNoUseList[i0_8].mInst.pBuyButton, IsOperate, t1 == 0, mNoUseList[i0_8].mInst.isEnable);
            if (mNoUseList[i0_8].mInst.pDetailButton != nullptr) {
                if (mType == 2) {
                    if (t1 == 0) {
                        mNoUseList[i0_8].mInst.pDetailButton->setSequenceId(7u);
                    } else {
                        if (IsOperate) {
                            mNoUseList[i0_8].mInst.pDetailButton->setSequenceId(4u);
                        } else {
                            mNoUseList[i0_8].mInst.pDetailButton->setSequenceId(1u);
                        }
                    }
                } else {
                    if (IsOperate) {
                        if (t1 != 0) {
                            mNoUseList[i0_8].mInst.pDetailButton->setSequenceId(4u);
                        } else {
                            mNoUseList[i0_8].mInst.pDetailButton->setSequenceId(6u);
                        }
                    } else {
                        mNoUseList[i0_8].mInst.pDetailButton->setSequenceId(1u);
                    }
                }
            }
            return;
        }
    }
}

void uGUIGPShop::updateGP() {
    if (sItemManager::getInstance()->getGp() != mGPNum) {
        mGPNum = static_cast<u32>(sItemManager::getInstance()->getGp());
        if (mCharge.pMessage != nullptr) {
            MtString str;
            str.format("%d", mGPNum);
            setObjectMessage(mCharge.pMessage, str.ptr(), 0u, false);
        }
    }
}

void uGUIGPShop::updateCAP() {
    if (mpCapNum != nullptr) {
        MtString str;
        if (mIsGetCAPSuccess) {
            str.format("%d", mCAPNum);
        } else {
            str.format("-");
        }
        setObjectMessage(mpCapNum, str.ptr(), 0u, false);
    }
}

__attribute__((weak)) void uGUIGPShop::updateScrollChargeListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIGPShop::updateScrollChargeListDisp")
    /* stub */
}

void uGUIGPShop::updateScrollChargeListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollChargeDispList* pdisp = static_cast<cScrollChargeDispList*>(pDispItem);
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    pdisp->mIndex = -1;
}

__attribute__((weak)) void uGUIGPShop::updateScrollUsedListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIGPShop::updateScrollUsedListDisp")
    /* stub */
}

void uGUIGPShop::updateScrollUsedListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollStatusDispBase* pbase = static_cast<cScrollStatusDispBase*>(pDispItem);
    s32 idx = pbase->mIndex;
    if (idx == -1) {
        return;
    }
    pbase->mIndex = -1;
    if (idx > 0) {
        cScrollStatusDispList* pdisp = static_cast<cScrollStatusDispList*>(pDispItem);
        setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    } else {
        cScrollTicketDispList* pdisp = static_cast<cScrollTicketDispList*>(pDispItem);
        if (pdisp->mpInst != nullptr) {
            pdisp->mpInst->cGUIInstance::setVisible(false);
        }
    }
}

__attribute__((weak)) void uGUIGPShop::updateScrollNoUseListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIGPShop::updateScrollNoUseListDisp")
    /* stub */
}

void uGUIGPShop::updateScrollNoUseListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollStatusDispList* pdisp = static_cast<cScrollStatusDispList*>(pDispItem);
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    pdisp->mIndex = -1;
}

__attribute__((weak)) void uGUIGPShop::updateScrollHistoryListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIGPShop::updateScrollHistoryListDisp")
    /* stub */
}

void uGUIGPShop::updateScrollHistoryListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollHistoryDispList* pdisp = static_cast<cScrollHistoryDispList*>(pDispItem);
    if (pdisp->mInst.pInst == nullptr) {
        return;
    }
    pdisp->mInst.pInst->setVisible(false);
    pdisp->mIndex = -1;
}

__attribute__((weak)) void uGUIGPShop::updateScrollShopListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIGPShop::updateScrollShopListDisp")
    /* stub */
}

void uGUIGPShop::updateScrollShopListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollShopDispList* pdisp = static_cast<cScrollShopDispList*>(pDispItem);
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    pdisp->mIndex = -1;
}

void uGUIGPShop::setType(u32 Type) {
    mType = Type;
    switch (Type) {
        case 0:
        {
            setPlayingFlow(getFlow(4u), true);
            cGUIObjMessage* t0 = mpTitleEng;
            cGUIObjMessage* t1 = mpTitleJp;
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u);
            setWindowTitle(t0, t1, t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
            play(0.0f);
            break;
        }
        case 1:
        {
            setPlayingFlow(getFlow(12u), true);
            cGUIObjMessage* t0 = mpTitleEng;
            cGUIObjMessage* t1 = mpTitleJp;
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u);
            setWindowTitle(t0, t1, t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
            play(0.0f);
            break;
        }
        case 2:
        {
            setPlayingFlow(getFlow(6u), true);
            cGUIObjMessage* t3 = mpTitleEng;
            cGUIObjMessage* t4 = mpTitleJp;
            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
            setWindowTitle(t3, t4, t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
            play(0.0f);
            break;
        }
        case 3:
        {
            setPlayingFlow(getFlow(9u), true);
            cGUIObjMessage* t3 = mpTitleEng;
            cGUIObjMessage* t4 = mpTitleJp;
            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
            setWindowTitle(t3, t4, t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
            play(0.0f);
            break;
        }
        case 4:
        {
            setPlayingFlow(getFlow(8u), true);
            cGUIObjMessage* t3 = mpTitleEng;
            cGUIObjMessage* t4 = mpTitleJp;
            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
            setWindowTitle(t3, t4, t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
            play(0.0f);
            break;
        }
        default:
        {
            play(0.0f);
            break;
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
}

__attribute__((weak)) void uGUIGPShop::startType() {
    DDON_STUB("uGUIGPShop::startType")
    /* stub */
}

void uGUIGPShop::setKeyStatus(u32 Mode) {
    mMode = Mode;
    switch (mType) {
        case 0:
        {
            mShopControl.setFocus(0u, true);
            mShopControl.setFocus(4u, true);
            mShopControl.setFocus(5u, false);
            if (Mode != 0) {
                mShopControl.disablePadControl(0u);
                mShopControl.enablePadControl(4u);
            } else {
                mShopControl.enablePadControl(0u);
                mShopControl.disablePadControl(4u);
            }
            break;
        }
        case 1:
        {
            mShopControl.setFocus(0u, true);
            mShopControl.setFocus(5u, true);
            mShopControl.setFocus(4u, false);
            if (Mode != 0) {
                mShopControl.disablePadControl(0u);
                mShopControl.enablePadControl(5u);
            } else {
                mShopControl.enablePadControl(0u);
                mShopControl.disablePadControl(5u);
            }
            break;
        }
        case 2:
        {
            mStatusControl.setFocus(0u, true);
            mStatusControl.setFocus(3u, true);
            mStatusControl.setFocus(4u, false);
            mStatusControl.setFocus(5u, false);
            if (Mode != 0) {
                mStatusControl.disablePadControl(0u);
                mStatusControl.enablePadControl(3u);
            } else {
                mStatusControl.enablePadControl(0u);
                mStatusControl.disablePadControl(3u);
            }
            break;
        }
        case 3:
        {
            mStatusControl.setFocus(0u, true);
            mStatusControl.setFocus(3u, false);
            mStatusControl.setFocus(4u, true);
            mStatusControl.setFocus(5u, false);
            if (Mode != 0) {
                mStatusControl.disablePadControl(0u);
                mStatusControl.enablePadControl(4u);
            } else {
                mStatusControl.enablePadControl(0u);
                mStatusControl.disablePadControl(4u);
            }
            break;
        }
        case 4:
        {
            mStatusControl.setFocus(0u, true);
            mStatusControl.setFocus(3u, false);
            mStatusControl.setFocus(4u, false);
            mStatusControl.setFocus(5u, true);
            if (Mode != 0) {
                mStatusControl.disablePadControl(0u);
                mStatusControl.enablePadControl(5u);
            } else {
                mStatusControl.enablePadControl(0u);
                mStatusControl.disablePadControl(5u);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIGPShop::setDetail(bool IsDisp) {
    if (!IsDisp || !isEnableDetailDisp()) {
        setInstanceVisibleTree(mShopDetail.pNull, false);
        return;
    }
    if (updateDetail()) {
        setInstanceVisibleTree(mShopDetail.pNull, true);
    }
}

__attribute__((weak)) bool uGUIGPShop::updateDetail() {
    DDON_STUB("uGUIGPShop::updateDetail")
    return {};
}

void uGUIGPShop::setButtonSequenceCore(cGUIInstAnimation* pButton, bool IsOperate, bool IsFocus, bool Enable) {
    if (pButton == nullptr) {
        return;
    }
    if (mType == 2) {
        if (IsFocus) {
            if (IsOperate) {
                if (Enable) {
                    pButton->setSequenceId(4u);
                } else {
                    pButton->setSequenceId(0xF425Cu);
                }
            } else {
                if (Enable) {
                    pButton->setSequenceId(1u);
                } else {
                    pButton->setSequenceId(7u);
                }
            }
        } else {
            pButton->setSequenceId(7u);
        }
    } else {
        if (IsOperate) {
            if (IsFocus) {
                if (Enable) {
                    pButton->setSequenceId(4u);
                } else {
                    pButton->setSequenceId(0xF425Cu);
                }
            } else {
                if (Enable) {
                    pButton->setSequenceId(6u);
                } else {
                    pButton->setSequenceId(7u);
                }
            }
        } else {
            if (Enable) {
                pButton->setSequenceId(1u);
            } else {
                pButton->setSequenceId(7u);
            }
        }
    }
}

void uGUIGPShop::setBuyItemDialog() {
    if (mpGPConfirm != nullptr) {
        mpGPConfirm->exitGUI();
    }
    mpGPConfirm = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return;
    }
    switch (pitem->m_unCategory) {
    case 1:
    case 2:
        checkBuyCallBack();
        break;
    case 8:
    case 9:
        checkBuyCallBack();
        break;
    case 3:
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::checkBuyPawnRequestServer);
            mServerCommandStatusRsv = 232;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::checkBuyCallBackPawn);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::checkBuyPawnRequestServer);
            mServerCommandStatus = 232;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::checkBuyCallBackPawn);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
        break;
    case 7:
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::checkBuyVoiceRequestServer);
            mServerCommandStatusRsv = 233;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::checkBuyCallBackPawnVoice);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::checkBuyVoiceRequestServer);
            mServerCommandStatus = 233;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::checkBuyCallBackPawnVoice);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
        break;
    }
}

void uGUIGPShop::setBuyGSDialog() {
    if (mpGPConfirm != nullptr) {
        mpGPConfirm->mEndType = 0;
        mpGPConfirm->end();
        mpGPConfirm = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
        if (plist != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
            if ((mpGPConfirm = new (16u) uGUIGPConfirm) != nullptr) {
                s32 index = mShopControl.getCurrentPos(7u);
                mpGPConfirm->setGoldStoneInfo(static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[index])->m_unGP, static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[index])->m_unCAP);
                mpGPConfirm->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mpGPConfirm->mPointerPrioRange = 1;
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGPConfirm), getUnitGroup());
            }
        }
    } else {
        mpGPConfirm = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
        if (plist != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
            if ((mpGPConfirm = new (16u) uGUIGPConfirm) != nullptr) {
                s32 index = mShopControl.getCurrentPos(7u);
                mpGPConfirm->setGoldStoneInfo(static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[index])->m_unGP, static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[index])->m_unCAP);
                mpGPConfirm->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mpGPConfirm->mPointerPrioRange = 1;
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGPConfirm), getUnitGroup());
            }
        }
    }
}

void uGUIGPShop::setUseItemDialog() {
    if (mpDialog != nullptr) {
        mpDialog->mEndType = 0;
        mpDialog->end();
        mpDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
        if (ppacket != nullptr) {
            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
            if ((mpDialog = t0) != nullptr) {
                t0->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                t0->mPointerPrioRange = 1;
                s32 t1 = mStatusControl.getCurrentPos(4u);
                t0->setMsgAnalyzeWorkText(0u, static_cast<CDataGPCourseAvailable*>(ppacket->m_Items.mpArray[static_cast<unsigned int>(t1)])->m_wstrName.ptr(), -1);
                uGUISystemMsg* t2 = mpDialog;
                t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 33u), -1);
                mpDialog->setSE(nGUIExt::TRG_DECIDE, 182u, static_cast<rSoundRequest*>(nullptr));
                mpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                uGUISystemMsg* t3 = mpDialog;
                t3->mMode = 2;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t4 = mpDialog;
                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpDialog->setDefaultChoicePos(1, -1);
                mpDialog->setCancelChoicePos(1, -1);
                sUnit* t5 = sUnit::getInstance();
                t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
            }
        }
    } else {
        mpDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
        if (ppacket != nullptr) {
            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
            if ((mpDialog = t0) != nullptr) {
                t0->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                t0->mPointerPrioRange = 1;
                s32 t1 = mStatusControl.getCurrentPos(4u);
                t0->setMsgAnalyzeWorkText(0u, static_cast<CDataGPCourseAvailable*>(ppacket->m_Items.mpArray[static_cast<unsigned int>(t1)])->m_wstrName.ptr(), -1);
                uGUISystemMsg* t2 = mpDialog;
                t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 33u), -1);
                mpDialog->setSE(nGUIExt::TRG_DECIDE, 182u, static_cast<rSoundRequest*>(nullptr));
                mpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                uGUISystemMsg* t3 = mpDialog;
                t3->mMode = 2;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t4 = mpDialog;
                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpDialog->setDefaultChoicePos(1, -1);
                mpDialog->setCancelChoicePos(1, -1);
                sUnit* t5 = sUnit::getInstance();
                t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
            }
        }
    }
}

__attribute__((weak)) bool uGUIGPShop::moveDialogShop() {
    DDON_STUB("uGUIGPShop::moveDialogShop")
    return {};
}

void uGUIGPShop::buyCallBack() {
    clearAllShopMenuRequest();
    if (isRequestServerMove()) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::lineupRequestServer);
        mServerCommandStatusRsv = 223;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::lineupCallBackForBuy);
        mpServerFailedFuncRsv = static_cast<ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::lineupRequestServer);
        mServerCommandStatus = 223;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::lineupCallBackForBuy);
        mpServerFailedFunc = static_cast<ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

__attribute__((weak)) void uGUIGPShop::lineupCallBackForBuy() {
    DDON_STUB("uGUIGPShop::lineupCallBackForBuy")
    /* stub */
}

bool uGUIGPShop::moveDialogGS() {
    if (mpGPConfirm != nullptr) {
        if (mpGPConfirm->mResult == RESULT_EXIT) {
            if (mpGPConfirm->isPushOK()) {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::buyGoldStoneRequestServer);
                    mServerCommandStatusRsv = 209;
                    mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::buyGSCallBack);
                    mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                } else {
                    mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::buyGoldStoneRequestServer);
                    mServerCommandStatus = 209;
                    mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::buyGSCallBack);
                    mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                    mServerRno = 0;
                    mServerResult = 0;
                }
            }
            mpGPConfirm->mEndType = 0;
            mpGPConfirm->end();
            mpGPConfirm = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            mIsBrowserExec = false;
            mGuide.setVisible(true);
        }
        return true;
    } else {
        return false;
    }
}

void uGUIGPShop::buyGSCallBack() {
    nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getChangeCAPToGPPacket();
    if (ppacket != nullptr) {
        mCAPNum = ppacket->CAP();
        updateCAP();
    }
    mChargeScrollbar.setupAllItem();
    nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
    if (plist != nullptr) {
        MtString str;
        str.format("%d", plist->m_List[mShopControl.getCurrentPos(7)]->m_unGP);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 416), 0, str, nullptr, 0, 0, true);
        sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 416), 20, nullptr, true, str.ptr(), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 240);
    }
}

bool uGUIGPShop::moveDialogUse() {
    if (mpDialog != nullptr) {
        if (mpDialog->mResult == RESULT_EXIT) {
            if (mpDialog->getChoicePos(-1) == 0) {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::useRequestServer);
                    mServerCommandStatusRsv = 218;
                    mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::useCallBack);
                    mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                } else {
                    mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::useRequestServer);
                    mServerCommandStatus = 218;
                    mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::useCallBack);
                    mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                    mServerRno = 0;
                    mServerResult = 0;
                }
            }
            if (mpDialog != nullptr) {
                mpDialog->mEndType = 0;
                mpDialog->end();
            }
            mpDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            mIsBrowserExec = false;
            mGuide.setVisible(true);
        }
        return true;
    } else {
        return false;
    }
}

void uGUIGPShop::useCallBack() {
    nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
    if (ppacket == nullptr) {
        return;
    }
    sGUI* t0 = sGUI::getInstance();
    MT_CTSTR t1 = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 41u);
    s32 t2 = mStatusControl.getCurrentPos(4u);
    static_cast<sGUIExt*>(t0)->requestAnnounce(t1, 0u, static_cast<CDataGPCourseAvailable*>(ppacket->m_Items.mpArray[static_cast<unsigned int>(t2)])->m_wstrName.ptr(), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    mIsUsedRequest = false;
    mIsNoUseRequest = false;
    startType();
}

__attribute__((weak)) void uGUIGPShop::useCallBack2() {
    DDON_STUB("uGUIGPShop::useCallBack2")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::useCallBack3() {
    DDON_STUB("uGUIGPShop::useCallBack3")
    /* stub */
}

bool uGUIGPShop::initRequestServer() {
    return sItemManager::getInstance()->reqGetGP() != 2;
}

bool uGUIGPShop::capRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCAP();
}

bool uGUIGPShop::menuRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopMenuList();
}

bool uGUIGPShop::urlRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCAPChargeURL();
}

bool uGUIGPShop::goldstoneRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changeCAPToGP();
}

bool uGUIGPShop::lineupRequestServer() {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    s32 t1 = mShopControl.getCurrentPos(2u);
    nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES* t2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopMenuListPacket();
    if (static_cast<unsigned int>(t1) < t2->m_Items.mLength) {
        return t0->getGPShopLineup(static_cast<CDataGPShopDisplayType*>(t2->m_Items.getBuffer()[t1])->m_unID);
    } else {
        return t0->getGPShopLineup(0u);
    }
}

bool uGUIGPShop::usedRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPValidList();
}

bool uGUIGPShop::cogidRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCogId();
}

bool uGUIGPShop::legendpawnRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFreeRentalPawnList();
}

bool uGUIGPShop::nouseRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPAvailableList();
}

bool uGUIGPShop::historyRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPBuyHistory();
}

bool uGUIGPShop::buyGoldStoneRequestServer() {
    nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
    if (plist != nullptr) {
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        return t0->changeCAPToGP(static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[mShopControl.getCurrentPos(7u)])->m_unID);
    } else {
        return false;
    }
}

bool uGUIGPShop::buyRequestServer() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->reqGPShopBuyItem(pitem->m_unID);
}

bool uGUIGPShop::useRequestServer() {
    nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
    if (ppacket != nullptr) {
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        return t0->getGPUseAvailableItem(static_cast<CDataGPCourseAvailable*>(ppacket->m_Items.mpArray[static_cast<unsigned int>(mStatusControl.getCurrentPos(4u))])->m_unID);
    } else {
        return false;
    }
}

bool uGUIGPShop::use2RequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPUseAvailableItem(mBuyId);
}

bool uGUIGPShop::manageGPDialog() {
    uGUIGPShopDialog* v0_1 = mpGPDialog;
    if (v0_1 != nullptr) {
        if (v0_1->mResult != RESULT_EXIT) {
            return true;
        } else {
            uGUIGPShopDialog* v1_4;
            if (!v0_1->isSelectedGSBuy()) {
                v1_4 = v0_1;
            } else {
                setInputEvent(69u);
                v1_4 = mpGPDialog;
            }
            if (v1_4 != nullptr) {
                v1_4->mEndType = 0;
                v1_4->end();
            }
            mpGPDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            mIsBrowserExec = false;
            mGuide.setVisible(true);
        }
    }
    return false;
}

void uGUIGPShop::updateShopMenuPointer() {
    if (mIsWindowActive) {
        cGUIInstAnimation* t0 = mShopMenuCursor.mpInstance;
        if (t0 == nullptr || (*reinterpret_cast<u32*>(reinterpret_cast<char*>(t0) + 0x58) & 1u) == 0u) {
            MtVector2 vec;
            f32 t1;
            s32 t2 = mShopControl.getCurrentPos(0u);
            if (t2 == 0) {
                t1 = -15.0f;
            } else if (t2 == 2) {
                t1 = -10.0f;
            } else {
                return;
            }
            MtVector2 t3 = mShopMenuCursor.getPointerPos();
            f32 t6 = 0.0f + t3.x;
            f32 t7 = t1 + t3.y;
            f32 t8 = t6 + mPos.x;
            f32 t9 = t7 + mPos.y;
            vec.x = t8;
            vec.y = t9;
            u32 t4 = mBasePointerPrio - mPointerPrioRange;
            sGUI* t5 = sGUI::getInstance();
            static_cast<sGUIExt*>(t5)->setPointerPosReq(static_cast<uGUIBase*>(this), vec, t4, static_cast<sGUIExt*>(t5)->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
        }
    }
}

void uGUIGPShop::updateStatusMenuPointer() {
    if (mIsWindowActive) {
        cGUIInstAnimation* t0 = mStatusMenuCursor.mpInstance;
        if (t0 == nullptr || (*reinterpret_cast<u32*>(reinterpret_cast<char*>(t0) + 0x58) & 1u) == 0u) {
            if (mStatusControl.getCurrentPos(0u) == 1) {
                MtVector2 vec;
                MtVector2 t3 = mStatusMenuCursor.getPointerPos();
                f32 t6 = 0.0f + t3.x;
                f32 t7 = t3.y + -10.0f;
                f32 t8 = t6 + mPos.x;
                f32 t9 = t7 + mPos.y;
                vec.x = t8;
                vec.y = t9;
                u32 t4 = mBasePointerPrio - mPointerPrioRange;
                sGUI* t5 = sGUI::getInstance();
                static_cast<sGUIExt*>(t5)->setPointerPosReq(static_cast<uGUIBase*>(this), vec, t4, static_cast<sGUIExt*>(t5)->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
            }
        }
    }
}

void uGUIGPShop::setPointerPos(cGUIObject* pObj, const MtVector2& Ofs) {
    MtVector3 pos;
    pos.x = mPos.x + Ofs.x;
    pos.y = mPos.y + Ofs.y;
    pos.z = mPos.z;
    if (pObj != nullptr) {
        MtVector2 t1 = getObjectScreenPos(pObj, pos);
        u32 t2 = mBasePointerPrio - mPointerPrioRange;
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(
            static_cast<uGUIBase*>(this),
            t1,
            t2,
            static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(mPrioIssueIdx),
            nullptr);
    } else {
        MtVector2 t3;
        t3.x = pos.x;
        t3.y = pos.y;
        u32 t4 = mBasePointerPrio - mPointerPrioRange;
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(
            static_cast<uGUIBase*>(this),
            t3,
            t4,
            static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(mPrioIssueIdx),
            nullptr);
    }
}

__attribute__((weak)) void uGUIGPShop::initDetail(uGUIGPShop::_ItemDetail& Detail, u32 NullInstId, u32 InfoInstId, u32 FrameInstId, u32 IconId) {
    DDON_STUB("uGUIGPShop::initDetail")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::setDetailExplain(uGUIGPShop::_ItemDetail& Detail, MT_CTSTR pExplain) {
    DDON_STUB("uGUIGPShop::setDetailExplain")
    /* stub */
}

MT_CTSTR uGUIGPShop::getCategoryName(u32 CategoryId) {
    switch (CategoryId - 1u) {
        case 0:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 71u);
        }
        case 1:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 72u);
        }
        case 2:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 74u);
        }
        case 6:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 38u);
        }
        case 7:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 83u);
        }
        case 8:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 84u);
        }
        default:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 73u);
        }
    }
}

__attribute__((weak)) void uGUIGPShop::manageExecBrowser() {
    DDON_STUB("uGUIGPShop::manageExecBrowser")
    /* stub */
}

void uGUIGPShop::changeShopMenu() {
    s32 t0 = mShopControl.getCurrentPos(0u);
    if (t0 == 1) {
        mType = 0;
        setPlayingFlow(getFlow(4u), true);
        cGUIObjMessage* t1 = mpTitleEng;
        cGUIObjMessage* t2 = mpTitleJp;
        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u);
        setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
        play(0.0f);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
        startType();
    } else {
        if (t0 == 0) {
            mType = 1;
            setPlayingFlow(getFlow(12u), true);
            cGUIObjMessage* t1 = mpTitleEng;
            cGUIObjMessage* t2 = mpTitleJp;
            MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u);
            setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
            play(0.0f);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
            startType();
        } else {
            mGuide.clearGuide();
            mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
            mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_Y, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
            mReqBrowserType = 1;
        }
    }
}

void uGUIGPShop::changeStatusList() {
    if (mStatusControl.getCurrentPos(0u) == 0) {
        s32 t0 = mStatusControl.getCurrentPos(1u);
        if (t0 != 2) {
            if (t0 == 1) {
                mType = 3;
                setPlayingFlow(getFlow(9u), true);
                cGUIObjMessage* t1 = mpTitleEng;
                cGUIObjMessage* t2 = mpTitleJp;
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
                setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
                play(0.0f);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
                startType();
                mReqBrowserType = 1;
                mHoldBrowserType = 0;
                mIsCAPChargeBrowserExec = false;
            } else {
                if (t0 == 0) {
                    mType = 2;
                    setPlayingFlow(getFlow(6u), true);
                    cGUIObjMessage* t1 = mpTitleEng;
                    cGUIObjMessage* t2 = mpTitleJp;
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
                    setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
                    play(0.0f);
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
                    startType();
                    mReqBrowserType = 1;
                    mHoldBrowserType = 0;
                    mIsCAPChargeBrowserExec = false;
                } else {
                    mReqBrowserType = 1;
                    mHoldBrowserType = 0;
                    mIsCAPChargeBrowserExec = false;
                }
            }
        } else {
            mType = 4;
            setPlayingFlow(getFlow(8u), true);
            cGUIObjMessage* t1 = mpTitleEng;
            cGUIObjMessage* t2 = mpTitleJp;
            MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
            setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
            play(0.0f);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
            startType();
            mReqBrowserType = 1;
            mHoldBrowserType = 0;
            mIsCAPChargeBrowserExec = false;
        }
    } else {
        mReqBrowserType = 1;
        mHoldBrowserType = 0;
        mIsCAPChargeBrowserExec = false;
    }
}

void uGUIGPShop::shiftShopList() {
    setKeyStatus(1u);
    updateShopCursor(true);
    updateShopButton(true);
    cGUIInstAnimation* t0 = mShopMenuList[mShopControl.getCurrentPos(2u)].pInst;
    if (mShopMenuCursor.mpInstance != nullptr) {
        mShopMenuCursor.mpInstance->setVisible(false);
    }
    if (mStatusMenuCursor.mpInstance != nullptr) {
        mStatusMenuCursor.mpInstance->setVisible(false);
    }
    if (t0 != nullptr) {
        t0->setSequenceId(5u);
    }
    mIsBrowserLowPriority = true;
}

void uGUIGPShop::shiftHistoryList() {
    // Approximate from the ELF
    cGUIInstAnimation* t0 = mStatusMenuList[2].pInst;
    if (mShopMenuCursor.mpInstance != nullptr) {
        mShopMenuCursor.mpInstance->setVisible(false);
    }
    if (mStatusMenuCursor.mpInstance != nullptr) {
        mStatusMenuCursor.mpInstance->setVisible(false);
    }
    if (t0 != nullptr) {
        t0->setSequenceId(5u);
    }
    setKeyStatus(1u);
    s32* v0_3 = &mHistoryList[0].mIndex;
    for (unsigned int i0_10 = 0; i0_10 <= 16u; v0_3 += 32, i0_10 = i0_10 + 1u) {
        s32 t1 = *v0_3;
        if (t1 == mStatusControl.getCurrentPos(5u)) {
            if (mHistoryList[i0_10].mInst.pInst != nullptr) {
                mHistoryScrollbar.setFocusCursor(true);
            }
            return;
        }
    }
}

__attribute__((weak)) void uGUIGPShop::setItemURL(MtString& Str) {
    DDON_STUB("uGUIGPShop::setItemURL")
    /* stub */
}

bool uGUIGPShop::checkBuyPawnRequestServer() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->getGPShopCanBuyPawn(pitem->m_unLineupID);
}

bool uGUIGPShop::checkBuyVoiceRequestServer() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->getGPShopCanBuyPawnVoice(pitem->m_unLineupID);
}

__attribute__((weak)) void uGUIGPShop::checkBuyCallBack() {
    DDON_STUB("uGUIGPShop::checkBuyCallBack")
    /* stub */
}

void uGUIGPShop::checkBuyCallBackPawn() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGPShopCanBuyPawn()) {
        checkBuyCallBack();
    } else {
        setAlreadyBuyDialog();
    }
}

void uGUIGPShop::checkBuyCallBackPawnVoice() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGPShopCanBuyPawnVoice()) {
        checkBuyCallBack();
    } else {
        setAlreadyBuyDialog();
    }
}

__attribute__((weak)) void uGUIGPShop::setAlreadyBuyDialog() {
    DDON_STUB("uGUIGPShop::setAlreadyBuyDialog")
    /* stub */
}

void uGUIGPShop::funcErrorGetCAPCallBack(nError::ERROR_CODE Error) {
    mIsGetCAPSuccess = false;
    mCAPNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGetCAP();
    updateCAP();
    mChargeScrollbar.setupAllItem();
    updateChargeCursor(false);
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
        mServerCommandStatusRsv = 222;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
        mServerCommandStatus = 222;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::funcErrorGetCAPCallBackAfterBrowser(nError::ERROR_CODE Error) {
    mIsGetCAPSuccess = false;
}

MtObject* uGUIGPShop::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop;
}

const MtDTI& uGUIGPShop::cScrollShopDispList::getDTI() const {
    return uGUIGPShop::cScrollShopDispList::DTI;
}

MtObject* uGUIGPShop::cScrollShopDispList::MyDTI::newInstance() const {
    return new (16u) cScrollShopDispList;
}

const MtDTI& uGUIGPShop::cScrollChargeDispList::getDTI() const {
    return uGUIGPShop::cScrollChargeDispList::DTI;
}

MtObject* uGUIGPShop::cScrollChargeDispList::MyDTI::newInstance() const {
    return new (16u) cScrollChargeDispList;
}

const MtDTI& uGUIGPShop::cScrollTicketDispList::getDTI() const {
    return uGUIGPShop::cScrollTicketDispList::DTI;
}

MtObject* uGUIGPShop::cScrollTicketDispList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollTicketDispList;
}

MtObject* uGUIGPShop::cScrollStatusDispBase::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uGUIGPShop::cScrollStatusDispList::getDTI() const {
    return uGUIGPShop::cScrollStatusDispList::DTI;
}

MtObject* uGUIGPShop::cScrollStatusDispList::MyDTI::newInstance() const {
    return new (16u) cScrollStatusDispList;
}

const MtDTI& uGUIGPShop::cScrollHistoryDispList::getDTI() const {
    return uGUIGPShop::cScrollHistoryDispList::DTI;
}

MtObject* uGUIGPShop::cScrollHistoryDispList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollHistoryDispList;
}

const MtDTI& uGUIGPShop::cScrollCOGDispList::getDTI() const {
    return uGUIGPShop::cScrollCOGDispList::DTI;
}

MtObject* uGUIGPShop::cScrollCOGDispList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollCOGDispList;
}

const MtDTI& uGUIGPShop::cScrollShopItemList::getDTI() const {
    return uGUIGPShop::cScrollShopItemList::DTI;
}

MtObject* uGUIGPShop::cScrollShopItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollShopItemList;
}

const MtDTI& uGUIGPShop::cScrollChargeItemList::getDTI() const {
    return uGUIGPShop::cScrollChargeItemList::DTI;
}

MtObject* uGUIGPShop::cScrollChargeItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollChargeItemList;
}

const MtDTI& uGUIGPShop::cScrollTicketItemList::getDTI() const {
    return uGUIGPShop::cScrollTicketItemList::DTI;
}

MtObject* uGUIGPShop::cScrollTicketItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollTicketItemList;
}

const MtDTI& uGUIGPShop::cScrollStatusItemList::getDTI() const {
    return uGUIGPShop::cScrollStatusItemList::DTI;
}

void uGUIGPShop::cScrollStatusItemList::addMouseTouchList(cControl* pCtrl, s32 Pos) {
    if (pCtrl == nullptr) {
        return;
    }
    if (mpItem == nullptr) {
        return;
    }
    pCtrl->addMouseTouchListLight(mpItem->mpInstMouseCollision, mpItem->mpObjMouseCollision, Pos, 0);
    pCtrl->addMouseTouchListLight(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpItem) + 216)), reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpItem) + 224)), Pos, 1);
}

MtObject* uGUIGPShop::cScrollStatusItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollStatusItemList;
}

const MtDTI& uGUIGPShop::cScrollHistoryItemList::getDTI() const {
    return uGUIGPShop::cScrollHistoryItemList::DTI;
}

MtObject* uGUIGPShop::cScrollHistoryItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollHistoryItemList;
}

const MtDTI& uGUIGPShop::cScrollCOGItemList::getDTI() const {
    return uGUIGPShop::cScrollCOGItemList::DTI;
}

MtObject* uGUIGPShop::cScrollCOGItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollCOGItemList;
}

inline uGUIGPShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::MyDTI uGUIGPShop::DTI("uGUIGPShop", &::uGUIBase::DTI, 26368ul, 0u, 0u);

inline uGUIGPShop::cScrollShopItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollShopItemList::MyDTI uGUIGPShop::cScrollShopItemList::DTI("uGUIGPShop::cScrollShopItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollShopDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollShopDispList::MyDTI uGUIGPShop::cScrollShopDispList::DTI("uGUIGPShop::cScrollShopDispList", &::uGUIBase::cScrollListItemBase::DTI, 216ul, 0u, 0u);

inline uGUIGPShop::cScrollChargeItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollChargeItemList::MyDTI uGUIGPShop::cScrollChargeItemList::DTI("uGUIGPShop::cScrollChargeItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollChargeDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollChargeDispList::MyDTI uGUIGPShop::cScrollChargeDispList::DTI("uGUIGPShop::cScrollChargeDispList", &::uGUIBase::cScrollListItemBase::DTI, 216ul, 0u, 0u);

inline uGUIGPShop::cScrollStatusDispBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollStatusDispBase::MyDTI uGUIGPShop::cScrollStatusDispBase::DTI("uGUIGPShop::cScrollStatusDispBase", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 1u);

inline uGUIGPShop::cScrollTicketItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollTicketItemList::MyDTI uGUIGPShop::cScrollTicketItemList::DTI("uGUIGPShop::cScrollTicketItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollTicketDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollTicketDispList::MyDTI uGUIGPShop::cScrollTicketDispList::DTI("uGUIGPShop::cScrollTicketDispList", &::uGUIGPShop::cScrollStatusDispBase::DTI, 120ul, 0u, 0u);

inline uGUIGPShop::cScrollStatusItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollStatusItemList::MyDTI uGUIGPShop::cScrollStatusItemList::DTI("uGUIGPShop::cScrollStatusItemList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIGPShop::cScrollStatusDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollStatusDispList::MyDTI uGUIGPShop::cScrollStatusDispList::DTI("uGUIGPShop::cScrollStatusDispList", &::uGUIGPShop::cScrollStatusDispBase::DTI, 232ul, 0u, 0u);

inline uGUIGPShop::cScrollHistoryItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollHistoryItemList::MyDTI uGUIGPShop::cScrollHistoryItemList::DTI("uGUIGPShop::cScrollHistoryItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollHistoryDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollHistoryDispList::MyDTI uGUIGPShop::cScrollHistoryDispList::DTI("uGUIGPShop::cScrollHistoryDispList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

inline uGUIGPShop::cScrollCOGItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollCOGItemList::MyDTI uGUIGPShop::cScrollCOGItemList::DTI("uGUIGPShop::cScrollCOGItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollCOGDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollCOGDispList::MyDTI uGUIGPShop::cScrollCOGDispList::DTI("uGUIGPShop::cScrollCOGDispList", &::uGUIBase::cScrollListItemBase::DTI, 520ul, 0u, 0u);

