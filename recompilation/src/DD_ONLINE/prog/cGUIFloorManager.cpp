// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cGUIFloorManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cAreaHit.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rGUIMapSetting.h"
#include "rStageMap.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uPlayer.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIFloorManager::getDTI() const {
    return cGUIFloorManager::DTI;
}

void* cGUIFloorManager::operator new(size_t sz, u32 align) {
    return cGUIFloorManager::getAllocator()->memAlloc(sz, align, cGUIFloorManager::DTI.getID());
}

cGUIFloorManager::cGUIFloorManager() {
    mParamArray.mAutoDelete = true;
    mPartsIndex = 0;
    mFloorId = 1024;
    mHitPartsIdx = 0xFFFFFFFF;
    mHitIdx = 0xFFFFFFFF;
    mHitGroupNo = -1;
    mpCurrentRes = nullptr;
    mIsWarpDungeon = false;
}

cGUIFloorManager::~cGUIFloorManager() {
}

void cGUIFloorManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mFloorId", &mFloorId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParamArray", static_cast<MtObject*>(&mParamArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHitGroupNo", &mHitGroupNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsWarpDungeon", &mIsWarpDungeon, 0u, 0u);
}

void cGUIFloorManager::release() {
    if (mParamArray.size() != 0) {
        u32 v0_0 = mParamArray.size();
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            MtObject* t0 = mParamArray.getBuffer()[static_cast<int>(i0_3)];
            if (t0 == nullptr) {
                v1_0 = v0_0;
            } else {
                cParam* pParam = static_cast<cParam*>(t0);
                if (pParam->mpRes == nullptr) {
                    v1_0 = v0_0;
                } else {
                    pParam->mpRes->release();
                    pParam->mpRes = nullptr;
                    v1_0 = mParamArray.size();
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mpCurrentRes = nullptr;
    mIsWarpDungeon = false;
}

void cGUIFloorManager::add(rGUIMapSetting* pRes, s32 gropuNo) {
    if (pRes != nullptr) {
        cParam* pParam = new(16) cParam();
        if (pParam != nullptr) {
            // workaround
            *reinterpret_cast<rGUIMapSetting**>(reinterpret_cast<u8*>(pParam) + 0x8) = pRes;
            pRes->addRef();
            // workaround
            *reinterpret_cast<s32*>(reinterpret_cast<u8*>(pParam) + 0x14) = gropuNo;
            mParamArray.add(pParam);
            if (gropuNo != -1) {
                mIsWarpDungeon = true;
            }
        }
    }
}

__attribute__((weak)) const MtFloat2& cGUIFloorManager::getCenter(u32 idx) {
    DDON_STUB("cGUIFloorManager::getCenter")
    __builtin_unreachable();
}

u32 cGUIFloorManager::getTextureNumX(u32 idx) {
    if (idx != 0xFFFFFFFFu) {
        if (idx < mParamArray.mLength) {
            if (mParamArray.getBuffer()[static_cast<int>(idx)] != nullptr) {
                if (static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes != nullptr) {
                    return static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes->mTextureNumX;
                }
            }
        }
    } else {
        if (mParamArray.mLength != 0) {
            if (mpCurrentRes != nullptr) {
                return mpCurrentRes->mTextureNumX;
            }
        }
    }
    return 0;
}

u32 cGUIFloorManager::getTextureNumY(u32 idx) {
    if (idx != 0xFFFFFFFFu) {
        if (idx < mParamArray.mLength) {
            if (mParamArray.getBuffer()[static_cast<int>(idx)] != nullptr) {
                if (static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes != nullptr) {
                    return static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes->mTextureNumY;
                }
            }
        }
    } else {
        if (mParamArray.mLength != 0) {
            if (mpCurrentRes != nullptr) {
                return mpCurrentRes->mTextureNumY;
            }
        }
    }
    return 0;
}

f32 cGUIFloorManager::getFoundationScale(u32 idx) {
    if (idx != 0xFFFFFFFFu) {
        if (idx < mParamArray.mLength) {
            if (mParamArray.getBuffer()[static_cast<int>(idx)] != nullptr) {
                if (static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes != nullptr) {
                    return static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes->mFoundationScale;
                }
            }
        }
    } else {
        if (mParamArray.mLength != 0) {
            if (mpCurrentRes != nullptr) {
                return mpCurrentRes->mFoundationScale;
            }
        }
    }
    return 0.0f;
}

f32 cGUIFloorManager::getOffsetPosX(u32 idx) {
    if (idx != 0xFFFFFFFFu) {
        if (idx < mParamArray.mLength) {
            if (mParamArray.getBuffer()[static_cast<int>(idx)] != nullptr) {
                if (static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes != nullptr) {
                    return static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes->mOffsetPosX;
                }
            }
        }
    } else {
        if (mParamArray.mLength != 0) {
            if (mpCurrentRes != nullptr) {
                return mpCurrentRes->mOffsetPosX;
            }
        }
    }
    return 0.0f;
}

f32 cGUIFloorManager::getOffsetPosY(u32 idx) {
    if (idx != 0xFFFFFFFFu) {
        if (idx < mParamArray.mLength) {
            if (mParamArray.getBuffer()[static_cast<int>(idx)] != nullptr) {
                if (static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes != nullptr) {
                    return static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes->mOffsetPosY;
                }
            }
        }
    } else {
        if (mParamArray.mLength != 0) {
            if (mpCurrentRes != nullptr) {
                return mpCurrentRes->mOffsetPosY;
            }
        }
    }
    return 0.0f;
}

s32 cGUIFloorManager::getFloorBaseId(u32 idx, bool bOfs) {
    // Approximate from the ELF
    if (idx != 0xFFFFFFFFu) {
        if (idx < mParamArray.mLength) {
            if (mParamArray.getBuffer()[static_cast<int>(idx)] != nullptr) {
                if (static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes != nullptr) {
                    if (bOfs) {
                        return static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes->mFloorBaseId + static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mFloorBaseIdOfs;
                    } else {
                        return static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes->mFloorBaseId;
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        if (mParamArray.mLength != 0) {
            if (mpCurrentRes != nullptr) {
                if (bOfs) {
                }
                return mpCurrentRes->mFloorBaseId;
            }
        }
        return 0;
    }
}

u32 cGUIFloorManager::getHouseTopNum(u32 idx) {
    if (idx != 0xFFFFFFFFu) {
        if (idx < mParamArray.mLength) {
            if (mParamArray.getBuffer()[static_cast<int>(idx)] != nullptr) {
                if (static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes != nullptr) {
                    return static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mpRes->getHouseTopNum();
                }
            }
        }
    } else {
        if (mParamArray.mLength != 0) {
            if (mpCurrentRes != nullptr) {
                return mpCurrentRes->getHouseTopNum();
            }
        }
    }
    return 0;
}

s32 cGUIFloorManager::getFloorGroupNo(u32 idx) {
    if (idx != 0xFFFFFFFFu) {
        if (idx < mParamArray.mLength) {
            return static_cast<cGUIFloorManager::cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->getFloorGroupNo();
        }
    }
    return -1;
}

void cGUIFloorManager::update() {
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        s32 t0 = getFloorIdFromPos(sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), mHitPartsIdx, mHitIdx, mHitGroupNo, -1);
        if (t0 == 1024) {
            mpCurrentRes = nullptr;
            mFloorId = 1024;
            mPartsIndex = 0;
            mHitPartsIdx = 0xFFFFFFFF;
            mHitIdx = 0xFFFFFFFF;
        } else {
            if (mHitPartsIdx < mParamArray.mLength) {
                mpCurrentRes = static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(mHitPartsIdx)])->mpRes;
            }
            mFloorId = t0;
            mPartsIndex = mHitPartsIdx;
        }
        execHitPartyCheck();
        execHitNpcCheck();
    } else {
        execHitPartyCheck();
        execHitNpcCheck();
    }
}

__attribute__((weak)) void cGUIFloorManager::execHitPartyCheck() {
    DDON_STUB("cGUIFloorManager::execHitPartyCheck")
    /* stub */
}

__attribute__((weak)) void cGUIFloorManager::execHitNpcCheck() {
    DDON_STUB("cGUIFloorManager::execHitNpcCheck")
    /* stub */
}

s32 cGUIFloorManager::getFloorIdFromPos(const MtVector3& vPos, u32& uHitPartsIdx, u32& uHitIdx, s32& uHitGroupNo, s32 sPartsIdx) {
    u32 uHitPartsIdxNext = uHitPartsIdx;
    u32 uHitIdxNext = uHitIdx;
    s32 sFloorIdNext = mFloorId;
    MtVector3 vPosChk = vPos;
    f32 fOfsY = 0.0f;
    f32 fOfsZ = 0.0f;
    for (u32 i = 0; i < mParamArray.length(); i++) {
        if (mParamArray[i]->mpRes == nullptr) {
            continue;
        }
        if (sPartsIdx < 0 || i == static_cast<u32>(sPartsIdx)) {
            for (u32 j = 0; j < mParamArray[i]->mpRes->mArray.length(); j++) {
                rGUIMapSetting::cData* pData = mParamArray[i]->mpRes->mArray[j];
                if (pData != nullptr && pData->mpShape != nullptr) {
                    if (pData->mpShape->hitCheck(vPosChk)) {
                        s32 sFloorBaseId = mParamArray[i]->mpRes->mFloorBaseId + mParamArray[i]->getFloorBaseIdOfs();
                        s32 sFloorId = sFloorBaseId + pData->mFloorId;
                        uHitPartsIdxNext = i;
                        uHitIdxNext = j;
                        uHitGroupNo = mParamArray[i]->mFloorGroupNo;
                        sFloorIdNext = sFloorId;
                        if (sFloorId == mFloorId) {
                            uHitPartsIdx = i;
                            uHitIdx = j;
                            return sFloorId;
                        }
                    }
                }
            }
        }
        switch (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapType()) {
        case 0:
            if (i < static_cast<sAreaExt*>(sArea::getInstance())->getPartsNum() - 1) {
                uStagePartsCtrl* pStagePartsCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStagePartsCtrl();
                if (pStagePartsCtrl != nullptr) {
                    MtVector3 vPosConnect = pStagePartsCtrl->getStartPos(i + 1);
                    fOfsY = -vPosConnect.y;
                    fOfsZ = -vPosConnect.z;
                }
            }
            break;
        case 3:
            if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                if (i < static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->getPartsNum(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage()) - 1) {
                    fOfsY = -static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->getPartsOffsetY(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage(), i + 1);
                    fOfsZ -= static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->getPartsSizeZLength(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage(), i);
                }
            }
            break;
        }
        vPosChk.y = vPos.y + fOfsY;
        vPosChk.z = vPos.z + fOfsZ;
    }
    uHitPartsIdx = uHitPartsIdxNext;
    uHitIdx = uHitIdxNext;
    return sFloorIdNext;
}

void cGUIFloorManager::setFloorBaseIdOfs(u32 idx, s32 sFloorBaseIdOfs) {
    if (idx == 0xFFFFFFFFu) {
        return;
    }
    if (idx < mParamArray.mLength) {
        static_cast<cParam*>(mParamArray.getBuffer()[static_cast<int>(idx)])->mFloorBaseIdOfs = sFloorBaseIdOfs;
    }
}

inline cGUIFloorManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFloorManager::MyDTI cGUIFloorManager::DTI("cGUIFloorManager", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* cGUIFloorManager::MyDTI::newInstance() const {
    return new (16u) cGUIFloorManager;
}

const MtDTI& cGUIFloorManager::cParam::getDTI() const {
    return cGUIFloorManager::cParam::DTI;
}

cGUIFloorManager::cParam::~cParam() {
    if (mpRes == nullptr) {
        return;
    }
    mpRes->release();
    mpRes = nullptr;
}

void cGUIFloorManager::cParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::cGUIFloorManager::cParam::getResource), reinterpret_cast<MT_MFUNC>(&::cGUIFloorManager::cParam::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* cGUIFloorManager::cParam::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIFloorManager::cParam::setResource(rGUIMapSetting* pRes) {
    if (mpRes != nullptr) {
        mpRes->release();
        mpRes = nullptr;
    }
    mpRes = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

static auto ddon_emit_0x0198a500 __attribute__((used)) = &cGUIFloorManager::cParam::getResource;

inline cGUIFloorManager::cParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFloorManager::cParam::MyDTI cGUIFloorManager::cParam::DTI("cGUIFloorManager::cParam", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cGUIFloorManager::cParam::MyDTI::newInstance() const {
    return new (16u) cGUIFloorManager::cParam;
}

template MtTypedArray<cGUIFloorManager::cParam>::~MtTypedArray();

