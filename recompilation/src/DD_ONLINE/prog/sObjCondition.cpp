// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sObjCondition.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cNetGameServer.h"
#include "cOcdPriority.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "nNetMsgData.h"
#include "rAdjustParam.h"
#include "rOcdIrAdj.h"
#include "rOcdParam.h"
#include "rOcdPriority.h"
#include "sArchiveManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sWorkRate.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sObjCondition::getDTI() const {
    return sObjCondition::DTI;
}

void* sObjCondition::operator new(size_t sz, u32 align) {
    return sObjCondition::getAllocator()->memAlloc(sz, align, sObjCondition::DTI.getID());
}

sObjCondition::sObjCondition() {
    sObjCondition::mpInstance = this;
    mCntCheatOcdAlter_Gold = 0;
    mSendInterval = 0.0f;
    mCntCheatOcdAlter_PL = 0;
    mCntCheatOcdAlter_EM = 0;
    mpOcdIrAdjPLRes = nullptr;
    mpOcdIrAdjRes = nullptr;
    mpOcdStatusCommonRes.elems[3] = nullptr;
    mpOcdStatusCommonRes.elems[2] = nullptr;
    mpOcdStatusCommonRes.elems[1] = nullptr;
    mpOcdStatusCommonRes.elems[0] = nullptr;
    mpPriOrityTable = nullptr;
    mpSystemParamRes = nullptr;
}

sObjCondition::~sObjCondition() {
    sObjCondition::mpInstance = nullptr;
    if (mpPriOrityTable != nullptr) {
        mpPriOrityTable->release();
        mpPriOrityTable = nullptr;
    }
    if (mpOcdIrAdjRes != nullptr) {
        mpOcdIrAdjRes->release();
        mpOcdIrAdjRes = nullptr;
    }
    if (mpOcdIrAdjPLRes != nullptr) {
        mpOcdIrAdjPLRes->release();
        mpOcdIrAdjPLRes = nullptr;
    }
    if (mpOcdStatusCommonRes.elems[0] != nullptr) {
        mpOcdStatusCommonRes.elems[0]->cResource::release();
        mpOcdStatusCommonRes.elems[0] = nullptr;
    }
    if (mpOcdStatusCommonRes.elems[1] != nullptr) {
        mpOcdStatusCommonRes.elems[1]->cResource::release();
        mpOcdStatusCommonRes.elems[1] = nullptr;
    }
    if (mpOcdStatusCommonRes.elems[2] != nullptr) {
        mpOcdStatusCommonRes.elems[2]->cResource::release();
        mpOcdStatusCommonRes.elems[2] = nullptr;
    }
    if (mpOcdStatusCommonRes.elems[3] != nullptr) {
        mpOcdStatusCommonRes.elems[3]->cResource::release();
        mpOcdStatusCommonRes.elems[3] = nullptr;
    }
}

__attribute__((weak)) void sObjCondition::reset() {
}

void sObjCondition::move() {
    cheatCheck();
}

