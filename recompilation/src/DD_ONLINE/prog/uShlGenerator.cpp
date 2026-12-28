// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlGenerator.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "cpLockOn.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uShlGenerator::MyDTI::newInstance() const {
    return new (16u) uShlGenerator;
}

MtObject* cShlParamGenerator::MyDTI::newInstance() const {
    return new (16u) cShlParamGenerator;
}

MtObject* cShlParamGenerator::cShootCtrlParam::MyDTI::newInstance() const {
    return new (16u) cShlParamGenerator::cShootCtrlParam;
}

void* cShlParamGenerator::cShootCtrlParam::operator new(size_t sz, u32 align) {
    return cShlParamGenerator::cShootCtrlParam::getAllocator()->memAlloc(sz, align, cShlParamGenerator::cShootCtrlParam::DTI.getID());
}

void cShlParamGenerator::cShootCtrlParam::operator delete(void* p_addr) {
    cShlParamGenerator::cShootCtrlParam::getAllocator()->memFree(p_addr);
}

uShlGenerator::uShlGenerator() {
    mInitDir.x = 0.0f;
    mInitDir.y = 0.0f;
    mIsLockon = false;
    mShlSetLimit = 0;
    mShlSetNum = 0;
    mShlSetFrame = 0.0f;
    mInitDir.z = 1.0f;
    mInitDir.pad_ = 0.0f;
}

uShlGenerator::~uShlGenerator() {
}

void uShlGenerator::setup() {
    uShlBase::setup();
    if ((getShlParam()->generatorOption & (cShlParamGenerator::CO_CREATE_TO_TARGET_POS | cShlParamGenerator::CO_OFFSET_DIR_INIT_TARGET)) != 0) {
        bool result = false;
        if (mpOwner != nullptr && mpOwner->isEnable() && mpOwner->isMaster()) {
            uDDOModel* pTgt = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(mShotReqInfo.mTargetUId));
            if (pTgt != nullptr && pTgt->isEnable()) {
                setTarget(pTgt);
                result = true;
            }
        }
        mIsLockon = result;
    }
}

void uShlGenerator::initSub() {
    uShlBase::initSub();
    if ((getShlParam()->generatorOption & cShlParamGenerator::CO_OFFSET_DIR_INIT_TARGET) != 0) {
        uDDOModel* ptarget = getTarget();
        if (mpOwner != nullptr && ptarget != nullptr) {
            MtVector3 vec = ptarget->mPos - mPos;
            vec.y = 0.0f;
            if (vec.length() > 0.0f) {
                mInitDir = vec.normalizeFast();
            } else {
                mInitDir = MtVector3(0.0f, 0.0f, 1.0f);
            }
        } else {
            mInitDir = mWmat.m[2];
        }
    }
}

void uShlGenerator::updateSub() {
    if (mShlSetLimit > 0 && mShlSetNum >= mShlSetLimit) {
        requestKill();
        return;
    }
    if (mShlSetNum >= getShlParam()->shlList.length()) {
        requestKill();
        return;
    }
    while (true) {
        const cShlParamGenerator::cShootCtrlParam* pParam = static_cast<const cShlParamGenerator::cShootCtrlParam*>(getShlParam()->shlList[mShlSetNum]);
        if (mShlSetFrame >= pParam->waitFrame) {
            MtVector3 realOffset = pParam->offset;
            if (getShlParam()->isOwnerScaleOffset) {
                if (getOwner() != nullptr) {
                    realOffset *= getOwner()->mScale.x;
                }
            }
            MtVector3 pos = realOffset;
            pos.x += nDDOMath::random(-pParam->offsetRnd.x, pParam->offsetRnd.x);
            pos.y += nDDOMath::random(-pParam->offsetRnd.y, pParam->offsetRnd.y);
            pos.z += nDDOMath::random(-pParam->offsetRnd.z, pParam->offsetRnd.z);
            setShl(pParam->shlNo, pos,
                pParam->degX + nDDOMath::random(-pParam->degRndX, pParam->degRndX),
                pParam->degY + nDDOMath::random(-pParam->degRndY, pParam->degRndY));
            mShlSetNum++;
            if (mShlSetNum >= getShlParam()->shlList.length()) {
                requestKill();
                mIsKillReq = true;
                break;
            }
        } else {
            if ((getShlParam()->generatorOption & cShlParamGenerator::CO_ACTIVE_OWNER_DELTA_TIME) != 0 && mpOwner != nullptr) {
                mShlSetFrame += mpOwner->getDeltaTime();
            } else {
                mShlSetFrame += getDeltaTime();
            }
            break;
        }
    }
}

__attribute__((weak)) void uShlGenerator::setShl(u32 shlNo, const MtVector3& offset, f32 degX, f32 degY) {
    DDON_STUB("uShlGenerator::setShl")
    /* stub */
}

void cShlParamGenerator::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "isOwnerScaleOffset", &isOwnerScaleOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "generatorOption", &generatorOption, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlList", static_cast<MtObject*>(&shlList), 0u, 0u);
}

void cShlParamGenerator::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
}

cShlParamGenerator::~cShlParamGenerator() {
    for (u32 i = 0; i < shlList.mLength; i++) {
        delete shlList.mpArray[i];
    }
    if (shlList.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(shlList.mpArray));
    }
    shlList.mpArray = nullptr;
    shlList.mBufsiz = 0;
    shlList.mLength = 0;
}

const MtDTI& cShlParamGenerator::getDTI() const {
    return cShlParamGenerator::DTI;
}

MtDTI& cShlParamGenerator::getShlDTI() const {
    return uShlGenerator::DTI;
}

__attribute__((weak)) void cShlParamGenerator::addShlList(const cShlParamGenerator* pParam) {
    DDON_STUB("cShlParamGenerator::addShlList")
    /* stub */
}

const MtDTI& uShlGenerator::getDTI() const {
    return uShlGenerator::DTI;
}

const MtDTI& cShlParamGenerator::cShootCtrlParam::getDTI() const {
    return cShlParamGenerator::cShootCtrlParam::DTI;
}

void cShlParamGenerator::cShootCtrlParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "waitFrame", &waitFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNo", &shlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "offset", &offset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "offsetRnd", &offsetRnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "degX", &degX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "degY", &degY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "degRndX", &degRndX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "degRndY", &degRndY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "joint", &joint, 0u, 0u);
}

inline uShlGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlGenerator::MyDTI uShlGenerator::DTI("uShlGenerator", &::uShlBase::DTI, 10960ul, 0u, 0u);

inline cShlParamGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamGenerator::MyDTI cShlParamGenerator::DTI("cShlParamGenerator", &::cShlParamBase::DTI, 400ul, 0u, 0u);

inline cShlParamGenerator::cShootCtrlParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamGenerator::cShootCtrlParam::MyDTI cShlParamGenerator::cShootCtrlParam::DTI("cShlParamGenerator::cShootCtrlParam", &::MtObject::DTI, 80ul, 0u, 0u);

