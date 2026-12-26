// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIShopTitle.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIShopTitle::getDTI() const {
    return uGUIShopTitle::DTI;
}

void* uGUIShopTitle::operator new(size_t sz, u32 align) {
    return uGUIShopTitle::getAllocator()->memAlloc(sz, align, uGUIShopTitle::DTI.getID());
}

uGUIShopTitle::uGUIShopTitle() : uGUIBase(0u, false), mpInstAnimMoney(static_cast<cGUIInstAnimation*>(nullptr)), mpInstAnimBase(static_cast<cGUIInstAnimation*>(nullptr)), mpGUIRes(static_cast<rGUI*>(nullptr)) {
    mTitleText.mStr[0] = 0;
    mTitleText.mLength = 0;
    mpObjTexIcon = nullptr;
    mpObjMsgPointValue = nullptr;
    mpObjMsgPoint = nullptr;
    mpObjMsgCtValue = nullptr;
    mpObjMsgGpValue = nullptr;
    mpObjMsgMoneyValue = nullptr;
    mpObjMsgMoney = nullptr;
    mpObjMsgTitleSub = nullptr;
    mpObjMsgTitle = nullptr;
    mpObjNullPawnpoint = nullptr;
    mpObjNullGacha = nullptr;
    mpObjNullMoney = nullptr;
    mType = sGUIExt::SHOPTITLE_TYPE::GOLD;
    mPointVal = 0xFFFFFFFFFFFFFFFFul;
    mValTicket = 0xFFFFFFFFFFFFFFFFul;
    mVal = 0xFFFFFFFFFFFFFFFFul;
    mChargesAttr = 0;
    mBaseF = mBaseF | 16u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIShopTitle"), 0u, false);
}

uGUIShopTitle::~uGUIShopTitle() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIShopTitle::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIShopTitle::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TITLE00_GUI"), 129u, 1468481156l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIShopTitle::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(10u), true);
    setPlay(false);
    mpObjMsgTitle = static_cast<cGUIObjMessage*>(getObjectFromId(6u, 4u));
    mpObjMsgTitleSub = static_cast<cGUIObjMessage*>(getObjectFromId(6u, 25u));
    mpInstAnimBase = static_cast<cGUIInstAnimation*>(getInstance(20u, false));
    cGUIInstance* t0 = getInstance(16u, false);
    mpInstAnimMoney = static_cast<cGUIInstAnimation*>(t0);
    mpObjNullMoney = static_cast<cGUIObjNull*>(getObjectFromId(t0, 13u));
    mpObjNullGacha = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 25u));
    mpObjNullPawnpoint = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 32u));
    mpObjMsgMoney = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 18u));
    mpObjMsgMoneyValue = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 17u));
    mpObjMsgGpValue = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 28u));
    mpObjMsgCtValue = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 31u));
    mpObjTexIcon = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 15u));
    mpObjMsgPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 34u));
    mpObjMsgPointValue = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpInstAnimMoney), 33u));
    mChargesInfo.setup(static_cast<uGUIBase*>(this), getInstance(22u, false), mChargesAttr);
    mChargesInfo.mSizeWFix = mChargesInfo.mDefaultSize;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIShopTitle::updateInit);
}

void uGUIShopTitle::kill() {
    this->uGUIBase::kill();
}

__attribute__((weak)) void uGUIShopTitle::updateMoney() {
    DDON_STUB("uGUIShopTitle::updateMoney")
    /* stub */
}

void uGUIShopTitle::changeMoneyType() {
    if (static_cast<unsigned int>(mType) <= 7) {
        if (((206u >> (mType & 31)) & 1u) == 0) {
            if (mType != sGUIExt::SHOPTITLE_TYPE::GP_CT) {
                if (mType == sGUIExt::SHOPTITLE_TYPE::RIM_SP) {
                    if (mpInstAnimBase != nullptr) {
                        mpInstAnimBase->setVisible(true);
                        if (mpInstAnimBase != nullptr) {
                            mpInstAnimBase->setCurrentFrame(2.0f, true);
                        }
                    }
                    if (mpObjNullMoney != nullptr) {
                        mpObjNullMoney->setVisible(true);
                    }
                    if (mpObjNullGacha != nullptr) {
                        mpObjNullGacha->setVisible(false);
                    }
                    if (mpObjNullPawnpoint != nullptr) {
                        mpObjNullPawnpoint->setVisible(true);
                    }
                } else {
                    if (mpInstAnimBase != nullptr) {
                        mpInstAnimBase->setVisible(false);
                    }
                    if (mpObjNullMoney != nullptr) {
                        mpObjNullMoney->setVisible(false);
                    }
                    if (mpObjNullGacha != nullptr) {
                        mpObjNullGacha->setVisible(false);
                    }
                    if (mpObjNullPawnpoint != nullptr) {
                        mpObjNullPawnpoint->setVisible(false);
                    }
                }
            } else {
                if (mpInstAnimBase != nullptr) {
                    mpInstAnimBase->setVisible(true);
                    if (mpInstAnimBase != nullptr) {
                        mpInstAnimBase->setCurrentFrame(1.0f, true);
                    }
                }
                if (mpObjNullMoney != nullptr) {
                    mpObjNullMoney->setVisible(false);
                }
                if (mpObjNullGacha != nullptr) {
                    mpObjNullGacha->setVisible(true);
                }
                if (mpObjNullPawnpoint != nullptr) {
                    mpObjNullPawnpoint->setVisible(false);
                }
            }
        } else {
            if (mpInstAnimBase != nullptr) {
                mpInstAnimBase->setVisible(true);
                if (mpInstAnimBase != nullptr) {
                    mpInstAnimBase->setCurrentFrame(0.0f, true);
                }
            }
            if (mpObjNullMoney != nullptr) {
                mpObjNullMoney->setVisible(true);
            }
            if (mpObjNullGacha != nullptr) {
                mpObjNullGacha->setVisible(false);
            }
            if (mpObjNullPawnpoint != nullptr) {
                mpObjNullPawnpoint->setVisible(false);
            }
        }
    } else {
        if (mpInstAnimBase != nullptr) {
            mpInstAnimBase->setVisible(false);
        }
        if (mpObjNullMoney != nullptr) {
            mpObjNullMoney->setVisible(false);
        }
        if (mpObjNullGacha != nullptr) {
            mpObjNullGacha->setVisible(false);
        }
        if (mpObjNullPawnpoint != nullptr) {
            mpObjNullPawnpoint->setVisible(false);
        }
    }
}

void uGUIShopTitle::updateInit() {
    if (mTitleText.mLength == 0) {
        return;
    }
    setPlay(false);
    setPlay(true);
    changeMoneyType();
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgTitle), &mTitleText.mStr[0], 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgTitleSub), &mTitleTextSub.mStr[0], 0u, false);
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 181u);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIShopTitle::updateWait);
    updateMoney();
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstAnimMoney), mType != sGUIExt::SHOPTITLE_TYPE::NODISP);
}

void uGUIShopTitle::updateWait() {
    updateMoney();
    mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
}

inline uGUIShopTitle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShopTitle::MyDTI uGUIShopTitle::DTI("uGUIShopTitle", &::uGUIBase::DTI, 2896ul, 0u, 0u);

MtObject* uGUIShopTitle::MyDTI::newInstance() const {
    return new (16u) uGUIShopTitle;
}

