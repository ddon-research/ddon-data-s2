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

const MtDTI& cOcdMsgCtrl2::getDTI() const {
    return cOcdMsgCtrl2::DTI;
}

cOcdMsgCtrl2::cOcdMsgCtrl2() {
    mpOcdCtrl = nullptr;
    mpModel = nullptr;
    memset(&mCurrentData, 0, sizeof(mCurrentData));
    mIsReceiveMsg = false;
    mInitFlag = false;
    mIsRecoverEnd = false;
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

void cOcdMsgCtrl2::setOwner(cpOcdCtrl* pOwner, uDDOModel* pModel) {
    mpOcdCtrl = pOwner;
    mpModel = pModel;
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

__attribute__((weak)) void cOcdMsgCtrl2::updateMsgData() {
    DDON_STUB("cOcdMsgCtrl2::updateMsgData")
    /* stub */
}

void cOcdMsgCtrl2::notifyEndRecover() {
    mIsRecoverEnd = true;
}

__attribute__((weak)) void cOcdMsgCtrl2::receiveOcdMsgData() {
    DDON_STUB("cOcdMsgCtrl2::receiveOcdMsgData")
    /* stub */
}

void cOcdMsgCtrl2::callBackReceiveActiveLv(u32 OcdUID, u32 currentLv, u32 receiveLv, bool initFlag, bool isAction) {
    // Approximate from the ELF
    if (currentLv != receiveLv) {
        u32 v0_3;
        if (currentLv >= receiveLv) {
            goto region_179b68;
        } else {
            if (currentLv == 0) {
                mpOcdCtrl->callbackReceiveActive(OcdUID, initFlag, isAction);
                if (((receiveLv - currentLv) - 1u) == 0) {
                    goto region_179b68;
                } else {
                    v0_3 = (receiveLv - currentLv) - 1u;
                }
            } else {
                if ((receiveLv - currentLv) == 0) {
                    goto region_179b68;
                } else {
                    v0_3 = receiveLv - currentLv;
                }
            }
        }
        for (;;) {
            mpOcdCtrl->callMulti(OcdUID, mInitFlag);
            if ((v0_3 - 1u) != 0) {
                v0_3 += 0xFFFFFFFFu;
            } else {
                break;
            }
        }
        region_179b68:;
        if (receiveLv < currentLv) {
            mpOcdCtrl->callFinal(OcdUID);
            if (receiveLv != 0) {
                mpOcdCtrl->callInit(OcdUID, mInitFlag);
                if (receiveLv != 1) {
                    for (u32 v2_10 = receiveLv - 1u;;) {
                        mpOcdCtrl->callMulti(OcdUID, mInitFlag);
                        if ((v2_10 - 1u) != 0) {
                            v2_10 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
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

inline cOcdMsgCtrl2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdMsgCtrl2::MyDTI cOcdMsgCtrl2::DTI("cOcdMsgCtrl2", &::MtObject::DTI, 480ul, 0u, 0u);

MtObject* cOcdMsgCtrl2::MyDTI::newInstance() const {
    return new (16u) cOcdMsgCtrl2;
}