void sObjCondition::createProperty(MtPropertyList& s) {
    // Approximate from the ELF
    this->cSystem::createProperty(s);
    if (mpPriOrityTable != nullptr) {
        u32 v0_10 = mpPriOrityTable->getDataNum();
        if (v0_10 != 0) {
            for (unsigned int i0_3 = 0;;) {
                cOcdPriorityParam* t0 = mpPriOrityTable->getData(i0_3);
                if (t0 != nullptr) {
                    t0->createProperty(s);
                }
                if (v0_10 != (i0_3 + 1u)) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

bool sObjCondition::checkAnnihilation(u32 OcdUID, u32 otherOcdUID) const {
    // Approximate from the ELF
    bool v3_0;
    if (mpPriOrityTable == nullptr) {
        v3_0 = false;
    } else {
        u32 v0_10 = mpPriOrityTable->getDataNum();
        if (v0_10 == 0) {
            v3_0 = false;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cOcdPriorityParam* t0 = mpPriOrityTable->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mOcdUID == OcdUID) {
                        v3_0 = t0->isAnnihilateOcd(otherOcdUID);
                        return v3_0;
                    }
                }
                if ((i0_3 + 1u) < v0_10) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = false;
        }
    }
    return v3_0;
}

const cOcdPriorityParam* sObjCondition::getPriorityData(u32 OcdUID) const {
    // Approximate from the ELF
    cOcdPriorityParam* v2_0;
    if (mpPriOrityTable == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 dataNum = mpPriOrityTable->getDataNum();
        if (dataNum == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cOcdPriorityParam* t0 = mpPriOrityTable->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mOcdUID == OcdUID) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < dataNum) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

u32 sObjCondition::getOcdUID(u32 index) {
    if (index > 26u) {
        if ((index - 27u) <= 30u) {
            return ((index - 27u) | 4096u) + 1u;
        } else {
            if ((index - 58u) <= 4u) {
                return ((index - 58u) | 8192u) + 1u;
            } else {
                if ((index - 63u) <= 8u) {
                    return ((index - 63u) | 12288u) + 1u;
                } else {
                    if ((index - 72u) <= 2u) {
                        return ((index - 72u) | 16384u) + 1u;
                    } else {
                        return 0;
                    }
                }
            }
        }
    } else {
        return index + 1u;
    }
}

__attribute__((weak)) nDDOGame::ELEMENT_TYPE sObjCondition::convertOcdToElement(u32 OcdUID) const {
    DDON_STUB("sObjCondition::convertOcdToElement")
    return {};
}

__attribute__((weak)) u32 sObjCondition::convertElementToOcd(nDDOGame::ELEMENT_TYPE type) const {
    DDON_STUB("sObjCondition::convertElementToOcd")
    return {};
}

void sObjCondition::createResource() {
    // Approximate from the ELF
    rOcdPriorityParam* pRes = static_cast<rOcdPriorityParam*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_OCD_PRIORITY", 1u, false));
    if (pRes != nullptr) {
        if (mpPriOrityTable != pRes) {
            if (mpPriOrityTable != nullptr) {
                mpPriOrityTable->release();
                mpPriOrityTable = nullptr;
            }
            mpPriOrityTable = pRes;
            pRes->addRef();
        }
        pRes->release();
    }
    rOcdStatusParamRes* pOcdResEm = static_cast<rOcdStatusParamRes*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_OCDCOMMONPARAM_OSP", 1u, false));
    if (pOcdResEm != nullptr) {
        if (mpOcdStatusCommonRes.elems[0] != pOcdResEm) {
            if (mpOcdStatusCommonRes.elems[0] != nullptr) {
                mpOcdStatusCommonRes.elems[0]->cResource::release();
                mpOcdStatusCommonRes.elems[0] = nullptr;
            }
            mpOcdStatusCommonRes.elems[0] = pOcdResEm;
            pOcdResEm->addRef();
        }
        pOcdResEm->release();
    }
    rOcdStatusParamRes* pOcdResBigEm = static_cast<rOcdStatusParamRes*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_OCDCOMMONPARAM_BIG_OSP", 1u, false));
    if (pOcdResBigEm != nullptr) {
        if (mpOcdStatusCommonRes.elems[1] != pOcdResBigEm) {
            if (mpOcdStatusCommonRes.elems[1] != nullptr) {
                mpOcdStatusCommonRes.elems[1]->cResource::release();
                mpOcdStatusCommonRes.elems[1] = nullptr;
            }
            mpOcdStatusCommonRes.elems[1] = pOcdResBigEm;
            pOcdResBigEm->addRef();
        }
        pOcdResBigEm->release();
    }
    rOcdStatusParamRes* pOcdResHmEm = static_cast<rOcdStatusParamRes*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_STATUS_COMMON_OSP", 1u, false));
    if (pOcdResHmEm != nullptr) {
        if (mpOcdStatusCommonRes.elems[2] != pOcdResHmEm) {
            if (mpOcdStatusCommonRes.elems[2] != nullptr) {
                mpOcdStatusCommonRes.elems[2]->cResource::release();
                mpOcdStatusCommonRes.elems[2] = nullptr;
            }
            mpOcdStatusCommonRes.elems[2] = pOcdResHmEm;
            pOcdResHmEm->addRef();
        }
        pOcdResHmEm->release();
    }
    rOcdStatusParamRes* pOcdResPL = static_cast<rOcdStatusParamRes*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_STATUS_COMMON_OSP", 1u, false));
    if (pOcdResPL != nullptr) {
        if (mpOcdStatusCommonRes.elems[3] != pOcdResPL) {
            if (mpOcdStatusCommonRes.elems[3] != nullptr) {
                mpOcdStatusCommonRes.elems[3]->cResource::release();
                mpOcdStatusCommonRes.elems[3] = nullptr;
            }
            mpOcdStatusCommonRes.elems[3] = pOcdResPL;
            pOcdResPL->addRef();
        }
        pOcdResPL->release();
    }
    rOcdIrAdj* pOcdIrRes = static_cast<rOcdIrAdj*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_OCDIRADJ_IR_ADJ", 1u, false));
    if (pOcdIrRes != nullptr) {
        if (mpOcdIrAdjRes != pOcdIrRes) {
            if (mpOcdIrAdjRes != nullptr) {
                mpOcdIrAdjRes->release();
                mpOcdIrAdjRes = nullptr;
            }
            mpOcdIrAdjRes = pOcdIrRes;
            pOcdIrRes->addRef();
        }
        pOcdIrRes->release();
    }
    rOcdIrAdjPL* pOcdIrPLRes = static_cast<rOcdIrAdjPL*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_OCDIRADJ_IR_ADJ_PL", 1u, false));
    if (pOcdIrPLRes == nullptr) {
        return;
    }
    if (pOcdIrPLRes != mpOcdIrAdjPLRes) {
        if (mpOcdIrAdjPLRes != nullptr) {
            mpOcdIrAdjPLRes->release();
            mpOcdIrAdjPLRes = nullptr;
        }
        mpOcdIrAdjPLRes = pOcdIrPLRes;
        pOcdIrPLRes->addRef();
    }
    pOcdIrPLRes->release();
}

void sObjCondition::releaseResource() {
    if (mpPriOrityTable != nullptr) {
        mpPriOrityTable->release();
        mpPriOrityTable = nullptr;
    }
    if (mpSystemParamRes == nullptr) {
        return;
    }
    mpSystemParamRes->release();
    mpSystemParamRes = nullptr;
}

__attribute__((weak)) void sObjCondition::cheatCheck() {
    // Approximate from the ELF
    f32 t0 = sWorkRate::getInstance()->calc(3u);
    mSendInterval = mSendInterval + t0;
    if (450.0f > mSendInterval) {
    } else {
        if (mCntCheatOcdAlter_PL != 0) {
            mCntCheatOcdAlter_PL = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(11));
        }
        if (mCntCheatOcdAlter_EM != 0) {
            mCntCheatOcdAlter_EM = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(12));
        }
        if (mCntCheatOcdAlter_Gold != 0) {
            mCntCheatOcdAlter_Gold = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(13));
        }
        mSendInterval = 0.0f;
    }
}

