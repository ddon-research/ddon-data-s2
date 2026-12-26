// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGPConfirm.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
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
#include "sBrowser.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIGPConfirm::getDTI() const {
    return uGUIGPConfirm::DTI;
}

void* uGUIGPConfirm::operator new(size_t sz, u32 align) {
    return uGUIGPConfirm::getAllocator()->memAlloc(sz, align, uGUIGPConfirm::DTI.getID());
}

void uGUIGPConfirm::setItemInfo(MT_CTSTR pCategoryName, MT_CTSTR pItemName, u32 Price, u32 IconId, u32 LineupId) {
    setMsgAnalyzerWork(0u, pCategoryName);
    setMsgAnalyzerWork(1u, pItemName);
    setMsgAnalyzerWork(2u, static_cast<s32>(Price));
    mPrice = Price;
    mIconId = IconId;
    mLineupId = LineupId;
    mType = 0;
}

void uGUIGPConfirm::setGoldStoneInfo(u32 GoldStoneNum, u32 Price) {
    setMsgAnalyzerWork(0u, static_cast<s32>(GoldStoneNum));
    setMsgAnalyzerWork(1u, static_cast<s32>(Price));
    mPrice = GoldStoneNum;
    mIconId = 0;
    mType = 1;
}

uGUIGPConfirm::~uGUIGPConfirm() {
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

void uGUIGPConfirm::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

MtUI* uGUIGPConfirm::createUI(MtProperty& prop) {
    return this->uGUI::createUI(prop);
}

bool uGUIGPConfirm::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CONFIRM_GUI"), 129u, 1441199666l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GPCONFIRM_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIGPConfirm::updatePtr() {
}

void uGUIGPConfirm::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    initConfirm();
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 9u);
}

