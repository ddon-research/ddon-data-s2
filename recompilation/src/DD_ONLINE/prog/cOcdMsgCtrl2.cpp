// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cOcdMsgCtrl2.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInterface.h"
#include "cOcdBase.h"
#include "cOcdInfo.h"
#include "../../XFramework/cUnit.h"
#include "cpOcdCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCondition.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cOcdMsgCtrl2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdMsgCtrl2::MyDTI cOcdMsgCtrl2::DTI("cOcdMsgCtrl2", &::MtObject::DTI, 480ul, 0u, 0u);

MtObject* cOcdMsgCtrl2::MyDTI::newInstance() const {
    return new (16u) cOcdMsgCtrl2;
}

cOcdMsgCtrl2::cOcdMsgCtrl2() {
    mpOcdCtrl = nullptr;
    mpModel = nullptr;
    memset(&mCurrentData, 0, sizeof(mCurrentData));
    mIsReceiveMsg = false;
    mInitFlag = false;
    mIsRecoverEnd = false;
}

void cOcdMsgCtrl2::setOwner(cpOcdCtrl* pOwner, uDDOModel* pModel) {
    mpOcdCtrl = pOwner;
    mpModel = pModel;
}

cOcdMsgCtrl2::~cOcdMsgCtrl2() {
}

void cOcdMsgCtrl2::createProperty(MtPropertyList& s) {
}

void cOcdMsgCtrl2::updatePtr() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cOcdMsgCtrl2::updateMsgData() {
    cContextInterface& context = mpModel->getContextInterface();
    for (u32 bank = 0; bank < nObjCondition::OCD_BANK_NUM; bank++) {
        const MtTypedArray<cOcdInfo>& ocdList = mpOcdCtrl->getOcdList(bank);
        for (u32 index = 0; index < ocdList.length(); index++) {
            if (ocdList[index] == nullptr || ocdList[index]->mpObjCondition == nullptr) {
                continue;
            }
            const cOcdInfo* pInfo = ocdList[index];
            const cOcdBase* pOcd = pInfo->mpObjCondition;
            u32 activeLv = 0;
            f32 activeTimer = 0.0f;
            if (pInfo->getOcdMode() == nObjCondition::OCD_MODE_ACTIVE) {
                const cOcdStatusParam* pParam = pInfo->mpObjCondition->getOcdStatusParam();
                if (pParam->isTimeRecover()) {
                    activeTimer = pParam->getActiveTime();
                }
                activeLv = 1;
                if (pOcd->mStatusParam.isMultiApply()) {
                    u32 mlutiNum = pOcd->mStatusParam.getMultiApplyNumMax() + 1;
                    activeLv = mlutiNum - pOcd->mStatusParam.getMultiApplyNum();
                }
            }
            u32 immuneNum = pOcd->mImmuneParam.getImmuneLv();
            nObjCondition::stOcdActiveData data;
            data.mActiveLv = activeLv;
            data.mImmuneLv = immuneNum;
            mCurrentData[bank][index].copy(data, true);
            context.setOcdActiveData(bank, index, data, false);
            context.setOcdActiveTimer(bank, index, activeTimer);
        }
    }
}

void cOcdMsgCtrl2::checkReceiveData() {
    if (mpOcdCtrl == nullptr) {
        return;
    }
    if (!isReceiveMsg()) {
        return;
    }
    receiveOcdMsgData();
    mIsReceiveMsg = false;
    mInitFlag = false;
}

