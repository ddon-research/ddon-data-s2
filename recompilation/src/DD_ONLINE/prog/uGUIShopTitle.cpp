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

inline uGUIShopTitle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShopTitle::MyDTI uGUIShopTitle::DTI("uGUIShopTitle", &::uGUIBase::DTI, 2896ul, 0u, 0u);

MtObject* uGUIShopTitle::MyDTI::newInstance() const {
    return new (16u) uGUIShopTitle;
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

void uGUIShopTitle::kill() {
    this->uGUIBase::kill();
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

void uGUIShopTitle::updateWait() {
    updateMoney();
    mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
}

void uGUIShopTitle::updateMoney() {
    MtString str;
    switch (mType) {
    case sGUIExt::SHOPTITLE_TYPE::GOLD: {
        const u64 gold = sItemManager::getInstance()->getGold();
        if (mVal != gold) {
            cGUIUtility::makeNumberString(str, gold, false);
            setObjectMessage(mpObjMsgMoneyValue, str, 0, false);
            setObjectMessage(mpObjMsgMoney, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 10), 0, false);
            cGUIUtility::setCurrentFrame(mpInstAnimMoney, 0.0f, true);
            mVal = gold;
        }
        break;
    }
    case sGUIExt::SHOPTITLE_TYPE::RIM: {
        const u64 rim = sItemManager::getInstance()->getRim();
        if (mVal != rim) {
            cGUIUtility::makeNumberString(str, rim, false);
            setObjectMessage(mpObjMsgMoneyValue, str, 0, false);
            setObjectMessage(mpObjMsgMoney, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 11), 0, false);
            cGUIUtility::setCurrentFrame(mpInstAnimMoney, 1.0f, true);
            mVal = rim;
        }
        break;
    }
    case sGUIExt::SHOPTITLE_TYPE::DOGMAORB: {
        const u64 dogma = sItemManager::getInstance()->getDogma();
        if (mVal != dogma) {
            cGUIUtility::makeNumberString(str, dogma, false);
            setObjectMessage(mpObjMsgMoneyValue, str, 0, false);
            setObjectMessage(mpObjMsgMoney, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 12), 0, false);
            cGUIUtility::setCurrentFrame(mpInstAnimMoney, 2.0f, true);
            mVal = dogma;
        }
        break;
    }
    case sGUIExt::SHOPTITLE_TYPE::GP_CT: {
        const u64 gp = sItemManager::getInstance()->getGp();
        if (mVal != gp) {
            cGUIUtility::makeNumberString(str, gp, false);
            setObjectMessage(mpObjMsgGpValue, str, 0, false);
            mVal = gp;
        }
        const u64 ct = sItemManager::getInstance()->getTicket();
        if (mValTicket != ct) {
            cGUIUtility::makeNumberString(str, ct, false);
            setObjectMessage(mpObjMsgCtValue, str, 0, false);
            mValTicket = ct;
        }
        break;
    }
    case sGUIExt::SHOPTITLE_TYPE::RIM_SP: {
        const u64 rim = sItemManager::getInstance()->getRim();
        if (mVal != rim) {
            cGUIUtility::makeNumberString(str, rim, false);
            setObjectMessage(mpObjMsgMoneyValue, str, 0, false);
            setObjectMessage(mpObjMsgMoney, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 11), 0, false);
            cGUIUtility::setCurrentFrame(mpInstAnimMoney, 1.0f, true);
            mVal = rim;
        }
        const u64 sp = sItemManager::getInstance()->getSupportPt();
        if (mPointVal != sp) {
            cGUIUtility::makeNumberString(str, sp, false);
            setObjectMessage(mpObjMsgPointValue, str, 0, false);
            setObjectMessage(mpObjMsgPoint, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 102), 0, false);
            cGUIUtility::setCurrentFrame(mpInstAnimMoney, 1.0f, true);
            mPointVal = sp;
        }
        break;
    }
    case sGUIExt::SHOPTITLE_TYPE::PP: {
        const u64 pp = 1000;
        if (mVal != pp) {
            cGUIUtility::makeNumberString(str, pp, false);
            setObjectMessage(mpObjMsgMoneyValue, str, 0, false);
            setObjectMessage(mpObjMsgMoney, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118), 0, false);
            cGUIUtility::setCurrentFrame(mpInstAnimMoney, 4.0f, true);
            mVal = pp;
        }
        break;
    }
    case sGUIExt::SHOPTITLE_TYPE::CLAN_POINT: {
        const u32 cp = sGame::getInstance()->getClanPoint();
        if (mVal != cp) {
            cGUIUtility::makeNumberString(str, cp, false);
            setObjectMessage(mpObjMsgMoneyValue, str, 0, false);
            setObjectMessage(mpObjMsgMoney, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 19), 0, false);
            cGUIUtility::setCurrentFrame(mpInstAnimMoney, 3.0f, true);
            mVal = cp;
        }
        break;
    }
    default: {
        break;
    }
    }
}

const MtDTI& uGUIShopTitle::getDTI() const {
    return uGUIShopTitle::DTI;
}