void uGUIGPConfirm::kill() {
    this->uGUIBase::kill();
    if (mIsUsingBrowser) {
        mIsUsingBrowser = false;
        if (mpOrgTex != nullptr) {
            mBrowserArea.replaceTex(mpOrgTex, false);
            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            if (mBrowserArea.mpObjTex != nullptr) {
                mBrowserArea.mpObjTex->setVisible(false);
            }
            if (mpGUIRes != nullptr) {
                mpGUIRes->release();
                mpGUIRes = nullptr;
            }
            if (mpGMDRes != nullptr) {
                mpGMDRes->release();
                mpGMDRes = nullptr;
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            if (mBrowserArea.mpObjTex != nullptr) {
                mBrowserArea.mpObjTex->setVisible(false);
            }
            if (mpGUIRes != nullptr) {
                mpGUIRes->release();
                mpGUIRes = nullptr;
            }
            if (mpGMDRes != nullptr) {
                mpGMDRes->release();
                mpGMDRes = nullptr;
            }
        }
    } else {
        if (mBrowserArea.mpObjTex != nullptr) {
            mBrowserArea.mpObjTex->setVisible(false);
        }
        if (mpGUIRes != nullptr) {
            mpGUIRes->release();
            mpGUIRes = nullptr;
        }
        if (mpGMDRes != nullptr) {
            mpGMDRes->release();
            mpGMDRes = nullptr;
        }
    }
}

void uGUIGPConfirm::adjustScale() {
    uGUIBase::adjustScale();
    if (mpBrowserArea != nullptr) {
        f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
        MtVector2 pos = getObjectScreenPos(mpBrowserArea, MtVector3(mBrowserOfs.x * scale, mBrowserOfs.y * scale, mBrowserOfs.z * scale));
        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserDispPos(static_cast<s32>(pos.x), static_cast<s32>(pos.y));
    }
}

void uGUIGPConfirm::moveInput() {
    mClose.execute();
    if (mpCtrl == nullptr) {
        return;
    }
    mpCtrl->execute();
}

void uGUIGPConfirm::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            if (mIsUsingBrowser) {
                mIsUsingBrowser = false;
                if (mpOrgTex != nullptr) {
                    mBrowserArea.replaceTex(mpOrgTex, false);
                    static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                    if ((t0 & 18439u) == 18434) {
                        callbackChangeVisibleTrueToFalse();
                        end();
                        if (mIsPushOK) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                        }
                    } else {
                        end();
                        if (mIsPushOK) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                        }
                    }
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                    if ((t0 & 18439u) == 18434) {
                        callbackChangeVisibleTrueToFalse();
                        end();
                        if (mIsPushOK) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                        }
                    } else {
                        end();
                        if (mIsPushOK) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                        }
                    }
                }
            } else {
                end();
                if (mIsPushOK) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                }
            }
            break;
        }
        case 1:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(true);
            break;
        }
        case 2:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            break;
        }
        case 3:
        {
            if (mpCtrl != nullptr) {
                if (mpCtrl->getCurrentPos() == 1) {
                    mButtonOK.uGUIBase::cReferenceUIButton::setFocus(mCursorX == 0);
                    mButtonNG.uGUIBase::cReferenceUIButton::setFocus(mCursorX == 1);
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                } else {
                    if (mpCtrl->getCurrentPos() == 0) {
                        mButtonOK.uGUIBase::cReferenceUIButton::setFocus(false);
                        mButtonNG.uGUIBase::cReferenceUIButton::setFocus(false);
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                    }
                }
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            }
            break;
        }
        case 4:
        {
            if (mpCtrl != nullptr) {
                if (mpCtrl->getCurrentPos() == 1) {
                    mButtonOK.uGUIBase::cReferenceUIButton::setFocus(mCursorX == 0);
                    mButtonNG.uGUIBase::cReferenceUIButton::setFocus(mCursorX == 1);
                    if (mIsUsingBrowser) {
                        mIsUsingBrowser = false;
                        if (mpOrgTex != nullptr) {
                            mBrowserArea.replaceTex(mpOrgTex, false);
                            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                            if ((t0 & 18439u) == 18434) {
                                callbackChangeVisibleTrueToFalse();
                                end();
                                if (mIsPushOK) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                } else {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                }
                            } else {
                                end();
                                if (mIsPushOK) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                } else {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                }
                            }
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                            if ((t0 & 18439u) == 18434) {
                                callbackChangeVisibleTrueToFalse();
                                end();
                                if (mIsPushOK) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                } else {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                }
                            } else {
                                end();
                                if (mIsPushOK) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                } else {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                }
                            }
                        }
                    } else {
                        end();
                        if (mIsPushOK) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                        }
                    }
                } else {
                    if (mpCtrl->getCurrentPos() == 0) {
                        mButtonOK.uGUIBase::cReferenceUIButton::setFocus(false);
                        mButtonNG.uGUIBase::cReferenceUIButton::setFocus(false);
                        if (mIsUsingBrowser) {
                            mIsUsingBrowser = false;
                            if (mpOrgTex != nullptr) {
                                mBrowserArea.replaceTex(mpOrgTex, false);
                                static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                                if ((t0 & 18439u) == 18434) {
                                    callbackChangeVisibleTrueToFalse();
                                    end();
                                    if (mIsPushOK) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                    } else {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                    }
                                } else {
                                    end();
                                    if (mIsPushOK) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                    } else {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                    }
                                }
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                                if ((t0 & 18439u) == 18434) {
                                    callbackChangeVisibleTrueToFalse();
                                    end();
                                    if (mIsPushOK) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                    } else {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                    }
                                } else {
                                    end();
                                    if (mIsPushOK) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                    } else {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                    }
                                }
                            }
                        } else {
                            end();
                            if (mIsPushOK) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                            }
                        }
                    } else {
                        if (mIsUsingBrowser) {
                            mIsUsingBrowser = false;
                            if (mpOrgTex != nullptr) {
                                mBrowserArea.replaceTex(mpOrgTex, false);
                                static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                                if ((t0 & 18439u) == 18434) {
                                    callbackChangeVisibleTrueToFalse();
                                    end();
                                    if (mIsPushOK) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                    } else {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                    }
                                } else {
                                    end();
                                    if (mIsPushOK) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                    } else {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                    }
                                }
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                                if ((t0 & 18439u) == 18434) {
                                    callbackChangeVisibleTrueToFalse();
                                    end();
                                    if (mIsPushOK) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                    } else {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                    }
                                } else {
                                    end();
                                    if (mIsPushOK) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                    } else {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                                    }
                                }
                            }
                        } else {
                            end();
                            if (mIsPushOK) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                            }
                        }
                    }
                }
            } else {
                if (mIsUsingBrowser) {
                    mIsUsingBrowser = false;
                    if (mpOrgTex != nullptr) {
                        mBrowserArea.replaceTex(mpOrgTex, false);
                        static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                        if ((t0 & 18439u) == 18434) {
                            callbackChangeVisibleTrueToFalse();
                            end();
                            if (mIsPushOK) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                            }
                        } else {
                            end();
                            if (mIsPushOK) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                            }
                        }
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
                        if ((t0 & 18439u) == 18434) {
                            callbackChangeVisibleTrueToFalse();
                            end();
                            if (mIsPushOK) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                            }
                        } else {
                            end();
                            if (mIsPushOK) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                            }
                        }
                    }
                } else {
                    end();
                    if (mIsPushOK) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                    }
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void uGUIGPConfirm::updateWait1st() {
    DDON_STUB("uGUIGPConfirm::updateWait1st")
    /* stub */
}