void cOcdMsgCtrl2::receiveOcdMsgData() {
    if (mpModel == nullptr || mpOcdCtrl == nullptr) {
        return;
    }
    u32 initActionOcd = 0;
    if (!mInitFlag) {
        initActionOcd = checkResetActOcd();
    }
    cContextInterface& context = mpModel->getContextInterface();
    for (u32 bank = 0; bank < 7; bank++) {
        const MtTypedArray<cOcdInfo>& ocdList = mpOcdCtrl->getOcdList(bank);
        for (u32 index = 0; index < ocdList.length(); index++) {
            const nObjCondition::stOcdActiveData receiveData = context.getOcdActiveData(bank, index);
            u32 OcdUID = (bank << 12) + index + 1;
            bool isAction = initActionOcd == OcdUID;
            nObjCondition::stOcdActiveData& currentData = mCurrentData[bank][index];
            cOcdBase* pOcd = mpOcdCtrl->getObjCondition(OcdUID);
            if (pOcd != nullptr) {
                if (pOcd->getImmuneMode() == nObjCondition::OCD_IMMUNE_MODE_NORMAL) {
                    callBackReceiveActiveLv(OcdUID, currentData.mActiveLv, receiveData.mActiveLv, mInitFlag, isAction);
                    {
                        const u32 currentLv = currentData.mImmuneLv;
                        const u32 receiveLv = receiveData.mImmuneLv;
                        cOcdBase* pOcd = mpOcdCtrl->getObjCondition(OcdUID);
                        if (currentLv != receiveLv && pOcd != nullptr) {
                            if (pOcd->getImmuneMode() == nObjCondition::OCD_IMMUNE_MODE_NORMAL) {
                                pOcd->applyImmuneNormal(receiveLv);
                            } else if (pOcd->getImmuneMode() == nObjCondition::OCD_IMMUNE_MODE_BOOST) {
                                pOcd->applyImmuneBoost(receiveLv);
                            }
                        }
                    }
                } else {
                    {
                        const u32 currentLv = currentData.mImmuneLv;
                        const u32 receiveLv = receiveData.mImmuneLv;
                        cOcdBase* pOcd = mpOcdCtrl->getObjCondition(OcdUID);
                        if (currentLv != receiveLv && pOcd != nullptr) {
                            if (pOcd->getImmuneMode() == nObjCondition::OCD_IMMUNE_MODE_NORMAL) {
                                pOcd->applyImmuneNormal(receiveLv);
                            } else if (pOcd->getImmuneMode() == nObjCondition::OCD_IMMUNE_MODE_BOOST) {
                                pOcd->applyImmuneBoost(receiveLv);
                            }
                        }
                    }
                    callBackReceiveActiveLv(OcdUID, currentData.mActiveLv, receiveData.mActiveLv, mInitFlag, isAction);
                }
            }
            if (mpOcdCtrl->isOcdActive(OcdUID)) {
                cOcdStatusParam* pParam = mpOcdCtrl->getStatusParam(OcdUID);
                if (pParam != nullptr && pParam->isTimeRecover()) {
                    if (context.isOcdAllTimerReset() || context.isOcdTimerReset(OcdUID)) {
                        pParam->resetActiveTime();
                        context.setOcdActiveTimer(OcdUID, pParam->getActiveTimeMax());
                    } else {
                        f32 timer = context.getOcdActiveTimer(OcdUID);
                        pParam->setActiveTime(timer);
                    }
                }
            }
        }
    }
    context.resetOcdTimerReset();
    context.setOcdAllTimerResetFlag(false);
    if (!mInitFlag) {
        notifyEndRecover();
    }
}

u32 cOcdMsgCtrl2::checkResetActOcd() const {
    if (mInitFlag) {
        return 0;
    }
    if (mpModel == nullptr || mpOcdCtrl == nullptr) {
        return 0;
    }
    cOcdActiveReqArray activeArray;
    for (u32 bank = 0; bank < 7; bank++) {
        activeArray[bank].fill(false);
    }
    cContextInterface& context = mpModel->getContextInterface();
    for (u32 bank = 0; bank < 7; bank++) {
        const MtTypedArray<cOcdInfo>& ocdList = mpOcdCtrl->getOcdList(bank);
        for (u32 index = 0; index < ocdList.length(); index++) {
            const nObjCondition::stOcdActiveData receiveData = context.getOcdActiveData(bank, index);
            u32 currentLv = mCurrentData[bank][index].mActiveLv;
            u32 receiveLv = receiveData.mActiveLv;
            if (receiveLv > currentLv && currentLv == 0) {
                activeArray[bank][index] = true;
            }
        }
    }
    return mpOcdCtrl->checkResetActOcd(activeArray);
}

void cOcdMsgCtrl2::callBackReceiveActiveLv(u32 OcdUID, u32 currentLv, u32 receiveLv, bool initFlag, bool isAction) {
    if (currentLv == receiveLv) {
        return;
    }
    if (receiveLv > currentLv) {
        u32 applyNum = receiveLv - currentLv;
        if (currentLv == 0) {
            mpOcdCtrl->callbackReceiveActive(OcdUID, initFlag, isAction);
            applyNum--;
        }
        for (u32 i = 0; i < applyNum; i++) {
            mpOcdCtrl->callMulti(OcdUID, mInitFlag);
        }
    }
    if (receiveLv < currentLv) {
        mpOcdCtrl->callFinal(OcdUID);
        if (receiveLv != 0) {
            mpOcdCtrl->callInit(OcdUID, mInitFlag);
            u32 applyNum = receiveLv - 1;
            for (u32 i = 0; i < applyNum; i++) {
                mpOcdCtrl->callMulti(OcdUID, mInitFlag);
            }
        }
    }
}

void cOcdMsgCtrl2::notifyEndRecover() {
    mIsRecoverEnd = true;
}

const MtDTI& cOcdMsgCtrl2::getDTI() const {
    return cOcdMsgCtrl2::DTI;
}

