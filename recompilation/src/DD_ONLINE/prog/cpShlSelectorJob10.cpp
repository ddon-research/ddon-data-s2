// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpShlSelectorJob10.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextPlayerInfo.h"
#include "cpComponent.h"
#include "cpShlBase.h"
#include "cpShlSelector.h"
#include "cpjob10.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlComponentCtrl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cpShlSelectorJob10Cs08::MyDTI::newInstance() const {
    return new (16u) cpShlSelectorJob10Cs08;
}

void cpShlSelectorJob10Cs08::initSub() {
    cpShlSelector::initSub();
    
    cShlParamCompSelectorJob10Cs08* pParam = static_cast<cShlParamCompSelectorJob10Cs08*>(mpParam);
    for (u32 i = 0; i < pParam->mShlList.length(); i++) {
        cShlParamComponent* pCompParam = pParam->mShlList[i];
        cpShlBase* pComp = static_cast<cpShlBase*>(pCompParam->getComponentDTI().newInstance());
        pComp->setOwner(getOwner());
        pComp->setParam(pCompParam);
        pComp->initSub();
        static_cast<uShlComponentCtrl*>(getOwner())->mShlComponent.add(pComp);
    }
    
    uShlComponentCtrl* pShl = static_cast<uShlComponentCtrl*>(mpOwner->cast(uShlComponentCtrl::DTI));
    if (pShl != nullptr) {
        uDDOModel* pModel = pShl->getOwner();
        if (pModel != nullptr) {
            uHuman* pHuman = static_cast<uHuman*>(pModel->cast(uHuman::DTI));
            if (pHuman != nullptr) {
                if (pParam->mIsReqSe) {
                    switch (pHuman->mpJob10->getCs08ShlSizeCache()) {
                    case cpJob10::CS08_SHL_SIZE_1:
                    case cpJob10::CS08_SHL_SIZE_2:
                        pShl->requestSe(0x70, pHuman, pShl->getWorldPos());
                        break;
                    case cpJob10::CS08_SHL_SIZE_3:
                    case cpJob10::CS08_SHL_SIZE_4:
                        pShl->requestSe(0x71, pHuman, pShl->getWorldPos());
                        break;
                    case cpJob10::CS08_SHL_SIZE_5:
                    case cpJob10::CS08_SHL_SIZE_6:
                        pShl->requestSe(0x73, pHuman, pShl->getWorldPos());
                        break;
                    default:
                        break;
                    }
                }
    
                mIsChargeMax = pHuman->mpJob10->getCs08ChargeRateCache() == 1.0f;
            }
        }
    }
}

void cpShlSelectorJob10Cs08::kill() {
    uShlComponentCtrl* pShl = static_cast<uShlComponentCtrl*>(mpOwner->cast(uShlComponentCtrl::DTI));
    if (pShl != nullptr) {
        uDDOModel* pModel = pShl->getOwner();
        if (pModel != nullptr) {
            uHuman* pHuman = static_cast<uHuman*>(pModel->cast(uHuman::DTI));
            cShlParamCompSelectorJob10Cs08* pParam = static_cast<cShlParamCompSelectorJob10Cs08*>(mpParam);
            if (pHuman != nullptr && pParam->mIsReqSe) {
                pShl->requestSe(0x6f, pHuman, pShl->getWorldPos());
            }
        }
    }
}