void sObjCondition::composeOcdActiveMsg(nObjCondition::stOcdActiveMsg& dstMsg, const nObjCondition::stOcdActiveInfo& srcInfo) {
    nNetMsgData::composeOcdActiveMsg(dstMsg, srcInfo);
}

void sObjCondition::decomposeOcdActiveMsg(nObjCondition::stOcdActiveInfo& dstInfo, const nObjCondition::stOcdActiveMsg& srcMsg) {
    nNetMsgData::decomposeOcdActiveMsg(dstInfo, srcMsg);
}

__attribute__((weak)) rOcdStatusParamRes* sObjCondition::getOcdStatusCommonRes(sObjCondition::OCD_COMMON_PATAM_TYPE type) const {
    DDON_STUB("sObjCondition::getOcdStatusCommonRes")
    return nullptr;
}

__attribute__((weak)) const cOcdIrAdj* sObjCondition::getOcdIrAdjData(u32 Lv) const {
    DDON_STUB("sObjCondition::getOcdIrAdjData")
    return nullptr;
}

__attribute__((weak)) const cOcdIrAdjPL* sObjCondition::getOcdIrAdjPLData(u32 itemLank) const {
    DDON_STUB("sObjCondition::getOcdIrAdjPLData")
    return nullptr;
}

inline sObjCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sObjCondition::MyDTI sObjCondition::DTI("sObjCondition", &::cSystem::DTI, 104ul, 0u, 0u);

sObjCondition* sObjCondition::mpInstance;

__attribute__((weak)) MtObject* sObjCondition::MyDTI::newInstance() const {
    DDON_STUB("sObjCondition::MyDTI::newInstance")
    return nullptr;
}