void uGUIGPConfirm::updateWait() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    mBrowserArea.update(getDeltaTime());
    sBrowser::getInstance()->mIsCursorDraw = !static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse();
    if (mpCtrl != nullptr) {
        if (mpCtrl->mCurrentPos == 0) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
            } else {
                updateBrowserPointer();
            }
        }
    }
    (&mButtonOK)->update();
    (&mButtonNG)->update();
}

__attribute__((weak)) void uGUIGPConfirm::initConfirm() {
    DDON_STUB("uGUIGPConfirm::initConfirm")
    /* stub */
}

u32 uGUIGPConfirm::evCtrlCancel(cControl::Message* pMsg) {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
        setInputEvent(68u);
    } else {
        mIsPushOK = false;
        setInputEvent(66u);
    }
    return 1;
}

u32 uGUIGPConfirm::evCtrlDecide(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
            if (mpCtrl->getCurrentPos() == 1) {
                mIsPushOK = mCursorX == 0;
                setInputEvent(66u);
                return 1;
            } else {
                if (mpCtrl->getCurrentPos() == 0) {
                    setInputEvent(67u);
                    return 1;
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIGPConfirm::evCtrlCursorUD(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
            mpCtrl->setCurrentPos(0, false);
        } else {
            setInputEvent(69u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPConfirm::evCtrlCursorLR(cControl::Message* pMsg) {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
        if (mpCtrl != nullptr) {
            if (mpCtrl->mCurrentPos != 0) {
                mCursorX = static_cast<s32>(mCursorX == 0);
                setInputEvent(69u);
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUIGPConfirm::evCtrlMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (mpCtrl != nullptr) {
            if (pMsg->mouse_hit_id != 0) {
                mIsPushOK = pMsg->click_vol == 0;
                setInputEvent(70u);
            } else {
                if (!static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
                    mpCtrl->setCurrentPos(0, false);
                    setInputEvent(67u);
                }
            }
            return 1;
        }
    }
    return 0;
}

void uGUIGPConfirm::updateBrowserPointer() {
    if (mpBrowserArea == nullptr) {
        return;
    }
    f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
    MtVector2 pos = getObjectScreenPos(mpBrowserArea, mBrowserOfs * scale);
    pos.y += 20.0f;
    setPointerPosReq(pos);
}

inline uGUIGPConfirm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPConfirm::MyDTI uGUIGPConfirm::DTI("uGUIGPConfirm", &::uGUIBase::DTI, 3408ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIGPConfirm::MyDTI::newInstance() const {
    DDON_STUB("uGUIGPConfirm::MyDTI::newInstance")
    return nullptr;
}