void cpShlSelectorJob10Cs08::callbackReplaceHitInfo_Atk(cHitInfo* pHitInfo) {
    MtObject* v0_3 = mpOwner;
    const MtDTI& t0 = v0_3->getDTI();
    MT_CTSTR v0_1 = uShlComponentCtrl::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            if (v0_3 != nullptr) {
                uShlComponentCtrl* pShl = static_cast<uShlComponentCtrl*>(v0_3);
                if (static_cast<unsigned int>(static_cast<uShlBase*>(v0_3)->getShlId() - 79) <= 1) {
                    if (static_cast<uShlBase*>(v0_3)->getOwner() != nullptr) {
                        if (static_cast<uShlBase*>(v0_3)->getOwner()->mIsHuman) {
                            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(static_cast<uShlBase*>(v0_3)->getOwner()) + 13376)) != 0) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(static_cast<uShlBase*>(v0_3)->getOwner()) + 13376)) + 40)) == 10) {
                                    if (!mIsChargeMax) {
                                        static_cast<uShlBase*>(v0_3)->getOwner()->attackParamReplace(pHitInfo, 1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

u32 cpShlSelectorJob10Cs08::getSelectedIndex() const {
    MtObject* v0_3 = mpOwner;
    const MtDTI& t0 = v0_3->getDTI();
    MT_CTSTR v0_1 = uShlComponentCtrl::DTI.mName;
    const MtDTI* v0_0 = &t0;
    const MtDTI* v2_0;
    MT_CTSTR v2_1;
    uDDOModel* pModel;
    for (;;) {
        if (v0_1 == v0_0->mName) {
            if (v0_3 != nullptr) {
                uShlComponentCtrl* pShl = static_cast<uShlComponentCtrl*>(v0_3);
                pModel = static_cast<uShlBase*>(v0_3)->getOwner();
                if (pModel == nullptr) {
                    return 0;
                } else {
                    const MtDTI& t2 = pModel->getDTI();
                    v2_1 = uHuman::DTI.mName;
                    v2_0 = &t2;
                    break;
                }
            } else {
                return 0;
            }
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                return 0;
            }
        }
    }
    for (;;) {
        if (v2_1 == v2_0->mName) {
            uHuman* pHuman = static_cast<uHuman*>(pModel);
            if (pHuman->mpContextPlayerInfo != nullptr) {
                if (pHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                    return static_cast<u32>(pHuman->mpJob10->getCs08ShlSizeCache());
                }
            }
            return 0;
        } else {
            if (v2_0->mpParent != nullptr) {
                v2_0 = v2_0->mpParent;
            } else {
                break;
            }
        }
    }
    return 0;
}

MtObject* cShlParamCompSelectorJob10Cs08::MyDTI::newInstance() const {
    return new (16u) cShlParamCompSelectorJob10Cs08;
}

const MtDTI& cpShlSelectorJob10Cs08::getDTI() const {
    return cpShlSelectorJob10Cs08::DTI;
}

void cShlParamCompSelectorJob10Cs08::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mShlComponent", static_cast<MtObject*>(&mShlComponent), 0, 0);
    s << MtProperty(static_cast<MtObject*>(this), "mShlList", static_cast<MtObject*>(&mShlList), 0, 0);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReqSe", &mIsReqSe, 0, 0);
}

const MtDTI& cShlParamCompSelectorJob10Cs08::getDTI() const {
    return cShlParamCompSelectorJob10Cs08::DTI;
}

const MtDTI& cShlParamCompSelectorJob10Cs08::getComponentDTI() const {
    return cpShlSelectorJob10Cs08::DTI;
}

void cShlParamCompSelectorJob10Cs08::copy(const cShlParamComponent* pParamBase) {
    cShlParamCompSelector::copy(pParamBase);
    const cShlParamCompSelectorJob10Cs08* pParam = static_cast<const cShlParamCompSelectorJob10Cs08*>(pParamBase);
    mShlList.deleteAll(true);
    for (u32 i = 0; i < pParam->mShlList.length(); i++) {
        cShlParamComponent* pComp = pParam->mShlList[i];
        cShlParamComponent* pDest = static_cast<cShlParamComponent*>(pComp->getDTI().newInstance());
        pDest->copy(pComp);
        mShlList.add(pDest);
    }
    mIsReqSe = pParam->mIsReqSe;
}

inline cpShlSelectorJob10Cs08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlSelectorJob10Cs08::MyDTI cpShlSelectorJob10Cs08::DTI("cpShlSelectorJob10Cs08", &::cpShlSelector::DTI, 96ul, 0u, 0u);

inline cShlParamCompSelectorJob10Cs08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCompSelectorJob10Cs08::MyDTI cShlParamCompSelectorJob10Cs08::DTI("cShlParamCompSelectorJob10Cs08", &::cShlParamCompSelector::DTI, 80ul, 0u, 0u);

